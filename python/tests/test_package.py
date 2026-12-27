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
import threading
from pathlib import Path

import numpy as np
import pytest

import narry as xp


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


def test_the_examples_of_the_readme():
    readme = (Path(__file__).parents[1] / "README.md").read_text(encoding="utf-8")
    examples = re.findall(r"```python\n(.*?)```\n```text\n(.*?)```", readme, re.S)
    assert len(examples) == 2
    for code, printed in examples:
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            exec(code, {})
        assert out.getvalue() == printed
