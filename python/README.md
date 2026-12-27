# narry for Python

An array library written in [Nim](https://nim-lang.org), with the functions of the
[Python array API standard](https://data-apis.org/array-api/latest/) and NumPy's values. Libraries that take arrays of the
standard, such as scikit-learn, take narry's.

```python
import narry as xp

x = xp.asarray([[2.0, 1.0], [1.0, 3.0]])
print(xp.sum(x, axis=0), x @ x.T, sep="\n")
b = xp.asarray([4.0, 7.0])
print(xp.linalg.solve(x, b))
x[x > 1] = 0
print(x)
```
```text
[3.0, 4.0]
[[5.0, 5.0], [5.0, 10.0]]
[1.0, 2.0]
[[0.0, 1.0], [1.0, 0.0]]
```

To and from NumPy, with a copy or without:

```python
import narry as xp
import numpy as np

a = np.arange(4.0)
# the same numbers in memory
x = xp.asarray(a, copy=False)
x[0] = 10
print(a, np.asarray(x * 2))
```
```text
[10.  1.  2.  3.] [20.  2.  4.  6.]
```

## What to know

- The names, the arguments and the dtypes are the standard's: there is `xp.permute_dims`, and no `xp.transpose`. The extensions
  are `xp.linalg` and `xp.fft`.
- The values are NumPy's. The package runs every test case it can make of the ones narry itself is
  [compared with NumPy on](https://pietroppeter.github.io/narry/coverage/), on each system it has a wheel for, and there
  scikit-learn's own array API tests and the standard's too.
- A wrong call is a `ValueError`, an `IndexError` or a `TypeError`. A right call on numbers that have no answer, as a table with no
  inverse, is an `xp.linalg.LinAlgError`, which is a `ValueError` too.
- It has no dependencies, and one wheel serves every Python from 3.10 on its system, the free-threaded one included. Several
  threads may use the same arrays; one call computes at a time.
- For a few numbers it is slower than NumPy, because each call goes through `ctypes`.
- Not here yet, and in narry for Nim: random numbers, drawings of arrays, arrays on a GPU.

## Build it

From a checkout of [the repository](https://github.com/pietroppeter/narry), with a C compiler and [uv](https://docs.astral.sh/uv/):

```sh
sh tools/setup.sh --only-nim
uv run --project python pytest python/tests
```

It is MIT, as narry is. `NOTICE` names the projects that parts of it are ported from.
