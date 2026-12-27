## devlog: 27 Dec 2026 12:20 perf.17 | The largest number | Finding the largest of a million numbers was five times slower than NumPy, because of a question asked a million times. Now it is asked beside the work.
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

let tried = tries({"carefulf": "both questions at once, 8 notes (before)", "flags8f": "apart, 8 notes", "flags16f": "apart, 16 notes", "flags32f": "**apart, 32 notes**", "two32f": "a NaN found by a sum of `x * 0`", "blocks32f": "one question for 128 numbers, then the other", "eightf": "8 notes, each with a name of its own"})

nbText: &"""
`max(a)` looks at every number once and keeps the largest. It is hard to think of less work. Yet on a million numbers narry was up to {short(ns("mac", "before", "float32: max(f)", "1000000") / ns("mac", "numpy", "float32: max(f)", "1000000"))} times slower than NumPy, and [we had left it so](../the-slow-loops/) for want of a loop that every C compiler likes.

## In short

- **For `float32`, `max` and `min` are now {short(ns("linux", "before", "float32: max(f)", "1000000") / ns("linux", "after", "float32: max(f)", "1000000"))} times as fast as before on Linux and {short(ns("mac", "before", "float32: max(f)", "1000000") / ns("mac", "after", "float32: max(f)", "1000000"))} times on a Mac.** For `float64` the gain is smaller, because a million of them wait for the memory.
- **It is one loop, in plain Nim**, the same for Nim 2 and Nimony, for gcc and for clang.
- **NumPy is still ahead**, by up to two times. It uses instructions we chose not to name.

Nanoseconds a number, for a million `float32`:

| | Before | Now | NumPy |
|---|---:|---:|---:|{lines("float32: max(f)", "1000000")}

And for a million `float64`:

| | Before | Now | NumPy |
|---|---:|---:|---:|{lines("max(a)", "1000000")}

## The question in the loop

Among floats there is one that is not a number: NaN, what `0/0` gives. The rule, NumPy's and ours, is that a row with a NaN in it has NaN as its largest. It is a good rule: a mistake far up in a computation should not be hidden by a `max`.

NaN is an odd thing to compare. It is not larger than anything, nor smaller, nor equal to itself. So keeping the larger of two numbers takes two questions, where `a` is what we keep and `b` the next one:

```nim
if a > b or a != a: a else: b
```

The first is the work. The second asks whether `a` is a NaN, and it is asked a million times, to hear *no*.

A processor has one instruction for the larger of two numbers, several pairs at a time. It answers `if a > b: a else: b`. The second question spoils the match, so the compiler writes three or four instructions, each waiting for the one before.

## Two rows of notes

So we ask the two questions apart. Go along the row 32 numbers at a time, and keep two lists of 32 notes. The first has the largest so far, found as if NaN did not exist. The second starts with ordinary numbers and takes a NaN if one passes:

"""

nbText: codeOf("src/narry/backends/cpu/folds.nim", "quickLargest")

nbText: &"""
At the end we look at the second list. No NaN: the largest of the first list is the answer. A NaN: we go over the row again with the old, careful loop. Rows with a NaN take longer than before, then, and all others less.

Neither list waits for the other, and a processor can work on both in the same moment. That is why asking twice costs so little when it is asked *beside* the work.

## Why it took so many tries

The idea is short. The trouble is to say it so that a compiler understands. We never tell the processor what to do: we write a loop, and hope that gcc or clang sees that it can take four or eight numbers at once. They see different things. Here are some of the loops we wrote, in C, each on a million `float32`, in nanoseconds a number:

| How it is written | gcc, Linux | clang, Mac |
|---|---:|---:|{tried}

With eight notes the same idea is *slower* than before with gcc. With 32 it is fast with both. Our guess is that a list of 32 is long enough for gcc to treat it as a loop worth its best work, while it takes a list of 8 apart into single numbers. We did not read the compiler to find out.

The line with `x * 0` is a neat trick: that product is 0 for every number and NaN for a NaN, so one sum tells. It was as fast. But infinity times 0 is a NaN too, and a row with an infinity is not rare: it is how [a model is told to ignore a word](https://arxiv.org/abs/1706.03762). Such rows would have become slower, so we left it.

## A compiler that stopped

There is one place where the new loop is not used. The Python package for [a web page](../narry-in-pyscript/) is compiled for WebAssembly, and the compiler that does it stopped with an error of its own: it had met a comparison it had no instruction for. An older version of the same compiler takes the loop. So a page keeps the careful one, and the matter is on the page [Upstream debt](../../upstream/).

"""

nbNote("""
- **The answers**: a NaN and an infinity at each kind of place in rows of 127 to 300 numbers, in `float64` and `float32`, on every backend, on Nim 2 and Nimony, besides the comparison with NumPy.
- **One thing may differ from before**: when the largest number is zero, and the row has both `0.0` and `-0.0`, which of the two comes back. They are equal, and NumPy does not promise one either.
- **Rows shorter than 128 numbers**, whole numbers, JavaScript and WebAssembly keep their loops.
- **The Mac** is one of GitHub's, an M1 shared with others. The run on a laptop, which the page [Benchmark](../../benchmark/) shows, is still the older one.
""", nkDone, "What was checked, and what was not")

nbText: """
## What NumPy does that we do not

NumPy is written for each kind of processor. On a Mac it uses [an instruction that keeps a NaN by itself](https://github.com/numpy/numpy/blob/main/numpy/_core/src/common/simd/neon/math.h), so both questions are one. On Intel's and AMD's processors it asks which one it runs on, and takes registers two or four times as wide as the ones every such processor has.

We do that in one place, [the product of two tables](../../decisions/#0096-the-matrix-product-may-be-as-wide-as-the-processor), and decided that it is an exception. `max` is not worth a second one.

## What this changes for narry

- `max` and `min` of long rows of floats, and what stands on them.
- A rule for a loop that has to be fast with every compiler: keep a list of 32, in short loops whose length is written in them, and time it with gcc and with clang.
- The Mac's column on the page Benchmark waits for a new run on a laptop.

## Sources

- The slow loops, [one reason each](../the-slow-loops/), where this was left.
- NumPy's [loops for the largest and the smallest](https://github.com/numpy/numpy/blob/main/numpy/_core/src/umath/loops_minmax.dispatch.c.src).
- What stands under them: the names NumPy gives to the instructions of [ARM's processors](https://github.com/numpy/numpy/blob/main/numpy/_core/src/common/simd/neon/math.h) and of [Intel's and AMD's](https://github.com/numpy/numpy/blob/main/numpy/_core/src/common/simd/sse/math.h).
- [Attention is all you need](https://arxiv.org/abs/1706.03762), section 3.2.3, for the infinities before a softmax.
"""
nbSave
