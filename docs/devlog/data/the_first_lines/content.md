<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The first lines a user types

```yaml
did:
  - {kind: added, part: functions, what: "Lists are typed in plain brackets, and like = x makes an array with the dtype and the backend of x"}
```

## Point

Seven lines of a first program with narry, an array library for Nim, were awkward to type. Lists are now written in plain brackets, `like = x` makes a new array with the dtype and on the backend of `x`, and a program for Nimony needs no file of narry's, which was already true. Pietro accepted it as built (decision 0094). True of 25 December 2026.

## Facts

- `asarray([1.0, 2.0])`, `reshape(a, [2, 2])`, `sum(a, axis = [0, 1])` work. Before, each list needed an `@`, because the functions asked for a `seq`; they now take an `openArray`. The `@` still works.
- A backend can follow the data: `asarray([1.0], bkTape)`. For positions, whose dtype does not depend on `x`: `arange(n, backend(x))`.
- Why `like`: an array on another backend makes the next operation fail, and a `float64` beside a `float32` makes the result `float64` in silence.
- In scikit-learn 1.10.0 and SciPy 1.18.1, of the calls that make an array from nothing and name a device, 57 of 67 and 52 of 57 name the dtype too. The count does not follow whose dtype it is.
- NumPy's `like=` (since 1.20) chooses the library only; the dtype stays `float64`.
- A fault corrected: `asarray(@[1, 2], dtFloat32)` failed, and `asarray(@[1, 300], dtInt8)` gave 44. A list now takes the dtype or fails.
- A number does not become an array by itself: a converter compiles, but makes a `float64` whatever stands beside it, and fails on another backend.
- An array argument left out has no value of ours. `Option[Array]` does not compile on Nimony; for one or two arguments an overload is best; `bracketMinimum`, with five, uses a NaN.
- A procedure that can fail is marked `{.raises: ArrayError.}`; that is enough on both compilers, also with `-d:narryStop`.
- Cost: lists as before; `zeros(@[2, 3])` 209 ns from 193, one more copy of a shape given as a seq.
- A fault of Nimony's: with a list in brackets beside a named argument it builds the call with the argument order of the last overload tried. narry adds a last overload that has every name and that nobody can call.

## Terms

- Backend: the part of narry that stores arrays and computes with them; `bkCpu` is the default, `bkTape` records.
- `seq`: Nim's list that can grow. `openArray`: a parameter that takes a `seq` or a fixed array.
- Converter: a Nim procedure that the compiler applies by itself.

## Not known

- Arraymancer, ndarray and MLX were read, not run; PyTorch and JAX are from their documentation.
- A list of `float32` or `uint8` Nim numbers is still refused.

## Links

- `calls.py`, `calls.json`, `making.nim`, `making.txt` and `a_converter.nim`, beside this file
- [Milestone M4](https://pietroppeter.github.io/narry/devlog/milestone-four/), the first six lines
- [Decision 0094](https://pietroppeter.github.io/narry/decisions/#0094-the-first-lines-a-user-types)
