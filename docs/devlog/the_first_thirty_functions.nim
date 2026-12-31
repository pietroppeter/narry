## devlog: 24 Dec 2026 I build.3 | The first thirty functions | The functions most libraries call, picked from a ranking of 44 libraries and built on both backends from a dozen basic requests; and what it took to add floats in exactly NumPy's order.
## kind: build
import std/[strutils, strformat, json, os]
import nimib
import tabelline, tabelline/nimib
import ../blocks
import narry
import ../../tools/difftest

nbInit
nb.usePost()
nb.builtWith("src/narry/functions.nim", "The functions of the standard, whole, as they are today (the post quotes them as they were on 24 December 2026).")
nb.builtWith("src/narry/concepts.nim", "What a backend must have: the requests.")
nb.builtWith("src/narry/backends/tape.nim", "The backend that records, and now runs on the CPU backend.")
nb.builtWith("tools/reference.py", "Asks NumPy for the reference values: this step added the cases of 38 functions.")
nb.builtWith("tools/conformance.nim", "Computes every case of the referee on every backend.")

let here = docsDir / "devlog" / "data" / "the_first_thirty_functions"
let list = parseFile(here / "list.json")
let summation = parseFile(here / "summation.json")
let newFunctions = list["new_functions"].len

# the conformance test, run when the page is built
let cpuTally = conformance(bkCpu, true)
let tapeTally = conformance(bkTape, true)
doAssert cpuTally.errors == 0 and tapeTally.errors == 0
# the counts of the day this was written, from what the referee printed then (referee.txt):
# the referee has grown since, and the tape does not answer the cases that write
var thenCases = ""
var thenValues = ""
for line in readFile(docsDir / "devlog" / "data" / "the_first_thirty_functions" / "referee.txt").splitLines:
  if line.startsWith("conformance cpu:"):
    thenCases = line.split(" cases")[0].split(" ")[^1]
    thenValues = line.split(" values")[0].split(" ")[^1]
doAssert thenCases.len > 0 and thenValues.len > 0

# what the referee printed about the matrix product (referee.txt)
var matmulLine = ""
for line in readFile(here / "referee.txt").splitLines:
  if line.startsWith("conformance cpu matmul"): matmulLine = line
doAssert matmulLine.len > 0
let matmulFar = matmulLine.split("the farthest ")[1].split(" ulp")[0]
let matmulAllowed = matmulLine.split("(")[1].split(" allowed")[0]
let matmulCount = matmulLine.split(": ")[1].split(" values")[0]

let views = summation["views"].getInt
let withoutGathering = summation["differ_without_gathering"].getInt
doAssert summation["differ_with_gathering"].getInt == 0 and summation["big_differ"].getInt == 0

nbText: &"""
narry is an array library for Nim, built in steps. The step [The reference CPU backend](../the-reference-cpu-backend/) left it with an
array that could be added, compared, reshaped and sliced, and little else. (A *backend* is the part of
narry that stores the numbers and computes with them.) This step gives it
the functions people call. Which ones was decided this morning
([decision 0025](../../decisions/)): the names most libraries use, in the order of the
ranking of [Where arrays are used](../where-arrays-are-used/), plus what a logistic
regression needs, because a milestone of the roadmap depends on it.

## The findings, first

- **{newFunctions} new names.** Thirty was the plan. The step went down the ranking to rank 68 and built
  what was missing of the Array API standard, the list of functions that array libraries agree on. It added
  `matmul` and `take`, which the regression needs.
  Each returns NumPy's values on the three targets (Nim 2, the new compiler Nimony, and JavaScript) and on both backends.
  The referee, our program that compares narry with NumPy, asked {thenCases} cases, {thenValues} values, and found no error.
- **A backend answers a dozen requests, and the functions are written from them.** A request is a basic operation, such as a sum over an axis. `mean` is
  a sum and a division, `stack` a reshape and a join, `diff` two slices and a subtraction. A
  new backend writes the requests and gets every function.
- **The hard one was `sum`.** A sum of floats depends on the order of the additions, and to
  return NumPy's bits narry has to add in NumPy's order: in pairs, along the axis with the
  smallest stride, and, for a view whose rows do not follow each other in memory, through a
  row of 8192 items that NumPy copies them into. That last rule is nowhere in NumPy's
  documentation; it was found by writing a model and checking it against NumPy on
  {views} random views.
- **The tape knows the shape and the dtype of every answer before it runs.** The tape is narry's second backend: it writes down
  the operations, and runs them, now on the
  CPU backend, when the numbers are asked for. Three functions cannot wait: `nonzero`,
  `uniqueValues` and `repeat` with an array of counts have an answer whose shape depends on
  the numbers.
- **A logistic regression runs on this page**, written with the new functions.
- **Everything here is computed by narry, in plain Nim**, with no library for matrix products or sorting. NumPy gave the
  values that narry is compared with, and the model of its order of additions is a small Python program. The code on the page is Nim.
- **One choice is for Pietro**, narry's author: how indexing with brackets is written
  ([decision 0026](../../decisions/), proposed). It is at the [end](#for-pietro-brackets),
  with three options and a try-out that runs on the three targets.

## The list

The ranking counts, for 44 libraries that use NumPy, how many of them write each NumPy name
in their own code. The step walked it from the top. A name is one of four things: something
narry already had, something built now, something the standard does not have, or
something left for later.
"""

block:
  type Row = object
    state: string
    names: int
  var rows: seq[Row]
  rows.add Row(state: "built in this step", names: list["this_step"].getInt)
  rows.add Row(state: "already there", names: list["before"].getInt)
  rows.add Row(state: "outside the standard", names: list["outside"].getInt)
  rows.add Row(state: "not yet", names: list["not_yet"].getInt)
  let t = tabella(rows, rownameCol = "state"):
    tabHeader "The first 75 names of the ranking", "where each stands after this step"
    colsLabel:
      names: "names"
    optCssTheme()
  nbTable t

nbFold "The 75 names, one by one":
  type Row = object
    rank: int
    numpy: string
    libraries: int
    nim: string
    state: string
  var rows: seq[Row]
  for r in list["rows"]:
    rows.add Row(rank: r["rank"].getInt, numpy: r["numpy"].getStr, libraries: r["libraries"].getInt,
                 nim: r["nim"].getStr, state: r["state"].getStr)
  let t = tabella(rows, rownameCol = "rank"):
    tabHeader "NumPy's name, and narry's", "libraries: how many of 44 write the name"
    colsLabel:
      numpy: "NumPy"
      nim: "narry"
    optCssTheme()
  nbTable t

nbText: """
Several NumPy names lead to one function of the standard: `concatenate` and `vstack` are
`concat`, `cumsum` is `cumulativeSum`, `unique` is `uniqueValues`, `dot` is `matmul`,
`issubdtype` with `integer`, `floating` or `number` is `isdtype`. narry uses the
standard's names in camelCase, so that is why the count of new names in the library is not the
count of rows.

The names outside the standard (`array_equal`, `append`, `allclose`, `nanmin`, `nanmax`,
`isscalar`, `frombuffer`) are left out for now, as [decision 0004](../../decisions/) says: the standard decides which functions exist.
Four names of the standard among the 75 are not built: `newaxis`, which belongs with the
brackets, and `finfo`, `tile` and `argmax`, which come after rank 68, where the step stopped.

## A dozen requests, and every function from them

Forty functions on two backends could be eighty pieces of code. They are not, because most
functions are a combination of a few things only a backend can do. Those few are the
**requests**, and the concepts list them. A *concept* in Nim is a list of procedures that a type must have, and narry
uses concepts to check a backend when the library is compiled ([decision 0018](../../decisions/)). `Self` stands for the backend's own array type:

```nim
  Shaped* = concept
    proc reshape(a: Self; shape: seq[int]; mode: CopyMode): Self
    proc permute(a: Self; axes: seq[int]): Self
    proc slice(a: Self; axis, start, stop, step: int): Self
    proc broadcastTo(a: Self; shape: seq[int]): Self

  Reduced* = concept
    proc reduce(op: ReduceOp; a: Self; axes: seq[int]; keepdims: bool): Self
    proc scan(op: ReduceOp; a: Self; axis: int): Self

  Arranged* = concept
    proc take(a, indices: Self; axis: int): Self
    proc sort(a: Self; axis: int; descending: bool): Self
    proc argsort(a: Self; axis: int; descending: bool): Self
    proc search(a, probes: Self; right: bool): Self

  Multiplied* = concept
    proc matrixProduct(a, b: Self): Self
```

With `fill` (an array of one value), `select` (the request behind `where`) and `join` (behind
`concat`), these are the fourteen requests that a backend has to answer beside its elementwise work. `CopyMode` says whether `reshape`
may copy the numbers, must, or must not. `reduce` takes the
operation as a value of the type `ReduceOp`: `rSum`, `rProd`, `rMax`, `rMin`, `rAny`, `rAll` are one request, not
six, for the same reason `add` and `multiply` are one `binary` request.

**Why this way.** The other way is a requirement per function, which is what the concepts
were before decision 0018. It makes a backend long to write, and it lets two backends
disagree on what `mean` of integers is. Written once, above the backends, `mean` has one
answer.
"""

nbMermaid """flowchart TD
  M["mean(x, axis = 0)"] --> R["reduce: the sum over the axis"]
  M --> D["divide: by how many were added"]
  S["stack([a, b])"] --> E["reshape: each gets a new axis of length 1"]
  S --> J["join: along the new axis"]
  F["diff(x)"] --> L["slice: all but the first"]
  F --> L2["slice: all but the last"]
  F --> B["subtract"]
  R --> K["the backend"]
  D --> K
  E --> K
  J --> K
  L --> K
  L2 --> K
  B --> K
""", "Three functions, written once in functions.nim. Each is a few requests to the backend, and the backend never hears the words mean, stack or diff."

nbText: """
Here are the three, whole, as they are in `functions.nim`. The mark `{.canFail.}` says that a procedure can raise an error:

```nim
proc meanOf(x: Array; axes: seq[int]; keepdims: bool): Array {.canFail.} =
  ## The sum over the axes, divided by how many elements each sum added.
  var y = x
  if kind(dtype(x)) != dkFloat: y = astype(x, dtFloat64, copy = false)
  let marks = axesOf(axes, shape(x).len)
  var count = 1
  var k = 0
  while k < marks.len:
    if marks[k]: count = count * shape(x)[k]
    k = k + 1
  let total = reduce(rSum, y, axes, keepdims)
  result = divide(total, filled(dtype(y), @[], scalar(float(count)), backend(x)))

proc stack*(arrays: openArray[Array]; axis: int = 0): Array {.canFail.} =
  if arrays.len == 0: fail("stack of no array")
  let at = axisIndex(axis, shape(arrays[0]).len + 1)
  var parts: seq[Array] = @[]
  for a in arrays:
    if not sameShape(shape(a), shape(arrays[0])):
      fail("stack of the shapes " & shapeText(shape(arrays[0])) & " and " & shapeText(shape(a)) &
           ": they must be the same")
    parts.add expandDims(a, at)
  result = concat(parts, at)

proc diff*(x: Array; axis: int = -1; n: int = 1): Array {.canFail.} =
  if n < 0: fail("diff taken " & $n & " times")
  if dtype(x) == dtBool: fail("diff is not here for bool")
  result = x
  var k = 0
  while k < n:
    result = subtract(slice(result, axis, 1), slice(result, axis, stop = -1))
    k = k + 1
```

`mean` turns integers into `float64` first, because that is what NumPy answers (the standard
only speaks of floats there). In `meanOf`, `axesOf` marks which axes are summed, and `filled(…, @[], scalar(…))` is an array with
no axes that holds one number. `diff` costs nothing to slice: on the CPU backend the two
slices are views, so the only loop is the subtraction.

They all work the same way from a program:
"""

nbCode:
  let marks = asarray(@[@[6, 8, 7], @[9, 4, 8]])     # two pupils, three tests
  echo "mean of each test   ", mean(marks, axis = 0)
  echo "best of each pupil  ", max(marks, axis = 1)
  echo "running total       ", cumulativeSum(marks, axis = 1)
  echo "change between tests", diff(marks)
  echo "sorted              ", sort(marks)
  echo "who is first        ", argsort(marks, descending = true)
  echo "passed (6 or more)  ", where(less(marks, full(@[], 6)), zerosLike(marks), onesLike(marks))
  echo "side by side        ", concat([marks, marks], axis = 1)

nbText: """
## Adding floats in NumPy's order

The referee compares bits ([decision 0004](../../decisions/)): the same value is the same 64
bits. For most functions that is easy to meet, because there is one right answer. A sum of
floats has many: every addition rounds, so the answer depends on the order. Ten times 0.1,
added from left to right, is not 1:
"""

nbCode:
  var inOrder = 0.0
  for k in 1 .. 10: inOrder = inOrder + 0.1
  echo "left to right: ", inOrder
  echo "sum:           ", sum(full(@[10], 0.1))

nbText: """
`sum` says 1.0 because it does not add from left to right, and neither does NumPy. NumPy adds
**in pairs**: a short run in order, a run of up to 128 into eight running sums that are added
two by two at the end, a longer run cut into two halves that are each summed this way. The
rounding errors of a long sum then grow far more slowly. The rule is in NumPy's source
(`pairwise_sum`, in `loops_utils.h.src`), and here it is in Nim, for a run of `n` floats that
starts at `at` and steps by `step`:

```nim
proc pairwiseSum*(a: seq[float]; at, step, n: int; single: bool): float =
  if n < 8:
    result = 0.0
    var k = 0
    while k < n:
      result = result + a[at + k * step]
      if single: result = toSingle(result)
      k = k + 1
  elif n <= 128:
    var r0 = a[at]
    var r1 = a[at + step]
    # ... r2 to r7: eight running sums
    let whole = n - n mod 8
    var k = 8
    while k < whole:
      let p = at + k * step
      r0 = r0 + a[p]
      r1 = r1 + a[p + step]
      # ... one item in turn to each of the eight
      k = k + 8
    result = ((r0 + r1) + (r2 + r3)) + ((r4 + r5) + (r6 + r7))
    while k < n:                       # what is left over, in order
      result = result + a[at + k * step]
      k = k + 1
  else:
    var half = n div 2
    half = half - half mod 8
    result = pairwiseSum(a, at, step, half, single) +
             pairwiseSum(a, at + half * step, step, n - half, single)
```

(`single` is true for `float32` arrays: `toSingle` then rounds each sum to a `float32`. The listing leaves out six of the running sums and some of that rounding.)

### Which run?

That would be the whole story for a row of numbers. An array has axes, and a view of it can
be reversed, transposed or stepped. Which numbers form "a run" then? The same 24 numbers give
two different sums, depending on how the view lies on the buffer:
"""

nbCode:
  let u = reshape(divide(arange(1.0, 25.0), full(@[], 10.0)), @[4, 6])   # 0.1, 0.2, ... 2.4
  echo sum(u)
  echo sum(flip(u, 0))        # the same rows, from the last to the first

nbText: &"""
Both are NumPy's answers, to the bit. To get them, `reduce` on the CPU backend follows what
NumPy's iterator does, the code that decides in which order NumPy walks an array. It took most of this step to pin down.
An axis that is summed over is *folded* here: its items become one. There are four rules:

1. **The axes are walked from the smallest stride.** NumPy sorts the axes by how far a step
   goes in memory, and the one with the shortest step is the innermost loop, whatever its
   place in the shape. So a transposed table is summed along its memory, not along its rows.
   An axis of length 1 counts as a stride of zero, and an axis with a negative stride is added
   in the order of the view, so from its last place in memory to its first.
2. **Neighbouring axes that continue each other become one.** If the end of one row is where
   the next begins, two axes are one longer run. A whole block of memory is one run, added in
   pairs from end to end.
3. **When the innermost run is folded whole, it is added in pairs**, and the runs' sums are
   added to the answer one after the other.
4. **When several axes are folded and rule 2 cannot join them, NumPy copies their items first.** The rows of a reversed
   or stepped table are such runs. NumPy's iterator gathers them, one after the other,
   into a buffer of 8192 items and hands the buffer to the pairwise sum. So the pairs are formed
   across the rows, and the answer differs from adding row by row. If the runs
   do not all fit in 8192 items, NumPy gathers as many whole runs as fit, adds them in pairs, and goes on with the next ones. When not
   even two fit, nothing is gathered, and rule 3 holds.

In the example, `u` is one run of 24 items by rule 2. In `flip(u, 0)` the end of a row is not where the next begins, so rule 4 holds.
Both ways of adding the flipped table can be tried by hand:
"""

nbCode:
  let upsideDown = flip(u, 0)
  var rowByRow = 0.0
  for k in 0 .. 3: rowByRow = rowByRow + item(sum(upsideDown, axis = 1), [k]).f
  echo "each row, then the rows: ", rowByRow
  echo "copied into one row:     ", sum(copy(reshape(upsideDown, @[24])))

nbText: &"""
NumPy's answer is the second. This is the loop of the CPU backend that does it, for `float64`, as it was that day. `g.core` holds the places of one run's items, counted from its start,
`g.rows` is how many runs there are, and `g.chunk` how many of them fit in the buffer `wide`:

```nim
var row = 0
while row < g.rows:
  let rows = min(g.chunk, g.rows - row)
  var at = 0
  var t = 0
  while t < rows:                          # copy as many runs as fit
    let start = w.i + (row + t) * g.rowStep
    var k = 0
    while k < span:                        # span: the items of one run
      wide[at] = x.f64[start + g.core[k]]
      at = at + 1
      k = k + 1
    t = t + 1
  acc[w.j] = acc[w.j] + pairwiseSum(wide, 0, 1, at, false)   # acc: the answer
  row = row + rows
```

Rule 4 is not in NumPy's documentation, and a first version without it failed the referee on
reversed views. To find it, the step wrote a model of the order in plain Python
(`summation.py`, in the fold at the end of this page) and compared it with NumPy itself on
random views: arrays of one to four axes, transposed, reversed, stepped and cut at random,
summed over random axes.

- Without rule 4, the model differs from NumPy on **{withoutGathering} of {views}** views.
- With it, on **none**, and on none of {summation["big_cases"].getInt} bigger cases built to
  cross the 8192 mark.

The Nim code follows the same model, with a loop for each type of float, for speed. The referee has cases for it: the reductions are
checked on reversed, stepped and transposed views, and `sum` on a reversed view of 4100 rows.

**Why bother.** One could say a sum that is one bit off is still a good sum. But "close" has
to be defined function by function and measured on every machine
([decision 0009](../../decisions/)), while "the same bits" is checked by an equals sign, and
a user who ports a NumPy program gets the same numbers. The cost is in one place: `reduce`
in `cpu.nim`, with a comment that says why it must not be reordered. How much time the copies of rule 4 take was not measured.
"""

nbNote("""
The rule holds for NumPy 2.5.5, the version that narry is compared with, on the machine that wrote the
reference values, an x86-64 processor with AVX-512. The size of NumPy's buffer (8192 items) is a setting of NumPy, and the
order inside a run of eight depends on how NumPy was compiled. If another machine's NumPy
adds in another order, the referee will show it when the values are written again, as it did
for `exp` and `sin`: there NumPy's last bits change with the instructions that the processor has ([The referee](../the-referee/)). The same check
is made when narry moves to a newer NumPy.
""", nkWarning, "What was not checked")

nbText: """
## NumPy's small rules

The other functions had no mystery of that size, but each had a rule or two that only
NumPy's values could settle. The ones that surprised:
"""

nbCode:
  let x = asarray(@[2.0, nan, 1.0, -inf])
  echo "max: a NaN wins          ", max(x)
  echo "sort: NaN goes last      ", sort(x)
  echo "descending: still last   ", sort(x, descending = true)
  echo "round: half to even      ", round(asarray(@[0.5, 1.5, 2.5, -0.5]))
  echo "sum of int8: an ", name(dtype(sum(asarray(@[100, 100], dtInt8)))), ", ", sum(asarray(@[100, 100], dtInt8))
  echo "mean of ints: a ", name(dtype(mean(asarray(@[1, 2]))))
  echo "an empty sum is 0, an empty product 1: ", sum(zeros(0)), " ", prod(zeros(0))

nbText: """
- **A NaN wins** in `max`, `min`, `maximum` and `minimum`; and of two equal numbers the
  second is kept, which only shows with the two zeros (`maximum(0.0, -0.0)` is `-0.0`).
- **A NaN sorts last**, also when the order is descending. Sorting is a merge sort written
  in Nim, always stable, so `argsort` of equal numbers keeps their order; descending keeps
  it too, as NumPy does.
- **`round` rounds a half to the even neighbour**, as Python does, and not away from zero as
  Nim's `round` does.
- **The sum of small integers is an `int64`** (or a `uint64`), so it does not wrap; the mean
  of integers is a `float64`.
- **`uniqueValues` is sorted here.** NumPy 2.5 returns them in the order of its hash table,
  which the standard allows and nobody can predict. The referee's cases hold NumPy's values
  sorted, and narry returns them sorted.
- **`arange` of floats** is the first value plus k times the step, not the step added k
  times: the two differ in the last bit after a few steps.
- **`empty` holds zeros.** NumPy hands out whatever was in memory. An array of numbers nobody
  wrote is not something a library should hand out, and it costs one pass.
- **`sort` returns a new array.** No function changes its argument
  ([decision 0014](../../decisions/)).
"""

nbText: &"""
## The matrix product

`matmul` is the one new function that is not compared bit for bit, for floats. NumPy does not
compute a float matrix product itself: it calls a BLAS, a library tuned for the machine, which
adds the products in an order of its own that changes with the machine and the size.
narry's is three plain loops in Nim ([decision 0006](../../decisions/): the plain version
is always there and is the default).

So the referee's cases are of two kinds. Integers, and floats that hold whole numbers, where
every order gives the same answer: these are compared bit for bit. And random positive
floats, compared within a tolerance, as decision 0009 allows when NumPy's own value moves
between machines. Measured here: {matmulCount} values are not NumPy's bits, the farthest
{matmulFar} units in the last place away; {matmulAllowed} are allowed. (One unit is the step from a float to the next one.)
"""

nbCode:
  let m = asarray(@[@[1.0, 2.0], @[3.0, 4.0]])
  echo matmul(m, m)                               # two matrices
  echo matmul(m, asarray(@[1.0, 1.0]))            # a matrix and a vector
  echo matmul(asarray(@[1, 2]), asarray(@[3, 4])) # two vectors: one number

nbText: """
## The tape, grown up

The tape is the second backend: it records what is asked and computes when the numbers are
read. It exists so that the library is never written for one backend only, and it stands for
the backends to come that do not compute at once, which are called *lazy* (a GPU, a compiler of expressions).

Until this step it recorded elementwise operations, and failed on a reshape, a slice or a transpose. Now it
records every request. What it must know at once, without running, is the **dtype and the
shape of the answer**, because the next function asks for them. Here is the tape's `reduce`:

```nim
proc reduce*(op: ReduceOp; a: TapeArray; axes: seq[int]; keepdims: bool): TapeArray {.canFail.} =
  if not supports(op, a.dtype): fail(name(op) & " is not here for " & name(a.dtype))
  let shape = reducedShape(a.shape, axesOf(axes, a.shape.len), keepdims)
  if (op == rMax or op == rMin) and size(a.shape) == 0 and size(shape) > 0:
    fail(name(op) & " of no item: an empty array has no largest and no smallest")
  result = record(cReduce, @[a], axes, keepdims, op, resultDType(op, a.dtype), shape)
```

It checks what can be checked from the shape, works out the shape of the answer
(`reducedShape`, in `shapes.nim`, is the same function the CPU backend calls), and adds one
step to the list (`record`, with `cReduce` for the kind of step). No number is touched.
"""

nbCode:
  let onTape = asarray(@[@[3, 1, 2], @[6, 5, 4]], dtInt8, bkTape)
  let later = matmul(cumulativeSum(sort(onTape), axis = 1), permuteDims(onTape, @[1, 0]))
  echo "known before running: ", name(dtype(later)), ", shape ", shapeText(shape(later))
  echo later                   # now it runs

nbText: """
**It runs on the CPU backend.** Before, the tape had simple, slow loops of its own, from the day when narry had two toy backends
([One array, two backends](../one-array-two-backends/)). Keeping two implementations of forty functions in step would have been the very
thing the requests avoid, and the tape's own sums would have needed NumPy's order a second
time. So when the numbers are asked for, each recorded step becomes a call to the CPU
backend. A real lazy backend would do something cleverer with the list (join loops, send it
to a GPU); the tape shows that the list is enough to do it.

**Three functions cannot be recorded.** The shape of `nonzero(x)` is how many items are not
zero; of `uniqueValues(x)`, how many differ; of `repeat(x, counts)`, the sum of the counts.
A backend that has not computed cannot say. For these, `functions.nim` reads the numbers
out, works in plain Nim, and puts the answer back on the same backend:

```nim
proc nonzero*(x: Array): seq[Array] {.canFail.} =
  let s = shape(x)
  if s.len == 0: fail("nonzero of an array with no axis")
  let v = values(x)                      # here the tape runs
  # ... walk the numbers, collect the index of each that is not zero
  result = @[]
  for list in at: result.add asarray(valuesOf(list), backend(x))
```

This is not peculiar to the tape. JAX, a Python library that compiles functions on arrays, refuses these functions inside a compiled function for
the same reason, and the standard lets a lazy library leave them out.
"""

nbNote("""
A concept can require a procedure that takes a list of arrays, a `seq[Self]`. Nim 2 finds that procedure in a backend, and the version of Nimony
that we use does not. With `proc join(arrays: seq[Self]; axis: int): Self` in the concept `Arranged`, Nimony said that the CPU backend
does not satisfy it, though the procedure was there. So `join` is the one request that is not in a
concept, and `backend.nim` calls each backend's `join` by name. The file `seq_self.nim` in
the fold at the end shows it in twenty lines; the page
[Nim 2 and Nimony](../../two-compilers/) has the row.
""", nkNim, "What Nimony taught: a seq of Self")

nbText: """
## A logistic regression

Milestone M2 of the [roadmap](../../roadmap/) is an array for logistic regression: the functions it needs, with NumPy's values, and NumPy's random numbers, which are not here yet. A regression with a real solver and real data is
for later. But the functions it is made of are here, so
here is a small one by hand: twelve flowers, two measurements each, two kinds, and plain
gradient descent. From the measurements, the program learns to say how likely it is that a flower is of the bigger kind. At each step it changes
the weights `w` and `b` a little, in the direction that makes its errors smaller. A single number beside an array is written as an array with no axes, `full(@[], 0.5)`.
"""

nbCode:
  # petal length and width in cm; the last six are the bigger kind
  let flowers = asarray(@[@[1.4, 0.2], @[1.3, 0.2], @[1.5, 0.4], @[1.7, 0.3], @[1.4, 0.3], @[1.6, 0.2],
                          @[4.7, 1.4], @[4.5, 1.5], @[4.9, 1.5], @[4.0, 1.3], @[4.6, 1.5], @[3.3, 1.0]])
  let kind = asarray(@[0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0])
  let one = full(@[], 1.0)
  let rate = full(@[], 0.5)

  proc predict(x, w, b: Array): Array =
    ## the chance that each row is of the bigger kind: 1 / (1 + exp(-(x @ w + b)))
    divide(one, add(one, exp(negative(add(matmul(x, w), b)))))

  var w = zeros(2)
  var b = zeros(@[])
  for step in 1 .. 200:
    let error = subtract(predict(flowers, w, b), kind)        # one number per flower
    let slope = divide(matmul(matrixTranspose(flowers), error), full(@[], 12.0))
    w = subtract(w, multiply(rate, slope))
    b = subtract(b, multiply(rate, mean(error)))

  let chance = predict(flowers, w, b)
  echo "chances, in percent: ", round(multiply(chance, full(@[], 100.0)))
  let said = where(less(full(@[], 0.5), chance), onesLike(kind), zerosLike(kind))
  echo "right: ", sum(astype(equal(said, kind), dtInt64)), " of ", size(kind)
  # a batch: the flowers 0, 6 and 11, taken by index
  echo "a batch: ", predict(take(flowers, @[0, 6, 11], axis = 0), w, b)

nbText: """
It learns, and it reads badly: `divide(one, add(one, exp(negative(...))))` is
`1 / (1 + exp(-z))`. Two things are missing, and both are choices about the public
interface, so neither was made here: operators (`+`, `*`, `@` are a step of their own on the
roadmap, with in-place ones), and brackets.

## For Pietro: brackets
"""

nbNote("""
The regression takes a batch, a few rows of the table, with `take(flowers, @[0, 6, 11], axis = 0)`. A Python user
writes `flowers[[0, 6, 11]]`, and `flowers[0:6]`, and `flowers[:, 0]`. Python's colon cannot
be written inside Nim's brackets, so the brackets need a spelling of their own, and it will
be in every program that uses narry. Three options
([decision 0026](../../decisions/), proposed):

1. **Nim's ranges, Python's meaning for the rest** (recommended).
   `a[1]` is a row; `a[1, 2]` one element; `a[0 ..< 2, 1 ..< 3]` a block; `a[whole, 0]` a
   column; `a[0 ..< 10 | 2]` every second item (the step goes after the bar); `a[-1]` the last row. It is close to what
   users of Arraymancer, the array library Nim users know, write. The trap: Nim's `1 .. 3` includes the 3, Python's `1:3` does not.
   `..<` is Python's colon, and `..` keeps Nim's meaning.
2. **Python's own text in a string**: `a["0:2, 1:3"]`. Nothing to learn; a mistake in the
   text shows only when the program runs.
3. **No brackets**: `slice`, `take` and `item` only, as today.

The first option was tried: forty lines over `slice` and `squeeze` (`brackets.nim`, in the
fold at the end), which print the same on Nim 2, on Nimony and on JavaScript:

```text
a = reshape(arange(12), [3, 4])
a[1]                  [4, 5, 6, 7]
a[1, 2]               6
a[0 ..< 2, 1 ..< 3]   [[1, 2], [5, 6]]
a[whole, 0]           [0, 4, 8]
a[whole, 0 ..< 4 | 2] [[0, 2], [4, 6], [8, 10]]
a[-1, 1 .. 2]         [9, 10]
```

It is not in the library: it waits for the answer. The word for a whole axis (`whole` here;
Python's lone `:`) is open too: Arraymancer's `_` cannot be declared as a constant, as `whole` is, on
either compiler.

**Pietro's answer** (24 December 2026): none of the three as written. "Brackets should be
done as in nim both syntax and semantics 1 .. 2 preferred over 1 ..< 3 (same meaning) but
both supported. ^1 instead of -1". So `..` includes its end, the end of an axis is `^1`, and
a negative number is not an index. [Decision 0026](../../decisions/) is accepted with that
meaning, and the try-out in the fold below was rewritten to it: `a[0 .. 1, 1 .. 2]` is the
block above, `a[^1]` the last row, `a[0 .. ^1, 0]` a column. A whole axis is an underscore,
`a[_, 0]`, as in Arraymancer (his answer to a second question, the same day: decision 0027);
Arraymancer turns the `_` into a value with a macro on its brackets, and the same idea runs
on the three targets here (`underscore.nim`, in the fold). It is built in the step *Operators and brackets* of the
[roadmap](../../roadmap/).
""", nkQuestion, "For Pietro: how indexing with brackets is written (decision 0026)")

nbText: &"""
## What is not here

On the roadmap, this step also had work that the step on the CPU backend had left over, some of it about speed. None of
the speed items was done, and no time was measured in this step:

- **Not done, back on the roadmap**: a float converted to an integer (`astype`), complex
  numbers, a tuple of axes in `flip`, in-place operators, and the speed items: loops for `int8` and other narrow integers that do not go through 64 bits, which is slow
  on JavaScript; taking the list of numbers out of the object that holds it before a loop, so that Nim does not check at each item which kind of list the object holds; small arrays that cost less to make; and one loop
  for `x * y + z` in place of two. They are the step *Faster loops and what is left*.
- **Not measured**: how fast the new functions are. `sort` is a merge sort in plain Nim,
  `matmul` three loops, and the gathering of rule 4 copies numbers. They are correct first.
- **Not here**: the `dtype` argument of `sum` and `prod`, `prepend` and `append` of `diff`,
  `axis = None` in `concat`. The notes of the [coverage map](../../coverage/) say so, row by
  row.

## What this changes for narry

- The library has {newFunctions} more names; the coverage map says `done` for each, and the
  page [Reference](../../api/) has an example for each, run in CI.
- The concepts are eight: `Stored` (which gained `fill`), `Elementwise` (which gained
  `select`), `Indexed`, `Viewed`, and the new `Shaped`, `Reduced`, `Arranged`, `Multiplied`.
  A backend is written against them; the functions are not touched.
- The tape records every request and runs on the CPU backend. It still lacks `Indexed` (one element read or written in place)
  and `Viewed` (strides and an offset in a buffer): its arrays are not places in memory.
- The referee has {thenCases} cases for the library, on each backend, on the
  three targets. The reductions are checked on reversed, stepped and transposed views.
- `nan`, `inf` and `pi` are constants of the library, spelled as Python does.
- The step *An open set of backends*, after which a program can bring a backend of its own, can start: we now know which requests such a backend has to answer.
- Indexing with brackets is Nim's, in syntax and meaning (decision 0026, accepted after
  this post was written); it is built in the step *Operators and brackets*.

## Sources

- The ranking: [Where arrays are used](../where-arrays-are-used/), and its `survey.json`.
- [The Array API standard, 2025.12](https://data-apis.org/array-api/2025.12/): the names,
  the arguments, and which functions a lazy library may leave out
  ([data-dependent output shapes](https://data-apis.org/array-api/2025.12/design_topics/data_dependent_output_shapes.html)).
- NumPy 2.5.5, run for every value. Its pairwise sum is in
  [`numpy/_core/src/umath/loops_utils.h.src`](https://github.com/numpy/numpy/blob/main/numpy/_core/src/umath/loops_utils.h.src);
  its iterator's buffer and the order of the axes are in
  [`numpy/_core/src/multiarray/nditer_constr.c`](https://github.com/numpy/numpy/blob/main/numpy/_core/src/multiarray/nditer_constr.c).
  The order of the axes and the gathering were found by experiment (the model in
  `summation.py`), not read from that file line by line.
- [JAX: the sharp bits](https://docs.jax.dev/en/latest/notebooks/Common_Gotchas_in_JAX.html),
  on functions whose shape depends on the values. Named from memory of the page; it was not
  read again for this post.
- [Arraymancer](https://github.com/mratsim/Arraymancer), for the spelling of slices with
  Nim's ranges (`_`, `|`), in its `accessors_macros_syntax.nim`.
"""

nbSave
