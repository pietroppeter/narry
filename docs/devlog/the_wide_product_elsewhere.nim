## devlog: 27 Dec 2026 12:45 perf.18 | The wide product, elsewhere | The product of two tables was fast on one compiler and two makes of processor. Now it is fast on Nimony too, and on a Mac, but not on Linux with an ARM processor, and we have a guess why.
## kind: performance
import std/[json, strformat, strutils]
import nimib
import ../blocks

nbInit
nb.usePost()
nb.builtWith("src/narry/backends/cpu/wide.nim", "the blocks around them")
nb.builtWith("tests/test_wide.nim", "the test: the bits of the plain loops, at each width")

const here = docsDir / "devlog" / "data" / "the_wide_product_elsewhere"
let measured = parseFile(here / "measured.json")
nb.builtWith("docs/devlog/data/the_wide_product_elsewhere/kernels_that_day.c", "the kernels, `src/narry/backends/cpu/kernels.c` as it was that day")
let kernels = block:
  ## The kernel and the lines that make its functions, without what asks the processor for its registers.
  let c = readFile(here / "kernels_that_day.c")
  c[c.find("#define KERNEL") ..< c.find("/* How many float64")] & c[c.find("#else") ..< c.find("static intptr_t registers(void) { return 4")] & "#endif\n"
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
[Yesterday](../a-product-as-wide-as-the-processor/) the product of two tables in narry, our array library for Nim, became two to three times as fast, by using the processor's wide registers, but only for a program compiled by Nim 2 for a processor of Intel's or AMD's. Nimony, the new Nim compiler, and the Mac were left for later. This is later.

## In short

- **On Nimony a product of two tables of side 400 is {times(gained)} times as fast as before**, and takes the same time as on Nim 2.
- **On a Mac it is up to {times(macGained)} times as fast** for large tables, and {times(macThin)} times for a tall one with few columns.
- **On Linux with an ARM processor it gains about 3% on large tables and takes half as long again on a thin one**, so nothing was changed: the *plain loops*, the ones the product had before the blocks, stay there.
- **Not one bit of an answer moved**, on any of them.

## The words

A *register* is one of the few places inside a processor where numbers must be to be added or multiplied. A *wide* one holds several, and one instruction works on all of them. Most Intel and AMD processors of the last ten years have registers of four `float64`, and some have registers of eight. Apple's have registers of two, but 32 of them, where a processor with registers of four has 16.

A *kernel* is the small loop at the centre of a product. It makes a *tile* of the answer, such as six rows by eight columns, and keeps it in registers for a few hundred steps, so the memory is not asked for it each time. In one step, each number of the tile gets one more product added to it. The code around the kernel takes the two tables a *block* at a time, and copies each block so that the kernel finds its numbers one after the other. In the tables below, *blocks* is this whole way to make a product, kernel included. Yesterday's post shows [the code of the blocks](../a-product-as-wide-as-the-processor/) and of the plain loops, and the fold at the end of this page has the blocks as they are now.

## Why Nimony was left out

narry is one source for Nim 2 and Nimony. The first version of the kernel used the C compiler's types for wide registers from Nim: a type with a C name, and pieces of C written in the middle of the Nim code. Nimony does not take such pieces, and yesterday we had not looked for another way.

What both compilers do have is a line that adds a C file to the program:

```nim
{{.compile("kernels.c", "-O3 -ffp-contract=off").}}
```

So the kernels moved to a C file, of about seventy lines with their comments, and everything around them is Nim again, one text for both compilers. This is the kernel. `KERNEL` is a macro of C: the kernel is written once in it, and each line at the end that starts with `KERNEL(` makes a function of it, for one width and one dtype. In the kernel `x` and `y` are the copies of the two tables, and `z` is the answer, where the next row starts `down` numbers further on. `t` is the tile: `tall` rows, each in `across` registers. The loop over `s` is the one over the steps. `lanes` is the type of a wide register, and `inMemory` the same numbers where they lie in memory. `intptr_t` is C's name for a whole number as large as an address, Nim's `int`:

```c
{kernels}```

There is no assembly and no name of an instruction in it. `vector_size(32)` tells gcc or clang that a type is 32 bytes wide, and `target("avx2")` that this one function may use the registers that hold it (AVX2 is the name of Intel's instructions for registers of four, and AVX-512 of those for eight). The program asks the processor which it has. Whether there are blocks at all is decided when the program is compiled: with gcc or clang, for Intel's and AMD's processors, and for ARM on a Mac only.

`-ffp-contract=off`, in the line that adds the C file, is there for the bits. A processor can multiply and add with one rounding in place of two, which is faster and ends in other last digits. If the C compiler used that, the answer would depend on the machine.

Two rules of Nimony's shaped the Nim side. Nimony checks a generic procedure, one written for any dtype, before the dtype is known. At that moment it cannot tell which kernel fits, so the procedure that goes through the blocks receives the kernel as an argument. And Nimony refuses a global variable that threads could read without synchronisation, so the width that was found is kept in the C file.

## On Nimony

Nanoseconds for each multiplication and its addition, on the cloud machine of the page [Benchmark](../../benchmark/), an Intel Xeon, one thread; less is better. `matmul` is the matrix product, `s` and `r` are square tables of `float64`, and `f` is one of `float32`. `s.T` is `s` transposed. The number after the name is the side of the tables.

| | Nimony before | Nimony now | Nim 2 | NumPy |
|---|---:|---:|---:|---:|{nimonyRows}

At side 10 the product is too small for blocks and keeps its loop: blocks start at 12 rows on the left and 1,728 multiplications. The two times on Nimony come from two runs, a day apart, and we take their difference there for that of the runs.

## On a Mac

Apple's processors have 32 registers of two `float64`. The tile of six rows by eight columns, the one that Intel's and AMD's registers of four use, takes 24 of them. So the same C is used, with registers half as wide and twice as many: the lines after `#else` above, where a row of the tile is in four registers and not in two.

Nanoseconds for each multiplication on GitHub's Mac, an M1, one thread. A size is rows, steps, columns: `1797 x 64 x 10` is a table of 1797 × 64 times one of 64 × 10.

| | Plain loops | Blocks | NumPy |
|---|---:|---:|---:|{onMac}

One line is slower than it was, by a twentieth: `float32` at side 100. We left it.

From side 100 up, the larger the tables, the more the blocks gain, because the plain loops go back to memory for the answer at every step. The tall tables with few columns are what a model with ten classes multiplies, such as one that learns to read the ten digits.

## On Linux with an ARM processor

The same C file, on GitHub's Linux machine with an ARM processor, in the same nanoseconds and on one thread:

| | Plain loops | Blocks | NumPy |
|---|---:|---:|---:|{onArm}

Here the blocks are about 3% faster on large tables, and on a thin one, `1797 x 64 x 10`, they take half as long again as the plain loops. So on Linux with ARM narry keeps the plain loops. That is why this post is longer than the change: *ARM* is not one thing. The Mac's processor is an ARM one too, and we had expected one answer for both machines.

Our guess at the reason is that this processor is limited by how many multiplications it can start in a given time, not by how it reaches memory. The plain loops already start as many as it can, so reading the tables in a better order gains little. We did not look at its counters to prove it.

On large tables NumPy is about twice as fast as our blocks, on this machine and on GitHub's Mac. On Linux it uses the library OpenBLAS; which one it used on GitHub's Mac we did not record. OpenBLAS multiplies and adds [with one rounding, in one instruction](https://github.com/OpenMathLib/OpenBLAS/blob/develop/kernel/arm64/dgemm_kernel_8x4.S). That halves the instructions. We could too, and the last digits of a product would then depend on the machine.

On a Mac laptop the distance is far larger. The one of the page Benchmark takes {t(measured["laptop"]["matmul(s, r)"]["400"].getFloat)} nanoseconds at side 400 with NumPy, about twenty times less than our blocks take on GitHub's Mac: on the laptop NumPy hands its products to Apple's own library, which reaches a part of the processor made for matrix products. A table that large, on a Mac, is work for a library like that one.
"""

nbNote("""
- **The bits**: `tests/test_wide.nim` compares the blocks with the plain loops, at each width, on shapes where the tiles end at the edge of the answer and on shapes where they hang over it. It passes on Nim 2 with gcc and with clang, on Nimony, on the Mac and on Linux with ARM, with and without optimisation.
- **Nim 2 is as fast as before** on Intel, with its kernels now in C.
- **The Mac of the table** is GitHub's, shared with others, and each time is the best of three passes. The laptop on the page Benchmark has not been timed again.
- **Nimony on a Mac** gets the same code. There we did not time it.
- **Nimony can also make a program without a C compiler.** That way cannot take a C file, so there the product keeps the plain loops.
""", nkDone, "What was checked, and what was not")

nbText: """
## What this changes for narry

- `src/narry/backends/cpu/kernels.c`, the first C file of the library, takes the place of the pieces of C inside the Nim. The switch `-d:narryPlainProduct` still leaves it all out.
- On Nimony, what narry computes with matrix products gains too: solving a system, an inverse, a determinant.
- We now have a way to give Nimony what only C can say: a C file of its own, small, that both compilers add.
- The rule of [decision 0096](../../decisions/#0096-the-matrix-product-may-be-as-wide-as-the-processor), one of the numbered records of the choices made for narry, stays: wide registers for the matrix product only, no assembly, the same bits.

## Sources

- [A product as wide as the processor](../a-product-as-wide-as-the-processor/), with the blocks explained from the start and their sources.
- clang's manual, [vectors and extended vectors](https://github.com/llvm/llvm-project/blob/main/clang/docs/LanguageExtensions.md), for the wide types, which it shares with gcc.
- OpenBLAS's [kernel for ARM processors](https://github.com/OpenMathLib/OpenBLAS/blob/develop/kernel/arm64/dgemm_kernel_8x4.S).
"""
nbSave
