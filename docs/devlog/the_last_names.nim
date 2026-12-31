## devlog: 26 Dec 2026 23:59 build.34 | The last names | The last three names of the standard lend an array to another library without copying a number. And an error now says whose fault it was.
## kind: build
import std/[json, os, strformat, strutils, sequtils]
import nimib
import narry
import narry/dlpack
import narry/draw
import ../blocks
import ../python
import data/the_last_names/between

nbInit
nb.usePost()
nb.builtWith("docs/python.nim", "How a page runs Python.")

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
let speed = readFile(here / "systems" / "Darwin-arm64.txt").splitLines.filterIt("ten million" in it)[0].split({' ', ','})   # a copy N ms, DLPack N ms
let (copied, lent) = (speed[speed.find("copy") + 1], speed[speed.find("DLPack") + 1])
let fewest = systems.mapIt(it.before).min
let most = systems.mapIt(it.before).max

nbText: &"""
The Array API standard is a list of functions that array libraries agree on. narry, an array library for Nim, had all of them but three. The project is built in phases, and [the plan of this phase](../the-plan-for-the-complete-library/) prepares a release for Nim and for Python. It ran the standard's tests and found a few corners, calls with unusual numbers such as infinity, where narry answered otherwise. This step adds the three functions and corrects the corners, and the Python package comes next.

## In short

- **An array can be lent to another library, and borrowed from one, with no number copied.** NumPy and PyTorch read narry's memory, and narry reads theirs.
- **No test of the standard fails only with narry any more.** Between {fewest} and {most} tests failed with narry and passed with NumPy, depending on the system. Now none does, on five systems.
- **An error says whether the call or the numbers were at fault**, so a program can go another way when a table has no inverse.
- Making it work found a mistake that had been there for a day: a sum could be written over memory that was only borrowed.

The parcels that carry an array from one library to another are made and read by narry, in Nim. The small examples ran when this page was built, with NumPy in the same program. The times and the counts of tests come from scripts that ran before, most of them on GitHub's machines. The errors, the tolerances and the NaNs of the last sections are the other places where the plan found narry short of the standard or of what scikit-learn needs.

## Two libraries, one row of numbers

An array is a row of numbers in memory and a few more that say how to read it: the shape, and the *strides*, how many places to step for the next item along each axis. So a transpose copies nothing. It is the same row, read in another order:
"""

nbFigure "The transpose of a table of 2 by 3. Its numbers are still in the order of the first table, and only the strides say otherwise.":
  let table = arange(6).reshape([2, 3])
  draw(table.T, memory = true)

nbText: &"""
If that is all an array is, another library needs only the same few facts to read it: where the first number is, what kind of numbers they are, the shape and the strides.

Why would it want to? Because nobody does everything in one library. A table is read with one, a model learns from it with another, and a third draws the result. Without an agreement there are two bad ways. Each library learns to read each of the others, or the numbers are copied at every border. A copy of ten million numbers took {copied} ms on GitHub's Mac, and lending them {lent}. For narry this is the way into Python: scikit-learn and the libraries that draw can take our arrays as they are.

**DLPack** is that agreement, a few lines of C that say how to write the facts down. NumPy, PyTorch, JAX and others keep it. *DL* is for *deep learning*: its [authors](https://github.com/dmlc/dlpack) wanted the libraries for neural networks to share their operations. They do not spell the two letters out, so that is our reading. Nothing in it is about learning, and it serves any array.

The standard asks for it under three names, and here they are in Nim:

- **`toDlpack(x)`** writes the facts down, in a *parcel*. In Python it is `x.__dlpack__()`.
- **`fromDlpack(parcel)`** makes an array from them. In Python, `from_dlpack(x)`.
- **`dlpackDevice(x)`** says where the numbers are: `(1, 0)` is the processor's memory. In Python, `x.__dlpack_device__()`.

They are in a module of their own:
"""

nbCode:
  import narry/dlpack

  let table = arange(6).reshape([2, 3])
  let parcel = toDlpack(table.T)
  echo typeof(parcel)
  echo "axes ", parcel.tensor.ndim, ", strides ", parcel.tensor.strides[0], " and ", parcel.tensor.strides[1]

  let same = fromDlpack(parcel)       # as another library would do
  same[0, 1] = 50
  echo table

nbText: """
We wrote into `same`, and `table` changed: there is only one row of numbers.

The parcel is a `ptr DLParcel`, the address of a small object laid out as C lays it out, because the other library may be written in anything. These are its parts:

| Part | What it says |
| --- | --- |
| `tensor.data`, `tensor.byteOffset` | where the first number is |
| `tensor.dtype` | what a number is: a float of 64 bits, for example |
| `tensor.ndim`, `tensor.shape`, `tensor.strides` | how to read the row as a table |
| `tensor.device` | which memory: the processor's, or that of a GPU |
| `flags` | whether the numbers are only to be read |
| `major`, `minor` | the version of the agreement |
| `owner`, `deleter` | for giving it back, in [Who throws it away](#who-throws-it-away) |

*Tensor* is the word for an array in deep learning. The code that fills these parts in is folded here.
"""

nbFold "How `toDlpack` fills the parcel":
  nbText: """
This is the part of `toDlpack` that does it, shortened. `a` is the array, `steps` its strides, `kept` a new piece of memory with room for the parcel, and `sizes` the place in it for the shape and the strides:

```nim
kept.parcel.major = dlpackMajor
kept.parcel.deleter = givenBack                # what to call at the end
if not writeable(a): kept.parcel.flags = onlyRead
kept.parcel.tensor.data = cast[pointer](firstNumber(a))
kept.parcel.tensor.ndim = int32(n)
for k in 0 ..< n:
  sizes[k] = int64(shape[k])
  sizes[n + k] = int64(steps[k])
kept.array = a                                 # keeps the numbers in memory
result = cast[ptr DLParcel](kept)
```
"""

nbText: """
## The same numbers in Nim and in Python

This page is a Nim program, and it can run Python too, with nimib's `nbPython`. So both can hold the same array at once. What passes between them is the address of the parcel. Python carries it in a *capsule*, a small object that holds an address, and `np.from_dlpack` asks an object for its capsule. Two procedures of this page, `lend` and `borrow`, take the address across. First narry lends, and NumPy writes:
"""

discard runPython(capsules)

nbCode:
  let ours = arange(6.0).reshape([2, 3])
  lend("ours", ours)

nbPython """
# Python
import numpy as np

n = np.from_dlpack(ours)
n[0, 1] = 50
print(n)
"""

nbCode:
  echo ours

nbText: """
The 50 that NumPy wrote is in narry's array. Now the other way round. NumPy lends, and narry writes:
"""

nbPython """
# Python
theirs = np.arange(6.0).reshape(2, 3)
"""

nbCode:
  let borrowed = borrow("theirs")
  borrowed[1, 2] = -1.0

nbPython """
# Python
print(theirs)
"""

nbFold "What `lend` and `borrow` do":
  nbText "They are not in the library. They carry the address of a parcel between the two languages, and the Python package will do the same." &
    codeOf("between.nim", "lend", "borrow", "capsules")

nbText: """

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
On our side the parcel and what must stay alive are one piece of memory, and the call back frees it. (`sizes` is declared with one item, but the memory asked for is longer, so that the shape and the strides fit behind it, as is usual in C.)
{codeOf("dlpack.nim", "Kept", "givenBack")}
`array` is a user like any other. As long as it is there, narry does not free the numbers, even if the program has forgotten the array.

The other way round, narry becomes the one who calls back. An array on borrowed memory has a buffer that is not its own, and when the last view of it goes, the lender is told. That part [was built for C](../what-a-first-build-costs/), and only had to be reached. In this code, `borrow` is the procedure of the CPU backend that makes such an array. Among its arguments are `finished`, the function to call when the last view goes, and the parcel to call it with:
{codeOf("dlpack.nim", "finished", "fromDlpack")}
Before it reads anything, narry checks what can be wrong with a parcel: numbers on a GPU, a dtype narry has not, an address that is no multiple of the number's size. Then it fails, and the parcel still belongs to whoever had it.

There is an older parcel, from before version 1 of DLPack, that some programs still ask for. It cannot say that numbers are only to be read. So `toOldDlpack` hands over a copy of an array that must not be written.

In JavaScript an array has no address to hand over. `import narry/dlpack` does not compile there, and the message says why.
"""

nbNote("""
narry saves memory by [writing an answer over an operand that nobody can name](../an-array-nobody-can-name/). In `f(x) + 1`, what `f(x)` gave is not needed after the sum, so the sum is written there.

With `fromDlpack(p) + 1` that array is NumPy's. No variable of our program holds it, so narry took it for an answer that nobody needs any more, and the sum went over NumPy's numbers. narry can also be used from C, where a program may lend its memory with `narry_borrow`. That had the same trouble since it was made, and narry 0.2.0, of the same day as this post, has it. A borrowed buffer is now marked (`lent`), and nothing is written over it unless the program asks with `+=` or brackets.
""", nkWarning, "The mistake it found")

nbText: &"""
The example with NumPy shows that it works once. [A longer program](https://github.com/pietroppeter/narry/blob/main/docs/devlog/data/the_last_names/python/both_ways.py) asks the harder questions, with PyTorch too: does an array stay while the other library reads it, and is it freed afterwards? It holds arrays of both libraries, throws one away, and looks at the other. We ran it on five systems. This is what it printed on GitHub's Mac (a capsule that no library opens has to give its parcel back too):

```text
{readFile(here / "systems" / "Darwin-arm64.txt").strip}
```

## An error that says whose fault it was

narry had one error, `ArrayError`, with a message. That is enough for a person. A program sometimes needs one thing more: scikit-learn tries another way when a table has no inverse, but a wrong shape is a mistake to show. Until now a program had to look for the words *has no inverse* in the message, and our [try-out of narry in Python](../narry-for-python/) did.

An *inverse* undoes what a table does to a vector. Some tables cannot be undone, such as this one, whose second row is twice the first:
"""

nbCode:
  let twins = asarray([[1.0, 2.0], [2.0, 4.0]])

  proc nearestInverse(x: Array): Array =
    try: result = inv(x)
    except NoAnswerError: result = pinv(x)      # the nearest thing to an inverse

  echo round(nearestInverse(twins) * 100.0) / 100.0

nbText: """
**`NoAnswerError` is new.** It says that the call was right and these numbers have no answer. A shape that does not fit is still a plain `ArrayError`, and the procedure above does not hide it:
"""

nbCode:
  try: echo nearestInverse(ones([2, 3]))
  except ArrayError as e: echo e.msg

nbText: """
A `NoAnswerError` is an `ArrayError` too, so a program that catches that one catches both, and programs written before go on as they are.

### A second type, or a field

NumPy has a type of error for this, `LinAlgError`, and scikit-learn shows what it is good for. Its ridge regression solves a system of equations the fast way. If the table has no inverse it takes a slower way that always works. In [its code](https://github.com/scikit-learn/scikit-learn/blob/1.10.0/sklearn/linear_model/_ridge.py), shortened:

```python
try:
    coef = _solve_cholesky(X, y, alpha)
except linalg.LinAlgError:
    solver = "svd"          # use SVD solver if matrix is singular
```

Only that error is caught. Any other goes on up and is seen, and nobody had to think of it.

We first built it another way, as a field of the one error, `kind`. Then the program has to send the others on by itself, in the last line here:

```nim
try: result = inv(x)
except ArrayError as e:
  if e.kind == aeNoAnswer: result = pinv(x)
  else: raise                 # forget this line, and a wrong shape goes unseen
```

We had a reason for the field, and it was wrong. On Nimony, the new Nim compiler, a procedure names the error it can raise, `{.raises: ArrayError.}`, and we wrote that with two types everything that calls `inv` would have to name both. It does not, when the second is a kind of the first: [a small program](https://github.com/pietroppeter/narry/blob/main/docs/devlog/data/the_last_names/two_errors.nim) that names only the first compiles and runs on Nimony, on Nim 2 and in JavaScript.

NumPy's own type is less exact than it looks. `np.linalg.inv` of a table of 2 by 3 raises `LinAlgError` too, *Last 2 dimensions of the array must be square*. It says that the error comes from linear algebra, and not whose fault it was. Ours says that.
"""

nbNote("""
A question for Pietro, narry's author: shall narry have a second type of error in place of the field?

**Pietro's answer**, 27 December 2026: yes, a second type. It is what this page shows, and [decision 0126](../../decisions/#0126-an-error-says-whether-the-call-or-the-numbers-are-at-fault). No release had the field.
""", nkQuestion, "For Pietro")

nbText: """
## A tolerance for each table

`matrixRank` counts how many directions a table really has, and `pinv` gives the nearest thing to an inverse. narry had both. Both look at the *singular values* of the table, which say how much it stretches each direction. They have to decide when one is so small that it counts as zero, and the argument `rtol`, a *relative tolerance*, says so: with 0.5, whatever is not above half of the table's largest singular value is nothing.

Until now `rtol` was one number, the same for every table of a stack. **What is new is that it can be an array, with a tolerance for each table**, as the standard asks. To see it, we stack a table on a copy of itself:
"""

nbFigure "Two tables in one array, and they are the same. Each has a 1 and a 0.1 on its diagonal, and those are its singular values.":
  let one = asarray([[1.0, 0.0], [0.0, 0.1]])
  draw(stack([one, one]))

nbCode:
  let one = asarray([[1.0, 0.0], [0.0, 0.1]])
  let two = stack([one, one])
  echo matrixRank(two, rtol = 0.5)                      # as before: one tolerance for both
  echo matrixRank(two, rtol = asarray([0.01, 0.5]))     # new: the first table has its own

nbText: """
With a tolerance of a hundredth, 0.1 is a number, and the table has two directions. With a half it is nothing, and one direction is left.

## Half an answer is better than none

A NaN is what a calculation gives when there is no number to give, such as infinity minus infinity. A complex number has two parts, and sometimes one of them can be known when the other cannot.

`tanh` of `0 + ∞j` is such a case. Along that line the real part of `tanh` is always zero, and the other part swings for ever and settles on nothing. The standard asks for `0 + NaN j`, and narry said `NaN + NaN j`, as if nothing were known:
"""

nbCode:
  echo tanh(asarray([complex(0.0, Inf)]))
  echo acosh(asarray([complex(0.0, NaN)]))       # the second part is a quarter of a turn, whatever the NaN was

nbText: &"""
We compared every function of complex numbers with NumPy on every pair of zeros, infinities, NaNs and plain numbers. `tanh`, `tan` (the same formula, turned) and `acosh` were the ones that said less than they knew. What is left are signs, and two of those had something to teach.

In `tanh(∞ + 2j)` the second part is zero, and NumPy's zero is `-0` on Linux and on a Mac, and `+0` on Windows. It is not NumPy's choice: it asks the C library that comes with each system. The standard says `+0`, so narry says `+0` everywhere. In `expm1(-0 + 0j)` NumPy says `-0` on all five, and the standard `+0`. There narry gives NumPy's answer. By [decision 0004](../../decisions/#0004-the-array-api-standard-says-what-exists-numpy-says-the-values-no-openspec-for-now) the standard says which functions exist and NumPy says the values, and narry follows it wherever NumPy gives the same answer on every system. That is [decision 0127](../../decisions/#0127-where-numpy-s-answer-changes-with-the-system-ours-is-the-standard-s).

**A NaN has a sign**, too. It means nothing, but it is there: one bit of the 64. `signbit` reads that bit, and narry answered that a NaN never has one, because two processors give the same calculation NaNs of different signs. That is still so, but NumPy and the standard read the bit as it is, whatever it means, and now so do narry's `signbit` and `copysign`. JavaScript does not show it, so there the answer stays *no*.

## The count, again

The Python try-out, now with every name of the standard, ran the same two suites of tests as in [the plan](../the-plan-for-the-complete-library/), the standard's and scikit-learn's, on the same five systems:
"""

block:
  var t = "| System | The standard's tests | Fail with NumPy too | Only with narry, before | Only with narry, now | scikit-learn's tests |\n| --- | ---: | ---: | ---: | ---: | ---: |\n"
  for s in systems: t.add &"| {s.name} | {insertSep($s.passed, ',')} pass | {s.alike} | {s.before} | **{s.ours}** | all {s.learn} |\n"
  nbText: t

nbText: """
The tests that fail with NumPy too are mostly about dividing infinity with `//`, where NumPy and the standard disagree and narry follows NumPy. narry will go on failing them.

The plan said that the corners changed with the system because narry asks each system's C library. That was wrong, and we corrected it. narry's formulas for complex numbers are its own and answer the same everywhere. It is NumPy that asks the C library, so on each system NumPy fails other tests. Where narry got a corner wrong and NumPy did too, the test was counted under *fail with NumPy too*. Where NumPy got it right, it was counted under *only with narry*. So both numbers changed from system to system, though narry's answers did not. There was some luck in the count too: the tests draw their numbers at random, and NumPy had not always met the one it fails for. Now NumPy's tests of special numbers draw 500 examples each, and not 20.
"""

nbNote("""
- The new cases of `tanh`, `tan`, `acosh`, `pinv` and `matrixRank` are in the referee, the program that compares narry with NumPy's stored answers, and pass on every backend and on the three targets: Nim 2, Nimony and JavaScript.
- PyTorch reads and writes narry's numbers, and narry PyTorch's, on Linux ARM, Apple's Macs and Windows. There is no PyTorch for Python 3.13 on Intel's Macs. Linux with Intel was not among the machines of GitHub's that we used for this, and there we asked only NumPy.
- A new file of tests makes parcels as C would, reads them, and checks that each is given back exactly once.
- Not checked: a parcel given back by another thread. narry counts who holds an array without a lock, so the module says that this has to happen on the program's own thread, or under a lock. In Python the interpreter's global lock is enough. The newer builds of Python without that lock (*free-threaded*) are not safe yet.
""", nkDone, "What was checked, and what was not")

nbText: """
## What this changes for narry

- **No name of the standard is planned any more.** The [coverage map](../../coverage/) has one that is left out, `__array_namespace__`, a question that only Python asks.
- The Python package can hand arrays over without copying them. That is the next step, with files that install on each system.
- An array on a GPU goes to the processor before it can be lent. DLPack has a way to lend it where it is, and **we should not build that now**, because nobody could take it. Our GPU backend speaks WebGPU. DLPack has a number for that, 15, but [PyTorch](https://github.com/pytorch/pytorch/blob/main/aten/src/ATen/DLConvertor.cpp) refuses it unless a plug-in brings such a device, and [JAX](https://github.com/jax-ml/jax/blob/main/jax/_src/dlpack.py) has no place for it in its list of devices. A GPU's memory in WebGPU also belongs to the program's own connection to the GPU, which another library would have to share. When somebody has two libraries that could, it becomes a step.

## Sources

- [DLPack](https://dmlc.github.io/dlpack/latest/): its [C part](https://dmlc.github.io/dlpack/latest/c_api.html), what each field means and who frees what, and its [Python part](https://dmlc.github.io/dlpack/latest/python_spec.html), the two kinds of parcel.
- [nimpy](https://github.com/yglukhov/nimpy) by Yuriy Glukhov, which lets a Nim program run Python: it is under the blocks of Python on this page.
- NumPy's [`linalg`](https://github.com/numpy/numpy/blob/main/numpy/linalg/_linalg.py), for where `LinAlgError` is raised.
- The Array API standard on [data interchange](https://data-apis.org/array-api/latest/design_topics/data_interchange.html), and why it chose DLPack.
- [array-api-tests](https://github.com/data-apis/array-api-tests), the standard's own tests.
- `everywhere.sh`, `both_ways.py` and the workflow that ran them on GitHub's machines are at the foot of this page.
"""

nbSave
