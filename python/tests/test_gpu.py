"""Arrays on a GPU, from Python. Without the package `wgpu` (the extra `gpu`), or without a GPU, there is only the error to look at."""
import os

import numpy as np
import pytest

import narry as xp

here = "gpu" in xp.__array_namespace_info__().devices()
if os.environ.get("NARRY_WANTS_GPU"):
    assert here, "NARRY_WANTS_GPU says that this machine has a GPU"
on_gpu = pytest.mark.skipif(not here, reason="no GPU here")
rng = np.random.RandomState(0)
X, Y = rng.random_sample((2, 50, 7)).astype("float32")


def test_without_one_the_error_says_what_to_do():
    if here:
        assert xp.zeros(3, device="gpu").device == "gpu"
    else:
        with pytest.raises(RuntimeError, match="no array on a GPU here"):
            xp.zeros(3, device="gpu")
    assert xp.zeros(3).device == "cpu"


@on_gpu
@pytest.mark.parametrize("name, f", [
    ("a formula", lambda m, x, y: (x - y) ** 2 / (x + 1) + 3), ("a product", lambda m, x, y: x @ y.T), ("a sum by columns", lambda m, x, y: m.sum(x, axis=0)),
    ("a mean", lambda m, x, y: m.mean(x)), ("functions", lambda m, x, y: m.exp(-x) + m.sqrt(y)), ("a view", lambda m, x, y: x[1:, ::2] * y[:-1, ::2]),
    ("a mask", lambda m, x, y: x[x > 0.5]), ("a choice", lambda m, x, y: m.where(x < y, x, y)), ("the largest", lambda m, x, y: m.max(x, axis=1)),
    ("places", lambda m, x, y: x[m.asarray([3, 1, 4]), 2]), ("a sort", lambda m, x, y: m.sort(x, axis=1))])
def test_as_numpys(name, f):
    got = f(OnGpu, xp.asarray(X, device="gpu"), xp.asarray(Y, device="gpu"))
    assert got.device == "gpu" and got.dtype == xp.float32
    np.testing.assert_allclose(np.asarray(got), f(np, X, Y), rtol=1e-5)


class OnGpu:
    """narry, making its new arrays on the GPU."""
    asarray = staticmethod(lambda x: xp.asarray(x, device="gpu"))


for _name in ["sum", "mean", "exp", "sqrt", "where", "max", "sort"]:
    setattr(OnGpu, _name, staticmethod(getattr(xp, _name)))


@on_gpu
def test_written_in_place():
    x = xp.asarray(X, device="gpu")
    row = x[1, ...]
    x[1, ...] = 7
    x -= 1
    assert xp.all(row == 6) and np.array_equal(np.asarray(x[0, ...]), X[0] - 1)


@on_gpu
def test_there_numbers_have_32_bits():
    x = xp.arange(5, device="gpu")
    assert x.dtype == xp.int32 and xp.ones(2, device="gpu").dtype == xp.float32
    assert xp.zeros(2, dtype=xp.int64, device="gpu").dtype == xp.int32            # a whole dtype it lacks is the one it has
    assert xp.sum(x, dtype=xp.int64).dtype == xp.int32
    with pytest.raises(OverflowError):
        xp.asarray([2 ** 40]).to_device("gpu")
    with pytest.raises(ValueError, match="no float64"):                          # digits are lost only when somebody says so
        xp.asarray([0.1], dtype=xp.float64).to_device("gpu")
    assert xp.astype(xp.asarray([0.1]), xp.float32).to_device("gpu").to_device("cpu").device == "cpu"
    assert xp.__array_namespace_info__().default_dtypes(device="gpu")["real floating"] == xp.float32


@on_gpu
def test_two_devices_do_not_mix_by_themselves():
    with pytest.raises(ValueError):
        xp.ones(3, device="gpu") + xp.ones(3, dtype=xp.float32)


@on_gpu
def test_the_same_random_numbers_on_the_gpu():
    a = xp.random.RandomState(3, device="gpu").normal(size=100)
    assert a.device == "gpu" and np.array_equal(np.asarray(a), np.asarray(xp.random.RandomState(3).normal(size=100)).astype("float32"))


@on_gpu
def test_strict_and_what_it_does():
    x = xp.asarray(X, device="gpu")
    xp.gpu_strict(True)
    try:
        assert float(xp.sum(x * 2)) == pytest.approx(2 * X.sum(), rel=1e-5)
        with pytest.raises(ValueError):
            xp.sort(x)
    finally:
        xp.gpu_strict(False)
    assert xp.sort(x).device == "gpu"
