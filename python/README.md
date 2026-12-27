# narry for Python

An array library written in [Nim](https://nim-lang.org), with the functions of the
[Python array API standard](https://data-apis.org/array-api/latest/) and NumPy's values. Libraries that take arrays of the
standard, such as scikit-learn, take narry's.

```python
import narry as ny

x = ny.asarray([[2.0, 1.0], [1.0, 3.0]])
print(ny.sum(x, axis=0), x @ x.T, sep="\n")
b = ny.asarray([4.0, 7.0])
print(ny.linalg.solve(x, b))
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
import narry as ny
import numpy as np

a = np.arange(4.0)
# the same numbers in memory
x = ny.asarray(a, copy=False)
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
import narry as ny

rng = ny.random.RandomState(42)
print(rng.randint(0, 10, size=(2, 4)))
print(rng.random(), rng.choice([10, 20, 30], size=2))
```
```text
[[6, 3, 7, 4], [6, 9, 2, 6]]
0.05808361216819946 [10, 30]
```

Drawings. In a notebook an array shows itself as a picture, and `ny.draw(x)` gives that picture to save or to change. With
`memory=True` it shows the row of numbers in memory too, and how far each axis steps through it. In a terminal, `ny.draw_text`:

```python
import narry as ny

x = ny.reshape(ny.arange(6), (2, 3))
ny.draw(x, memory=True, mark=x[:, 1]).save("x.svg")
print(ny.draw_text(x.T, memory=True))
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
import narry as ny

a = ny.asarray([[4.0, 2.0], [2.0, 5.0]])
L = ny.linalg.cholesky(a)
b = ny.asarray([8.0, 12.0])
print(ny.linalg.cho_solve((L, True), b))
print(ny.linalg.solve_triangular(L, b, lower=True))
```
```text
[1.0, 2.0]
[4.0, 4.0]
```

And three small ones: `x[ny.ix_(rows, columns)]` is the block where some rows cross some columns, as with NumPy's `ix_`;
`ny.strides(x)` says how far each axis steps through memory, counted in items and not in bytes; `ny.shares_memory(x, y)` whether
two arrays read the same piece of memory.

A function of your own that takes numbers, for whole arrays, with NumPy's `vectorize`. It calls the function once for each number, so it
runs at Python's speed; from Nim [the same thing](https://pietroppeter.github.io/narry/guide/) runs at the speed of a loop.

```python
import narry as ny

@ny.vectorize
def common(a, b):  # the largest number that divides both
    while b:
        a, b = b, a % b
    return a

print(common(ny.asarray([[12], [35]]), ny.asarray([8, 10])))
```
```text
[[4, 2], [1, 5]]
```

## Arrays on a GPU

From version 0.3.0 on, for who asks: `pip install "narry[gpu]"` also brings the library that reaches the GPU, about 4 MB, through the
package [wgpu](https://pypi.org/project/wgpu/). It uses Metal on a Mac, Vulkan on Linux, DirectX on Windows.

```python
import narry as ny

x = ny.asarray([[2.0, 1.0], [1.0, 3.0]], dtype=ny.float32, device="gpu")
y = ny.exp(-x) @ x.T            # on the GPU, and stays there
print(y.to_device("cpu"))       # or np.asarray(y)
```

- `ny.__array_namespace_info__().devices()` has `"gpu"` in it when there is one that works. Where there is none, asking for it is a
  `RuntimeError` that says why.
- **Numbers have 32 bits there**: `float32`, `int32`, `uint32` and `bool`. `float64` is an error, so that no digit is lost without
  a word. A whole dtype it lacks, such as `int64`, becomes the one of 32 bits, and a number too large for it is an `OverflowError`.
- Arrays on two devices do not mix: `x.to_device("gpu")` moves one.
- It pays on large arrays, a million numbers or a product of tables a thousand wide, and costs on small ones. What the GPU has no way
  to do, such as sorting, the processor does, and the numbers travel there and back: `ny.gpu_strict(True)` makes that an error, and
  `ny.gpu_counts()` counts it.
- scikit-learn works on such arrays, as on any other library's: `sklearn.set_config(array_api_dispatch=True)`, then `fit(X, y)` with
  both on the GPU. The few functions that insist on 64 bits, such as `confusion_matrix`, fail with that error.

## What to know

- `ny` is narry's short name, as `np` is NumPy's. Code written for any array library of the standard calls whichever it is given `xp`.
  Programs with a grid often call its two sizes `nx, ny`: in those, name the sizes another way, or `ny` is no longer narry.
- The names, the arguments and the dtypes are the standard's: there is `ny.permute_dims`, and no `ny.transpose`. The extensions
  are `ny.linalg` and `ny.fft`.
- The values are NumPy's. The package runs every test case it can make of the ones narry itself is
  [compared with NumPy on](https://pietroppeter.github.io/narry/coverage/), on each system it has a wheel for, and there
  scikit-learn's own array API tests and the standard's too.
- A wrong call is a `ValueError`, an `IndexError` or a `TypeError`. A right call on numbers that have no answer, as a table with no
  inverse, is an `ny.linalg.LinAlgError`, which is a `ValueError` too.
- It has no dependencies but the one of the extra `gpu`, and one wheel serves every Python from 3.10 on its system, the free-threaded one included. Several
  threads may use the same arrays; one call computes at a time.
- It runs in a web page too, with PyScript: [a page to copy](https://pietroppeter.github.io/narry/devlog/narry-in-pyscript/#in-your-own-page).
- For a few numbers it is slower than NumPy, because each call goes through `ctypes`.

## Build it

From a checkout of [the repository](https://github.com/pietroppeter/narry), with a C compiler and [uv](https://docs.astral.sh/uv/):

```sh
sh tools/setup.sh --only-nim
uv run --project python pytest python/tests
```

It is MIT, as narry is. `NOTICE` names the projects that parts of it are ported from.
