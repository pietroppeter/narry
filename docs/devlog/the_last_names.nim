## devlog: 26 Dec 2026 23:59 build.34 | The last names | The last three names of the standard lend an array to another library without copying a number. And an error now says whose fault it was.
## kind: build
import std/[json, os, strformat, strutils, sequtils]
import nimib
import narry
import narry/dlpack
import narry/draw
import ../blocks

nbInit
nb.usePost()

let here = docsDir / "devlog" / "data" / "the_last_names"

type System = object
  name: string
  passed, alike, ours, before, learn: int
var systems: seq[System]
for (file, name) in {"Linux-x86_64": "Linux, Intel and AMD", "Linux-aarch64": "Linux, ARM", "Darwin-arm64": "Mac, Apple's chips", "Darwin-x86_64": "Mac, Intel",
                     "Windows-x86_64": "Windows, Intel and AMD"}:
  let now = parseFile(here / "systems" / file & ".json")
  let then = parseFile(here / "before" / file & ".json")
  doAssert now["sklearn"]["failed"].getInt == 0 and now["standard"]["error"].getInt == 0
  systems.add System(name: name, passed: now["standard"]["passed"].getInt, alike: now["standard"]["numpy_too"].getInt, ours: now["standard"]["ours"].len,
                     before: then["standard"]["ours"].len, learn: now["sklearn"]["passed"].getInt)
doAssert systems.allIt(it.ours == 0)
let fewest = systems.mapIt(it.before).min
let most = systems.mapIt(it.before).max

nbText: &"""
The Array API standard is a list of functions that array libraries agree on. narry had all of them but three, and [the plan of this phase](../the-plan-for-the-complete-library/) found a few corners where it answered otherwise. This step does both, and everything that comes next in the phase stands on it.

## In short

- **An array can be lent to another library, and borrowed from one, with no number copied.** NumPy and PyTorch read narry's memory, and narry reads theirs.
- **The standard's own tests find nothing left that is only ours.** Between {fewest} and {most} tests failed with narry and passed with NumPy, depending on the system. Now none does, on five systems.
- **An error says whether the call or the numbers were at fault**, so a program can go another way when a table has no inverse.
- Making it work found a mistake that had been there for a day: a sum could be written over memory that was only borrowed.

## Two libraries, one row of numbers

An array is a row of numbers in memory and a few more that say how to read it: the shape, and the *strides*, how many places to step for the next item along each axis. So a transpose copies nothing. It is the same row, read in another order:
"""

let a = arange(6).reshape([2, 3])
nbFigure "The transpose of a table of 2 by 3. Its numbers are still in the order of the first table, and only the strides say otherwise.":
  draw(a.T, memory = true)

nbText: """
If that is all an array is, another library needs only the same few facts to read it: where the first number is, what kind of numbers they are, the shape and the strides. **DLPack** is an agreement on how to write those facts down, in a few lines of C. NumPy, PyTorch, JAX and others keep it. The standard asks for it under three names, and here they are in Nim:

- **`toDlpack(x)`** writes the facts down, in a *parcel*. In Python it is `x.__dlpack__()`.
- **`fromDlpack(parcel)`** makes an array from them. In Python, `from_dlpack(x)`.
- **`dlpackDevice(x)`** says where the numbers are: `(1, 0)` is the processor's memory. In Python, `x.__dlpack_device__()`.

They are in a module of their own:
"""

nbCode:
  import narry/dlpack

  let table = arange(6).reshape([2, 3])
  let parcel = toDlpack(table.T)
  echo "axes ", parcel.tensor.ndim, ", strides ", parcel.tensor.strides[0], " and ", parcel.tensor.strides[1]

  let same = fromDlpack(parcel)       # as another library would do
  same[0, 1] = 50
  echo table

nbText: """
We wrote into `same`, and `table` changed: there is only one row of numbers.

## Who throws it away

The hard part is not to read the numbers. It is to know when nobody reads them any more. narry frees an array when its last user is gone, and NumPy frees its own the same way, but neither knows who uses it in the other. So the parcel has one more thing in it, a function to call when you have finished.
"""

nbMermaid("""sequenceDiagram
  participant N as narry
  participant O as NumPy
  N->>O: a parcel: where, what kind, shape, strides
  Note over N: keeps the array
  O->>N: reads and writes the numbers
  O->>N: I have finished
  Note over N: may free it""", "A parcel's life. The array stays in memory until the other library calls back.")

nbText: &"""
On our side the parcel and what must stay alive are one piece of memory, and the call back frees it:
{codeOf("dlpack.nim", "Kept", "givenBack")}
`array` is a user like any other. As long as it is there, narry does not free the numbers, even if the program has forgotten the array.

The other way round, narry becomes the one who calls back. An array on borrowed memory has a buffer that is not its own, and when the last view of it goes, the lender is told. That part [was built for C](../what-a-first-build-costs/) and only had to be reached:
{codeOf("dlpack.nim", "finished", "fromDlpack")}
What a parcel can be wrong about is asked before anything is read: numbers on a GPU, a dtype narry has not, an address that is no multiple of the number's size. Then it fails, and the parcel still belongs to whoever had it.

There is an older parcel, from before version 1 of DLPack, that some programs still ask for. It cannot say that numbers are only to be read. So `toOldDlpack` hands over a copy of an array that must not be written.

In JavaScript an array has no address to hand over. `import narry/dlpack` does not compile there, and the message says why.
"""

nbNote("""
narry saves memory by [writing an answer over an operand that nobody can name](../an-array-nobody-can-name/). In `f(x) + 1`, what `f(x)` gave is not needed after the sum, so the sum is written there.

With `fromDlpack(p) + 1` that array is NumPy's. Nobody in our program can name it, so the sum went over NumPy's numbers. Memory lent from C had the same trouble since the C interface was made. A borrowed buffer now says that it is one, and nothing is written over it unless the program asks with `+=` or brackets.
""", nkWarning, "The mistake it found")

nbText: &"""
We checked it from the other side, with [a program in Python](https://github.com/pietroppeter/narry/blob/main/docs/devlog/data/the_last_names/python/both_ways.py) that has the same numbers open in both libraries. This is what it printed on GitHub's Mac:

```text
{readFile(here / "systems" / "Darwin-arm64.txt").strip}
```

## An error that says whose fault it was

narry has one error, `ArrayError`, with a message. That is enough for a person. A program sometimes needs one thing more: scikit-learn tries another way when a table has no inverse, but a wrong shape is a mistake to show. Until now it had to look for the words *has no inverse* in the message.

An *inverse* undoes what a table does to a vector. Some tables cannot be undone, such as this one, whose second row is twice the first:
"""

nbCode:
  let twins = asarray([[1.0, 2.0], [2.0, 4.0]])
  try:
    echo inv(twins)
  except ArrayError as e:
    echo e.kind
    if e.kind == aeNoAnswer: echo "the nearest thing: ", round(pinv(twins) * 100.0) / 100.0

  try: echo inv(ones([2, 3]))
  except ArrayError as e: echo e.kind, ": ", e.msg

nbText: """
There are two kinds and no more:

- **`aeCall`**: what was asked for cannot be. The program has to change. It is what every error is unless it says otherwise.
- **`aeNoAnswer`**: the call was right, and these numbers have no answer.

NumPy uses a second type of error, `LinAlgError`. We kept one type because on Nimony a procedure names the error it can raise, `{.raises: ArrayError.}`, and with two types everything that calls `inv` would have to name both. A field works the same on Nim 2, in a web page and on Nimony. It is [decision 0126](../../decisions/#0126-an-error-says-whether-the-call-or-the-numbers-are-at-fault).
"""

nbNote("""
Is one error with a `kind` right, or would you rather catch a second type by its name, as in NumPy? The first is built. Changing it later would break programs that ask for the kind.
""", nkQuestion, "For Pietro")

nbText: """
## A tolerance for each table

`matrixRank` counts how many directions a table really has, and `pinv` gives the nearest thing to an inverse. Both have to decide when a number is so small that it counts as zero, and `rtol` says so, as a part of the table's largest. For a stack of tables, the standard allows one tolerance for each:
"""

nbCode:
  let two = asarray([[[1.0, 0.0], [0.0, 0.001]],
                     [[1.0, 0.0], [0.0, 0.001]]])
  echo matrixRank(two, rtol = asarray([1e-6, 0.01]))

nbText: """
The two tables are the same. With the first tolerance 0.001 is a number, and with the second it is nothing.

## Half an answer is better than none

A NaN is what a calculation gives when there is no number to give, such as infinity minus infinity. A complex number has two parts, and sometimes one of them can be known when the other cannot.

`tanh` of `0 + ∞j` is such a case. Along that line the real part of `tanh` is always zero, and the other part swings for ever and settles on nothing. The standard asks for `0 + NaN j`, and narry said `NaN + NaN j`, as if nothing were known:
"""

nbCode:
  echo tanh(asarray([complex(0.0, Inf)]))
  echo acosh(asarray([complex(0.0, NaN)]))       # the second part is a quarter of a turn, whatever the NaN was

nbText: &"""
We compared every function of complex numbers with NumPy on every pair of zeros, infinities, NaNs and plain numbers. `tanh`, `tan` (the same formula, turned) and `acosh` were the ones that said less than they knew. What is left are signs, and two of those had something to teach.

In `tanh(∞ + 2j)` the second part is zero, and NumPy's zero is `-0` on Linux and on a Mac, and `+0` on Windows. It is not NumPy's choice: it asks the C library that comes with each system. The standard says `+0`, so narry says `+0` everywhere. In `expm1(-0 + 0j)` NumPy says `-0` on all five, and the standard `+0`. There we stay with NumPy, as [narry always does](../../decisions/#0004-the-array-api-standard-says-what-exists-numpy-says-the-values-no-openspec-for-now) when it has one answer. That is [decision 0127](../../decisions/#0127-where-numpy-s-answer-changes-with-the-system-ours-is-the-standard-s).

**A NaN has a sign**, too. It means nothing, but it is there: one bit of the 64. `signbit` reads that bit, and narry answered that a NaN never has one, because two processors give the same calculation NaNs of different signs. NumPy and the standard read the bit as it is, and now so do `signbit` and `copysign`. JavaScript does not show it, so there the answer stays *no*.

## The count, again

The Python try-out ran the same two suites of tests as in [the plan](../the-plan-for-the-complete-library/), on the same five systems:
"""

block:
  var t = "| System | The standard's tests | Fail with NumPy too | Only with narry, before | Only with narry, now | scikit-learn's tests |\n| --- | ---: | ---: | ---: | ---: | ---: |\n"
  for s in systems: t.add &"| {s.name} | {insertSep($s.passed, ',')} pass | {s.alike} | {s.before} | **{s.ours}** | all {s.learn} |\n"
  nbText: t

nbText: """
The tests that fail with NumPy too are mostly about dividing infinity with `//`, where NumPy and the standard disagree and narry follows NumPy. They stay.

The plan said that the corners changed with the system because narry asks each system's C library. That was wrong, and we corrected it. narry's formulas for complex numbers are its own and answer the same everywhere. It is NumPy that asks the C library, so on each system NumPy fails other tests, and *only with narry* counted what was left. There was some luck in the count too: the tests draw their numbers at random, and NumPy had not always met the one it fails for. Now it gets 500 draws and not 20.
"""

nbNote("""
- The new cases of `tanh`, `tan`, `acosh`, `pinv` and `matrixRank` are in the referee, with NumPy's answers, on every backend and on the three targets.
- PyTorch reads and writes narry's numbers, and narry PyTorch's, on Linux ARM, Apple's Macs and Windows. There is no PyTorch for this Python on Intel's Macs, and on Linux with Intel we asked only NumPy.
- A new file of tests makes parcels as C would, reads them, and checks that each is given back exactly once.
- Not checked: a parcel given back by another thread. narry counts who holds an array without a lock, so the module says that this has to happen on the program's own thread, or under a lock. Python's lock does it, except in the Python without one.
""", nkDone, "What was checked, and what was not")

nbText: """
## What this changes for narry

- **No name of the standard is planned any more.** The [coverage map](../../coverage/) has one that is left out, `__array_namespace__`, a question that only Python asks.
- The Python package can hand arrays over without copying them. That is the next step, with files that install on each system.
- An array on a GPU goes to the processor before it can be lent. DLPack has a way to lend it where it is, for libraries that use the same GPU through the same system. We have not tried.

## Sources

- [DLPack](https://dmlc.github.io/dlpack/latest/): its [C part](https://dmlc.github.io/dlpack/latest/c_api.html), what each field means and who frees what, and its [Python part](https://dmlc.github.io/dlpack/latest/python_spec.html), the two kinds of parcel.
- The Array API standard on [data interchange](https://data-apis.org/array-api/latest/design_topics/data_interchange.html), and why it chose DLPack.
- [array-api-tests](https://github.com/data-apis/array-api-tests), the standard's own tests.
- `everywhere.sh`, `both_ways.py` and the workflow that ran them on GitHub's machines are at the foot of this page.
"""

nbSave
