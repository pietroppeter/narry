"""What the package adds to the library: brackets, sharing with NumPy, errors, and several threads at once."""
import contextlib
import copy
import gc
import importlib.metadata
import io
import itertools
import pickle
import random
import re
import sys
import threading
from pathlib import Path

import numpy as np
import pytest

import narry as xp

needs_threads = pytest.mark.skipif(sys.platform == "emscripten", reason="a web page has one thread")


def test_version():
    assert xp.__version__ == importlib.metadata.version("narry")


PARTS = [0, -1, slice(None), slice(None, None, -1), slice(1, None), slice(0, 0), ..., None, np.array([0, 1, -1]), np.array([[0], [1]]), np.array([True, False])]


@pytest.mark.parametrize("length", [1, 2, 3])
def test_brackets_read_and_write_as_numpys(length):
    a = np.arange(16.0).reshape(2, 2, 2, 2)
    ours = lambda key: tuple(xp.asarray(k) if isinstance(k, np.ndarray) else k for k in key)
    done = 0
    for key in itertools.product(PARTS, repeat=length):
        try:
            want = a[key]
        except IndexError:
            with pytest.raises((IndexError, ValueError)):
                xp.asarray(a)[ours(key)]
            continue
        got = np.asarray(xp.asarray(a)[ours(key)])
        assert got.shape == want.shape and (got == want).all(), key
        target, mine = a.copy(), xp.asarray(a)
        places = [k for k in key if isinstance(k, np.ndarray)]
        if len(places) < 2:  # with repeated places the last write stays, and which is last is not promised
            values = -1.0 - np.arange(want.size).reshape(want.shape)
            target[key] = values
            mine[ours(key)] = xp.asarray(values)
            assert (np.asarray(mine) == target).all(), key
        done += 1
    assert done > 5


def test_a_wrong_index_is_an_error():
    x = xp.zeros((3, 4))
    for key in [(3,), (0, 4), (slice(None), xp.asarray([4])), (xp.asarray([0]), xp.asarray([-5])), (0, 0, 0), xp.asarray([True]), (..., ...), xp.asarray([0.5])]:
        with pytest.raises(IndexError):
            x[key]


def test_a_float_does_not_go_into_whole_numbers():
    x = xp.asarray([1, 2, 3])
    with pytest.raises(TypeError):
        x[0] = 0.5
    with pytest.raises(TypeError):
        x += 0.5
    x[0] = True
    assert x.tolist() == [1, 2, 3]


def test_a_number_that_does_not_fit():
    small = xp.asarray([1, 200], dtype=xp.uint8)
    for wrong in (lambda: small + 300, lambda: xp.full((2,), -1, dtype=xp.uint16), lambda: xp.asarray([1, 300], dtype=xp.uint8)):
        with pytest.raises(OverflowError):
            wrong()
    assert (small < 300).tolist() == [True, True] and (small == -1).tolist() == [False, False] and (300 > small).tolist() == [True, True]
    assert xp.asarray(2**64 - 1).dtype is xp.uint64


def test_errors_say_whose_fault_it_was():
    with pytest.raises(xp.linalg.LinAlgError, match="no inverse"):
        xp.linalg.inv(xp.zeros((2, 2)))
    with pytest.raises(ValueError) as wrong:
        xp.linalg.inv(xp.zeros((2, 3)))
    assert wrong.type is ValueError
    with pytest.raises(ValueError, match="broadcast"):
        xp.zeros((2, 3)) + xp.zeros((4,))


def test_numbers_from_numpy_and_back():
    for name in xp.__array_namespace_info__().dtypes():
        a = np.arange(24).reshape(2, 3, 4).astype(name)
        for b in (a, a.T, a[::-1, :, ::2], a[1, 2, 3], a[:0], np.asfortranarray(a), a.astype(np.dtype(name).newbyteorder(">"))):
            x = xp.asarray(b)
            assert x.dtype.name == name and x.shape == b.shape
            back = np.asarray(x)
            assert back.dtype == np.dtype(name) and (back == b).all()
            assert (np.asarray(xp.permute_dims(x, tuple(range(x.ndim))[::-1])) == b.T).all()
    raw = np.frombuffer(b"x" + np.arange(3.0).tobytes(), dtype="u1")[1:].view("f8")       # at an odd address
    assert xp.asarray(raw).tolist() == [0.0, 1.0, 2.0]


def test_sharing():
    a = np.arange(6.0)
    lent = xp.asarray(a, copy=False)
    lent[0] = 9
    back = np.asarray(lent, copy=False)
    back[1] = 8
    assert a[:2].tolist() == [9, 8] and xp.asarray(a)[0] == 9
    own = xp.asarray(a)
    own[0] = 1
    assert a[0] == 9
    a.flags.writeable = False
    with pytest.raises(ValueError):
        xp.from_dlpack(a)[0] = 0
    x = xp.asarray([1.0, 2.0])
    kept = np.from_dlpack(x[::-1])
    del x
    gc.collect()
    assert kept.tolist() == [2.0, 1.0]



def test_copy_and_pickle():
    x = xp.asarray([[1.0, 2.0], [3.0, 4.0]]).T
    for y in (copy.deepcopy(x), pickle.loads(pickle.dumps(x))):
        assert y.tolist() == x.tolist() and y.dtype is x.dtype


def test_text():
    assert str(xp.asarray([[1, 2], [3, 4]])) == "[[1, 2], [3, 4]]"
    assert repr(xp.asarray([True])) == "narry.Array([true], dtype=bool)"
    assert len(str(xp.zeros((40, 40)))) > 100


def test_the_backend_that_records():
    x = xp.asarray([1.0, 2.0], device="tape")
    assert (x + 1).device == "tape" and (x + 1).tolist() == [2.0, 3.0] and np.asarray(x).tolist() == [1.0, 2.0]
    with pytest.raises(ValueError):
        xp.set_backend("mars")


@needs_threads
def test_eight_threads_on_the_same_arrays():
    """Views, answers, errors, and parcels given back by a thread that did not make them. One count of owners gone wrong is a crash, or a number that is not ours."""
    shared, wrong = xp.reshape(xp.arange(64.0), (8, 8)), []
    pool = [np.from_dlpack(shared[i]) for i in range(8)]

    def work(seed):
        rng = random.Random(seed)
        try:
            for _ in range(1500):
                i = rng.randrange(8)
                view = shared[i]
                if float(xp.sum(view)) != sum(range(8 * i, 8 * i + 8)): wrong.append("sum")
                pool[rng.randrange(8)] = np.from_dlpack(shared.T[i] if rng.random() < 0.5 else view + 1)
                mine = xp.from_dlpack(np.arange(5.0))
                if (mine + mine).tolist() != [0.0, 2.0, 4.0, 6.0, 8.0]: wrong.append("lent")
                try:
                    view + mine
                    wrong.append("no error")
                except ValueError as e:
                    if "(8) and (5)" not in str(e): wrong.append(str(e))
        except Exception as e:
            wrong.append(repr(e))
    threads = [threading.Thread(target=work, args=(k,)) for k in range(8)]
    for t in threads: t.start()
    for t in threads: t.join(120)
    assert not any(t.is_alive() for t in threads), "a thread waits for ever"
    assert not wrong, wrong[:5]


def test_the_examples_of_the_readme(tmp_path, monkeypatch):
    readme = (Path(__file__).parents[1] / "README.md").read_text(encoding="utf-8")
    examples = re.findall(r"```python\n(.*?)```\n```text\n(.*?)```", readme, re.S)
    assert len(examples) == 6
    monkeypatch.chdir(tmp_path)
    for code, printed in examples:
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            exec(code, {})
        assert out.getvalue() == printed


# ---- beyond the standard

def test_a_generator_starts_again_and_is_one_object():
    rng = xp.random.RandomState([3, 4])
    first = rng.random_sample(5).tolist()
    assert rng.random_sample(5).tolist() != first
    rng.seed([3, 4])
    assert rng.random_sample(5).tolist() == first == np.random.RandomState([3, 4]).random_sample(5).tolist()                  # to the bit: no logarithm, whose last digit is the system's
    assert xp.random.RandomState().random() != xp.random.RandomState().random()
    for copied in (copy.copy, copy.deepcopy, pickle.dumps):
        with pytest.raises(TypeError):
            copied(rng)


def test_draws_as_numpys_other_spellings():
    ours, theirs = xp.random.RandomState(8), np.random.RandomState(8)
    for draw in [lambda r: r.rand(), lambda r: r.rand(2, 3), lambda r: r.randn(), lambda r: r.randn(4), lambda r: r.random(3), lambda r: r.randint(9), lambda r: r.randint(3, 9),
                 lambda r: r.randint(9, size=(2, 2)), lambda r: r.choice([5, 6, 7]), lambda r: r.choice([5, 6, 7], 2, p=[0.5, 0.25, 0.25]), lambda r: r.permutation([[1, 2], [3, 4], [5, 6]]),
                 lambda r: r.uniform(size=3), lambda r: r.exponential()]:
        got, want = draw(ours), draw(theirs)
        assert isinstance(got, xp.Array) == isinstance(want, np.ndarray)
        assert np.allclose(np.asarray(got), want, rtol=1e-14, atol=0)


def test_wrong_draws():
    rng = xp.random.RandomState(0)
    for wrong in [lambda: rng.randint(5, 5), lambda: rng.choice(3, 4, replace=False), lambda: rng.normal(scale=-1), lambda: xp.random.RandomState(-1), lambda: xp.random.RandomState([]),
                  lambda: xp.random.RandomState(1, device="abacus")]:
        with pytest.raises(ValueError):
            wrong()
    with pytest.raises(TypeError):
        rng.shuffle([1, 2])


@needs_threads
def test_many_threads_draw_from_one_generator():
    rng, seen = xp.random.RandomState(1), []

    def work():
        for _ in range(200):
            seen.append(rng.random())
            if len(seen) % 50 == 0: rng.seed(len(seen))
    threads = [threading.Thread(target=work) for _ in range(8)]
    for t in threads: t.start()
    for t in threads: t.join()
    assert len(seen) == 1600 and all(0 <= x < 1 for x in seen)


def test_drawings(tmp_path):
    x = xp.reshape(xp.arange(6), (2, 3))
    picture = xp.draw(x, memory=True, mark=x[:, 1], legend="six numbers")
    assert picture.startswith("<svg") and "six numbers" in picture and picture != xp.draw(x)
    assert xp.draw(x, mark=[1, 4]) == xp.draw(x, mark=x[:, 1])
    assert x._repr_svg_() == picture._repr_svg_().__class__(xp.draw(x))
    picture.save(tmp_path / "x.svg")
    assert (tmp_path / "x.svg").read_text(encoding="utf-8") == picture
    assert xp.draw_text(x).split()[-6:] == list("012345")
    assert len(xp.draw(xp.zeros((2000, 2000)))) < 200_000                          # a long axis is its two ends
    for y in [xp.zeros(()), xp.zeros((0, 3)), xp.asarray([1 + 2j]), xp.asarray([True]), xp.asarray(xp.nan), x.to_device("tape")]:
        assert y._repr_svg_().startswith("<svg")
    with pytest.raises(ValueError):
        xp.draw(x, mark=x + 1)


@pytest.mark.parametrize("dtype", ["float32", "float64", "complex128"])
def test_triangles_and_factors(dtype):
    rng = np.random.RandomState(2)
    a = rng.normal(size=(20, 20)).astype(dtype) + (1j * rng.normal(size=(20, 20)) if dtype == "complex128" else 0) + 20 * np.eye(20, dtype=dtype)
    b, near = rng.normal(size=(20, 3)).astype(dtype), 1e-4 if dtype == "float32" else 1e-12
    for lower in (False, True):
        half = np.tril(a) if lower else np.triu(a)
        for trans, turned in [(0, half), (1, half.T), ("T", half.T), ("C", half.conj().T)]:
            x = np.asarray(xp.linalg.solve_triangular(xp.asarray(a), xp.asarray(b), trans=trans, lower=lower))
            assert np.abs(turned @ x - b).max() < near
    unit = np.triu(a, 1) / 20 + np.eye(20)
    assert np.abs(unit @ np.asarray(xp.linalg.solve_triangular(xp.asarray(a / 20), xp.asarray(b), unit_diagonal=True)) - b).max() < near * 10
    whole = a @ a.conj().T
    for upper in (False, True):
        x = np.asarray(xp.linalg.cho_solve((xp.linalg.cholesky(xp.asarray(whole), upper=upper), not upper), xp.asarray(b)))
        assert np.abs(whole @ x - b).max() < near * 100
    with pytest.raises(xp.linalg.LinAlgError):
        xp.linalg.solve_triangular(xp.zeros((2, 2)), xp.ones((2,)))


def test_strides_and_shared_memory():
    x = xp.reshape(xp.arange(12), (3, 4))
    assert xp.strides(x) == (4, 1) and xp.strides(x.T) == (1, 4) and xp.strides(x[::-1, ::2]) == (-4, 2)
    assert xp.shares_memory(x, x[1:]) is True and xp.shares_memory(x, x + 0) is False
    with pytest.raises(ValueError):
        xp.strides(x.to_device("tape"))


def test_a_block_is_read_and_written():
    a = np.arange(12).reshape(3, 4)
    x = xp.asarray(a)
    assert (np.asarray(x[xp.ix_([2, 0], [1, 3])]) == a[np.ix_([2, 0], [1, 3])]).all()
    x[xp.ix_([True, False, True], [0, 1])] += 100
    a[np.ix_([True, False, True], [0, 1])] += 100
    assert (np.asarray(x) == a).all()
    with pytest.raises(ValueError):
        xp.ix_([[1, 2]], [0])


def test_vectorize_as_numpys():
    def step(a, b): return a - b if a > b else a + b
    a, b = np.arange(12).reshape(3, 4), np.linspace(-1, 1, 4)
    for x, y in [(a, b), (a.T, 2), (b, 0.5), (a % 3 == 0, a), (a.astype(np.uint8), a), (b * 1j + b, b)]:
        f = (lambda a, b: a * b + 1) if np.iscomplexobj(x) else step
        want = np.vectorize(f)(x, y)
        got = xp.vectorize(f)(xp.asarray(x), xp.asarray(y) if isinstance(y, np.ndarray) else y)
        name = "int64" if want.dtype == np.dtype(int) else want.dtype.name       # NumPy's own whole number has 32 bits in a web page
        assert got.dtype.name == name and (np.asarray(got) == want).all()
    assert xp.vectorize(step)(xp.asarray(b, dtype=xp.float32), 1.0).dtype is xp.float32
    assert xp.vectorize(lambda t: t > 1)(xp.asarray(b)).dtype is xp.bool
    with pytest.raises(ValueError):
        xp.vectorize(step)(xp.zeros((0, 2)), 1.0)
    assert xp.vectorize(step, otypes=[xp.float64])(xp.zeros((0, 2)), 1.0).shape == (0, 2)


@pytest.mark.parametrize("weighed", [False, True])
def test_bincount_as_numpys(weighed):
    rng = np.random.RandomState(4)
    for n, minlength in [(0, 0), (0, 3), (50, 0), (50, 20)]:
        a, w = rng.randint(0, 9, n), rng.random_sample(n)
        got = np.asarray(xp.bincount(xp.asarray(a), xp.asarray(w) if weighed else None, minlength=minlength))
        want = np.bincount(a, w if weighed else None, minlength)
        counted = np.dtype('int64') if want.dtype == np.intp else want.dtype  # NumPy counts in the machine's own whole number, which has 32 bits in a web page
        assert n == 0 or got.dtype == counted  # of no numbers at all NumPy counts in int64, whatever the weights
        assert got.tolist() == want.tolist()
    for wrong in [xp.asarray([1, -1]), xp.asarray([1.0]), xp.asarray([[1]])]:
        with pytest.raises(ValueError):
            xp.bincount(wrong)
