## devlog: 25 Dec 2026 O perf.6 | Every loop over plain rows | Comparing, summing, sorting, picking with a mask: every loop of the library was rewritten, and timed before and after beside NumPy, on C and in a browser. Many are now about as fast as NumPy on C. What did not get faster, and what got slower, is here too.
## kind: performance
import std/[strutils, strformat, json, math]
import nimib
import ../blocks
import narry
import data/what_does_a_plus_b_times_c_cost/chart

nbInit
nb.usePost()
nb.builtWith("docs/decisions/0061-one-check-for-a-walk-and-a-mask-for-take.md", "The record this post proposes.")
nb.builtWith("tests/test_pieces.nim", "The test that counts pieces of memory.")
nb.builtWith("src/narry/compat/handing.nim", "How a result is handed on without a copy in a browser.")

let root = docsDir.parentDir
let measured = parseFile(docsDir / "devlog" / "data" / "every_loop_over_plain_rows" / "measured.json")

const million = 1_000_000

proc at(program: string; n: int; what: string): float =
  ## Nanoseconds an item (a call, for the size 1): a case of bench.nim, in one of the programs of measure.sh.
  doAssert measured[program][$n].hasKey(what), program & " has no " & what & " at " & $n
  measured[program][$n][what].getFloat
proc left(what: string): float = measured["left"][what].getFloat
proc ns(x: float): string =
  ## Nanoseconds for a reader: two decimals under one, one under ten, none above.
  if x >= 9.95: $int(round(x))
  elif x >= 0.995: formatFloat(x, ffDecimal, 1)
  else: formatFloat(x, ffDecimal, 2)
proc times(slow, fast: float): string =
  let r = slow / fast
  if r >= 9.95: $int(round(r)) else: formatFloat(r, ffDecimal, 1)
proc gain(target: string; n: int; what: string): string =
  times(at(target & "_before", n, what), at(target & "_after", n, what))

proc source(path, first, last: string): string =
  ## The lines of a source file from the one that starts with `first` up to the one before the
  ## next that starts with `last`, as a fence.
  var on = false
  for line in readFile(root / path).splitLines:
    if on and line.startsWith(last): break
    if line.startsWith(first): on = true
    if on: result.add line & "\n"
  doAssert result.len > 0, "nothing in " & path & " starts with " & first
  result = "```nim\n" & result.strip(leading = false).dedent & "\n```\n"

proc table(title: string; n: int; rows: openArray[(string, string)]): string =
  ## Before and now on C and in a browser, beside NumPy.
  result = &"| {title} | C | JavaScript | NumPy |\n|---|---:|---:|---:|\n"
  for (name, what) in rows:
    result.add "| " & name
    for target in ["c", "js"]:
      result.add &" | {ns(at(target & \"_before\", n, what))} → **{ns(at(target & \"_after\", n, what))}**"
    result.add &" | {ns(at(\"numpy\", n, what))} |\n"

nbNote(&"""
A million numbers, nanoseconds an item, before and now:

- **A comparison** takes {ns(at("c_after", million, "a < b"))} on C, from {ns(at("c_before", million, "a < b"))}; NumPy {ns(at("numpy", million, "a < b"))}.
  **A sum** {ns(at("c_after", million, "sum"))}, from {ns(at("c_before", million, "sum"))}; NumPy {ns(at("numpy", million, "sum"))}.
- **`a[mask]`** takes {ns(at("c_after", million, "a[mask]"))}, from {ns(at("c_before", million, "a[mask]"))}. NumPy takes {ns(at("numpy", million, "a[mask]"))}.
- **`argmax`** is {gain("c", million, "argmax")} times faster on C and {gain("js", million, "argmax")} times in a browser.
- **A row of a small table, `a[1]`,** takes {ns(at("c_after", 1, "a[1]"))} ns, from {ns(at("c_before", 1, "a[1]"))}. **One element in a browser**
  {ns(at("js_after", 1, "item(a, [1, 2])"))}, from {ns(at("js_before", 1, "item(a, [1, 2])"))}.
- **Not one value changed**: the referee, our test program that compares narry's answers with NumPy's, finds the same bits as before on the three targets (Nim 2 on C, JavaScript, and Nimony, a new compiler for Nim).
- **Furthest behind NumPy now**: finding the different values, `nonzero`, the matrix product of anything but small tables, the length of a complex number, `exp`. Sorting is behind too, by less.
- **Slower than before**: a few cases, in a browser with `int64` and with short rows, and on C with ten items or with complex numbers. They have a section of their own.
""", nkDone, "What changed")

nbText: &"""
The library before the step, the library after it and NumPy ran the same operations in turns, on one machine: {measured["machine"].getStr}. narry computes on one core. *In a browser* means the library compiled to JavaScript and run in Node, which has the engine of Chrome.

## Where the time went

narry, our array library for Nim, had two kinds of loop. The step [An array nobody can name](../an-array-nobody-can-name/) had rewritten `+ - * /` and the like
to read *plain rows*: the numbers are taken out of the array once, before the loop (on C their address, in JavaScript the list of numbers itself), and no index is checked inside it. Everything
else still ran the old loop. This is the body of `a < b`, as it was, for each item:

1. follow the array to its buffer, and the buffer to its numbers;
2. check that the index is inside, for `a`, then for `b`, then for the answer;
3. turn both numbers into 64 bits, compare, store;
4. ask which axis moves next.

Only the third is the comparison. And a C compiler that sees a check in a loop does one item at a time, since it
may have to stop at any of them.

## One check for the whole walk

A walk over an array is regular: it starts somewhere and steps by fixed amounts, so the first and the last place it
will touch are known before it moves. They are compared with the length of the row, once:
"""

nbText: source("src/narry/backends/cpu/buffers.nim", "proc checkWalk", "const uncounted")

nbText: """
A `Walk` goes through two arrays in straight runs. It holds where the run starts in the two rows (`i` and `j`), the steps between items (`si` and `sj`), and how many items the run has before another axis moves (`n`). For the other axes it has their lengths (`outer`) and their steps (`sx` and `sy`), and `runs` counts the runs that are left.

Then the loop runs with nothing in the way. A loop is written once, as a template that takes the body, and `nextRun` moves the walk to its next run:
"""

nbText: source("src/narry/backends/cpu/buffers.nim", "template runsBy", "template pairs")

nbText: """
For a body as short as a comparison, C gains a lot when it knows that the items follow each other: it then takes 2, 4 or
16 of them with one instruction. So there the loop is written four times, and the steps pick one:
"""

nbText: source("src/narry/backends/cpu/buffers.nim", "template quickPairs", "proc bufferLen")

nbText: """
And this is all that is left of a comparison. `floatTrio` compiles it once for each dtype of float, and `xown(i)` reads an item of `a` at that dtype's own width. `xlen` and `ylen` are the lengths of the two rows:
"""

nbText: source("src/narry/backends/cpu/comparisons.nim", "proc floatComparison", "proc signedComparison")

nbText: "In the tables of this post a cell shows the time before the step → **the time after it**. Less is better."

nbText: table("a million items, ns an item", million, [("`a < b`", "a < b"), ("`a < b` on bytes", "bytes <"),
  ("`abs(a)`", "abs"), ("`sqrt(a)`", "sqrt"), ("`floor(a)`", "floor"), ("`a // b`", "a // b"), ("`where(m, a, b)`", "where"), ("`and` of the bits of two `int64`", "int64 and"),
  ("`exp(a)`", "exp")])

nbText: &"""
Two smaller things helped here.

**New memory is not zeros any more.** A new buffer was filled with zeros, then with the answer. Now it holds whatever was there.
The price is a new kind of mistake: a loop that forgets an item now answers with rubbish, where it used to answer 0. The
referee's cases are there to see it, and a loop that means to leave zeros asks for them (`zeros = true`).

**`sqrt` asks for less.** By the rules of C a square root of a negative number must also set a global variable, `errno`. The CPU backend now tells the compiler
that nobody reads it, and the compiler takes two roots at a time.

## Folding

`sum`, `max` and `any` fold a row into one number, and there the order matters. Floats are added in NumPy's order, in pairs of
halves, or the last digits differ. That order was already right. What changed is that a run of numbers that follow each other is read
where it lies, and that a sum down the columns adds a whole row to the answer at a time, instead of jumping from row to row.
"""

nbText: table("ns an item", million, [("`sum`, a million", "sum"), ("`max`", "max"), ("`any`", "any"), ("`argmax`", "argmax"),
  ("`argmax` of rows of ten", "argmax of tens"), ("running sum", "cumulativeSum"), ("sum without the NaN", "sum but nan"), ("variance", "variance")])

nbText: table("a table with a side of 1024, ns an item", 1024, [("sum down the columns", "sum down"), ("sum along the rows", "sum across"),
  ("the largest, down", "max down"), ("`s + s.T`", "s + s.T")])

nbText: &"""
`argmax` was four passes: the largest value, a comparison with it, a count, a search. It is now a reduction of its own, in one pass.

`sum(where(isnan(x), 0, x))` is what one writes to skip missing values. The question from [A number that is not
there](../a-number-that-is-not-there/) was whether a sum should take a mask, as NumPy's `where=` does. Three plain
loops take {ns(at("c_after", million, "sum but nan"))} ns now, and the same three in NumPy {ns(at("numpy", million, "sum but nan"))}. So no: the formula is
as fast as it needs to be, and the library keeps one argument less.

With a side of 1024, `s + s.T` did not get faster on C, and takes NumPy's time. It reads one of the two against the grain, jumping from row to row, whatever the order. An item costs {ns(at("c_after", 1024, "s + s.T"))} ns there,
and with a side of 1000 only {ns(at("c_after", 1000, "s + s.T"))}, because the columns of a side of 1024 fall in the same few places of the cache. A sum down the columns used to jump in the same way. It no longer
feels it, since it does not go down: it adds whole rows, which `s + s.T` cannot do for both arrays at once.

## A mask goes in as it is

`a[mask]` used to ask the backend for the mask's numbers, build a list of positions in a `seq`, make an array of
it, and take the items there. Now a mask is accepted where positions were:
"""

nbCode:
  let a = asarray(@[3.0, -1.0, 4.0, -1.5, 5.0])
  echo a[a > 0]
  echo takeWhere(a, a > 0, axis = 0)      # what the brackets ask the backend
  echo uniqueValues(asarray(@[3, 1, 3, 2, 1]))

nbText: """
The backend counts the trues, then writes their places down. The second loop has no `if`:
"""

nbText: source("src/narry/backends/cpu.nim", "proc truesOf", "proc numbersOf")

nbText: """
Every place is written, and `at` moves only when it was a true, so the next one goes over a false. An `if`
would make the processor guess which way it goes, and on a mask without a pattern half the guesses are wrong. Each wrong guess costs
more than several writes.

`nonzero` and the four `unique` functions used to read their numbers out of the backend. We rewrote them with `takeWhere`, the request that takes a mask. (A *request* is an operation that the library asks of a backend.) This is `uniqueValues`,
whole: sort, compare each item with the one before, keep where they differ. `slice(ordered, 0, 1)` is NumPy's `ordered[1:]`, `slice(ordered, 0, 0, n - 1)` is `ordered[:n-1]`, and `first` is a mask with one
true, because the first item is always kept.
"""

nbText: source("src/narry/functions.nim", "proc firsts", "proc uniqueValues")
nbText: source("src/narry/functions.nim", "  let ordered = sort(reshape(x, @[-1]))", "type Grouped")

nbText: table("a million items, ns an item", million, [("`a[mask]`", "a[mask]"), ("`w[mask] += 1`", "w[mask] += 1"), ("`w[mask] = 0`", "w[mask] = 0"),
  ("`nonzero(mask)`", "nonzero"), ("`a[places]`", "a[places]"), ("`takeAlongAxis`", "takeAlongAxis"), ("`sort`", "sort"), ("`argsort`", "argsort"),
  ("`searchsorted`", "searchsorted"), ("`isin`", "isin"), ("`uniqueValues`", "uniqueValues"), ("`uniqueCounts`", "uniqueCounts")])

nbText: &"""
The sort is still a merge sort, which keeps equal items in order. Its merge no longer has
an `if` either (the answer of each comparison, 0 or 1, is added to one of the two positions it reads from, and its opposite to the other), and it moves the numbers themselves instead of their positions. The table compares it with NumPy's stable sort, which keeps equal items in order too. NumPy's default sort does not, and works on several items at a time with vector instructions.
That is the sort with which NumPy finds the different values of an array of floats, as here (for integers it uses a hash table instead). The vector sort and the hash table are algorithms to borrow one day, not loops to polish.

## The matrix product

The three loops of a matrix product can be nested in any order. The old one took a row of the first table and went down a
column of the second, one jump for each item. The product now goes along the rows of both. Each number of the
answer still adds the same products in the same order, so its last digits are the same.
"""

block:
  var rows = "| a square times itself, ns a product | C | JavaScript | NumPy |\n|---|---:|---:|---:|\n"
  for side in [10, 100, 400]:
    rows.add &"| side {side} | {ns(at(\"c_before\", side, \"matmul\"))} → **{ns(at(\"c_after\", side, \"matmul\"))}** | " &
      &"{ns(at(\"js_before\", side, \"matmul\"))} → **{ns(at(\"js_after\", side, \"matmul\"))}** | {ns(at(\"numpy\", side, \"matmul\"))} |\n"
  nbText: rows

nbText: """
NumPy hands this to OpenBLAS, a library of fast matrix products, which here used every core of the machine. A borrowed product has its own place in the plan; this one is the plain version it will be checked against.

## Small arrays

On ten numbers the loop is nothing, and the way to it is everything. [The price of a small
array](../the-price-of-a-small-array/) counted how many pieces of memory an operation asks for: a new array is six, a view four. `a[1]` asked for fifteen. It was a slice of one
item and then a reshape to drop the axis, with four copies of the shape between them. It is now one request, `pick`, and asks for five.
"""

nbText: source("src/narry/backends/cpu.nim", "  let left = a.shape.len - 1", "proc broadcastTo")

nbText: table("one call, ns", 1, [("`a[1]`", "a[1]"), ("`a[1, 2]`", "a[1, 2]"), ("`a[_, 1]`", "a[_, 1]"), ("`row[1 .. 2]`", "row[1 .. 2]"),
  ("`a.T`", "a.T"), ("`row + row`", "row + row"), ("`row + 1.0`", "row + 1.0"), ("`sum(row)`", "sum(row)"), ("`item(a, [1, 2])`", "item(a, [1, 2])")])

nbText: """
A slice, `row[1 .. 2]`, and `a + b` were already near what their pieces of memory cost, and stayed there on C.

A copy of a shape changes no value, so a test of values never sees one come back. A test now counts the pieces of memory:

```nim
atMost 6: -a
atMost 8: a * a + a              # the second operation writes over the first
atMost 5: t[1]
```

## What a browser copies

The first version of all this was *slower* in a browser, with the same loops that had become fast on C.
The loops were innocent. It was this line, which makes the memory they write to:

```nim
b = if zeros: newSeq[float](n) else: unwritten[float](n)
```

Nim for JavaScript copies a seq that comes out of an `if`, or out of a call, item by item, though nobody else has it. With that gone, elementwise loops
passed the old ones. The same happens to every small object. One element of an array was copied, field by field,
by each procedure it went through on its way out. A result is now handed on:
"""

nbText: source("src/narry/compat/handing.nim", "when defined(js)", "zzz")

nbText: """
One more thing is about how a browser stores numbers. An array of small whole numbers is kept one way, and one of
fractions another. A new array of zeros is taken for whole numbers, and the first fraction written into it moves all of
it. New memory now starts with a `0.5`, which tells the engine what will come.

## Complex numbers
"""

nbText: table("a million complex numbers, ns an item", million, [("`z * z`", "complex *"), ("`z * z + z`", "complex * and +"), ("`z / z`", "complex /"), ("`sum(z)`", "complex sum"),
  ("`abs(z)`", "complex abs"), ("`exp(z)`", "complex exp"), ("`sqrt(z)`", "complex sqrt")])

nbText: &"""
In `z * z + z` the sum is now written over the memory of the product, which has no name and so cannot be read again, as [was already done for floats](../an-array-nobody-can-name/). In a browser the functions make one object for a
number where they made several copies of it. On C, at a million items, the length, `exp` and `sqrt` gained nothing: their time is spent inside the C library. In this run they were between a tenth and a fifth slower.

## What got slower
"""

block:
  var rows = "| | before | now | why |\n|---|---:|---:|---|\n"
  proc row(name, target: string; n: int; what, why: string): string =
    &"| {name} | {ns(at(target & \"_before\", n, what))} | {ns(at(target & \"_after\", n, what))} | {why} |\n"
  rows.add row("bools to `int64`, a million, in a browser", "js", million, "bool to int64", "see below")
  rows.add row("`nonzero`, a million, in a browser", "js", million, "nonzero", "see below")
  rows.add row("a table with rows of five, minus a column, in a browser", "js", million, "table - column", "not found; the loop is entered every five items")
  rows.add row("the same table, minus a row, in a browser", "js", million, "table - row", "not found, as above")
  rows.add row("`exp` of complex numbers, on C", "c", million, "complex exp", "not found; other runs gave a tenth, or nothing")
  rows.add row("`nonzero` of ten items, on C", "c", 10, "nonzero", "a whole request where it was a loop over a list")
  rows.add row("`uniqueValues` of ten items, on C", "c", 10, "uniqueValues", "five operations where it was a loop over a list")
  rows.add row("`uniqueCounts` of ten items, on C", "c", 10, "uniqueCounts", "also written with requests now")
  nbText: rows

nbText: """
The last three are the price of writing a function with requests: on a handful of numbers each request costs its pieces of memory, and from
somewhere below a thousand items the new way wins.

The first two make `int64` in a browser (the answer of `nonzero` is a list of positions, which are `int64`), and there such a number is an object, a `BigInt`. At a thousand items the new loops are
faster; at a million they are not, and `and` on `int64` shows the same jump. We think it is the JavaScript engine managing the memory of a million small
objects, and did not prove it. Positions kept as plain numbers would avoid it, but then they would not be `int64`: that is a question for the dtypes, not for a loop.

## What was not done, and why
"""

block:
  nbText: "Each of these was an idea to make something faster. The table says what we measured, in nanoseconds, and why we left it."
  var rows = "| | measured | why not |\n|---|---|---|\n"
  rows.add &"| Write `sqrt(a * a)` over the product | a root into new memory {ns(left(\"sqrt into new memory\"))} ns, over the operand {ns(left(\"sqrt over an operand\"))} | not worth another rule |\n"
  rows.add &"| The length of a complex number as √(x² + y²) | {ns(left(\"a root of two squares\"))} ns against {ns(left(\"hypot\"))} for C's `hypot`, but {ns(left(\"lengths that differ, of a hundred\"))} answers in a hundred differ in the last digit | the bits come first |\n"
  rows.add &"| `exp` as fast as NumPy's | {ns(at(\"c_after\", million, \"exp\"))} against {ns(at(\"numpy\", million, \"exp\"))} | it needs an `exp` written with vector instructions: to borrow |\n"
  rows.add &"| `-d:lto` by default, which lets the C compiler optimise across files | `row + row` {ns(at(\"lto\", 1, \"row + row\"))} ns with it, {ns(at(\"c_after\", 1, \"row + row\"))} without | the choice of whoever builds: a line in the [user guide](../../guide/) |\n"
  rows.add &"| The shape inside the array's object, not in a piece of memory of its own | `row + row` takes {ns(at(\"c_after\", 1, \"row + row\"))} ns, NumPy {ns(at(\"numpy\", 1, \"row + row\"))} | [a toy](../the-price-of-a-small-array/) was faster on C and slower in a browser |\n"
  rows.add &"| A number beside an array without an array for it | `row + 1.0` {ns(at(\"c_after\", 1, \"row + 1.0\"))} ns, NumPy {ns(at(\"numpy\", 1, \"row + 1.0\"))} | it would double the requests of every backend |\n"
  rows.add "| Reuse a named array at its last use on Nim 2 | nothing to time | [it gave wrong numbers](../an-array-nobody-can-name/): in `maximum(t, t + a)` the sum was written over `t`, which `maximum` still had to read |\n"
  nbText: rows

nbText: &"""
Two questions that were open on the [roadmap](../../roadmap/) have an answer now. *Why did `a + b * c` cost more than two operations?* [The post that measured it](../what-does-a-plus-b-times-c-cost/) had found it to take more than twice the time of `a + b`, and did not know why. Because of the memory: a
sum into memory the system has just handed out takes {ns(left("sum into new memory"))} ns an item, into memory already in use {ns(left("sum over an operand"))}.
And *what does looking at the order of the axes cost?* For a table of 3 by 4 `a + a` takes {ns(at("c_after", 1, "a + a"))} ns,
where a row of four takes {ns(at("c_after", 1, "row + row"))}: the second axis and eight more numbers, together, are the difference, so looking at the order costs no more than that.

## Nimony
"""

block:
  var rows = "| a million items, ns an item | before | now | Nim 2, now |\n|---|---:|---:|---:|\n"
  for (name, what) in [("`a < b`", "a < b"), ("`sum`", "sum"), ("`where`", "where"), ("`a[mask]`", "a[mask]"), ("`sort`", "sort"), ("`argmax`", "argmax"), ("`exp`", "exp")]:
    rows.add &"| {name} | {ns(at(\"nimony_before\", million, what))} | **{ns(at(\"nimony_after\", million, what))}** | {ns(at(\"c_after\", million, what))} |\n"
  nbText: rows

nbText: """
The same source. The step found one more difference between the two compilers: `cast[int16](x)` of a negative `int8` keeps the sign on Nim 2 and fills
with zeros on Nimony. The page [Nim 2 and Nimony](../../two-compilers/) has the row.
"""

nbNote("""
[Decision 0061](../../decisions/#0061-one-check-for-a-whole-walk-and-a-mask-where-positions-go) says it: one check for a whole walk instead of one for each
index, in every build; new memory that is not zeros; masks that go to the backend. And two new names in `import narry`: `pick(a, axis, at)`, which is `a[at]`, and
`takeWhere(a, mask, axis)`, which NumPy calls `compress`. Would you keep the names?

**Pietro's answer**, 25 December 2026: keep both public. They help where the axis is a variable, and can still change before the first release.
""", nkQuestion, "For Pietro: the names pick and takeWhere")

nbFold "How it was measured":
  nbText: &"""
`measure.sh` in the post's folder builds `bench.nim` against the library at commit `{measured["before"].getStr}` and as it is now, for
C, Nimony and JavaScript (in Node), and runs them in turns with `numpy_bench.py`. {measured["about"].getStr} `left.nim` has the plain loops of the
table of what was not done. This page times nothing when it is built.

The machine is shared and not quiet: a number can move by a fifth between two runs, and by half on small arrays.
"""

nbFold "Every case, at a thousand items":
  var rows: seq[(string, string)]
  for what, _ in measured["c_after"]["1000"]:
    if measured["numpy"]["1000"].hasKey(what): rows.add ("`" & what & "`", what)
  nbText: table("a thousand items, ns an item", 1000, rows)

nbText: """
## What was checked, and what was not

- The library's tests pass on Nim 2, Nimony and JavaScript, with a small backend that the tests add from outside the library, and on Nimony with
  `-d:narryStop`, the switch that makes a failure stop the program and not raise. The referee's cases, the formulas, the 1720 chains of views (views taken of views) and the 700 orders (how an answer lies in memory) have NumPy's
  answers as before, and no tolerance was widened.
- `tests/test_reuse.nim`, the attempts to have an array overwritten, passes with `--mm:arc` too, with new cases for complex numbers.
- Not checked: any compiler but gcc, any processor but one from Intel, a real browser.

## What this changes for narry

- **Loops have one shape**, and the [file for agents](../../agents/) says how to write one: rows, one check, a body.
- **A function whose answer depends on the numbers is written with a mask**, and runs on any backend.
- **A backend that somebody writes outside the library must have `pick`**, and accept a mask in `take` and `scatter`, the requests that read and write the items at a list of positions.
- **What is still behind NumPy is mostly a job for borrowed code**: `exp`, sorting, the matrix product.

## Sources

- NumPy 2.5.5, for the times and for the values; the post [How array loops get fast](../how-array-loops-get-fast/) for what NumPy does in its loops.
- The questions that this step answers were left open by eight posts, most of all [The price of a small array](../the-price-of-a-small-array/),
  [Three ways to say that a value is missing](../a-number-that-is-not-there/), [A write that is not lost](../a-write-that-is-not-lost/) and
  [Complex arrays](../complex-arrays/).
- gcc's manual, on [`-fno-math-errno`](https://gcc.gnu.org/onlinedocs/gcc/Optimize-Options.html).
- The rest is this repository: the tests, the programs in the post's folder and what they printed.
"""

nbSave
