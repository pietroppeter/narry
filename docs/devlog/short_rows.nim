## devlog: 26 Dec 2026 08:55 perf.15 | Short rows | On C, with gcc, the largest of each row of ten takes a quarter of the time it took, because no processor has to guess any more. And in a browser, products and sums of `float32` and of whole numbers of up to 32 bits no longer fall far behind `float64`.
## kind: performance
import std/[json, strformat, strutils]
import nimib
import ../blocks, ../benchmarks
import data/short_rows/pictures

nbInit
nb.usePost()
nb.builtWith("tests/test_short_rows.nim", "the test: rows of 1 to 40 numbers, read in several ways, against a loop that goes one number at a time")
nb.builtWith("docs/devlog/data/where_a_fit_spends_its_time/watch.nim", "the stopwatch that timed the fit, request by request")

const here = docsDir / "devlog" / "data" / "short_rows"
let measured = parseFile(here / "measured.json")
proc ns(way, name: string): float = measured[way][name].getFloat
proc t(way, name: string): string = formatFloat(ns(way, name), ffDecimal, 2)
proc gain(target, name: string): string = short(ns(target & "_before", name) / ns(target & "_after", name))
proc lines(target: string; names: openArray[(string, string)]; numpy = false): string =
  for (shown, name) in names:
    result.add "| " & shown & " | " & t(target & "_before", name) & " | " & t(target & "_after", name) & " |"
    if numpy: result.add " " & t("numpy", name) & " |"
    result.add "\n"
proc fit(way: string): float =
  ## Milliseconds of the fit of ten classes and 10,000 rows.
  for l in measured[way]:
    let w = l.getStr.splitWhitespace
    if w[0 .. 3] == @["10", "64", "10000", "fit"]: return parseFloat(w[6]) / 1e6
proc ms(x: float): string = $int(x + 0.5)
proc guess(which: string): string =
  for l in readFile(here / "guess.txt").splitLines:
    if l.startsWith(which & "|"): return formatFloat(parseFloat(l.split('|')[1]), ffDecimal, 1)
var rowsOf: seq[(string, string)]
for k in [2, 3, 5, 10, 15, 20, 50, 200]: rowsOf.add ($k, "max float64 " & $k)

nbNote(&"""
- **`max(z, axis = 1)` on rows of ten takes {t("gcc_after", "max float64 10")} ns a number on C, where it took {t("gcc_before", "max float64 10")}**; on rows of two, {t("gcc_after", "max float64 2")} where it took {t("gcc_before", "max float64 2")}. A logistic regression with ten classes learns from 10,000 rows in {ms(fit("profile_c_after"))} ms where it took {ms(fit("profile_c_before"))}.
- **The time was going into guesses.** The old loop asked a question of every number, and a processor has to guess such answers before it has them. In a short row it was often wrong.
- **In a browser, a product of two `float32` tables takes {t("js_after", "matmul float32")} ns a multiplication where it took {t("js_before", "matmul float32")}**, and a sum of whole numbers {t("js_after", "sum int32")} where it took {t("js_before", "sum int32")}.
- **Every bit of every answer is as before.**
""", nkDone, "What we found")

nbText: &"""
The post [Where a fit spends its time](../where-a-fit-spends-its-time/) put a stopwatch on a logistic regression written with narry, our array library for Nim, and left two of the library's slow loops for later: we could make both faster ourselves, without borrowing code from another library. This is later. All times are
nanoseconds for one number (a billionth of a second; a processor does about three simple things in one), the best of many rounds, on one thread. The times on C are with the compiler gcc. Those in a browser are from Node, which runs the JavaScript
engine of Chrome; no browser was timed. The tables, except the one of the sorted rows, are from a run of 26 December 2026 on a virtual machine in the cloud, with an Intel Xeon processor at 2.1 GHz. All the code on the page is Nim.

## The largest of a short row

A model that chooses among ten classes gives ten scores to each example. To turn them into probabilities it first looks for the largest of the ten, for each of thousands of rows. That is `max(z, axis = 1)`, and it took 7% of
the time the regression needs to learn from 1,797 handwritten digits (its *fit*). A long row went quickly already. It was the short ones:

| Numbers in a row | Before | Now | NumPy |
|---:|---:|---:|---:|
{lines("gcc", rowsOf, true)}

NumPy is slow on short rows too, for a reason of its own: it does some work to start each row, whatever the row holds.

## Guessing wrong

This is the heart of the old loop, for one row. `x` is the row, and `result` the largest so far:

```nim
while k < n:
  result = (if result > x[k] or result != result: result else: x[k])
  k = k + 1
```

(The second question is for NaN, *not a number*, the only value that differs from itself: a row that holds one has NaN as its largest.)

A processor works on many instructions at once, and starts each before the one ahead of it is finished. At an `if` it does not know yet which way to go, so it guesses, from what happened the last times. A right guess is free. A wrong one throws away
the work begun, about fifteen steps of it. In a long row the guess is easy: after a while the largest so far is hardly ever beaten. In a row of ten it is beaten three times on average, at places nobody can foresee, and then the next row
starts all over.

To see whether that was it, we gave the old loop the same rows, sorted. Now each number beats the one before, every time, and the guess is always right. The work is the same:

| Rows of ten | Before | Now |
|---|---:|---:|
| in a random order | {guess("before random")} | {guess("after random")} |
| sorted | {guess("before sorted")} | {guess("after sorted")} |

A time that depends on the numbers is the sign of a guess. The new loop takes the same for both.

## Down the columns

Without the guesses one thing is still in the way: each comparison needs the answer of the one before. So our first try, a loop without the `if` that still went along one row at a time, took 1.6 ns. The way out is to work on another row while this one waits. The new loop takes the first number of
each of 128 rows, then the second of each, and so on.
"""

nbSvg(ordersPicture(), "**The order in which the numbers are met.** The first four are filled. Before, each waited for the one ahead of it. Now they belong to four different rows, and a processor compares several of them in one instruction.")

nbHowMade """
Each table is drawn twice, and an item shows the moment it is met: row times five plus column before, column times four plus row now.

""" & codeOf("pictures.nim", "ordersPicture")

nbText: &"""
The new loop does the same comparisons as the old one, with the two loops swapped: the one over the numbers of a row is now outside, and the one over the rows inside. `z[r]` is the largest so far of row `r`, and `step` is how far apart two rows are in memory:

```nim
while k < n:                                          # the numbers of a row
  var r = 0
  while r < rows:                                     # many rows
    z[r] = plain(bMaximum, z[r], x[k + r * step])     # the largest so far of row r
    r = r + 1
  k = k + 1
```

`plain(bMaximum, a, b)` gives the larger of two numbers, and still has the same two questions in it. But now neighbours in the loop have nothing to do with each other, and a C compiler can turn the whole line into instructions that compare two or four numbers at once and
pick the larger without going one way or the other. There is no `if` left to guess. With clang, another C compiler, the rows of ten went from {t("clang_before", "max float64 10")} ns to {t("clang_after", "max float64 10")}.

Each row still meets its numbers from the first to the last, so the answer is the same to the bit. That includes the two cases where the order shows: a NaN, and the two zeros, `0.0` and `-0.0`, which are equal and not the same. 128 rows are few enough to stay in the
memory nearest to the processor: with 32 `float64` in each they take 32 KB. Longer rows had another loop already: from 16 numbers on, it kept eight running answers, one for every eighth number, and compared the eight at the end, so a number waited only for the one eight places before it. From 32 numbers in a row that loop is as good, and it stays.

Something smaller helped the sums of floats too: going from one row to the next went through a general counter, made for any number of axes. Now a plain loop goes from row to row. A sum of each row of ten takes {t("gcc_after", "sum float64 10")} ns where it took {t("gcc_before", "sum float64 10")}.

## In a browser: the other dtypes

JavaScript was the other slow place, and the same earlier post had found the reason. A loop of ours calls a small procedure for each operation. A JavaScript engine can write such a procedure into the loop and save the call, but only up to a limit for each function. Past the limit it leaves calls, and every number waits for them.
For `float64` that post had cured it, with a *template* in place of the procedure: Nim copies the operation into the loop when it compiles the program, so there is no call left for the engine to remove. The other dtypes had not been cured. Now all of them are written that way. For `float32` it is this, where `single` rounds to a `float32`, and `when` chooses while the program is compiled:

```nim
template plain(op: static BinaryOp; a, b: float32): float32 =
  when op == bAdd: single(float(a) + float(b))
  elif op == bMultiply: single(float(a) * float(b))
  ...                                                 # and the others
```

| In JavaScript | Before | Now |
|---|---:|---:|
{lines("js", [("product of two tables, `float32`", "matmul float32"), ("the same, `int64`", "matmul int64"), ("the same, `uint8`", "matmul uint8"), ("the same, `float64`, for comparison", "matmul float64"), ("`a / b`, `float32`", "a / b float32"), ("`maximum(a, b)`, `float32`", "maximum float32"), ("`sum(a)`, `float32`", "sum float32"), ("`sum(a)`, `int32`", "sum int32"), ("`sum(a)`, `uint8`", "sum uint8"), ("`sum(a, axis = 0)`, `uint8`", "sum axis 0 uint8"), ("`max(z, axis = 1)`, rows of ten", "max float64 10"), ("the same, rows of twenty", "max float64 20")])}

The sums of whole numbers have another reason. NumPy adds an `int32` or a `uint8` into 64 bits, and so do we. JavaScript's only ordinary number is a float with 53 bits for a whole number, so a 64-bit integer there is a *BigInt*, an integer of any
size, and adding to one takes about 20 ns. But 53 bits is a lot of room: a million `int32` can be added in a float and none of it is lost. So up to a million go into a float, and then the float goes into the BigInt, once.

A sum of the columns of a picture (`uint8`) is {gain("js", "sum axis 0 uint8")} times faster. An `int64` array is itself made of BigInts, and nothing here helps its sums.

The rows of twenty were slow for a small reason. They went through the loop with eight running answers. It keeps them in a little array, and JavaScript made that array anew for each row. In JavaScript that loop is now used only for rows of a hundred numbers or more.

## What the first version broke

The plain loop that goes from row to row, the one that replaced the general counter, was so cheap that at first every operation got it. That included those that go item by item, such as `-a`, for which a thousand numbers are one long row. The answers were right and the timings of this post were good. Then the site's benchmark, which times every function, came back: `-a` on a thousand numbers took
three times as long as before, and the root of a thousand `float32` twice. For a C compiler, one loop more around the numbers was enough to stop computing several of them at once in those two.

So the loops that go item by item are back as they were, and only the largest, the smallest and the sum of floats have the new one. On C the sums of whole numbers do not, because with clang the sum of a long row of `uint8` had become a third slower. `-a` and `sqrt` are now among the operations that this post times.

## What it means for a fit

The fit that started this, ten classes and 10,000 rows of 64 numbers, takes {ms(fit("profile_c_after"))} ms on C where it took {ms(fit("profile_c_before"))}, and {ms(fit("profile_js_after"))} in JavaScript where it took {ms(fit("profile_js_before"))}. It is a fit in `float64`: one in
`float32` in a browser should gain much more, from the products, but we did not time it.
"""

nbNote(&"""The benchmark of this post computes every case with the library before the step and after it, and compares the answers, with gcc, with clang and in JavaScript: they are the same. narry still gives NumPy's values with both compilers it is written for, Nim 2 and Nimony (a new Nim compiler), and in JavaScript. A new test takes the largest and the smallest of rows of 1 to 40 floats,
with NaNs and zeros of both signs, read forwards, backwards, transposed and every second row. It also sums whole numbers near the ends of their range.

The operations that were not meant to change were timed too. With clang and in JavaScript, those that go item by item are at most about 15% slower than before. With gcc, the ones on floats came out about a fifth slower in this run, and up to a third: `a + b` took {t("gcc_after", "a + b float64")} ns where it took {t("gcc_before", "a + b float64")},
and the product of two `float64` tables {formatFloat(ns("gcc_after", "matmul float64"), ffDecimal, 3)} where it took {formatFloat(ns("gcc_before", "matmul float64"), ffDecimal, 3)}. Their loops on C are as they were before the step, and this run does not say where the difference comes from.""", nkDone, "Checked")
nbNote("The times on a Mac. Its processor guesses too, but its registers and its compiler are others: that is for a later piece of work, which measures on a Mac.", nkQuestion, "Not checked")

nbText: """
## What this changes for narry

- `eachRun` (`src/narry/backends/cpu/buffers.nim`) is the plain loop that goes from row to row of a table. A new loop over short rows uses it.
- A change to what every loop is made of is timed on every function: `tools/bench/run.py`, before the pull request and not after it.
- A loop whose time depends on the numbers, and not only on how many there are, is guessing. Time it on sorted numbers too.
- The site's [benchmark](../../benchmark/) had this case all along: `max(t, axis = 1)` on a million numbers in rows of ten took 3.9 ns on C where the largest of all of them took 0.4. (The table at the top has 2.12 for rows of ten: it was timed in another run, on 18,000 numbers.) NumPy took 5.9, so ours looked good beside it, and nobody asked. A loop is also worth comparing with its own sisters: here, the same operation on one long row.

## Sources

- The measurements: `measure.sh` in the fold below runs them all.
- NumPy 2.5.5, for its times and for its values.
- MDN on [BigInt](https://developer.mozilla.org/en-US/docs/Web/JavaScript/Reference/Global_Objects/BigInt) and on [the largest whole number a float keeps exactly](https://developer.mozilla.org/en-US/docs/Web/JavaScript/Reference/Global_Objects/Number/MAX_SAFE_INTEGER).
"""

nbSave
