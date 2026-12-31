## devlog: 27 Dec 2026 09:30 build.35 | narry in Python | narry, an array library written in the language Nim, is now a Python package too: one file for each system, checked on each, and waiting to be published. What it took to let several threads use it, and what asking 18,700 questions from Python found.
## kind: build
import std/[json, os, strformat, strutils, sequtils]
import nimib
import ../blocks

nbInit
nb.usePost()
nb.builtWith("python/library/capi.nim", "The C interface: the lock, the parcels, the errors.")
nb.builtWith("python/suites/run.sh", "Runs scikit-learn's tests and the standard's on a wheel.")
nb.builtWith(".github/workflows/wheels.yml", "Builds and checks the wheels on GitHub's machines.")

let here = docsDir / "devlog" / "data" / "narry_in_python"
let speed = parseFile(here / "speed.json")
let wheels = parseFile(here / "wheels.json")

proc us(items: int; call, whose: string): float =
  for c in speed["calls"]:
    if c["items"].getInt == items and c["call"].getStr == call: return c[whose].getFloat
  doAssert false, call
proc short(x: float): string = (if x < 10: formatFloat(x, ffDecimal, 1) else: wholeNumber(x))
let questions = wheels["questions"].getInt

nbText: &"""
Pietro, narry's author, asked for narry in Python early in the project. [A try-out](../narry-for-python/) showed that it could be done, and scikit-learn, a Python library for machine learning, learned from a Nim array. This step makes the package that people can install: the one that has to be right on a computer we have never seen.

## In short

- **`import narry as ny` works on five systems**: Linux on two kinds of processor, Macs with Apple's chips and with Intel's, and Windows. One file serves every version of Python from 3.10 on its system. Linux needs two for each processor, because Alpine Linux has another C library than most.
- **Each file is checked on the system it is for**, with {insertSep($questions, ',')} calls to which we have NumPy's answers. On each of the five systems one file (on Linux, not the one for Alpine) is also checked with two suites of tests that are not ours: scikit-learn's, which run its models and functions on narry's arrays, and those of the Array API standard, which says what functions an array library should have.
- **Several threads can use the same arrays.** The try-out crashed when four of them did, on the new Python that runs threads side by side. Now one call computes at a time.
- **Asking from Python found mistakes that no test in Nim could see**, all in the thin layer between the two languages.
- **It is not published.** It will be with the next release, which is Pietro's to make: [how that works](#to-publish-it).

## What it looks like

```python
import narry as ny
import numpy as np

x = ny.asarray([[2.0, 1.0], [1.0, 3.0]])
b = ny.asarray([4.0, 7.0])
ny.linalg.solve(x, b)       # [1.0, 2.0]

a = np.arange(4.0)
# NumPy's own numbers, not a copy
y = ny.asarray(a, copy=False)
y[0] = 10                   # a[0] is 10 too
```

`ny` is narry's short name, as `np` is NumPy's. Programs written for the [Array API standard](https://data-apis.org/array-api/latest/) say `xp`, for whichever array library they are handed, and narry can be that one. The package has the standard's names and only one of ours, `set_backend`, which chooses the backend, the part of narry that holds and computes arrays, for the arrays made after it. So it has `permute_dims`, and it does not have `transpose`, which is NumPy's. The page [narry in Python](../../in-python/) is where a user starts.

## From one language to the other

Python cannot call a Nim function directly. It can call one of C's, through `ctypes`, a module that comes with it. Nim compiles to C, so a Nim library can offer functions that look like C's, and that is [the door we chose](../../decisions/#0073-the-python-package-is-a-c-library-called-with-ctypes-and-one-package).
"""

nbMermaid("""flowchart TD
  P["your program: x + y"] --> A["Python: narry.Array, brackets, dtypes"]
  A -->|ctypes| C["C: na_call, by name"]
  C --> D["Nim: the door finds the function"]
  D --> L["narry"]""", "What a sum goes through. The *door* is the Nim code that finds a function by its name. All the arithmetic is in the last box.")

nbText: """
The C part has twelve functions, and one does nearly everything. It takes the *name* of a function and the arrays. The code from here on is Nim, and `cint` and `cstring` are C's `int` and text:

```nim
proc na_call(name: cstring; xs: ptr UncheckedArray[int]; n: cint; params: cstring;
             answers: ptr UncheckedArray[int]; room: cint): cint
```

`xs` are the arrays, `params` the other arguments, and the answers are written into `answers`, which has space for `room` of them. An array travels as a number, its *handle*: like the ticket of a cloakroom, it says which array you mean, and the array stays in Nim. When Python throws its side of the array away, it calls another of the twelve, `na_free`, and Nim lets go of the array too. The other arguments, such as `axis=0`, are written as text in JSON. On the Nim side a long `case` finds the function. Here `x` is the first array, `xs[1]` the second, and `p` the JSON:

```nim
  of "solve": @[solve(x, xs[1])]
  of "trace": @[trace(x, p["offset"].getInt)]
```

This makes a new function one line in Nim and one in Python. It is also why a call costs a few microseconds, as we will see.

## One at a time

A *thread* is a part of a program that runs beside the others. narry was written for one. Every array remembers how many places in the program hold it, so that its memory can be given back when the count reaches zero. If two threads change that count at the same moment, one of the two changes is lost, and then either memory is never given back or it is given back while somebody still reads it.

For most of its life Python hid this problem, because it has a lock of its own that lets one thread run at a time. But `ctypes` lets go of that lock during a call, on purpose, so that a long calculation does not stop the others. And since version 3.13 there is a Python with no such lock at all, called *free-threaded*.

So the library has a lock too. A thread takes it on the way in and gives it back on the way out. During a long calculation, then, other threads that call narry wait, and those that do something else go on. In the code, `body` is the work of the call, and a negative number tells Python that it failed:

```nim
template turn(body: untyped): cint =
  ## `body`, when no other thread is inside.
  acquire turnLock
  var code: cint
  try: code = body
  except NoAnswerError as e: ...    # remember the message, -2
  except Exception as e: ...        # remember the message, -1
  endTurn()
  code
```

There was another way. Counting with *atomic* numbers, which the processor changes in one step, would let several threads compute at once. It would also make every array slower for the programs in Nim that have one thread. We chose the lock, so two threads do not make a program faster here, as they can with NumPy.

### Two locks can wait for each other

One case needs more care. When narry [lends an array](../the-last-names/) to NumPy with no copy, it goes through DLPack, a format that array libraries agree on for sharing memory, and NumPy tells narry when it has finished. It does so whenever Python throws NumPy's array away, and at that moment it holds *Python's* lock. If it then waited for ours, while another thread is inside narry, this could happen:
"""

nbMermaid("""sequenceDiagram
  participant A as Thread A
  participant B as Thread B
  Note over A: holds narry's lock
  Note over B: holds Python's lock
  A->>A: needs Python's lock, waits for B
  B->>B: brings an array back, waits for A
  Note over A,B: both wait for ever""", "What must not happen. It has a name: a deadlock. Each thread holds the lock that the other one waits for. Thread A, inside narry, can need Python's lock because narry borrows arrays from NumPy too, and has to tell NumPy when it has finished with one. Thread B is the one in which Python throws NumPy's array away.")

nbText: """
The way out is that a thread that brings a lent array back never waits for narry's lock. It leaves the array on a list, as one drops a key in the box of a hotel, and goes on. The thread that has narry's lock empties the list before it leaves. In the code, `lent` is the array that comes back and `returned` is the list:

```nim
proc comesBack(lent: ptr Lent) =
  lent.next = returned.load
  while not returned.compareExchange(lent.next, lent): discard   # put it on the list
  if tryAcquire(turnLock): endTurn()                             # nobody inside? empty it now
```

`tryAcquire` takes the lock only if it is free, and says whether it did. `endTurn`, which was also in the code above, empties the list and gives the lock back. Then it looks at the list once more, because another thread may have left an array there between its last look and that moment.

The test for this has eight threads that share one table. They read parts of it, lend parts to NumPy, throw away what other threads were lent, and make mistakes on purpose, to see that each gets its own error message. It runs on the free-threaded Python, too.

## The same questions, asked from Python
"""

nbText: &"""
narry is compared with NumPy by a *referee*: files of calls with the answers NumPy gave. Until now only Nim read them. A small reader in Python (`reader.py` and `test_values.py`, in [`python/tests`](https://github.com/pietroppeter/narry/tree/main/python/tests)) now asks the same questions through the package, all those that the package can answer: {insertSep($questions, ',')} in {wheels["files"].getInt} files.

We expected them to pass, because the arithmetic is the same. They did not, and every mistake was in the thin layer, where the try-out had been written quickly. Not every row of this table comes from the referee's files. They hold only calls that have an answer, so not `x + 300`, which must fail, and none with two lists of positions and a `:` between them. Tests written for the package ask those two:

| The call | What it did | What is right |
| --- | --- | --- |
| `x + 300`, with `x` of bytes (`uint8`) | added 44, without a word: 300 does not fit in a byte, and what was left was 44 | an error, `OverflowError`, as in NumPy |
| `x < 300`, with the same `x` | compared with 44 | true for every item |
| `x[[0, 1], :, [0, 1]]` | picked along the wrong axes | the axis of the picked items comes first in the answer |
| `x ** 2`, `x ** -1` | took the long way, and the last digit was another | a product `x * x`, a division `1 / x`: the nearest number there is |
| `clip(x, 0, nan)` | gave the wrong dtype or number | NaN, in the dtype of the array |
| `x[True] = 1`, a mask with no axis | failed | writes to the whole array |

The first is the kind of mistake that worries us most, because nothing tells you. All the package's tests, these questions included, now run on each system before its file is accepted. **The rule that follows: no value is made in Python.** Where a number has to be made, Nim makes it.

## One file for each system

A Python package that holds compiled code is called a *wheel*, a file for one kind of computer. Ours are made on GitHub's machines, one for each system, and tested there: on the oldest Python we support, on the newest, and on the free-threaded one. Then come the two suites that are not ours, scikit-learn's and the standard's. The last two columns count the standard's tests that fail:
"""

block:
  var t = "| System | Size of the wheel | scikit-learn's tests | The standard's tests | Fail with NumPy too | Only with narry |\n| --- | ---: | ---: | ---: | ---: | ---: |\n"
  for w in wheels["systems"]:
    doAssert w["ours"].getInt == 0
    t.add &"| {w[\"name\"].getStr} | {w[\"kilobytes\"].getInt} kB | all {w[\"sklearn\"].getInt} | {insertSep($w[\"standard\"].getInt, ',')} pass | {w[\"numpy_too\"].getInt} | **0** |\n"
  nbText t

nbText: """
The tests that fail with NumPy too are about corners where the standard and NumPy disagree, and there narry [follows NumPy](../the-last-names/). The standard's tests draw their numbers by chance, so on the Mac with Intel's processor narry met one more of these corners than elsewhere. narry and NumPy do not get the same draws, so NumPy may pass a test that narry fails only because it never got the number that both fail on. So before a failure counts as narry's alone, NumPy now gets up to forty other draws of the test.

The files for Linux are really two for each processor, seven files in all. Most Linux systems use one C library (glibc) and Alpine, a small one that is common on servers, uses another (musl). The *C library* is the collection of basic functions that a system gives to every program, `exp` and `log` among them. The table shows the files for glibc. Those for Alpine pass the calls with NumPy's answers, and the two suites did not run on them.

**The system's C library also decides the last digit of an answer**, because each one rounds `exp` and `log` in its own way. The first time the questions ran on a Mac and on Alpine, a few failed. One function that did is `logaddexp(x, y)`, the logarithm of `exp(x) + exp(y)`. It is computed as the larger of `x` and `y` plus a small logarithm, and the two can nearly cancel. Take 0.999 from 1.000 and one digit is left, the one that was in doubt. So another last digit in the logarithm can be a large part of the answer. We had [met this on GPUs](../../decisions/#0117-what-a-right-answer-in-float32-is) and in browsers, and we judge it here as we did there: the difference from NumPy's answer may be a few roundings of the larger of `x` and `y`, even when that is much beside the little that is left.

## What a call costs
"""

block:
  var t = "| The call | narry, 10 numbers | NumPy | narry, a million numbers | NumPy |\n| --- | ---: | ---: | ---: | ---: |\n"
  for call in ["x + x", "x + 1", "sum(x)", "exp(x)", "x[1:5]", "asarray(x)", "asarray(x, copy=False)"]:
    t.add &"| `{call}` | {us(10, call, \"narry\").short} µs | {us(10, call, \"numpy\").short} µs | {us(1_000_000, call, \"narry\").short} µs | {us(1_000_000, call, \"numpy\").short} µs |\n"
  nbText t
  let small = speed["fits"][0]
  let large = speed["fits"][2]
  proc ms(x: JsonNode; whose: string): string = short(x[whose].getFloat / 1000)
  nbText: &"""
A µs is a millionth of a second, and less is better. Both ran on one thread of the machine in the cloud where we work, before this page was built, and each time is the shortest of several rounds.

The calls in the table take narry from {us(10, "exp(x)", "narry").short} to about {us(10, "x + 1", "narry").short} µs with ten numbers, and nearly all of it is the way there and back, not the computing. The call goes through Python, C and often JSON, where NumPy's goes through C alone. So with ten numbers `x + x` is about ten times faster in NumPy, and `x[1:5]`, which computes nothing, about a hundred times. With a million numbers to compute the cost of the call no longer shows: a sum takes the same time in both. `exp` is slower there for another reason, which is that NumPy computes `exp` for several numbers at a time, with special instructions of the processor, and narry for one.

In a whole program the difference is somewhere in between: scikit-learn fits a logistic regression on a table of 100 rows in {ms(small, "narry")} ms with narry's arrays and in {ms(small, "numpy")} ms with NumPy's. With 100,000 rows it is {ms(large, "narry")} ms and {ms(large, "numpy")} ms, so narry comes closer and is still slower.

The price of a call can come down. A number beside an array, as in `x + 1`, becomes an array of its own first, and that is a second call. We left it for when somebody needs it.

## To publish it

[PyPI](https://pypi.org) is where `pip` and `uv` find packages. The name `narry` was free there on 27 December 2026. The workflow that builds the wheels also uploads them when a release is published, with what PyPI calls a *trusted publisher*: PyPI trusts that workflow of this repository, and no password is kept anywhere. nimaki, Pietro's library that draws diagrams, is published the same way.

Pietro did this once, on 27 December 2026, on [PyPI's page for publishers](https://pypi.org/manage/account/publishing/), under *Add a new pending publisher*:

| Field | What to write |
| --- | --- |
| PyPI Project Name | `narry` |
| Owner | `pietroppeter` |
| Repository name | `narry` |
| Workflow name | `wheels.yml` |
| Environment name | `pypi` |

After that, every release of narry on GitHub is a release for Python too, with the same version. The plan is to begin with 0.3.0, [the complete release](../../roadmap/#phase-6-the-complete-library-for-nim-and-for-python): the first with the whole standard, for Nim and for Python together.
"""

nbNote(&"""
- {insertSep($questions, ',')} calls with NumPy's answers, brackets of one to three parts read and written beside NumPy's, sharing both ways, errors, pickling, and eight threads: on five systems, on Python 3.10, 3.14 and the free-threaded 3.14.
- scikit-learn 1.10.0's array API tests and the standard's own, on the wheel, on each system, on Python 3.13. Not on the wheels for Alpine.
- The upload to PyPI has not been tried: it needs a release.
- Not checked: Windows on ARM, for which we make no wheel, and Pythons that are not CPython.
- Not in the package: random numbers, the drawings of arrays, arrays on a GPU.
""", nkDone, "What was checked, and what was not")

nbNote("""
[Decision 0128](../../decisions/#0128-the-python-package-has-the-standard-s-names-one-lock-and-one-wheel-for-each-system) in our list of design choices is proposed: apart from `set_backend`, the package has the names of the standard and no others. So there is no `ny.random`, although narry has random numbers in Nim. Should the first release have only the standard's names?

**Pietro's answer**, 27 December 2026: no, add all that can be useful. It is [decision 0130](../../decisions/#0130-the-python-package-has-everything-in-narry-that-is-useful-from-python), and two steps on the [roadmap](../../roadmap/#phase-6-the-complete-library-for-nim-and-for-python).
""", nkQuestion, "For Pietro")

nbText: """
## What this changes for narry

- **The package is in [`python/`](https://github.com/pietroppeter/narry/tree/main/python)**, with its tests, and a change to narry that breaks it is seen in the pull request that makes it.
- narry itself is now tested on Macs, on Windows and on Alpine with every change to the library, through Python. Until today most of its tests ran on one kind of Linux.
- The page [narry in Python](../../in-python/) is for its users. PyPI will show the same text.
- Next are ready-made libraries for programs in Nim: narry's loops already compiled, to download with a release instead of compiling them yourself. GitHub's machines can build them in the same way.

## Sources

- [ctypes](https://docs.python.org/3/library/ctypes.html), and Python's page on [free threading](https://docs.python.org/3/howto/free-threading-python.html).
- [cibuildwheel](https://cibuildwheel.pypa.io/), which builds and tests wheels for each system, and [auditwheel](https://github.com/pypa/auditwheel), which checks that a Linux one runs on older systems.
- PyPI on [trusted publishers](https://docs.pypi.org/trusted-publishers/), and on [creating a project with one](https://docs.pypi.org/trusted-publishers/creating-a-project-through-oidc/).
- [array-api-tests](https://github.com/data-apis/array-api-tests), the standard's tests, and scikit-learn's page on [array API support](https://scikit-learn.org/stable/modules/array_api.html).
- [nimaki's Python package](https://github.com/pietroppeter/nimaki/tree/main/python), whose workflow this one follows.
"""

nbSave
