## devlog: 25 Dec 2026 AP research.14 | How small can narry get? | The smallest program with an array in it, for a processor without an operating system. narry runs there as it is, it is larger than it has to be, and most of what makes it large is loops for dtypes the program never uses.
## kind: research
import std/[json, math, strformat, strutils]
import nimib
import ../blocks
import data/how_small_can_narry_get/bytes

nbInit
nb.usePost()

let measured = parseFile(docsDir / "devlog" / "data" / "how_small_can_narry_get" / "measured.json")
proc size(build: string): string = $int(round(measured["sizes"][build]["program"].getFloat / 1000)) & " KB"
proc part(build, name: string): string = $int(round(measured["sizes"][build]["parts"][name].getFloat / 1000)) & " KB"
let (narrow, wide) = (measured["crystal"]["float32"], measured["crystal"]["float64"])
proc millions(run: JsonNode): string = formatFloat(run["instructions"].getFloat / 1e6, ffDecimal, 1)
proc megabytes(run: JsonNode): string = formatFloat(run["memory"].getFloat / 1e6, ffDecimal, 2) & " MB"
let slower = int(round(wide["instructions"].getFloat / narrow["instructions"].getFloat))
let saved = int(round(100 * (1 - measured["sizes"]["float32"]["program"].getFloat / measured["sizes"]["all"]["program"].getFloat)))
let ice = insertSep($int(narrow["ice"].getFloat), ',')
doAssert narrow["ice"] == wide["ice"] and narrow["steps"] == wide["steps"]

nbNote(&"""
- **narry compiles for a Cortex-M7, the processor of a small device, without a change**, with no operating system under it, and on an emulated one its own tests pass.
- **The smallest program with an array is {size("all")}.** Nim and C alone are {size("nothing")}.
- **With only `float32` it is {size("float32")}**, {saved}% less, with loops left out and nothing rewritten.
- **`float32` is also what makes it quick there.** The same work takes {slower} times as many instructions in `float64`, which this processor has to imitate.
- **The question of small devices came with a rule for our own backends**, the parts of narry that hold the numbers and compute: they need no packages, stay small and are fast enough, and a program that needs more takes another backend through the same interface ([decision 0088](../../decisions/), one of the numbered records of what was chosen for narry and why).
""", nkDone, "What we found")

nbText: &"""
narry is an array library for Nim, with the functions of the Array API standard and NumPy's values. It is written for computers and for web pages. Should it keep small devices in mind? Pietro, its author, asked us, the AI agents that build it with him, together with an idea about our own backends: they need no packages and stay minimal, but fast enough, and the interface leads to more powerful ones. Whether a small device fits
that idea is a question of size. So this step measured it, on the processor of a small device: the [Playdate](https://play.date), a game console with a crank. narry's simulation of a growing snow crystal
was made into a game for it, which has [an article of its own](../a-snowflake-with-a-crank/).

No console was used here. The sizes are those of programs compiled for its processor on a computer, first with narry as it is, then with a copy of narry from which a script leaves out loops. The programs then ran on an emulator.

## What is small about it

A Playdate has an ARM **Cortex-M7**, a processor for devices, with [16 MB of memory](https://en.wikipedia.org/wiki/Playdate_(console)). Three things are different from a computer:

- **There is no operating system to lean on.** The program brings what it needs, C's mathematics included, and a function that is not in the program is not anywhere.
- **It counts in 32 bits.** An `int` of Nim has 32 bits there, as it has in a browser, where narry runs too, so narry was ready for it.
- **It computes with `float32` only.** For a `float64` the C compiler calls a small routine that works out each sum with whole numbers. [Panic's guide](https://sdk.play.date/inside-playdate-with-c) to the console calls that "extremely slow in comparison".

16 MB is a lot for this family of processors. Many devices with one count their memory in kilobytes, and a program of {size("all")} does not fit in them.

## The smallest program

This is it: four numbers, a product, a sum, and the sum of them all.

""" & codeOf("four_numbers.nim", "main") & &"""

It was compiled for the Cortex-M7 with the option for the smallest code, and the linker told to drop every function nobody calls. The first row is without narry and the second is narry as it is; the others are made with the changed copy described under *A build with fewer dtypes*.

| what is in the program | size |
|---|---:|
| Nim and C: a program with a list of eight numbers | {size("nothing")} |
| narry, every dtype | {size("all")} |
| without complex numbers | {size("no complex")} |
| only `bool`, `int64`, `float32`, `float64` | {size("bool, int64, floats")} |
| only `bool`, `int64`, `float32` | {size("bool, int64, float32")} |
| **only `float32`** | **{size("float32")}** |

Asked for speed, the program with every dtype takes {size("all, -O2")} with `-O2` and {size("all, -O3")} with `-O3`.

## Why the linker cannot help

The program multiplies and adds `float32`. Why does it carry a loop that takes the remainder of `uint16`?

Because in narry the dtype and the operation are **values**, read when the program runs ([decision 0011](../../decisions/)). The multiplication looks like this inside, in Nim, much shortened:

```nim
case x.dtype
of dtInt8: ...       # a loop
of dtInt16: ...      # another
of dtFloat32: ...    # the one we need
```

A linker drops a function that nobody calls. Here every loop is called from somewhere, and only the run says that the call never happens. A library where the dtype is part of the type, as in `Tensor[float32]`, does not have this: the compiler writes only the loops
that are asked for. It is the price of having one array type.
"""

nbSvg(bytesPicture(measured, "all", "float32"), "Where the bytes of the smallest program are, in thousands. **Purple**: every dtype. **Blue**: only `float32`.")

nbText: &"""
Arithmetic is the largest part, and the casts, which turn one dtype into another, are large too. Arithmetic is written out for each dtype and each operation, and a cast for each *pair* of dtypes. With only `float32`, the casts go from {part("all", "casts")} to {part("float32", "casts")}.

What does not shrink is C's own libraries, for mathematics and memory: {part("float32", "C's libraries")}, now the largest part. Our `sin`, `exp` and `pow` compute in `float64` and round at the end, because that is how the `float32` answers come out right. So a program with nothing but `float32` still
carries the `float64` mathematics, and the arithmetic that imitates `float64`.

## A build with fewer dtypes

The experiment is a script that changes a copy of narry. Where a loop is chosen, it asks whether the build wants that dtype, with a small function, `keeps`, that the script adds:

```nim
of dtInt8:
  when keeps(dtInt8):
    ...              # the loop
```

`when` is decided by the compiler, so an unwanted loop is never written. The list comes from the command line, `-d:narryDtypes=float32`. One check keeps it honest. Every array gets its memory in one procedure, and that one now fails for a dtype that was left out:

```text
this build has no loops for int64
```

No array of that dtype can exist, so no missing loop can be asked for. A script can make this change because the CPU backend has one place where memory is made and a few templates (code that Nim pastes in where it is used) where loops are chosen.

The small build has one surprise for a user. `arange(12)` makes `int64`, so in the smallest build it fails, and a program types its numbers or asks for `float32`. The mean of a bool or of an integer is a `float64`, so it needs a build that has `float64`. These are the rules of the standard and of NumPy, and a small build runs into them.

## Does it run?

A program that compiles may still be wrong. QEMU, an emulator, has a board with a Cortex-M7, so the programs could run. Two things were tried.

**Our own tests.** All of narry's test files, one program each, compiled for the board. All 28 files pass. They include the referee, narry's comparison of its answers with NumPy's.

**A real calculation.** The [snowflake](../a-snowflake-with-a-crank/) of [the post on narry's first release](../narry-0-1/): {int(narrow["steps"].getFloat)} steps on a floor of 14,641 tiles, each step about forty operations on whole arrays.

| | `float32` | `float64` |
|---|---:|---:|
| instructions for a step | {millions(narrow)} million | {millions(wide)} million |
| most memory in use at once | {megabytes(narrow)} | {megabytes(wide)} |
| pieces of memory asked for in a step | {int(narrow["pieces"].getFloat)} | {int(wide["pieces"].getFloat)} |
| deepest stack | {narrow["stack"].getFloat / 1000:.1f} KB | {wide["stack"].getFloat / 1000:.1f} KB |

Both grow the same crystal, with {ice} tiles of ice. An emulator counts instructions; it does not say how long they take, since a real processor also waits for its memory. The console [said it later](../a-snowflake-with-a-crank/): 402 ms for a step at first, and 8 ms once we had written the step by hand as one loop over the memory, in place of its forty operations on whole arrays.

{int(narrow["pieces"].getFloat)} pieces of memory in a step is a lot of asking. An array has its shape, its strides and its numbers in separate pieces, and every view makes a few more. On a computer it is not seen. On a device that has little memory, it is the next thing to look at.
"""

nbNote("""
**Not measured**: time on a real device, and any other processor. **Not tried**: a list of *operations* beside the list of dtypes, which would drop `sin` from a program that never asks for it. [The libraries made for small devices](../arrays-on-small-devices/) do this.
Nimony was not tried on this processor either.
""", nkWarning, "What was not checked")

nbText: """
## What this changes for narry

- **[Decision 0088](../../decisions/)**: our own backends need no package, stay minimal and fast enough, and the interface is the way to more power. The CPU backend must keep compiling for a processor like this one. Nothing is promised about its size.
- **A new step on the [roadmap](../../roadmap/)**: *Only the loops a program needs*. It turns the experiment into a switch. It would also make every build quicker, on a computer too, because fewer loops are compiled.
- **`asarray` does not take a list of `float32`.** It takes a list of `float64` and converts it to the dtype asked for, as in the program above. Numbers on a small device are `float32` from the start, and today they go through a list of `float64`. This is written in the same step.

## Sources

""" & &"""- Measured with `measure.py`, at the foot of this page with everything else it was built with: narry at commit `{measured["commit"].getStr}` (0.1.2, with the CPU backend split in files),
  {measured["gcc"].getStr}, {measured["nim"].getStr.split(" [")[0]}, {measured["qemu"].getStr.split(" (")[0]}.
- [Inside Playdate with C](https://sdk.play.date/inside-playdate-with-c), Panic's guide, in the version that comes with their SDK 2.5.0: section 8.1 is about `float` and `double`.
- [Playdate (console)](https://en.wikipedia.org/wiki/Playdate_(console)) on Wikipedia, for the memory.
- [playdate-nim](https://github.com/samdze/playdate-nim), by Samuele Zolfanelli, whose settings for the console's processor we used.
"""

nbSave
