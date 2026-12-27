## devlog: 27 Dec 2026 15:00 perf.19 | How fast is narry? | Fourteen whole programs on every way to run narry, on two machines, beside NumPy. Which way to choose, what is still slow, and the day in which it became fast.
## kind: performance
import std/[json, math, os, strformat, strutils]
import nimib
import tabelline, tabelline/nimib
import ../blocks, ../benchmarks

nbInit
nb.usePost()
nb.builtWith("tools/bench/programs.nim", "The fourteen programs in Nim.")
nb.builtWith("tools/bench/programs.py", "The same in Python, for NumPy and for narry's Python package.")
nb.builtWith("tools/bench/whole.py", "What builds them for every way to run, takes turns, and compares the answers.")
nb.builtWith("tools/bench/run.py", "The same for the single operations of the page Benchmark.")
nb.builtWith("docs/benchmarks.nim", "What reads the runs and draws them.")

const here = docsDir / "devlog" / "data" / "how_fast_is_narry"
let
  cloud = readBench(here / "whole_cloud.json")
  cloudOps = readBench(here / "cloud.json")
  hasMac = fileExists(here / "whole_mac.json")     # the page is read before the Mac's run is in
  mac = if hasMac: readBench(here / "whole_mac.json") else: cloud
  macOps = if hasMac: readBench(here / "mac.json") else: cloudOps
  old = readBench(here / "history.json")
  versions = old.moments
const million = 1_000_000

const
  nim: Way = ("nim", "float64", "numpy", "Nim", "float64")
  nimony: Way = ("nimony", "float64", "numpy", "Nimony", "float64")
  page: Way = ("js", "float64", "numpy", "Browser", "float64")
  python: Way = ("python", "float64", "numpy", "Python", "float64")
  tensors: Way = ("arraymancer", "float64", "numpy", "Tensors", "1 core")
  cores: Way = ("arraymancer threads", "float64", "numpy", "Tensors", "4 cores")
  half: Way = ("nim", "float32", "numpy", "Nim", "float32")
  gpu: Way = ("gpu", "float32", "numpy", "GPU", "float32")

proc r(b: Bench; program: string; w: Way): string = short(b.wholeRatio(program, w))
proc said(b: Bench; program: string; w: Way): string =
  ## `2.3 times faster`, `1.4 times slower`, `even`.
  let x = b.wholeRatio(program, w)
  if verdict(x) == vEven: "even" else: words(x).replace(" ", " times ")
proc ms(b: Bench; program: string; w: Way): string = short(b.ms(w.name, w.dtype, program))
proc titleOf(program: string): string =
  for (p, title) in programs: (if p == program: return title)
proc typical(b: Bench; w: Way): string = short(b.wholeTypical(w))
let sinhMac = if hasMac: " On the Mac, whose registers hold two numbers of 64 bits, `sinh` is " & words(macOps.ratio("elementwise", "sinh(s)", million)).replace(" ", " times ") & "." else: ""
let millionMac = if hasMac: " On the Mac, whose registers are narrower, the typical operation of ours takes " & short(macOps.typical(million)) & " times NumPy's time." else: ""
proc count(b: Bench; w: Way; v: Verdict): int =
  for (p, _) in programs: (if verdict(b.wholeRatio(p, w)) == v: inc result)
proc at(name: string): string =
  for v in versions: (if v.name == name: return v.commit)
  doAssert false, name
proc before(name: string): string =
  for i, v in versions: (if v.name == name: return versions[i - 1].commit)
  doAssert false, name
proc gain(name, way, program: string): string =
  ## How many times faster a program became with a step.
  short(old.then(before(name), way, program) / old.then(at(name), way, program))

let (cSpeed, jsSpeed) = (old.climb("c float64"), old.climb("js float64"))
let (loose, looser) = cloud.wholeSpread

let gpuShort = if hasMac: "- **A GPU pays for large work only**, and costs dearly for small. On the Mac's, one long formula takes " & ms(mac, "bell", gpu) & " ms and " & ms(mac, "bell", half) & " on the processor, five planets " & ms(mac, "planets", gpu) & " and " & ms(mac, "planets", half) & ". The typical program takes " & typical(mac, gpu) & " times NumPy's time.\n" else: ""
nbNote &"""
We wrote fourteen small programs that do what people do with arrays: a formula, a k-means step, a sort, a game of life, a spectrogram, a model that learns. We ran each on every way to run narry, beside NumPy on one thread.

- **Compiled with Nim, narry is close to NumPy.** The typical program takes {typical(cloud, nim)} times NumPy's time in the cloud{(if hasMac: " and " & typical(mac, nim) & " times on Pietro's Mac" else: "")}.
- **The other ways cost more, for a reason each.** In the cloud Nimony takes {typical(cloud, nimony)} times NumPy's time, narry in Python {typical(cloud, python)}, a browser {typical(cloud, page)}.
- **Small arrays are where narry wins**, large sorts are where it loses most{(if hasMac: ", and on the Mac products of tables" else: "")}.
- **It was not born fast.** The same programs, on the library as it was on its second day, take {short(cSpeed[^1])} times as long as now on C, and {short(jsSpeed[^1])} times in a browser.
{gpuShort}""", nkDone, "In short"

nbText: """
## The whole picture

Read a row to see one program on every way to run it, and a column to see what one way is good at. Each cell compares with NumPy on the same machine: **↑3** is three times faster than NumPy, **↓3** three times slower, **=** within a quarter of it.

First Claude's machine in the cloud, with an Intel processor:
"""

nbSvg(board(cloud, [nim, nimony, page, python, tensors, cores]), "**In the cloud.** *Tensors* is narry with [Arraymancer's tensors](../arraymancer-as-a-backend/) inside, on one core and on all four. The last row is the typical program, a geometric mean. Rest the pointer on a cell for its milliseconds.")

if hasMac: nbText: "Then Pietro's Mac, with a processor of Apple's. NumPy there multiplies tables with Apple's own library. The last two columns are in `float32`, numbers of half the size, the only ones a GPU takes, and NumPy too is timed in `float32` for them. A GPU has no complex numbers, so the spectrogram has a dash there:"

if hasMac: nbSvg(board(mac, [nim, nimony, page, python, half, gpu]), "**On a Mac.** The same fourteen programs, from the same commit.")

nbHowMade &"""
`tools/bench/whole.py` builds `programs.nim` once for each way to run, and runs one program at a time, each in a process of its own. The ways take turns, and everything is repeated {cloud.data["passes"].getInt} times. A cell is the fastest run of a way over the fastest run of NumPy. All ways must give the same answer, or the script stops.

This is the k-means step in Nim, and what draws a picture from the times:

{codeOf("tools/bench/programs.nim", "clusters")}
{codeOf("docs/benchmarks.nim", "board")}
"""

type Program = object
  name, what, nim, numpy: string
var rows: seq[Program]
for (p, title) in programs:
  let what = case p
    of "planets": "ten numbers at a time, many small steps"
    of "bell": "`exp` and arithmetic on a million numbers"
    of "standardise": "means and spreads of 20 columns, 100,000 rows"
    of "chances": "a softmax of 100,000 rows of ten"
    of "clusters": "the nearest of 16 centres for 100,000 points"
    of "over": "the mean of the numbers above a limit, of a million"
    of "orders": "a median, and how often each value comes, of a million"
    of "life": "ten generations on a board of 512 by 512"
    of "learn": "ten steps of a logistic regression, 100,000 × 20"
    of "product": "two tables of side 500"
    of "solve": "500 equations with 500 unknowns"
    of "spectrogram": "1,024 Fourier transforms of 1,024 samples"
    of "fit": "scikit-learn's logistic regression, 10,000 × 64"
    of "pca": "five components of 100,000 × 50"
    else: ""
  rows.add Program(name: title, what: what, nim: ms(cloud, p, nim), numpy: short(cloud.ms("numpy", "float64", p)))
nbFold "What the fourteen programs do, in milliseconds":
  let t = tabella(rows):
    tabHeader "Milliseconds in the cloud", "narry compiled with Nim, and NumPy on one thread"
    colsLabel {"name": "", "what": "", "nim": "narry", "numpy": "NumPy"}
    fmtMarkdown "what"
    optCssTheme()
  nbTable t

let gpuRow = if hasMac: "| Large tables and a graphics card | the GPU backend, `float32` | The matrix product takes " & ms(mac, "product", gpu) & " ms on the Mac, and " & ms(mac, "product", half) & " on its processor |\n" else: ""
nbText: &"""
## Which way to choose

| You want | Take | What to expect |
|---|---|---|
| A program in Nim | Nim 2, `-d:release` | About NumPy's time, and much less on small arrays |
| The same, on Nimony | nothing else to do | Often Nim 2's time, sometimes nearly twice: *One long formula* takes {ms(cloud, "bell", nimony)} ms, and {ms(cloud, "bell", nim)} on Nim 2. We have not looked into why |
| Something in a web page | `nim js` | {typical(cloud, page)} times NumPy's time. A few milliseconds for a hundred thousand numbers, so a page can move |
| scikit-learn or NumPy code in Python | `pip install narry` | Large arrays cost what they cost in Nim. Each call costs a few microseconds more, so many small calls are slow |
| Large products, many cores | the Arraymancer backend | On four cores a product takes {ms(cloud, "product", cores)} ms, in place of {ms(cloud, "product", nim)}, and *One long formula* {ms(cloud, "bell", cores)}, in place of {ms(cloud, "bell", nim)}. Small arrays lose |
{gpuRow}| The fastest sort, or Apple's matrix product | NumPy | See the next section |

Narry computes on one core, on purpose: [our own backends stay small](../../decisions/#0088-our-own-backends-need-nothing-and-stay-small), and reach for others when a program needs more.

## What is still slow

Four things, and the first picture shows three of them.

**Sorting.** *Sort and count* is {said(cloud, "orders", nim)} than NumPy in the cloud. NumPy has a sort [written for the wide registers](https://github.com/numpy/x86-simd-sort) of Intel's and AMD's processors, which moves eight numbers at a time. Ours moves one.{(if hasMac: " On the Mac it is " & said(mac, "orders", nim) & "." else: "")}

**Mathematical functions.** In the cloud, `exp` of a million numbers takes {short(cloudOps.ratio("elementwise", "exp(s)", million))} times NumPy's time, `sinh` {short(cloudOps.ratio("elementwise", "sinh(s)", million))}, `tanh` {short(cloudOps.ratio("elementwise", "tanh(s)", million))} and `atan` {short(cloudOps.ratio("elementwise", "atan(s)", million))}. NumPy has them [written for registers of eight numbers](https://github.com/numpy/SVML). With those turned off, NumPy takes {short(cloudOps.ns("numpy sse", "elementwise", "sinh(s)", million))} nanoseconds for a `sinh`, and narry {short(cloudOps.ns("nim", "elementwise", "sinh(s)", million))}.{sinhMac} The programs above need only `exp`, so the picture shows little of this.

**Fourier transforms.** The *Spectrogram* is {said(cloud, "spectrogram", nim)}. NumPy's transforms are C++ that works on several signals at once in wide registers. Ours are plain Nim, [the same on every backend](../fourier-transforms/).

**Small arrays from Python.** The planets take {ms(cloud, "planets", python)} ms in Python, and {ms(cloud, "planets", nim)} in Nim. The 200 steps are about two thousand calls on ten numbers, and each call crosses from Python to Nim. The numbers themselves take almost none of that time.
{(if hasMac: "\nAnd one on a Mac only: the **matrix product**, " & said(mac, "product", nim) & " than NumPy, which hands it to a part of Apple's processors that only Apple's library can reach. What stands on that product feels it: *" & titleOf("solve") & "* is " & said(mac, "solve", nim) & ", *" & titleOf("pca") & "* " & said(mac, "pca", nim) & ".\n" else: "")}
## Kind by kind

The programs mix operations. The page [Benchmark](../../benchmark/) times {cloudOps.ratios(1000).len} operations alone, at three sizes, and ran again for this post. Here they are by kind:
"""

nbSvg(kinds(if hasMac: @[cloudOps, macOps] else: @[cloudOps]), "Kinds of operations on arrays of 10, 1,000 and a million numbers, narry compiled with Nim beside NumPy. Each cell is the typical operation of its kind.")

nbText: &"""
The columns say more than the rows. At **ten** numbers what counts is the price of a call, and a call in compiled Nim is cheaper than one from Python. At **a thousand** the loops count, and ours are close. At **a million**, in the cloud, NumPy's wide registers and years of care show: the typical operation of ours takes {short(cloudOps.typical(million))} times as long, and only {short(cloudOps.typical(million, beside = "numpy sse"))} times when NumPy may not use them.{millionMac}

## How it became fast

Every version of narry can still be built, so we ran today's programs on the library as it was, from the end of its second day: at each release, and after each step that changed its speed.
"""

nbSvg(ladder(old), "How many times faster the typical program is than at the start, version by version. The programs that the first version could not run yet are not counted.")

type Step = object
  name, idea, gain: string
func link(title, slug: string): string = &"[{title}](../{slug}/)"
let steps = @[
  Step(name: link("No temporaries", "an-array-nobody-can-name"), idea: "In `a + b * c` nobody can name the product, so the sum is written over it. No new memory, and nothing to clean.",
       gain: &"""*One long formula*: {gain("No temporaries", "c float64", "bell")} times on C, {gain("No temporaries", "js float64", "bell")} in a browser"""),
  Step(name: link("Every loop over plain rows", "every-loop-over-plain-rows"), idea: "Check the whole walk once, before it starts, and then let the loop run over plain numbers with no question inside.",
       gain: &"""*Pick with a mask*: {gain("Every loop over plain rows", "c float64", "over")} times; *Game of life*: {gain("Every loop over plain rows", "c float64", "life")}"""),
  Step(name: link("Where a fit spends its time", "where-a-fit-spends-its-time"), idea: "In a browser, a small procedure called in a loop stays a call. Write it into the loop.",
       gain: &"""In a browser, *Matrix product*: {gain("Where a fit spends its time", "js float64", "product")} times; *Fit ten classes*: {gain("Where a fit spends its time", "js float64", "fit")}"""),
  Step(name: link("The slow loops, one reason each", "the-slow-loops"), idea: "One missing word, `inline`, kept C from doing several `float32` at a time.",
       gain: &"""In `float32`, *Matrix product*: {gain("0.1.2", "c float32", "product")} times; *Regression by hand*: {gain("0.1.2", "c float32", "learn")}"""),
  Step(name: link("A table times a vector", "a-table-times-a-vector"), idea: "A sum waits for itself. Take several rows together, each with its own sum.",
       gain: &"""*Regression by hand*: {gain("A table times a vector", "c float64", "learn")} times on C, {gain("A table times a vector", "js float64", "learn")} in a browser"""),
  Step(name: link("A product as wide as the processor", "a-product-as-wide-as-the-processor"), idea: "Cut the tables in blocks that fit in the near memory, and use registers of four or eight numbers.",
       gain: &"""*Matrix product*: {gain("The wide matrix product", "c float64", "product")} times""")]
nbText: "Six steps did most of it. After each, how many times faster it made the programs that gained most."
block:
  var told = ""
  for s in steps: told.add &"- **{s.name}.** {s.idea} {s.gain}.\n"
  nbText told

nbText: """
The four ideas under all of them:

1. **Do not make what nobody will keep.** Memory that is new costs more than the arithmetic done in it.
2. **Ask before the loop, not in it.** A check, a guess or a call for every number keeps the processor from taking several at once.
3. **Do not wait.** A sum that needs the sum before it leaves most of the processor idle.
4. **Use what is near.** Numbers in the first cache come many times sooner than numbers in memory.

None of them changed an answer: every step passed the comparison with NumPy's values, and the programs here give the same answers on all twelve versions.

Program by program, the same history looks like this. The line at 1 is NumPy today:
"""

nbSvg(paths(old, cloud), "Each program on every version, from left to right, beside NumPy's time. Lower is faster, and each line of the grid is ten times the one below. A line that starts late is a program the library could not run before.")

nbHowMade &"""
`history.py` takes each version of the library out of git, puts today's fourteen programs beside it, builds both, and lets the versions take turns.

{codeOf("docs/benchmarks.nim", "climb", "paths")}
"""

nbText: &"""
Most of the gain came in little more than a day, from the night of 24 December to the small hours of the 26th. Since then the releases added functions, and the speed of these programs has moved little: the lines are flat on the right. The two steps of today show in single operations. [The largest number](../the-largest-number/) is found faster, and [the wide product](../the-wide-product-elsewhere/) reached Nimony and the Mac.

"""

if hasMac: nbText: &"""
## On a GPU

The last column of the Mac's picture has all there is to know. A GPU likes one large piece of work, and dislikes being asked often:

- *Matrix product*: {ms(mac, "product", gpu)} ms, and {ms(mac, "product", half)} on the processor.
- *One long formula* over a million numbers: {ms(mac, "bell", gpu)} ms, and {ms(mac, "bell", half)}. The formula becomes [one program for the GPU](../one-kernel-for-a-whole-formula/).
- *Five planets*: {ms(mac, "planets", gpu)} ms, and {ms(mac, "planets", half)}. Ten numbers are not worth the trip.

What it lacks a program for, such as a sort, goes back to the processor and pays the trip twice.

"""

nbText: &"""
## In a web page

The column *Browser* was timed in Node, whose engine is Chrome's. Two things cost most there: whole numbers of 64 bits, which JavaScript keeps in a slow form, and loops that a C compiler would do several numbers at a time.

Python runs in a page too, and narry [runs in it](../narry-in-pyscript/), compiled to WebAssembly. Its speed there is in that post. We did not time these programs in it.

## How sure these numbers are

Benchmarks easily lie, so here is what we did about it, and what is left.

- **One commit.** Everything on this page except the history ran on commit `{cloud.data["commit"].getStr}`, with nothing else running.
- **Turns.** The ways take turns, {cloud.data["passes"].getInt} times over, so a slow minute hits all of them.
- **The passes differ.** For the typical program the slowest pass took {wholeNumber((loose - 1) * 100)}% longer than the fastest, and for one in ten more than {wholeNumber((looser - 1) * 100)}%. That is why a cell takes the fastest run of each side, and why a difference under a quarter is written **=**.
- **Two machines are not all machines.** The cloud's machine is shared with strangers, and another day gives another processor.
- **One thread for NumPy**, as narry has one. With all its threads the *Matrix product* takes {short(cloud.ms("numpy threads", "float64", "product"))} ms, in place of {short(cloud.ms("numpy", "float64", "product"))}, and the fit takes {short(cloud.ms("numpy threads", "float64", "fit"))}, in place of {short(cloud.ms("numpy", "float64", "fit"))}: for small products the threads cost more than they give. The other programs hardly change.
- **The programs are ours.** We chose them to be things people do. Other programs give other averages.

## What this changes for narry

- The fourteen programs are now part of the [Benchmark](../../benchmark/) page, and will run again with it. A change to one loop can be judged by what it does to a whole program.
- The list of what is worth doing next is short: a sort that uses wide registers, a few functions such as `tanh` that do too, a Fourier transform that takes several signals at once, and a cheaper call from Python.
- Nothing here has to be mended before release 0.3.0.

## Sources

- The posts linked in the table above, each with its measurements.
- NumPy's sort, [x86-simd-sort](https://github.com/numpy/x86-simd-sort), and its transforms, [PocketFFT](https://github.com/mreineck/pocketfft).
- [NEP 38](https://numpy.org/neps/nep-0038-SIMD-optimizations.html), on how NumPy uses the wide registers of each processor.
"""
nbSave
