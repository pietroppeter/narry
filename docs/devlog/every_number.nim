## devlog: 27 Dec 2026 13:00 build.38 | Every number | A function you wrote for one number, called for each number of an array. It is as fast as the loop you would type, and it lets narry have the gamma function at SciPy's speed.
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

let gammaFile = readFile(docsDir / "devlog" / "data" / "which_piece_of_scipy" / "gamma.nim")
proc piece(first, last: string): string =
  ## The lines of gamma.nim from the one that starts with `first`, the last time it stands there, to the one that starts with `last`.
  let start = gammaFile.rfind("\n" & first) + 1
  doAssert start > 0, first
  let stop = gammaFile.find("\n" & last, start)
  doAssert stop > 0, last
  "```nim\n" & gammaFile[start ..< gammaFile.find("\n", stop + 1)].dedent & "\n```\n"

nbText: &"""
A taxi takes 4 to start, 1.5 for each of the first ten kilometres, and 1.1 for each one after that. For one trip, anybody who has programmed for a week can write it. For an array of trips it was a small puzzle: a mask for the short trips, a mask for the long ones, two formulas, and a `where` to put them together.

Now it is the function for one trip, and a word in front. The word is `vectorize`, new in narry, an array library for Nim. The code is Nim, except where the page says Python:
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
- **It is as fast as a loop typed by hand**, on Nim 2, on Nimony (the new Nim compiler) and in JavaScript.
- **A gamma function written this way is {t(ns("Nim 2", "gammainc, arrays") / ns("Nim 2", "gammainc, vectorize"))} times as fast as the one written with arrays**, and takes about the time of SciPy's, which is in C++. The one we timed is a port of SciPy's, made for [an earlier post](../which-piece-of-scipy/), and part of it is below.
- **Python has it too**, as `ny.vectorize`, at Python's speed.
- **The name is NumPy's.** Pietro, narry's author, chose it.

## Why arrays are not enough

A function of arrays does one thing to all the numbers, then the next thing. That is fast when every number needs the same things. It goes wrong when each number has a story of its own.

The *gamma function* is such a case. It is the factorial for numbers that are not whole, and most of statistics stands on it. Its *incomplete* form, `gammainc(a, x)`, says how much of the function's integral lies before `x`. If buses come at random, `gammainc(5, x)` is the chance that the fifth has come after a wait of `x` times the average gap between two.

It is computed by adding smaller and smaller terms until they no longer matter. One number needs a few terms and its neighbour dozens. For one number, this is the sum, which is used when `x` is not above `a` or 1 (`epsHalf` is half the gap between 1 and the next float):

{piece("    var r = a", "    result = result * front")}
With arrays, all the numbers wait for the slowest, and a mask, `going`, keeps count of who is not done:

{piece("  var r = a", "  result = total * front")}
`front` is a factor in front of the sum. We [tried the version with arrays on Christmas Day](../which-piece-of-scipy/): it was right, it was slow, and it was hard to read. A plain loop over the numbers was much faster, and there was no way to ask narry for one.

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
import narry as ny

@ny.vectorize
def fare(km):
    return 0.0 if km <= 0 else 4 + 1.5 * km if km <= 10 else 19 + 1.1 * (km - 10)

fare(ny.asarray([0.0, 2.0, 10.0, 30.0]))
```

There each call is a call of Python, so it is a convenience and not a way to be fast. NumPy's own documentation says [the same of its own](https://numpy.org/doc/stable/reference/generated/numpy.vectorize.html).
""", nkReference, "From Python")

nbText: &"""
## How fast

The times are from one machine, an {measured["cpu"].getStr.replace("(R)", "").replace("Processor @", "at")}, the best of three passes; the JavaScript ran in Node. Nanoseconds for each number (less is better), `gammainc` on 100,000 of them, with `a` = 4:

| | `vectorize` | A loop typed by hand | With arrays |
|---|---:|---:|---:|{gammaRows}

SciPy's own takes {t(ns("Python", "gammainc, SciPy"))} on the same machine and the same numbers. SciPy's covers all values of `a`, and has more formulas to choose among for each number. Ours covers `a` from 1.1 to 20. So this says *in the same class*, not *equal*. Why `vectorize` is faster than the loop by hand in JavaScript, we did not look into.

The simpler the function, the less there is to gain. The bump below is a smooth hill, 1 in the middle and 0 from -1 back and from 1 on, so it has one `if`. On Nim 2:

| | `vectorize` | A loop typed by hand | With arrays |
|---|---:|---:|---:|{otherRows}

The last line is the limit. For a few additions the operators win by four times, because they do several numbers with one instruction, and `vectorize` does one after the other.

In Python, the same bump on 100,000 numbers takes {t(ns("Python", "bump, xp.vectorize"))} nanoseconds a number with `ny.vectorize` and {t(ns("Python", "bump, np.vectorize"))} with NumPy's, so NumPy's is twice as fast; we did not look into why. Both are far from the {t(ns("Nim 2", "bump, vectorize"))} of Nim.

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

Julia's dot is the shortest of all, and Nim's grammar has no place for it. Of the two names that are left, `map` and `vectorize`, `map` reads better for one array and `vectorize` for several.
"""

nbNote("""
**Call the function that runs yours on every number `vectorize`, or `map`?**

**Pietro's answer**, 27 December 2026: `vectorize(f, x, y)`. It is [decision 0132](../../decisions/#0132-a-function-of-one-number-over-an-array-is-vectorize).
""", nkQuestion, "Asked, and answered")

nbText: """
## How it is built

The numbers of each array are taken out in reading order, the function runs on them, and the answers go back to where the first array lives. This is the code for a function of two numbers. `A` and `B` are the types the function takes, and `R` the type it gives. `given` marks each argument as an array or a single number. `plan` finds the shape the arrays broadcast to and `home`, the *backend* of the first array: the part of narry that stores its numbers, in the computer's memory or on a GPU. `column` takes out the numbers of one argument, `numberAt` reads one of them, and `keep` adds an answer to the list `v`:

""" & codeOf("src/narry/everynumber.nim", "called2") & """

The function is a *value*: the loop has its address and calls it. The other way is to copy its code into the loop, as Arraymancer's `map_inline` does, and we expected to need that. We measured both, and for these functions there was no difference worth having. A call costs a nanosecond or two. In exchange the function can come from anywhere, and can hold numbers from the place it was written in.

Two things took longer than the loop:

- **`vectorize(sin, x)` did not compile.** Nim has several functions called `sin`, for two sizes of float and for arrays, and the compiler would not choose. It chooses when it is told the types. So functions of floats, which are most of them, have a form of their own where the types are written.
- **A program that says which errors it raises could not call it.** In Nim a procedure can declare the errors it may raise, and the compiler checks that. Nim 2 has to assume that a function it is handed may raise anything. One word in the declaration of `vectorize`, `effectsOf`, tells the compiler to look at each call at the errors of the function that is really given. An example in the user guide found this.
"""

nbNote("""
- **The answers**: every kind of number in and out, broadcasting, arrays that are views of another one, plain numbers, arrays with nothing in them, on every backend and on the three targets, Nim 2, Nimony and JavaScript. In Python the answers and the dtypes are compared with `np.vectorize`.
- **`gammainc` has the same bits** with `vectorize` and with the loop by hand.
- **On a GPU** the numbers travel to the processor and back. It works, and it is not a way to use the GPU.
- **Not there**: a function of four numbers or more, one that gives several answers, and, on Nimony, one that can fail, because there whether a function can fail is part of its type, and `vectorize` asks for the type of one that cannot.
""", nkDone, "What was checked, and what was not")

nbText: """
## What this changes for narry

- `vectorize` in Nim and in Python, in the [user guide](../../guide/) and in `llms.txt`, which coding agents read first.
- SciPy's special functions, such as `gammainc`, can now be added to narry at a good speed: they can be written for one number, as SciPy writes them, and reach arrays with one line.
- It was the last function planned before 0.3.0, the release that is to have the whole Array API standard. What remains of this phase are pages: a guide for agents, a home page that shows what was built, and the articles that look back.

## Sources

- [Which piece of SciPy](../which-piece-of-scipy/), where this was missed, and the gamma functions written both ways.
- The seven libraries in the table above: each link is the file where the name is declared or explained.
- [xsf](https://github.com/scipy/xsf), the special functions under SciPy.
"""
nbSave
