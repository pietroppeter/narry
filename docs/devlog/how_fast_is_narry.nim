## devlog: 27 Dec 2026 15:00 perf.19 | How fast is narry? | We timed fourteen small programs on every way to run narry, on two machines, beside NumPy. Which way to choose, what is still slow, and the changes that made narry five times as fast, most of them in little more than a day.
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
let sinhMac = if hasMac: " On the Mac " & (let x = macOps.ratio("elementwise", "sinh(s)", million); if verdict(x) == vEven: "narry and NumPy take about the same time for `sinh`" else: "narry's `sinh` is " & words(x).replace(" ", " times ") & " than NumPy's") & "." else: ""
let millionMac = if hasMac: "\n\nOn the Mac, the typical operation on 1,000,000 numbers takes narry " & short(macOps.typical(million)) & " times as long as NumPy, so narry is faster. The Mac's registers hold only two numbers, so NumPy probably gains less from them." else: ""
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
let ranAtFirst = (block:      # the programs the first version could run, which `climb` counts
  var n = 0
  for (p, _) in programs: (if old.then(versions[0].commit, "c float64", p) > 0: inc n)
  n)
# what headings and sentences say without a number computed in them: the build fails if a run says otherwise
doAssert programs.len == 14 and int(round(cSpeed[^1])) == 5 and int(round(jsSpeed[^1])) == 5
doAssert int(round(cloud.wholeTypical(page))) == 8
doAssert cloudOps.typical(10) < 1 and cloudOps.typical(million) > 1
if hasMac:
  doAssert int(round(mac.wholeTypical(page))) == 8 and macOps.typical(10) < 1 and macOps.typical(million) < 1
  doAssert mac.wholeRatio("planets", gpu) > mac.wholeRatio("planets", half)
  var (gains, all) = (0, 0)      # large arrays: all but the planets
  for (p, _) in programs:
    if p != "planets" and mac.hasWhole("gpu", "float32", p):
      inc all
      if mac.ms("gpu", "float32", p) < mac.ms("nim", "float32", p): inc gains
  doAssert 2 * gains > all and all == 12
  doAssert mac.ms("gpu", "float32", "over") > mac.ms("nim", "float32", "over") and mac.ms("gpu", "float32", "orders") > mac.ms("nim", "float32", "orders")

let gpuShort = if hasMac: "- **A GPU helps with most large arrays and is slow with small ones.** On the Mac's GPU, one long formula over a million numbers takes " & ms(mac, "bell", gpu) & " ms, where the Mac's processor takes " & ms(mac, "bell", half) & ". The typical one of the thirteen programs that it can run takes " & typical(mac, gpu) & " times NumPy's time, both in `float32`, numbers of half the usual size.\n" else: ""
nbNote &"""
narry is our array library for Nim. We wrote fourteen small programs that do what people do with arrays: a formula, a step of k-means, a sort, a game of life, a spectrogram, a model that learns. We ran each in every way narry can run, beside NumPy on one thread.

- **Compiled with Nim, narry is close to NumPy.** The typical program, a mean over the fourteen, takes {typical(cloud, nim)} times NumPy's time in the cloud{(if hasMac: " and " & typical(mac, nim) & " times on Pietro's Mac" else: "")}, a little slower.
- **Nimony, Python and a browser are slower.** In the cloud, the typical program takes {typical(cloud, nimony)} times NumPy's time with Nimony, the new Nim compiler. It takes {typical(cloud, python)} times with narry's Python package, and {typical(cloud, page)} times in a browser.
- **Compiled narry is faster than NumPy on small arrays.** It loses most when it sorts a large array{(if hasMac: ", and on the Mac when it multiplies two tables" else: "")}.
- **narry was slow at first.** Of the {ranAtFirst} programs that the library of its second day could run, the typical one took {short(cSpeed[^1])} times as long as now when compiled to C, and {short(jsSpeed[^1])} times as long in a browser.
{gpuShort}""", nkDone, "In short"

nbText: """
## The fourteen programs beside NumPy

Each row is a program, and each column a way to run narry. A cell compares narry with NumPy on the same machine. **↑3** means that narry is three times faster, **↓3** three times slower, and **=** that the two times are within a quarter of each other.

*One long formula*, for example, is one line, the mean of a bell curve over a million numbers. In Nim with narry, and in Python, where `xp` is NumPy, or narry for the column *Python*:

```nim
toFloat(mean(exp(-0.5 * square((x - 0.1) / 0.7)) / 1.7546))
```

```python
xp.mean(xp.exp(-0.5 * xp.square((x - 0.1) / 0.7)) / 1.7546)
```

The clock starts when the arrays are already where they will be used, and stops when the program has its one number. So making the arrays, or moving them to a GPU, is not counted.

The first picture is from Claude's machine in the cloud, with an Intel Xeon processor at 2.1 GHz. We timed the column *Browser* in Node, which runs JavaScript with the same engine as Chrome, and not in a real browser:
"""

nbSvg(board(cloud, [nim, nimony, page, python]), "**In the cloud.** The last row is the typical program: the geometric mean, in which twice as fast and twice as slow cancel out. Rest the pointer on a cell for its milliseconds.")

if hasMac: nbText: "The second is from Pietro's Mac, with an Apple M3 Pro. There NumPy multiplies tables with Apple's own library. The last two columns are in `float32`, the only ones that a GPU takes. NumPy is timed in `float32` for them too. The GPU has no complex numbers, which the spectrogram needs, so that cell has a dash:"

if hasMac: nbSvg(board(mac, [nim, nimony, page, python, half, gpu]), "**On a Mac.** The same fourteen programs, from the same commit.")

nbHowMade &"""
`tools/bench/whole.py` builds `programs.nim` once for each way to run narry. Then it runs one program at a time, each in a process of its own. The ways take turns, and everything is repeated {cloud.data["passes"].getInt} times. A cell is the fastest run of that way divided by the fastest run of NumPy. The script stops if a way gives another answer than the rest. It allows a small difference for rounding, and a larger one for *Fit ten classes*, which stops near its best answer and not exactly at it.

The first piece of code is the step of k-means in Nim. The second draws a picture from the times:

{codeOf("tools/bench/programs.nim", "clusters")}
{codeOf("docs/benchmarks.nim", "board")}
"""

type Program = object
  name, what, nim, numpy: string
var rows: seq[Program]
for (p, title) in programs:
  let what = case p
    of "planets": "200 small steps of five planets around a sun, on arrays of ten numbers or fewer"
    of "bell": "`exp` and arithmetic on a million numbers"
    of "standardize": "each of 20 columns shifted to mean 0 and scaled to standard deviation 1, 100,000 rows"
    of "chances": "a softmax, which turns scores into probabilities, of 100,000 rows of ten"
    of "clusters": "the nearest of 16 centers for 100,000 points"
    of "over": "the mean of those of a million numbers that are above a limit"
    of "orders": "the median of a million numbers, and how often each value comes"
    of "life": "ten generations on a board of 512 by 512"
    of "learn": "ten steps of a logistic regression, 100,000 × 20"
    of "product": "two tables of side 500"
    of "solve": "500 equations with 500 unknowns"
    of "spectrogram": "how loud each pitch is in a sound: 1,024 Fourier transforms of 1,024 samples"
    of "fit": "scikit-learn's logistic regression, 10,000 × 64"
    of "pca": "the five main directions of a table of 100,000 × 50"
    else: ""
  rows.add Program(name: title, what: what, nim: ms(cloud, p, nim), numpy: short(cloud.ms("numpy", "float64", p)))
nbFold "What the fourteen programs do, in milliseconds":
  let t = tabella(rows):
    tabHeader "Milliseconds in the cloud", "narry compiled with Nim, and NumPy on one thread (with scikit-learn for the last two)"
    colsLabel {"name": "", "what": "", "nim": "narry", "numpy": "NumPy"}
    fmtMarkdown "what"
    optCssTheme()
  nbTable t

let gpuRow = if hasMac: "| Large tables, on a computer with a GPU | the GPU backend, in `float32` | On the Mac, the matrix product takes " & ms(mac, "product", gpu) & " ms on the GPU and " & ms(mac, "product", half) & " on the processor |\n" else: ""
nbText: &"""
## Which way of running narry to choose

A *backend* is the part of narry that holds the numbers and computes with them, and a program can choose it.

| You want | Take | What to expect |
|---|---|---|
| A program in Nim | Nim 2, with `-d:release` | {typical(cloud, nim)}{(if hasMac: " to " & typical(mac, nim) else: "")} times NumPy's time, and much less than it on small arrays |
| The same program on Nimony | the same code | Often the same time as Nim 2, sometimes about twice: *One long formula* takes {ms(cloud, "bell", nimony)} ms instead of {ms(cloud, "bell", nim)}, *Standardize a table* {ms(cloud, "standardize", nimony)} instead of {ms(cloud, "standardize", nim)}{(if hasMac: ". On the Mac *Game of life* takes " & short(mac.ms("nimony", "float64", "life") / mac.ms("nim", "float64", "life")) & " times as long" else: "")}. We have not looked into why |
| Something in a web page | `nim js`, which compiles Nim to JavaScript | {typical(cloud, page)} times NumPy's time. A hundred thousand numbers take a few milliseconds, so a page can show things that move |
| scikit-learn or NumPy code in Python | `pip install narry` | Each call costs a few microseconds more than in Nim, so many small calls are slow. On large arrays some programs take the same time as in Nim (*Matrix product*, {ms(cloud, "product", python)} ms and {ms(cloud, "product", nim)}), and others longer (*Standardize a table*, {ms(cloud, "standardize", python)} and {ms(cloud, "standardize", nim)}) |
| Large products, on many cores | the backend of Arraymancer, another array library for Nim | On four cores *Matrix product* takes {ms(cloud, "product", cores)} ms instead of {ms(cloud, "product", nim)}, and *One long formula* {ms(cloud, "bell", cores)} instead of {ms(cloud, "bell", nim)}. Small arrays are slower. In most programs this backend uses narry's own code, so a column for it would not show Arraymancer's speed ([why, and how fast Arraymancer is by itself](../is-arraymancer-slower-than-numpy/)) |
{gpuRow}| The fastest sort, or the fastest matrix product on a Mac | NumPy | The next section says why |

narry's own backend for the processor uses one core, on purpose: [our backends stay small](../../decisions/#0088-our-own-backends-need-nothing-and-stay-small), and a program that needs more can choose another.

## What is still slow

Four things are much slower than in NumPy, and the first picture shows all but the second.

**Sorting.** In the cloud, *Sort and count* is {said(cloud, "orders", nim)} than NumPy. NumPy's sort is [written for the wide registers](https://github.com/numpy/x86-simd-sort) of Intel's and AMD's processors. A wide register is a place inside the processor that holds several numbers, and one instruction works on all of them. So NumPy's sort moves eight numbers at a time. narry's sort moves one.{(if hasMac: " On the Mac narry is " & said(mac, "orders", nim) & "." else: "")}

**Mathematical functions.** In the cloud, on a million numbers, `exp` takes {short(cloudOps.ratio("elementwise", "exp(s)", million))} times NumPy's time, `sinh` {short(cloudOps.ratio("elementwise", "sinh(s)", million))} times, `tanh` {short(cloudOps.ratio("elementwise", "tanh(s)", million))} and `atan` {short(cloudOps.ratio("elementwise", "atan(s)", million))}. NumPy has them [written for registers of eight numbers](https://github.com/numpy/SVML). With those turned off, NumPy takes {short(cloudOps.ns("numpy sse", "elementwise", "sinh(s)", million))} nanoseconds for one `sinh`, and narry {short(cloudOps.ns("nim", "elementwise", "sinh(s)", million))}.{sinhMac} The fourteen programs use only `exp` of these, so the pictures show little of it.

**Fourier transforms.** In the cloud the *Spectrogram* is {said(cloud, "spectrogram", nim)} than NumPy. NumPy's C++ works on several signals at once in wide registers. narry's transforms are plain Nim, [the same on every backend](../fourier-transforms/).

**Small arrays from Python.** *Five planets* takes {ms(cloud, "planets", python)} ms in Python and {ms(cloud, "planets", nim)} in Nim. Its 200 steps make about two thousand calls, on arrays of ten numbers or fewer, and each call has to cross from Python to Nim. The computing itself takes almost no time.
{(if hasMac: "\nA fifth thing is slow only on the Mac: the **matrix product**, which is " & said(mac, "product", nim) & " than NumPy. NumPy hands the product to a part of Apple's processors that only Apple's library can reach. That slows the programs with matrix products: *" & titleOf("solve") & "* is " & said(mac, "solve", nim) & " than NumPy, and *" & titleOf("pca") & "* " & said(mac, "pca", nim) & ".\n" else: "")}
## narry is faster on small arrays, and on large ones it depends on the machine

The page [Benchmark](../../benchmark/) times {cloudOps.ratios(1000).len} operations one by one, at three sizes, and we ran it again for this post. The picture groups them by kind:
"""

nbSvg(kinds(if hasMac: @[cloudOps, macOps] else: @[cloudOps]), "Kinds of operations on arrays of 10, 1,000 and a million numbers, narry compiled with Nim beside NumPy. Each cell is the typical operation of its kind.")

nbText: &"""
How narry compares with NumPy depends on the size of the array and on the kind of operation. On arrays of 10 numbers, the typical operation is faster in narry. Almost all the time is then the cost of calling the function, and a call in compiled Nim costs less than one from Python. On arrays of 1,000 numbers, most of the time is spent in the loops that do the arithmetic. There the typical operation takes narry {short(cloudOps.typical(1000))} times as long as NumPy in the cloud{(if hasMac: ", and " & short(macOps.typical(1000)) & " times on the Mac" else: "")}.

On arrays of 1,000,000 numbers, the result depends on the machine. In the cloud, the typical operation takes narry {short(cloudOps.typical(million))} times as long as NumPy. The difference comes mostly from the processor's wide registers, which hold eight numbers there, and NumPy has loops made for them. With those turned off, narry took {short(cloudOps.typical(million, beside = "numpy sse"))} times as long as NumPy.{millionMac}

## How narry became about five times as fast

We ran today's programs on {versions.len} versions of narry, in the cloud: from the end of its second day to today, with four releases and each step that changed the speed.
"""

nbSvg(ladder(old), "How many times faster the typical program is than at the start, version by version. Programs that the first version could not run are not counted.")

type Step = object
  name, idea, gain: string
func link(title, slug: string): string = &"[{title}](../{slug}/)"
let steps = @[
  Step(name: link("No temporaries", "an-array-nobody-can-name"), idea: "In `a + b * c` the product is an array without a name, so nothing can read it after the sum. narry now writes the sum into the memory of the product, not into new memory.",
       gain: &"""*One long formula*: {gain("No temporaries", "c float64", "bell")} times on C, {gain("No temporaries", "js float64", "bell")} in a browser"""),
  Step(name: link("Every loop over plain rows", "every-loop-over-plain-rows"), idea: "This step rewrote the loops of the library. narry now checks once, before a loop starts, that every place it will visit is inside the array. Nothing is checked inside it.",
       gain: &"""*Pick with a mask*: {gain("Every loop over plain rows", "c float64", "over")} times; *Game of life*: {gain("Every loop over plain rows", "c float64", "life")}"""),
  Step(name: link("Where a fit spends its time", "where-a-fit-spends-its-time"), idea: "A fit is the training of a model, and we timed its parts. In a browser, the loop of the matrix product called a small procedure for each number. The operation is now written into the loop.",
       gain: &"""In a browser, *Matrix product*: {gain("Where a fit spends its time", "js float64", "product")} times; *Fit ten classes*: {gain("Where a fit spends its time", "js float64", "fit")}"""),
  Step(name: link("The slow loops, one reason each", "the-slow-loops"), idea: "We looked for the cause of each slow loop. Here a small procedure lacked the word `inline`, so the C compiler could not see inside it, and computed `float32` numbers one at a time.",
       gain: &"""In `float32`, *Matrix product*: {gain("0.1.2", "c float32", "product")} times; *Regression by hand*: {gain("0.1.2", "c float32", "learn")}"""),
  Step(name: link("A table times a vector", "a-table-times-a-vector"), idea: "This product makes one sum for each row of the table. In a sum, each addition needs the result of the one before, so the processor waits. narry now computes the sums of several rows together, and works on one while another waits.",
       gain: &"""*Regression by hand*: {gain("A table times a vector", "c float64", "learn")} times on C, {gain("A table times a vector", "js float64", "learn")} in a browser"""),
  Step(name: link("A product as wide as the processor", "a-product-as-wide-as-the-processor"), idea: "The product now works on blocks that fit in the cache, the small, fast memory near the processor, and uses registers of four or eight numbers.",
       gain: &"""*Matrix product*: {gain("The wide matrix product", "c float64", "product")} times""")]
nbText: "Six steps gave most of the gain. Beside each: how many times faster some programs became."
block:
  var told = ""
  for s in steps: told.add &"- **{s.name}.** {s.idea} {s.gain}.\n"
  nbText told

nbText: """
Four ideas are behind these steps:

1. **Make no array that will not be kept.** New memory costs more than the arithmetic done in it.
2. **Check before the loop, not inside it.** A check, a choice or a call for every number keeps the processor from computing several numbers at once.
3. **Give the processor something to do while it waits.** One long sum leaves most of it idle.
4. **Work on numbers that are already in the cache.** Reading them from the main memory takes many times longer.

The steps did not change the answers. narry's tests compare its functions with values stored from NumPy, and every step passed them. The programs too gave the same answers, within rounding, on every version, but for *Fit ten classes*, whose answers we did not compare.

This is the same history for each program. The line at 1 is NumPy's time today:
"""

nbSvg(paths(old, cloud), "Each program on every version, from left to right, beside NumPy's time. Lower is faster, and each grid line is ten times the one below. A line starts late when earlier versions could not run the program.")

nbHowMade &"""
`history.py` takes each version of the library out of git, puts today's fourteen programs beside it, builds both, and lets the versions take turns.

{codeOf("docs/benchmarks.nim", "climb", "paths")}
"""

nbText: &"""
Most of the gain came in little more than a day, from the night of 24 December to the small hours of the 26th. Since then the releases added functions, and these programs hardly changed in speed. Two steps of today do not show here. narry finds [the largest number](../the-largest-number/) of an array faster, which shows in single operations. And [the fast matrix product](../the-wide-product-elsewhere/) now works on Nimony and on the Mac, while this history was run only with Nim 2 in the cloud.

"""

if hasMac: nbText: &"""
## A GPU helps with most large arrays, and is slow with small ones

A GPU is fast with one large piece of work. On the Mac:

- *Matrix product*: {ms(mac, "product", gpu)} ms on the GPU, and {ms(mac, "product", half)} on the processor.
- *One long formula*, over a million numbers: {ms(mac, "bell", gpu)} ms on the GPU, and {ms(mac, "bell", half)} on the processor. narry turns the whole formula into [one program for the GPU](../one-kernel-for-a-whole-formula/).
- *Five planets*: {ms(mac, "planets", gpu)} ms on the GPU, and {ms(mac, "planets", half)} on the processor. Asking the GPU many times takes longer than computing ten numbers each time.

Not every large array gains. narry has no GPU program for some operations, such as a sort, so the numbers go to the processor and the answer comes back. *Pick with a mask* is slower on the GPU too: {ms(mac, "over", gpu)} ms, and {ms(mac, "over", half)} on the processor.

"""

nbText: &"""
## In a web page, narry takes about eight times NumPy's time

What costs most in the column *Browser* are whole numbers of 64 bits, which JavaScript keeps in a slow form, and loops that compute one number at a time where C would compute several.

Python runs in a web page too, and narry runs in it, compiled to WebAssembly, a kind of machine code for browsers. The post [narry in PyScript](../narry-in-pyscript/) has its speed. We did not time these programs there.

## How sure these numbers are

Benchmarks easily mislead. What we did about it:

- **One version of narry.** Everything on this page except the history ran on commit `{cloud.data["commit"].getStr}`, with nothing else running.
- **The ways took turns**, {cloud.data["passes"].getInt} times over, so a slow minute affects all of them.
- **Times vary.** In the cloud, over all the timings, the slowest of the {cloud.data["passes"].getInt} passes took {wholeNumber((loose - 1) * 100)}% longer than the fastest in the middle case, and over {wholeNumber((looser - 1) * 100)}% longer in one case of ten. A cell compares only the fastest runs, because the slower ones may have been held up by other people's work on the machine. Differences under a quarter may still be chance, so we write them **=**.
- **We tried only two machines.** The one in the cloud is shared with others, and another day gives another processor.
- **NumPy ran on one thread**, because narry's own backend uses one. In the cloud, with all its threads, NumPy takes {short(cloud.ms("numpy threads", "float64", "product"))} ms instead of {short(cloud.ms("numpy", "float64", "product"))} for *Matrix product*, {short(cloud.ms("numpy threads", "float64", "solve"))} instead of {short(cloud.ms("numpy", "float64", "solve"))} for *500 equations*, and {short(cloud.ms("numpy threads", "float64", "chances"))} instead of {short(cloud.ms("numpy", "float64", "chances"))} for *Scores to chances*. Others became slower: *Fit ten classes* takes {short(cloud.ms("numpy threads", "float64", "fit"))} ms instead of {short(cloud.ms("numpy", "float64", "fit"))}, because for small products the threads cost more than they give, and *Regression by hand* {short(cloud.ms("numpy threads", "float64", "learn"))} instead of {short(cloud.ms("numpy", "float64", "learn"))}. The typical program takes the same time.
- **We chose the programs ourselves.** Other programs would give other averages.

## What this changes for narry

- The fourteen programs are now part of the [Benchmark](../../benchmark/) page, and will run again with it. So we can see what one changed loop does to whole programs.
- Four things are worth doing next: a sort and a few functions, such as `tanh`, that use wide registers, a Fourier transform that takes several signals at once, and a cheaper call from Python.
- None of this has to come before release 0.3.0: the slow programs give right answers, only later.

## Sources

- The posts linked in the list of the six steps, each with its measurements.
- NumPy's sort, [x86-simd-sort](https://github.com/numpy/x86-simd-sort), and its transforms, [PocketFFT](https://github.com/mreineck/pocketfft).
- [NEP 38](https://numpy.org/neps/nep-0038-SIMD-optimizations.html), the NumPy document on how it uses the wide registers of each processor.
"""
nbSave
