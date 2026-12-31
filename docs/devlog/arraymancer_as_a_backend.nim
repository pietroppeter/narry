## devlog: 25 Dec 2026 AL perf.10 | Arraymancer as a backend | A narry array whose numbers are an Arraymancer tensor. It gives NumPy's answer in every case we have, multiplies matrices much faster and can use every core. The rest is often slower on one thread. What it took, what it cannot do, and the whole benchmark.
## kind: performance
import std/[json, strformat, strutils]
import nimib
import ../blocks, ../benchmarks

nbInit
nb.usePost()
nb.builtWith("tools/arraymancer.sh", "Fetches Arraymancer and gives Nim the flags the backend needs.")
nb.builtWith("tests/arraymancer")
nb.builtWith("tools/bench/run.py", "The benchmark, with its new option `--with arraymancer`.")
nb.builtWith("docs/decisions/0084-arraymancer-is-a-backend-you-ask-for.md", "The record of the decision.")

const
  here = docsDir / "devlog" / "data" / "arraymancer_as_a_backend"
  backend = "arraymancer_that_day.nim"   # in the data folder: the backend as it was when this was written
  million = 1_000_000
let run = readBench(here / "run.json")
let test = readFile(docsDir.parentDir / "tests" / "arraymancer" / "test_arraymancer.nim")
let sharing = test[test.find("# a tensor becomes") ..< test.find("# the same function")].strip
let look = parseFile(here / "first_look.json")

proc t(program, group, name: string; n = million): string = short(run.ns(program, group, name, n))
proc gain(name: string; n = 400; program = "arraymancer"; beside = "nim"; group = "product"): string =
  ## How many times less than the time of `beside`.
  short(1 / run.ratio(group, name, n, program, beside))
proc loss(group, name: string; n = million; program = "arraymancer"; beside = "nim"): string =
  short(run.ratio(group, name, n, program, beside))
proc counts(n: int; program: string): string =
  &"{run.count(n, vFaster, program, \"nim\")} faster, {run.count(n, vEven, program, \"nim\")} even, {run.count(n, vSlower, program, \"nim\")} slower"
proc typical(n: int, program: string): string = short(run.typical(n, program, "nim"))
proc ms(build: string; k: int): string = short(look["product"][build][k].getFloat)

nbNote(&"""
- **It works.** narry is an array library for Nim, and a *backend* is the part of it that holds the numbers of an array and computes with them. The whole test suite passes with arrays that are Arraymancer's tensors, and every answer is NumPy's. An array and a tensor
  share their numbers in both directions, with no copy.
- **The matrix product is the gain.** On our Intel Xeon, at side 400, it is {gain("matmul(s, r)")} times faster than our own loops for `float64` and {gain("float32: matmul(f, f)")} times for `float32`. On four
  cores it is {gain("matmul(s, r)", program = "arraymancer threads")} and {gain("float32: matmul(f, f)", program = "arraymancer threads")} times.
  Most of the `float32` gain came from a fault of ours, a procedure called for every number, which made our own `float32` loops slow. Later the same day [our loops were mended](../the-slow-loops/), and Arraymancer's `float32` product is now 1.5 times faster than ours, not
  tens of times. This post keeps the times of its own run; the page [Benchmark](../../benchmark/) has the latest.
- **On one thread the rest is often slower.** Of {run.ratios(million).len} operations on a million items, {counts(million, "arraymancer")} than the CPU backend, narry's own in plain Nim; the typical one
  (the geometric mean of all of them; *even* is within a factor of 1.25) takes {typical(million, "arraymancer")} times as long. On ten items it is {typical(10, "arraymancer")} times.
- **Four cores turn that around on large arrays**: {counts(million, "arraymancer threads")}, and the typical one takes {typical(million, "arraymancer threads")} times the time. On small ones they cost: {typical(10, "arraymancer threads")} times on ten items.
- **It fits in a 0.1.x**, a small release after narry's first, 0.1.0, as a module that nothing in narry imports, so narry still depends on no package. A program that wants it has to ask for it: `bkCpu`, the CPU backend, stays the default.
- **It is for Nim 2 on C.** Arraymancer compiles neither on Nimony, the new Nim compiler, nor to JavaScript. narry's CPU backend runs on both.
""", nkDone, "What we found")

nbText: """
Pietro asked to try Arraymancer as a backend, to see whether it fits in a 0.1, and to run the benchmark with it if it works.
[Arraymancer](https://github.com/mratsim/Arraymancer), started by Mamy Ratsimbazafy, is the tensor library that Nim has had for years. We
already borrowed its matrix product twice: when we tried [narry under Python's scikit-learn](../narry-for-python/), and when we [timed a fit](../where-a-fit-spends-its-time/), in which a logistic regression learns from data. Here
the whole array is Arraymancer's.

## An array that is a tensor

In narry the type of an array's numbers, its dtype, is known only when the program runs. Arraymancer's array is a `Tensor[T]`, and its `T` has to be known when the program is compiled. So the backend's own array
has a field for a tensor of each type, and uses the one that its dtype `dt` names:

"""
nbText: codeOf(backend, "type")

nbText: """
A view costs nothing on either side: a tensor has a shape, strides and an offset, counted in items, as our arrays have. Transposing or slicing makes
another tensor on the same storage. Only a little had to be added beside it. `Mark`, which all the views of one storage share, says whether the numbers may be written (decision 0020 in the code is our record of that rule) and how many there are. And each array has `readOnly`, for a view that repeats items.

So a tensor becomes an array, and an array a tensor, without a copy of the numbers. These are the two procedures:
"""
nbText: codeOf(backend, "asTensor", "fromTensor")
nbText: """
This is the test that checks it. A write on one side is seen on the other:
"""
nbText: "```nim\n" & sharing & "\n```"

nbText: """
## Who does what

The aim was NumPy's answers with Arraymancer's machinery, and the two do not agree on everything. So the work is divided:

| | Whose |
|---|---|
| the storage, the views | Arraymancer's tensors |
| the loops over floats and `int64`, and their threads | Arraymancer's `forEach` |
| what is computed for each item | narry's kernels, the code for one number, which have NumPy's answers |
| the matrix product of floats | Arraymancer's, plain Nim, with no BLAS to install |
| thin products (an answer of one row or one column) and small ones (fewer than 8,000 multiplications) | narry's loop, on the tensor's memory |
| `sum`, `max` and `min` of floats | narry's loops, on the tensor's memory |
| everything else: sorting, joining, picking, bools, every integer but `int64`, complex numbers | the CPU backend, on a copy |

A loop is short to write. The body is ours, the walk is Arraymancer's:
"""
nbText: codeOf(backend, "mapped", "mappedPairs", "combined")
nbText: """
Arraymancer has a `sum` of its own, and we do not use it. It adds from left to right, NumPy adds in pairs, and the last digits differ. The last row of the table
is the simplest way to write an operation: `onCpu` copies the numbers to the CPU backend, which answers, and `fromCpu` copies the answer back. `take`, which picks items by their positions, is written that way:
"""
nbText: codeOf(backend, "onCpu", "fromCpu", "take")

nbText: """
An array with more than two axes is a stack of matrices, as in NumPy's `matmul`. The product is one call of Arraymancer's `gemm_strided` for each matrix of the stack:
"""
nbText: codeOf(backend, "matrixProduct")

nbText: &"""
## What went wrong on the way

**A C file of {short(look["size"]["first"].getFloat)} MB.** The first version gave every dtype and every operation a loop of its own. Arraymancer's loops are macros: each use writes the
code again, once for numbers that follow each other in memory and once for numbers apart. The C compiler did not finish in 100 seconds. Now floats and `int64` have loops, the
other integers go to the CPU backend, and the file has {short(look["size"]["now"].getFloat)} MB.

**An array with no axes.** For Arraymancer a tensor with no axes has no item, for the Array API standard, which narry follows, it has one. In `a > 2.0` the 2.0 is such an array. Arraymancer kept no memory for its number, and it came out as 0.
The backend now asks for a tensor with one axis and one item, and then takes the axis away.

**A benchmark of the wrong backend.** The first run said that Arraymancer was even with the CPU backend everywhere, the matrix product included. We had just measured
the product by hand and it was three times faster. The benchmark builds a copy of narry in which Arraymancer is the default, but Nim's settings file put the original before the copy, so it had compiled the CPU backend twice. It now asks each program which backend it
times, and stops if it is the wrong one.

**Hundreds of tiny products.** `vecdot` on 400 rows is 400 products of a row and a column. Arraymancer prepares both sides before it multiplies, and doing so 400 times made it ten
times slower than our loop. Small and thin products now take ours.

## The benchmark

The [benchmark](../../benchmark/) of narry, whole: the same cases, the same numbers, NumPy on one thread, and every answer compared. Two programs are new. **Arraymancer** is this
backend on one thread, and **four cores** the same with OpenMP (`-d:openmp`), which shares the turns of a loop among the cores. Both are built with `-d:danger`, which turns off Nim's checks, because with the checks on the version with threads does not compile (see *What it cannot do*); the CPU backend is an ordinary `-d:release` build.

### The matrix product

Nanoseconds for each multiplication and addition, so less is better. `s` and `r` are square matrices of `float64`, `f` is one of `float32`, and `x` is a vector. `vecdot` multiplies each row of `s` with the same row of `r` and adds up the products:

| | CPU backend | Arraymancer | four cores | NumPy | NumPy, four cores |
|---|---:|---:|---:|---:|---:|
""" & (block:
  var rows = ""
  for (name, n) in [("matmul(s, r)", 10), ("matmul(s, r)", 100), ("matmul(s, r)", 400), ("float32: matmul(f, f)", 100), ("float32: matmul(f, f)", 400), ("matmul(s, x)", 400), ("vecdot(s, r)", 400)]:
    rows.add &"| `{name}`, side {n} |"
    for program in ["nim", "arraymancer", "arraymancer threads", "numpy", "numpy threads"]: rows.add " " & t(program, "product", name, n) & " |"
    rows.add "\n"
  rows) & &"""

NumPy keeps a lead of {loss("product", "matmul(s, r)", 400, beside = "numpy")} times at side 400 on one thread. Its product, OpenBLAS, uses the newest vector instructions of this processor, which take eight numbers
at a time; Arraymancer's uses those that take four. With `-d:avx512` it uses the newest too, and the `float64` product at side 400 takes {ms("-d:danger -d:avx512", 0)} ms instead of {ms("-d:danger", 0)}. The program then needs a processor that has them, and the benchmark was run without this option.

The `float32` product goes through `float64`, because Arraymancer's compiles for one type in a program (see below). It still wins by far, since ours for `float32` is
slow for [a reason we know](../as-fast-as-numpy/): a small procedure rounds every `float32` result, and it is in another C file, so the C compiler cannot write it into the loop. When we ran this benchmark that was not mended yet, and we can mend it without Arraymancer.

### Everything else

Each tile is an operation on a million items, by its time beside NumPy's: on the left narry is faster. (The counts at the top of the page compare Arraymancer with our CPU backend instead.)
"""
nbSvg(tiles(run, million, "nim"), &"**The CPU backend**: {run.count(million, vFaster)} faster than NumPy, {run.count(million, vEven)} even, {run.count(million, vSlower)} slower.")
nbSvg(tiles(run, million, "arraymancer"), &"**Arraymancer**: {run.count(million, vFaster, \"arraymancer\")} faster than NumPy, {run.count(million, vEven, \"arraymancer\")} even, {run.count(million, vSlower, \"arraymancer\")} slower.")
nbSvg(tiles(run, million, "arraymancer threads"), &"**Arraymancer on four cores**, beside NumPy on one: {run.count(million, vFaster, \"arraymancer threads\")} faster, {run.count(million, vEven, \"arraymancer threads\")} even, {run.count(million, vSlower, \"arraymancer threads\")} slower.")
nbHowMade: """
Each operation falls in a column by its time over NumPy's; a column is a factor of the square root of two. It is the drawing of the page *Benchmark*, asked for another program.
""" & codeOf("docs/benchmarks.nim", "tiles")

nbText: """
Nanoseconds an item, on a million items, so less is better. The arrays hold `float64`, unless the name says otherwise. `s` is here a row of a million numbers between -2 and 2, `v` is every second item of a longer array, `t` is a table with ten columns, and `row` is its first row:

| | CPU backend | Arraymancer | four cores | NumPy |
|---|---:|---:|---:|---:|
""" & (block:
  var rows = ""
  for (group, name) in [("elementwise", "a + b"), ("elementwise", "sqrt(a)"), ("elementwise", "exp(s)"), ("elementwise", "sign(s)"), ("reductions", "sum(a)"),
      ("making", "full(n, 7.0)"), ("making", "concat([a, b])"), ("sorting", "sort(a)"), ("views", "v + v"), ("views", "t - row"), ("dtypes", "uint8: p + q"),
      ("dtypes", "complex128: z * z"), ("formulas", "a + b * c"), ("formulas", "softmax"), ("formulas", "logistic loss")]:
    rows.add &"| `{name}` |"
    for program in ["nim", "arraymancer", "arraymancer threads", "numpy"]: rows.add " " & t(program, group, name) & " |"
    rows.add "\n"
  rows)

nbText: &"""
What the table says:

- **Faster on one thread, and a hint for us.** `sqrt(a)` takes half the time of our CPU backend, and `full(n, 7.0)` {loss("making", "full(n, 7.0)")} of it. The kernels are ours in both, so what differs is the loop
  around them. The CPU backend can have the same gain without Arraymancer: a lead for the step on slow loops.
- **Slower where the numbers travel.** Joining arrays, integers other than `int64` and complex numbers go to the CPU backend on a copy, and come back on another. For cheap work the
  copies are most of the time: `z * z` takes {loss("dtypes", "complex128: z * z")} times as long. Each of them can get a loop of its own when somebody needs it.
- **Slower on numbers that are not in a row.** `v + v`, on every second item, takes {loss("views", "v + v")} times as long. Arraymancer's loop finds its place again at each item; ours walks a whole row at a time.
- **`sign(s)` is {loss("elementwise", "sign(s)")} times slower**, and we did not look for the reason.
- **Threads need large arrays.** On a million items `exp(s)` takes {loss("elementwise", "exp(s)", program = "arraymancer threads")} of the CPU backend's time. On a thousand, `a + 1.0` takes {loss("elementwise", "a + 1.0", 1000, "arraymancer threads")} times
  as long, and asking for the memory of ten numbers takes {t("arraymancer threads", "calls", "empty(10)", 1)} ns instead of {t("nim", "calls", "empty(10)", 1)}: waking the threads costs more than the work.
- **Every call costs more.** `t[1]`, which only makes a view of a row, takes {t("arraymancer", "calls", "t[1]", 1)} ns instead of {t("nim", "calls", "t[1]", 1)}.

The four cores are beside NumPy on one core, so they say what a user gains by building with `-d:openmp`, not which code is better.

## What it cannot do

- **Nimony and JavaScript.** Arraymancer compiles on neither.
- **More than 6 axes**, unless the program is built with `-d:LASER_MAXRANK=8`. Fourteen of the cases in which we compare narry with NumPy, all of the function `tile`, need 8.
- **Threads with Nim's checks on.** With `-d:release -d:openmp` the C that comes out of Arraymancer does not compile (*invalid branch to/from OpenMP structured block*). It does with `-d:danger`.
  On one thread it compiles with `-d:release` too, and the `float64` product at side 400 takes {ms("-d:danger", 0)} ms with `-d:danger` and {ms("-d:release", 0)} with `-d:release`.
- **A product in two float types.** In one program Arraymancer's product compiles for `float64` or for `float32`, not for both: Nim 2.4.5 says *cannot bind another '=destroy' to: Tiles*.
- **Build by itself.** The vector instructions need flags for the C compiler. They are in Arraymancer's own `nim.cfg`, which a program that uses Arraymancer does not read, so
  `tools/arraymancer.sh` repeats them.
- **Be fast on an Apple processor.** The times above are from an Intel machine, with Linux and gcc. On an M3 Pro every answer is NumPy's too, but Arraymancer's `float64` product at
  side 400 was 2.6 times slower than our CPU backend's, because the fast inner loops of its product, written with vector instructions, are there only on Intel and AMD. So since later the same day the backend uses narry's own
  product on other processors (the code above is from before that). The page [Benchmark](../../benchmark/) follows both machines.

## Does it fit in a 0.1?

Yes. [Decision 0084](../../decisions/) says how: the module is in narry's package, nothing imports it, and Arraymancer is not among what narry requires. Who
installs narry gets what they got before. A program asks for the backend with two lines, which import and export the backend's module, and a switch,
`-d:narryBackends=arraymancer`; the page [Backends](../../backends/) shows them.

The cost is ours. The backend has about 800 lines, uses some of Arraymancer's internal modules, and has to follow every new request, which is what we call an operation that narry asks of a backend. The test suite
runs on it in CI, for about a minute, against a fixed commit of Arraymancer.
"""

nbNote("""
Ship it as 0.1.2, right after 0.1.1 is published? 0.1.1 is ready and says that nothing a program types has changed, so this would not go into it. The other way is a package
of its own, `narry_arraymancer`, which requires both.

**Pietro's answer**, 25 December 2026: yes, as 0.1.2, inside narry's package. It is [decision 0084](../../decisions/).
""", nkQuestion, "For Pietro")

nbText: """
## What this changes for narry

- **The interface fits an array it was not written for.** The list of operations that narry asks of a backend stayed as it was: none changed, and none was added. To prove that the interface fits such an array was the point of the step *A bridge to Arraymancer*, planned for phase 5, so that step is done.
- **A backend can start small.** `fromCpu(request(onCpu(a)))` is a right answer to any request. The loops worth having come after, one at a time.
- **The benchmark takes a second backend** (`--with arraymancer`), and checks which one it times.
- **Two leads for the CPU backend**: `sqrt` and `full`, whose loops can be faster in plain Nim.
- **Three things for Arraymancer**, if Pietro wants to tell its authors: the product in two types, the flags that do not reach a program, and `-d:openmp` with Nim's checks on.

## Sources

- [Arraymancer](https://github.com/mratsim/Arraymancer), version 0.7.33 at commit `544515d`: `laser/strided_iteration/foreach.nim`, `laser/tensor/`, `laser/primitives/matrix_multiplication/`, `nim.cfg`.
- [nimblas](https://github.com/SciNim/nimblas) and [nimlapack](https://github.com/SciNim/nimlapack), which it imports.
- [Is narry as fast as NumPy?](../as-fast-as-numpy/), for the benchmark; [An open set of backends](../an-open-set-of-backends/), for how a program adds one.
"""

nbSave
