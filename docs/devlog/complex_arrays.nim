## devlog: 25 Dec 2026 J build.14 | Complex arrays | `complex64` and `complex128` on C, on Nimony and in a browser: NumPy's arithmetic to the bit, two parts that are views, and no order.
## kind: build
import std/[strutils, strformat, json]
import nimib
import ../blocks
import narry, narry/draw

nbInit
nb.usePost()
nb.builtWith("src/narry/complexkernels.nim", "The arithmetic and the functions, one number at a time, ported from NumPy.")
nb.builtWith("src/narry/complexnumbers.nim", "One complex number in a program: how it is typed, and its arithmetic.")
nb.builtWith("tools/reference_complex.py", "The cases asked of NumPy.")
nb.builtWith("tests/test_complex.nim", "What the referee cannot check: what fails, and what is shared.")

let root = docsDir.parentDir
let dataDir = docsDir / "devlog" / "data" / "complex_arrays"

const thatDay = "docs/devlog/data/complex_arrays/code_that_day.nim"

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

# the referee and the coverage map, that day
var cases, casesBefore = ""
for line in readFile(dataDir / "referee.txt").splitLines:
  if line.startsWith("# Before the step"): casesBefore = line.split(' ')[^2]
  if line.startsWith("conformance cpu:"): cases = line.split(", ")[1].split(' ')[0]
let newCases = parseInt(cases) - parseInt(casesBefore)
let coverage = parseFile(dataDir / "coverage.json")

# the timings
let measured = parseFile(dataDir / "measured.json")["ways"]
let before = parseFile(dataDir / "before.json")
let (onC, browser, numpy) = (measured[0], measured[1], measured[2])
proc op(way: JsonNode, name: string): float = way["operations"][name].getFloat
proc picture(way: JsonNode, name: string): float = way["pictures"][1][name].getFloat
proc ns(x: float): string = (if x >= 100: $int(x + 0.5) else: formatFloat(x, ffDecimal, 1))
proc times(a, b: float): string = (if a / b >= 10: $int(a / b + 0.5) else: formatFloat(a / b, ffDecimal, 1))
for way in measured:
  for p in way["pictures"]: doAssert p["differ"].getInt == 0

nbText: &"""
narry, an array library for Nim that follows the Array API standard and gives NumPy's values, had the names `complex64` and `complex128` and nothing behind them. The research post
[Complex numbers, for two compilers and a browser](../complex-numbers/) said what to build. This step
built it. The storage, the views and the arithmetic are narry's own code, some of it ported from NumPy. Nim's standard library gives
only the type of a single number, and NumPy gives the answers we compare with. All the code on this page is Nim.

The times below are nanoseconds for each number, or for each point of a picture, so less is better. They were measured once, on 24 December 2026, on one virtual machine
(an Intel Xeon at 2.60 GHz): narry compiled to C with Nim 2, narry in a headless Chromium, and NumPy 2.5.5.

## The findings, first

- **Complex arrays work on the three targets**: Nim 2, Nimony (the new Nim compiler) and JavaScript. narry gives NumPy's answer on {newCases} new *cases*, calls whose answers we stored from NumPy: the arithmetic to the
  bit, the functions within a few epsilons (an epsilon is the gap between 1 and the next float), which is how far NumPy moves from itself between
  machines. {coverage["rows"].len} rows of the [Coverage map](../../coverage/) went to *done*: it lists every function of the standard, and whether narry has it.
- **`z.real` and `z.imag` are places in the array.** `z.imag += 1` changes `z`, and nothing is copied.
- **There is no order.** `z < w`, `max(z)`, `sort(z)` and a cast to a real dtype fail, with a message that says
  what to write instead. This and the spelling `2'j` (Python's `2j`) are for Pietro, narry's author, to confirm.
- **In a browser, a product became {times(before["operations"]["multiply"].getFloat, browser.op("multiply"))} times faster when we stopped making an object for each number.** The first
  version of the loop made a Nim object for every number it read or wrote. With the loop written on the two parts as plain floats, a
  product went from {ns(before["operations"]["multiply"].getFloat)} ns to {ns(browser.op("multiply"))}.
- **The program for the Mandelbrot set is shorter with complex numbers, and not faster on C**: {ns(onC.picture("one_complex"))} ns a point with one complex array, {ns(onC.picture("two_reals"))}
  with two real ones. In a browser it is {times(browser.picture("two_reals"), browser.picture("one_complex"))} times faster. NumPy takes {ns(numpy.picture("one_complex"))}.

## What a complex number is, and how one is typed

A complex number is two floats: a real part and an imaginary part. It is a point on a plane. Adding moves the
point; multiplying turns it round zero and stretches it: (a + bi)(c + di) is (ac - bd) + (ad + bc)i. The unit of the second direction is written
`1'j`, and `1'j * 1'j` is -1.
"""

nbCode:
  let z = asarray(@[3 + 4'j, 1 - 1'j, 2'j])
  echo z, " ", dtype(z)
  echo z * 1'j               # a quarter of a turn
  echo abs(z)                # the distances from zero

nbText: """
Python writes `4j`. Nim lets a library give a meaning to an ending after a quote, as in its own `4'u8`, so
`4'j` is as near as it gets. This procedure is all of it. The NaN is there only until the digits are read:
"""
nbText: source(thatDay, "proc `'j`*", "proc asPairs")

nbText: """
The number is a `Complex[float]`, the type of Nim's `std/complex`, so it can go to any library that takes one.
What is computed with it is not `std/complex`'s: it is the arithmetic of the arrays, so that a number
and an array of one number answer alike.

## Two floats a number, and parts that are views

The array keeps its numbers in the same seq of floats a real array has: real, imaginary, real,
imaginary. That row of floats in memory is the array's *buffer*. What is new is that an array now has a dtype of its own, beside its buffer's. The buffer says
`float64`, the array says `complex128`, and the shape and the strides count complex numbers.
"""

nbCode:
  let table = asarray(@[@[1 + 2'j, 3 + 4'j], @[5 + 6'j, 7 + 8'j]])
  echo strides(table), " ", strides(imag(table))
  table.imag += 100
  echo table

nbFigure "The imaginary parts of the table, and the eight floats they are read from. The step is 4 floats down and 2 across.":
  draw(imag(table), memory = true)

nbText: """
The imaginary parts are every second float, so an array that steps by two reads them where they are.
Two small procedures do it. `asPairs` gives the floats, as an array with one more axis of length 2, and
`part` drops that axis and starts at 0 or at 1. A `CpuArray` is an array of narry's CPU backend: a buffer (`buf`), a dtype, a shape, the strides, and the
`offset` where its first item is:
"""
nbText: source(thatDay, "proc asPairs", "proc part") &
  source(thatDay, "proc part", "proc quotient")

nbText: """
`asPairs` saves most of the work of this step. Whatever treats the two parts alike, such as adding,
negating, copying, joining, taking or writing through the brackets, is the loop of a real array
on one more axis. Only what mixes the parts, or needs both at once, has a loop of its own:
products, quotients, functions, comparisons and sums. A sum could add the parts alike, but NumPy adds complex numbers in another
order than real ones, and the order changes the last bits.

A real array has no imaginary part to point to. As in NumPy, `imag` of one is zeros that cannot be
written, because a write there could not change the array.

## NumPy's arithmetic, not the textbook's

A quotient by the textbook squares its divisor, and 1e200 squared is infinite. NumPy divides both sides by the
larger part of the divisor first. This is the port, on `Number`, another name for `Complex[float]`. `narrow` is true for `complex64`, and then `rounded` rounds to 32 bits; `fabs` is the
absolute value:
"""
nbText: source(thatDay, "proc quotient", "proc nearAsNumbers")
nbCode:
  echo asarray(@[1 + 0'j]) / asarray(@[complex(1e200, 1e200)])
  echo sqrt(asarray(@[complex(-4.0, 0.0), complex(-4.0, -0.0)]))     # the two sides of the cut

nbText: """
The second line shows why the sign of a zero matters. The square root of -4 is 2i or -2i, and `sqrt`
jumps from one to the other along a line, the *cut*. Other functions, such as `log`, have a cut too. The sign of the zero says on which side of
the line the number is.

For a `complex64`, C rounds to 32 bits after every addition, product and quotient. Nim's JavaScript has only 64-bit floats, so there the code rounds after every one of them itself.

Three things came out of comparing with NumPy, and none was in the plan:

- **The mean of a `complex64` array is divided in `complex128`.** NumPy divides the sum by a 64-bit integer, and the two
  together make a `complex128`. Dividing in `complex64` was one bit off, over and over.
- **NumPy's source has a gap it never falls into.** Its own `exp` of x + iy changes method where x is 710.4758, to keep `exp(x) * cos(y)` finite where `exp(x)` alone
  is not. But `exp` overflows from 709.7827, so between the two the source would say infinity. The NumPy we asked gives the finite
  number. We think that its wheels (the compiled packages that `pip` installs) call the C library's `exp` for complex numbers, and never run this code of NumPy's. We did not verify it. Our port changes method at 709.7827.
- **NumPy adds complex numbers with four running totals for each part**, where it has eight for real numbers. The research
  had found it, and narry now adds in the same order: the sums of 3 to 10,000 numbers, and of views, now agree to the bit.

## How two complex numbers are compared

The *referee* is our tool that compares narry's answers with stored answers of NumPy's. It measured distance in units in the last place, one float at a time. For a complex number
that can be unfair: when a number is 1 + 1e-17i, the second part is small beside the first, and
may be wrong in every digit while the number is as good as it can be. So a stored case can now have a field `whole`: the distance allowed between
the two complex numbers, in epsilons of the modulus (the distance from zero) of NumPy's.

This is the comparison. `sameBits` asks whether two floats are identical, `ulpDistance` counts the units in the last place between them, and `scale2(1.0, -52)` is 2⁻⁵²:
"""
nbText: source(thatDay, "proc nearAsNumbers", "proc refusal")
nbText: """
Two things stay strict. An infinity or a NaN must be there, part by part, and so must the sign of a zero, since on a cut
the sign tells which of the two answers it is. The self test of the referee has five new lines, one for each way this could go wrong.

NumPy's product has a trap, found by the research: on a processor with an instruction that multiplies and adds at once, NumPy
uses it, and its last bits change. So the cases of complex numbers are asked in a process of their own with those
instructions turned off. There NumPy is the textbook formula, the same on every machine.

## No order

NumPy compares real parts, and imaginary parts when those are equal. The Array API standard, which narry follows, leaves the order undefined. In narry an
operation that needs an order fails, and so does a cast to a real dtype:
"""

nbCode:
  try: discard max(z)
  except ArrayError as error: echo error.msg
  try: discard astype(z, dtFloat64)
  except ArrayError as error: echo error.msg
  echo max(abs(z))

nbText: """
Which operations complex numbers lack is said once, in the procedure `supports`, and the two messages are written
once, beside it. So the answer is easy to change. This is the first message:
"""
nbText: source(thatDay, "proc refusal", "proc complexArithmetic")

nbNote("""
Built as [decision 0052](../../decisions/#0052-a-complex-array-is-pairs-of-floats-and-its-parts-are-views)
proposes, by the agents who write narry, while you were away. The other ways: `im` as a constant or only the call `complex(re, im)`;
and NumPy's order, which would let a ported `np.sort(z)` run.

**Pietro's answer**, 25 December 2026: yes to both, `1 + 2'j` and no order.
""", nkQuestion, "For Pietro: `2'j`, and no order?")

nbNote("""
The `unique` functions, `isin` and `searchsorted` fail on complex numbers too, since they sort inside. The standard allows
`unique` on them. It can be added without an order, if each number is compared with the others instead of sorted, which is slower
([decision 0056](../../decisions/#0056-the-smaller-answers-of-complex-numbers)).

**Pietro's answer**, 25 December 2026: yes, they fail.
""", nkQuestion, "For Pietro: no unique values either?")

nbText: &"""
## The object that cost a browser {times(before["operations"]["multiply"].getFloat, browser.op("multiply"))} times the product

The *kernels*, the procedures that compute one answer at a time, were first written on a `Number`, an object with two fields. On C the compiler takes it apart, and it costs
nothing. In JavaScript every `Number` is an object made and thrown away. One product of 120,000 numbers took
{ns(before["operations"]["multiply"].getFloat)} ns an item, where a real one takes {ns(browser.op("real multiply"))}.

The research had compared two ways to store an array, pairs of floats and objects, and chosen pairs. It had not timed our combination, pairs in the array and an
object made for each number inside the loop. It did have a warning: the `*` of `std/complex`, which makes a new object for each answer, took 166 ns in a browser, against 2.6 for pairs.

The loop now takes the four floats of the two numbers, and makes no object. `complexTrio` gives the body access to the three buffers, `x` and `y` to read and `o` to write: `xre(i)` is the real part of
number `i` of `x`, `yim(j)` an imaginary part of `y`, and `opair` writes the two parts of an answer. `pairs(w)` walks through the items of the three arrays. `productRe` and `productIm` are the
textbook's ac - bd and ad + bc:
"""
nbText: source(thatDay, "proc complexArithmetic", "proc fourierByDefinition")

proc row(name, was: string): string =
  let w = (if was.len > 0: ns(before["operations"][was].getFloat) else: "")
  "| " & name & " | " & ns(onC.op(name)) & " | " & ns(numpy.op(name)) & " | " & w & " | " & ns(browser.op(name)) & " |\n"

nbText: "Nanoseconds a number, so less is better, on 120,000 numbers of `complex128`; the row named *real* is `float64`. *Browser, first* is the version with an object for each number:\n\n" &
  "| | C | NumPy | browser, first | browser, now |\n|---|---|---|---|---|\n" &
  row("real multiply", "") & row("multiply", "multiply") & row("add", "") & row("sum", "sum") & row("abs", "abs") &
  row("divide", "divide") & row("exp", "") & row("sqrt", "")

nbText: &"""
On C, products, sums of two arrays, quotients and functions take between {times(onC.op("divide"), numpy.op("divide"))} and {times(onC.op("multiply"), numpy.op("multiply"))} times NumPy's time. The sum of an array and `abs` are further
behind, and they are left to a later step, *Faster loops*. So are the quotient and the functions in a browser, which still make objects.

## The Mandelbrot set, again

The Mandelbrot set is drawn by repeating z = z² + c for each point c of the plane, and counting the turns before z leaves the circle of radius 2.
The side quest [The Mandelbrot set without a loop](../a-mandelbrot-set-broadcast/) had to carry two real arrays, one for each part. Now the
rule is typed as it is said:
"""
nbText: source("docs/devlog/data/complex_arrays/mandelbrot.nim", "proc turns*", "proc living*")
nbText: &"""
For 300 by 400 points and 50 turns, in nanoseconds a point (less is better):

| | two real arrays | one complex array | only the points still in |
|---|---|---|---|
| narry, C | {ns(onC.picture("two_reals"))} | {ns(onC.picture("one_complex"))} | {ns(onC.picture("living"))} |
| narry, browser | {ns(browser.picture("two_reals"))} | {ns(browser.picture("one_complex"))} | {ns(browser.picture("living"))} |
| NumPy | {ns(numpy.picture("two_reals"))} | {ns(numpy.picture("one_complex"))} | {ns(numpy.picture("living"))} |

The counts are the same for every point. On C the complex array wins nothing, because `abs` takes most of what the shorter
formula saves: {ns(onC.op("abs"))} ns a number, where NumPy's takes {ns(numpy.op("abs"))}. The version with two real arrays has no `abs`: it compares x² + y² with 4. Over the 50 turns `abs` adds up to about {int(50 * onC.op("abs") + 0.5)} of narry's {ns(onC.picture("one_complex"))} ns, and to {int(50 * numpy.op("abs") + 0.5)} of NumPy's {ns(numpy.picture("one_complex"))}.

For the last column, each turn makes a mask, `near = abs(z) <= 2.0`, writes the count of the points that have just left, and keeps the others with `z[near]` and `c[near]`. An earlier step,
[A write that is not lost](../a-write-that-is-not-lost/), made such a write through a mask possible. The code is `living` in `mandelbrot.nim`, in the fold at the end of this page.

## A Fourier transform by its definition

A signal is a sum of waves, and the Fourier transform finds how much of each there is. For each speed, it multiplies the signal by a complex number that
turns round a circle at that speed, and adds up. With complex numbers it is three lines. It is one of four formulas this step adds to [the collection](../how-array-formulas-are-written/), formulas from SciPy, scikit-learn and textbooks that we type with narry to try its spelling. `n[_, newaxis] * n` is a table with every speed times every place in the signal
(`_` is a whole axis, Python's `:`), and `{{.canFail.}}` marks a procedure that can raise narry's error:
"""
nbText: source(thatDay, "proc fourierByDefinition", "# ---- the end")
nbCode:
  let k = arange(8)
  let signal = cos(2.0 * pi * k / 8) + 0.5 * sin(2.0 * pi * 3 * k / 8)
  let turns = exp(-2'j * pi * (k[_, newaxis] * k) / 8)
  let strength = abs(sum(turns * signal, axis = 1)) / 4
  echo round(strength * 1000) / 1000

nbText: """
The strengths at 1 and at 3 are the ones put in, 1 and 0.5. (At 5 and 7 are their mirror images: a real signal
always has them.)

## What was checked, and what was not

- narry's answers were compared with NumPy's on the hard cases of the research (very large and very small numbers, infinities, NaN), on both sides of every cut with both zeros, on products to the bit, sums of views, a real number beside a complex array, and casts. They agree on both of narry's backends (the parts that store the numbers and compute) and on the three targets.
- A separate test checks that the operations that must fail do fail, and that a write into a part changes the array. It also ran with a backend that
  lives outside the library, and on Nimony with both ways to fail (raising an error, and stopping the program).
- `log1p` near zero is as NumPy has it, `log(1 + z)`, and loses digits as NumPy's does. The cases stay away from there.
- No machine with an ARM processor was tried. The library tells the C compiler not to join a product and a sum, which is
  what would change the bits there.
- The timings are from one virtual machine and one browser. Nimony was not timed.

## What this changes for narry

- The [User guide](../../guide/#complex-numbers) has a section on complex numbers, and the reasons for the spelling. `arrayNamespaceInfo().dtypes` lists 13 dtypes.
- The referee can compare complex numbers whole.
- A rule in [AGENTS.md](../../agents/): a short loop over complex numbers is written on the parts.
- Another: a procedure that can fail is never declared before its body. On Nim 2 such a line says that it may raise anything, and a
  user's program stopped compiling. The guide's own example caught it.
- The Fourier transforms of the next phase, and the side quest on a spectrogram, can start.

## Sources

- [Complex numbers, for two compilers and a browser](../complex-numbers/), the research.
- NumPy 2.5.5: [`npy_math_complex.c.src`](https://github.com/numpy/numpy/blob/v2.5.5/numpy/_core/src/npymath/npy_math_complex.c.src),
  most of it from FreeBSD's msun by David Schultz and Stephen Montgomery-Smith;
  [`loops.c.src`](https://github.com/numpy/numpy/blob/v2.5.5/numpy/_core/src/umath/loops.c.src) for the quotient; and
  [`_methods.py`](https://github.com/numpy/numpy/blob/v2.5.5/numpy/_core/_methods.py) for the mean.
- Robert L. Smith, *Algorithm 116: Complex division*, Communications of the ACM, 1962. Known to us through NumPy's
  comments; the paper was not read.
- The Array API standard on [complex numbers](https://data-apis.org/array-api/latest/design_topics/complex_numbers.html).
- SciPy's `freqs` and `csd`, for two of the formulas; the links are in `tools/formulas.py`.
"""

nbSave
