## devlog: 27 Dec 2026 20:30 build.38 | Every number | A function you wrote for one number, called for each number of an array. It is as fast as the loop you would type, and it lets narry have the gamma function at SciPy's speed.
## kind: build
import std/[json, strformat, strutils, math]
import nimib
import narry
import ../blocks

nbInit
nb.usePost()
nb.builtWith("src/narry/everynumber.nim", "vectorize, as it is in the library")
nb.builtWith("tests/test_vectorize.nim", "its test, on every backend")
nb.builtWith("docs/devlog/data/which_piece_of_scipy/gamma.nim", "the gamma functions, for one number and with arrays")

const here = docsDir / "devlog" / "data" / "every_number"
let measured = parseFile(here / "measured.json")
proc ns(target, name: string; n = "100000"): float = measured[target][name][n].getFloat
proc t(x: float): string = (if x < 100: formatFloat(x, ffDecimal, 1) else: $int(round(x)))
let gammaRows = block:
  var rows = ""
  for target in ["Nim 2", "Nimony", "JavaScript"]:
    rows.add &"\n| {target} | {t(ns(target, \"gammainc, vectorize\"))} | {t(ns(target, \"gammainc, by hand\"))} | {t(ns(target, \"gammainc, arrays\"))} |"
  rows
let otherRows = block:
  var rows = ""
  for (name, shown) in {"gammainc": "the gamma function, two loops", "bump": "a bump, one choice", "polynomial": "a polynomial, four operations"}:
    rows.add &"\n| {shown} | {t(ns(\"Nim 2\", name & \", vectorize\"))} | {t(ns(\"Nim 2\", name & \", by hand\"))} | {t(ns(\"Nim 2\", name & \", arrays\"))} |"
  rows

nbText: &"""
A taxi takes 4 to start, 1.5 for each of the first ten kilometres, and 1.1 for each one after that. For one trip, anybody who has programmed for a week can write it. For an array of trips it was a small puzzle: a mask for the short trips, a mask for the long ones, two formulas, and a `where` to put them together.

Now it is the function for one trip, and a word in front:
"""

nbCode:
  proc fare(km: float): float =
    if km <= 0: 0.0
    elif km <= 10: 4 + 1.5 * km
    else: 19 + 1.1 * (km - 10)

  echo vectorize(fare, asarray([0.0, 2.0, 10.0, 30.0]))

nbText: &"""
## In short

- **`vectorize(f, x)` calls your function once for each number of an array**, and gives an array of the answers. Two or three arrays broadcast, and a plain number can stand for any of them.
- **It is as fast as a loop typed by hand**, on Nim 2, on Nimony and in JavaScript.
- **A gamma function written this way is {t(ns("Nim 2", "gammainc, arrays") / ns("Nim 2", "gammainc, vectorize"))} times as fast as the one written with arrays**, and takes about the time of SciPy's, which is in C++.
- **Python has it too**, as `xp.vectorize`, at Python's speed.
- **The name is NumPy's.** Pietro chose it.

## Why arrays are not enough

A function of arrays does one thing to all the numbers, then the next thing. That is fast when every number needs the same things. It goes wrong when each number has a story of its own.

The *gamma function* is such a case. It is the factorial for numbers that are not whole, and most of statistics stands on it. Its *incomplete* form, `gammainc(a, x)`, says how much of the function's integral lies before `x`. If buses come at random, it is the chance that the fifth has come by now.

It is computed by adding smaller and smaller terms until they no longer matter. One number needs a few terms and its neighbour dozens. With arrays, all of them wait for the slowest, and masks keep count of who is done. We [tried it on Christmas Day](../which-piece-of-scipy/): it was right, it was slow, and it was hard to read. A plain loop over the numbers was much faster, and there was no way to ask narry for one.

## How it looks

Two arrays, and the function for one pair of numbers. Here a column of trips meets a row of people who share the taxi:
"""

nbCode:
  let trips = asarray([[2.0], [30.0]])
  echo vectorize(proc (km: float; people: int): float = fare(km) / float(people), trips, asarray([1, 2, 4]))

nbText: """
The function says what it takes and what it gives, so the array of answers has a dtype before anything is computed. One that gives a bool makes an array of bools:
"""

nbCode:
  let far = vectorize(proc (km: float): bool = km > 5, trips)
  echo far, " ", dtype(far)

nbText: """
And because Nim lets two functions share a name, one line gives yours a form for arrays:
"""

nbCode:
  proc fare(km: Array): Array = vectorize(fare, km)

  echo fare(3.0), " ", fare(asarray([3.0, 12.0]))

nbNote("""
In Python the same thing is a decorator, as in NumPy:

```python
import narry as xp

@xp.vectorize
def fare(km):
    return 0.0 if km <= 0 else 4 + 1.5 * km if km <= 10 else 19 + 1.1 * (km - 10)

fare(xp.asarray([0.0, 2.0, 10.0, 30.0]))
```

There each call is a call of Python, so it is a convenience and not a way to be fast. NumPy's own documentation says [the same of its own](https://numpy.org/doc/stable/reference/generated/numpy.vectorize.html).
""", nkReference, "From Python")

nbText: &"""
## How fast

Nanoseconds for each number, `gammainc` on 100,000 of them:

| | `vectorize` | A loop typed by hand | With arrays |
|---|---:|---:|---:|{gammaRows}

SciPy's own takes {t(ns("Python", "gammainc, SciPy"))} on the same machine and the same numbers. Ours has fewer cases to choose from: it covers shapes from 1.1 to 20, and SciPy's covers all of them. So this says *in the same class*, not *equal*.

The simpler the function, the less there is to gain. On Nim 2:

| | `vectorize` | A loop typed by hand | With arrays |
|---|---:|---:|---:|{otherRows}

The last line is the limit. For a few additions the operators win by four times, because they do several numbers with one instruction, and `vectorize` does one after the other.

In Python, a bump on 100,000 numbers takes {t(ns("Python", "bump, xp.vectorize"))} nanoseconds a number with `xp.vectorize` and {t(ns("Python", "bump, np.vectorize"))} with NumPy's. Both are far from the {t(ns("Nim 2", "bump, vectorize"))} of Nim.

## What others call it

This is an old idea with several names, and a name is hard to change once people type it. So we typed real functions each way first.

| | One array | Two arrays |
|---|---|---|
| [NumPy](https://github.com/numpy/numpy/blob/main/numpy/lib/_function_base_impl.py), [JAX](https://github.com/jax-ml/jax/blob/main/jax/_src/numpy/vectorize.py) | `vectorize(f)(x)` | `vectorize(f)(x, y)` |
| [Numba](https://github.com/numba/numba/blob/main/docs/source/user/vectorize.rst) | `@vectorize` before `f` | the same |
| [R](https://github.com/wch/r-source/blob/trunk/src/library/base/man/Vectorize.Rd) | `Vectorize(f)(x)` | `mapply(f, x, y)` |
| [Julia](https://github.com/JuliaLang/julia/blob/master/doc/src/manual/functions.md) | `f.(x)` | `f.(x, y)` |
| [Nim's lists](https://github.com/nim-lang/Nim/blob/devel/lib/pure/collections/sequtils.nim) | `x.map(f)` | |
| [Arraymancer](https://github.com/mratsim/Arraymancer/blob/master/src/arraymancer/tensor/higher_order_applymap.nim) | `x.map(f)` | `map2_inline(x, y)`, then the formula |
| **narry** | `vectorize(f, x)` | `vectorize(f, x, y)` |

Julia's dot is the shortest of all, and Nim's grammar has no place for it. Between the other two, `map` reads better for one array and `vectorize` for several.
"""

nbNote("""
**Call the function that runs yours on every number `vectorize`, or `map`?**

**Pietro's answer**, 27 December 2026: `vectorize(f, x, y)`. It is [decision 0132](../../decisions/#0132-a-function-of-one-number-over-an-array-is-vectorize).
""", nkQuestion, "Asked, and answered")

nbText: """
## How it is built

The numbers of each array are taken out in reading order, the function runs on them, and the answers go back to where the first array lives. This is the loop, for a function of two numbers:

""" & codeOf("src/narry/everynumber.nim", "called2") & """

The function is a *value*: the loop has its address and calls it. The other way is to copy its code into the loop, as Arraymancer's `map_inline` does, and we expected to need that. We measured both, and for these functions there was no difference worth having. A call costs a nanosecond or two. In exchange the function can come from anywhere, and can hold numbers from the place it was written in.

Two things took longer than the loop:

- **`vectorize(sin, x)` did not compile.** Nim has several functions called `sin`, for two sizes of float and for arrays, and the compiler would not choose. It chooses when it is told the types. So functions of floats, which are most of them, have a form of their own where the types are written.
- **A program that says which errors it raises could not call it.** Nim 2 has to assume that a function it is handed may raise anything. One word in the declaration, `effectsOf`, tells it to look at the function it was really given. An example in the user guide found this.
"""

nbNote("""
- **The answers**: every kind of number in and out, broadcasting, views, plain numbers, arrays with nothing in them, on every backend and on the three targets. In Python the answers and the dtypes are compared with `np.vectorize`.
- **`gammainc` has the same bits** with `vectorize` and with the loop by hand.
- **On a GPU** the numbers travel to the processor and back. It works, and it is not a way to use the GPU.
- **Not there**: a function of four numbers or more, one that gives several answers, and one that can fail on Nimony, where that is part of a function's type.
""", nkDone, "What was checked, and what was not")

nbText: """
## What this changes for narry

- `vectorize` in Nim and in Python, in the [user guide](../../guide/) and in what agents are told first.
- The door to SciPy's special functions is open: they can be written for one number, as SciPy writes them, and reach arrays with one line.
- It was the last function planned before the complete release. What remains of this phase are pages: a guide for agents, a home page that shows what was built, and the articles that look back.

## Sources

- [Which piece of SciPy](../which-piece-of-scipy/), where this was missed, and the gamma functions written both ways.
- The seven libraries in the table above: each link is the file where the name is declared or explained.
- [xsf](https://github.com/scipy/xsf), the special functions under SciPy.
"""
nbSave
