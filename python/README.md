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

## Beyond the standard

These are not in the standard, so a program that uses them works with narry and not with every library of the standard.

Random numbers, with the names and the numbers of NumPy's `RandomState`: a seed gives here what it gives there.

```python
import narry as xp

rng = xp.random.RandomState(42)
print(rng.randint(0, 10, size=(2, 4)))
print(rng.random(), rng.choice([10, 20, 30], size=2))
```
```text
[[6, 3, 7, 4], [6, 9, 2, 6]]
0.05808361216819946 [10, 30]
```

Drawings. In a notebook an array shows itself as a picture, and `xp.draw(x)` gives that picture to save or to change. With
`memory=True` it shows the row of numbers in memory too, and how far each axis steps through it. In a terminal, `xp.draw_text`:

```python
import narry as xp

x = xp.reshape(xp.arange(6), (2, 3))
xp.draw(x, memory=True, mark=x[:, 1]).save("x.svg")
print(xp.draw_text(x.T, memory=True))
```
```text
memory: 6 items (^ marks the ones the array reads)
  0  1  2  3  4  5
  ^  ^  ^  ^  ^  ^
strides (1, 3), starts at item 0
shape (3, 2) of int64 on cpu
  0  3
  1  4
  2  5
```

Systems of equations whose table is a triangle, with SciPy's names and arguments:

```python
import narry as xp

a = xp.asarray([[4.0, 2.0], [2.0, 5.0]])
L = xp.linalg.cholesky(a)
b = xp.asarray([8.0, 12.0])
print(xp.linalg.cho_solve((L, True), b))
print(xp.linalg.solve_triangular(L, b, lower=True))
```
```text
[1.0, 2.0]
[4.0, 4.0]
```

And three small ones: `x[xp.ix_(rows, columns)]` is the block where some rows cross some columns, as with NumPy's `ix_`;
`xp.strides(x)` says how far each axis steps through memory, counted in items and not in bytes; `xp.shares_memory(x, y)` whether
two arrays read the same piece of memory.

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
- It runs in a web page too, with PyScript: [a page to copy](https://pietroppeter.github.io/narry/devlog/narry-in-pyscript/#in-your-own-page).
- For a few numbers it is slower than NumPy, because each call goes through `ctypes`.
- Not here yet, and in narry for Nim: arrays on a GPU.

## Build it

From a checkout of [the repository](https://github.com/pietroppeter/narry), with a C compiler and [uv](https://docs.astral.sh/uv/):

```sh
sh tools/setup.sh --only-nim
uv run --project python pytest python/tests
```

It is MIT, as narry is. `NOTICE` names the projects that parts of it are ported from.
