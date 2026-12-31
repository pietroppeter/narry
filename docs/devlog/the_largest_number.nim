## devlog: 27 Dec 2026 12:20 perf.17 | The largest number | Finding the largest of a million `float32` took up to five times as long as in NumPy, because of a question asked a million times. Now it is asked beside the work.
## kind: performance
import std/[json, strformat, strutils]
import nimib
import ../blocks

nbInit
nb.usePost()
nb.builtWith("tests/test_short_rows.nim", "the test: a NaN or an infinity at each kind of place of a long row")

const here = docsDir / "devlog" / "data" / "the_largest_number"
let measured = parseFile(here / "measured.json")
proc ns(machine, way, name, n: string): float = measured[machine][way][name][n].getFloat
proc short(x: float): string = formatFloat(x, ffDecimal, 1)
proc t(x: float): string = formatFloat(x, ffDecimal, 2)
proc lines(name, n: string): string =
  for (machine, shown) in {"cloud": "Linux, Intel", "linux": "Linux, AMD", "mac": "Mac, M1"}:
    result.add &"\n| {shown} | {t(ns(machine, \"before\", name, n))} | {t(ns(machine, \"after\", name, n))} | {t(ns(machine, \"numpy\", name, n))} |"
proc tries(rows: openArray[(string, string)]): string =
  let (g, c) = (measured["tries"]["gcc on Linux"], measured["tries"]["clang on a Mac"])
  for (name, shown) in rows:
    result.add &"\n| {shown} | {t(g[name][2].getFloat)} | {t(c[name][2].getFloat)} |"

let tried = tries({"carefulf": "both questions at once, 8 notes (before)", "flags8f": "the questions apart, 8 notes", "flags16f": "apart, 16 notes", "flags32f": "**apart, 32 notes (now)**", "two32f": "32 notes, a NaN found by a sum of `x * 0`", "blocks32f": "32 notes, 128 numbers at a time: is there a NaN, then the largest", "eightf": "8 notes, each in a variable of its own and not in a list"})

nbText: &"""
`max(a)` looks at every number once and keeps the largest. It is hard to think of less work. Yet on a million `float32` narry, our array library, was up to {short(ns("linux", "before", "float32: max(f)", "1000000") / ns("linux", "numpy", "float32: max(f)", "1000000"))} times slower than NumPy, and [we had left it so](../the-slow-loops/) for want of a loop that is fast with every C compiler. narry is written in Nim, which is translated to C, and the loop we had tried then was faster with clang and slower with gcc.

## In short

- **For `float32`, `max` is now {short(ns("linux", "before", "float32: max(f)", "1000000") / ns("linux", "after", "float32: max(f)", "1000000"))} times as fast as before on Linux with an AMD processor, {short(ns("cloud", "before", "float32: max(f)", "1000000") / ns("cloud", "after", "float32: max(f)", "1000000"))} with an Intel one, and {short(ns("mac", "before", "float32: max(f)", "1000000") / ns("mac", "after", "float32: max(f)", "1000000"))} times on a Mac.** `min` has the same loop, and we timed it only for `float64`. There the gain is smaller for both, probably because one instruction compares two `float64`, where it compares four `float32`. We did not measure why.
- **It is one loop, in plain Nim**, the same for both compilers of Nim that narry is written for, Nim 2 and Nimony, and for the C compilers gcc and clang.
- **NumPy is still ahead**: `max` takes narry up to about twice as long. NumPy uses instructions of the processor that we chose not to write (*What NumPy does that we do not*, below).

The times in the next two tables were taken on 27 December 2026 on one thread, with the program of the page [Benchmark](../../benchmark/), and the fastest round counts. The Intel machine is the one of that page, and the AMD one and the Mac are GitHub's. narry was compiled with gcc 13.3 on Linux and Apple's clang 17 on the Mac, and NumPy is version 2.5.5.

Nanoseconds a number, for a million `float32` (the ratios above come from the times before they were rounded):

| | Before | Now | NumPy |
|---|---:|---:|---:|{lines("float32: max(f)", "1000000")}

And for a million `float64`:

| | Before | Now | NumPy |
|---|---:|---:|---:|{lines("max(a)", "1000000")}

## The question in the loop

Among floats there is one that is not a number: NaN, what `0/0` gives. The rule, NumPy's and ours, is that a row with a NaN in it has NaN as its largest. It is a good rule: a mistake far up in a computation should not be hidden by a `max`.

NaN is an odd thing to compare. It is not larger than anything, nor smaller, nor equal to itself. So keeping the larger of two numbers takes two questions, where `a` is what we keep and `b` the next one. In Nim:

```nim
if a > b or a != a: a else: b
```

The first is the work. The second asks whether `a` is a NaN, and it is asked a million times, to hear *no*.

A processor has one instruction for the larger of two numbers, several pairs at a time. It answers `if a > b: a else: b`. The second question spoils the match, so in place of that one instruction the compiler writes three or four, each waiting for the answer of the one before.

## Two rows of notes

So we ask the two questions apart. Go along the row 32 numbers at a time, and keep two lists of 32 notes, a note for each place in the group. The first list, `lanes`, has the largest so far at each place, found as if NaN did not exist. The second, `strange`, is there only to remember a NaN: a note in it becomes a NaN if one passes at its place, and otherwise does not change. It has to start with something, and starts with the first 32 numbers, as `lanes` does.

In the code `manyLanes` is 32, `x` holds the numbers, the row starts at `i` and has `n` of them, and `first` is the largest from before this row. `laneLargest` is the old loop, which keeps eight notes and asks both questions of each number. `plain` is that comparison of two numbers, with both questions. `T` is the type of the numbers, `Row[T]` a row of them in memory, and the template `folding` is there to write the loop once for `max` and once for `min`:

"""

nbText: codeOf("folds_that_day.nim", "quickLargest")

nbText: &"""
At the end we look at the second list. No NaN: the largest of the first list is the answer. A NaN: we go over the row again with the old, careful loop. Rows with a NaN take longer than before, then (how much longer, we did not time), and all others less.

Neither list waits for the other, and a processor can work on both in the same moment. That is why asking twice costs so little when it is asked *beside* the work.

## Why it took so many tries

The idea is short. The trouble is to say it so that a compiler understands. In these loops we do not tell the processor what to do: we write the loop, and hope that gcc or clang sees that it can take four or eight numbers at once. They see different things. Here are some of the loops we wrote, in C, each on a million `float32`, in nanoseconds a number:

| How it is written | gcc, Linux | clang, Mac |
|---|---:|---:|{tried}

With eight notes the same idea is *slower* than before with gcc. With 32 it is fast with both. Our guess is that a list of 32 is long enough for gcc to treat it as a loop worth its best work, while it takes a list of 8 apart into single numbers. We did not read the compiler to find out. The loop that takes 128 numbers at a time is as fast on a million numbers, and slower on a thousand.

The line with `x * 0` is a neat trick: that product is 0 for every number and NaN for a NaN, so one sum tells. It was as fast. But infinity times 0 is a NaN too, and a row with an infinity is not rare: a language model is told to ignore a word [by giving it a score of minus infinity](https://arxiv.org/abs/1706.03762). Such rows would have gone through the old loop too, and become slower than before, so we did not use the trick.

## A compiler that stopped

There is one place where the new loop is not used. The Python package for [a web page](../narry-in-pyscript/) is compiled for WebAssembly, the instructions that a browser runs, by Emscripten, a C compiler built on clang. It stopped with an error of its own: it had met a comparison it had no instruction for. clang 18, an older version of the same compiler, takes a small version of the loop in C. So a page keeps the careful one, and the matter is on the page [Upstream debt](../../upstream/), our list of what could be changed in other projects.

"""

nbNote(&"""
- **The answers**: a NaN and an infinity in seven places of rows of 127 to 300 numbers (the first and the last, on both sides of a group of 32, and further on), in `float64` and `float32`, on Nim 2 and Nimony, and on every backend, which is what narry calls each of the parts that can do its computing. The comparison with NumPy's values passes too.
- **One thing may differ from before**: when the largest number is zero, and the row has both `0.0` and `-0.0`, which of the two comes back. They are equal, and NumPy does not promise one either.
- **Rows shorter than 128 numbers**, whole numbers, JavaScript and WebAssembly keep their loops. On a short row the two lists cost more than they save: in C with gcc, 100 `float32` took {t(measured["tries"]["gcc on Linux"]["flags32f"][0].getFloat)} ns a number with the new loop and {t(measured["tries"]["gcc on Linux"]["carefulf"][0].getFloat)} with the old one.
- **The Mac** is an M1 shared with others. The page Benchmark shows a Mac too, a laptop, and that run is from before this change.
""", nkDone, "What was checked, and what was not")

nbText: """
## What NumPy does that we do not

NumPy is written for each kind of processor. On a Mac it uses [an instruction that keeps a NaN by itself](https://github.com/numpy/numpy/blob/main/numpy/_core/src/common/simd/neon/math.h), so both questions are one. On Intel's and AMD's processors it asks which one it runs on, and takes registers two or four times as wide as the ones every such processor has.

narry uses such wide registers in one place, [the product of two tables](../../decisions/#0096-the-matrix-product-may-be-as-wide-as-the-processor), and decided that it is an exception, because its own loops are meant to stay small and plain. `max` is not worth a second one.

## What this changes for narry

- `max` and `min` of long rows of floats are faster on C, and what calls them gains with them. `argmax` and `argmin` keep the old loop.
- A rule for a loop that has to be fast with every compiler: keep a list of 32, in short loops whose length is written in them, and time it with gcc and with clang.
- The Mac's column on the page Benchmark waits for a new run on a laptop.

## Sources

- The slow loops, [one reason each](../the-slow-loops/), where this was left.
- NumPy's [loops for the largest and the smallest](https://github.com/numpy/numpy/blob/main/numpy/_core/src/umath/loops_minmax.dispatch.c.src).
- What stands under them: the names NumPy gives to the instructions of [ARM's processors](https://github.com/numpy/numpy/blob/main/numpy/_core/src/common/simd/neon/math.h) and of [Intel's and AMD's](https://github.com/numpy/numpy/blob/main/numpy/_core/src/common/simd/sse/math.h).
- [Attention is all you need](https://arxiv.org/abs/1706.03762), section 3.2.3, for the infinities before a softmax.
"""
nbSave
