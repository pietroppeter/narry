## devlog: 27 Dec 2026 12:45 perf.18 | The wide product, elsewhere | The product of two tables was fast on one compiler and two makes of processor. Now it is fast on Nimony too, and on a Mac, and we know why not on Linux with an ARM processor.
## kind: performance
import std/[json, strformat, strutils]
import nimib
import ../blocks

nbInit
nb.usePost()
nb.builtWith("src/narry/backends/cpu/kernels.c", "the kernels, as they are in the library")
nb.builtWith("src/narry/backends/cpu/wide.nim", "the blocks around them")
nb.builtWith("tests/test_wide.nim", "the test: the bits of the plain loops, at each width")

const here = docsDir / "devlog" / "data" / "the_wide_product_elsewhere"
let measured = parseFile(here / "measured.json")
proc t(x: float): string = formatFloat(x, ffDecimal, 3)
proc times(x: float): string = formatFloat(x, ffDecimal, 1)
proc bench(name, way, n: string): float = measured["bench"][name][way][n].getFloat
proc at(machine, shape, way: string): float = measured[machine][shape][way].getFloat

proc onNimony(names: openArray[(string, string)]): string =
  for (name, n) in names:
    result.add &"\n| `{name}`, {n} | {t(bench(name, \"nimony before\", n))} | {t(bench(name, \"nimony\", n))} | {t(bench(name, \"nim\", n))} | {t(bench(name, \"numpy\", n))} |"
proc swept(machine: string; shapes: openArray[string]): string =
  for shape in shapes:
    result.add &"\n| {shape} | {t(at(machine, shape, \"plain\"))} | {t(at(machine, shape, \"blocks\"))} | {t(at(machine, shape, \"numpy\"))} |"

let nimonyRows = onNimony({"matmul(s, r)": "10", "matmul(s, r)": "100", "matmul(s, r)": "400", "matmul(s.T, r)": "400", "float32: matmul(f, f)": "400"})
const shown = ["16 x 16 x 16 float64", "100 x 100 x 100 float64", "400 x 400 x 400 float64", "1000 x 1000 x 1000 float64", "1797 x 64 x 10 float64", "100000 x 20 x 8 float64",
               "100 x 100 x 100 float32", "1000 x 1000 x 1000 float32"]
let onMac = swept("mac", shown)
let onArm = swept("arm", shown)
let gained = bench("matmul(s, r)", "nimony before", "400") / bench("matmul(s, r)", "nimony", "400")
let macGained = at("mac", "1000 x 1000 x 1000 float64", "plain") / at("mac", "1000 x 1000 x 1000 float64", "blocks")
let macThin = at("mac", "100000 x 20 x 8 float64", "plain") / at("mac", "100000 x 20 x 8 float64", "blocks")

nbText: &"""
[Yesterday](../a-product-as-wide-as-the-processor/) the product of two tables became two to three times as fast, but only for a program compiled by Nim 2 for a processor of Intel's or AMD's. Nimony and the Mac were left for later. This is later.

## In short

- **On Nimony a product of two tables of side 400 is {times(gained)} times as fast as before**, and takes the same time as on Nim 2.
- **On a Mac it is up to {times(macGained)} times as fast** for large tables, and {times(macThin)} times for a tall one with few columns.
- **On Linux with an ARM processor it changes nothing**, so nothing was changed: the plain loops stay there.
- **Not one bit of an answer moved**, on any of them.

## The words

A *register* is one of the few places inside a processor where numbers must be to be added or multiplied. A *wide* one holds several, and one instruction works on all of them. An Intel or AMD processor of the last ten years has registers of four `float64`, and some have registers of eight. Apple's have registers of two, but more of them.

A *kernel* is the small loop at the centre of a product. It makes a *tile* of the answer, such as six rows by eight columns, and keeps it in registers for a few hundred steps, so the memory is not asked for it each time. The rest of the product, the *blocks*, copies the two tables so that the kernel finds its numbers one after the other.

*Nimony* is the new Nim compiler. narry is one source for both.

## Why Nimony was left out

The first version named the C compiler's wide types from Nim: a type with a C name, and pieces of C written in the middle of the Nim code. Nimony has no such pieces, and we had written that this was as far as it could go.

What both compilers do have is a line that adds a C file to the program:

```nim
{{.compile("kernels.c", "-O3 -ffp-contract=off").}}
```

So the kernels moved to a C file, of about seventy lines with their comments, and everything around them is Nim again, one text for both compilers. This is the kernel, written once and given a name for each width:

```c
{(let c = readFile(docsDir.parentDir / "src/narry/backends/cpu/kernels.c"); c[c.find("#define KERNEL") ..< c.find("/* ARM with 64")])}```

There is no assembly and no name of an instruction in it. `vector_size(32)` tells gcc or clang that a type is 32 bytes wide, and `target("avx2")` that this one function may use the registers that hold it. The program asks the processor which it has.

`-ffp-contract=off` is there for the bits. A processor can multiply and add with one rounding in place of two, which is faster and ends in other last digits. Then the answer would depend on the machine.

Two things of Nimony's shaped the Nim side. A generic procedure is checked before its type is known, so the kernel is handed to it as a value. And no thread may read a global variable without saying how, so the width that was found is kept in the C file.

## On Nimony

Nanoseconds for each multiplication, on the machine of the page [Benchmark](../../benchmark/), one thread. The number after the name is the side of the tables.

| | Nimony before | Nimony now | Nim 2 | NumPy |
|---|---:|---:|---:|---:|{nimonyRows}

At side 10 the product is too small for blocks and keeps its loop.

## On a Mac

Apple's processors have 32 registers of two `float64`. The tile of six rows by eight, the one of Intel's and AMD's smaller width, takes 24 of them. So the same C is used, with registers half as wide and twice as many.

Nanoseconds for each multiplication on GitHub's Mac, an M1, one thread. A size is rows, steps, columns: the first is a table of 16 × 16 by another.

| | Plain loops | Blocks | NumPy |
|---|---:|---:|---:|{onMac}

One line is slower than it was, by a twentieth: `float32` at side 100. We left it.

The larger the tables, the more it gains, because the plain loops go back to memory for the answer at every step. The tall tables with few columns are what a model with ten classes multiplies.

## On Linux with an ARM processor

The same C file, on GitHub's Linux machine with an ARM processor:

| | Plain loops | Blocks | NumPy |
|---|---:|---:|---:|{onArm}

Here the blocks win three hundredths on large tables, and lose by half on a thin one. So on Linux with ARM narry keeps the plain loops. It is why this post is longer than the change: *ARM* is not one thing, and we had expected one answer for both.

Our guess at the reason is that this processor is limited by how many multiplications it starts, not by how it reaches memory. The plain loops already start as many as it can. We did not look at its counters to prove it.

NumPy is about twice as fast on both. The library it uses there, OpenBLAS, multiplies and adds [with one rounding, in one instruction](https://github.com/OpenMathLib/OpenBLAS/blob/develop/kernel/arm64/dgemm_kernel_8x4.S), which halves the instructions. We could too, and the last digits of a product would then depend on the machine.

On a real Mac the distance is far larger. The laptop of the page Benchmark takes {t(measured["laptop"]["matmul(s, r)"]["400"].getFloat)} nanoseconds at side 400 with NumPy, about twenty times less than our blocks: there NumPy hands its products to Apple's own library, which reaches a part of the processor made for this. A table that large, on a Mac, is work for a library like that one.
"""

nbNote("""
- **The bits**: `tests/test_wide.nim` compares the blocks with the plain loops, at each width, with tiles that end and hang over the edge. It passes on Nim 2 with gcc and with clang, on Nimony, on the Mac and on Linux with ARM, with and without optimisation.
- **Nim 2 is as fast as before** on Intel, with its kernels now in C.
- **The Mac** is GitHub's, shared with others, and the best of three passes. The laptop on the page Benchmark has not been timed again.
- **Nimony on a Mac** gets the same code. There we did not time it.
- **Nimony's other backend**, which writes the program without a C compiler, cannot take a C file: it keeps the plain loops.
""", nkDone, "What was checked, and what was not")

nbText: """
## What this changes for narry

- `src/narry/backends/cpu/kernels.c`, the first C file of the library, takes the place of the pieces of C inside the Nim. The switch `-d:narryPlainProduct` still leaves it all out.
- What stands on a product gains with it on Nimony: solving a system, an inverse, a determinant.
- A way to give Nimony what only C can say: a C file of its own, small, that both compilers add.
- The rule of [decision 0096](../../decisions/#0096-the-matrix-product-may-be-as-wide-as-the-processor) stays: this one request, no assembly, the same bits.

## Sources

- [A product as wide as the processor](../a-product-as-wide-as-the-processor/), with the blocks explained from the start and their sources.
- clang's manual, [vectors and extended vectors](https://github.com/llvm/llvm-project/blob/main/clang/docs/LanguageExtensions.md), for the wide types, which it shares with gcc.
- OpenBLAS's [kernel for ARM processors](https://github.com/OpenMathLib/OpenBLAS/blob/develop/kernel/arm64/dgemm_kernel_8x4.S).
"""
nbSave
