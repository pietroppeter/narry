## devlog: 26 Dec 2026 18:30 build.30 | An array in a GPU's memory | narry's first backend that computes on a graphics card, on a Mac and on Linux from one source. When it computes, what it gives back to the processor, and how large an array must be before it wins.
## kind: build
import std/[os, strformat, strutils, tables, math]
import nimib
import tabelline, tabelline/nimib
import ../blocks

nbInit
nb.usePost()

let here = docsDir / "devlog" / "data" / "an_array_in_a_gpu"

proc part(file, first, last: string): string =
  ## The lines of a file of the data folder from the one that starts with `first` to the next one that starts with `last`.
  var inside = false
  for line in readFile(here / file).splitLines:
    if line.startsWith(first): inside = true
    if inside: result.add line & "\n"
    if inside and line.startsWith(last): return result.strip
  doAssert false, file & " has no " & first

# ---- the times: the better of two runs for each number, in microseconds
type Way = enum cpu, there, copied, many
var times: Table[string, array[Way, float]]
var waits: Table[string, float]
for machine in ["mac", "linux"]:
  for line in readFile(here / machine & ".txt").splitLines:
    let p = line.split(" | ")
    if p[0] == "wait":
      let key = machine & "|" & p[1]
      waits[key] = min(waits.getOrDefault(key, 1e9), parseFloat(p[3]))
    if p[0] != "size": continue
    let key = [machine, p[1], p[2]].join("|")
    var best = times.getOrDefault(key)
    for way in Way:
      let us = parseFloat(p[3 + ord(way)])
      if best[way] == 0 or us < best[way]: best[way] = us
    times[key] = best

const lengths = [100, 1000, 10_000, 100_000, 1_000_000, 10_000_000]
const sides = [10, 32, 100, 320, 1000]
proc time(machine, what: string; n: int; way: Way): float = times[[machine, what, $n].join("|")][way]
proc ms(x: float): string = formatFloat(x / 1000, ffDecimal, if x < 9500: 1 else: 0).strip(chars = {'.'}, leading = false)

proc wins(machine, what: string; way: Way): float =
  ## The size from which the GPU is faster and stays so, between the sizes that were measured, on a line drawn through logarithms. 0: never.
  let sizes = (if what == "x ∙ y": @sides else: @lengths)
  proc behind(n: int): float = ln(time(machine, what, n, way) / time(machine, what, n, cpu))
  result = 0.0
  if behind(sizes[^1]) >= 0: return
  for k in countdown(sizes.len - 2, 0):
    if behind(sizes[k]) >= 0:
      let (a, b) = (behind(sizes[k]), behind(sizes[k + 1]))
      return exp(ln(float(sizes[k])) + a / (a - b) * ln(sizes[k + 1] / sizes[k]))
  result = float(sizes[0])

proc about(x: float; square: bool): string =
  if x == 0: return "never"
  let unit = pow(10.0, floor(log10(x)))
  let n = int(round(x / unit) * unit)
  let text = (if n >= 1_000_000: $(n div 1_000_000) & " million" else: insertSep($n, ','))
  if square: text & " by " & text else: text

# ---- the trip
var trip: Table[string, float]
for line in readFile(here / "copies.txt").splitLines:
  if " | " in line: trip[line.split(" | ")[0]] = parseFloat(line.split(" | ")[1])
let whole = trip["to gpu"] + trip["to cpu"]
let itself = (trip["asarray gpu"] - trip["asarray cpu"]) + (trip["values of gpu"] - trip["values of cpu"])

let table = readFile(here / "first.txt").splitLines
let faster = time("mac", "exp(x)", 10_000_000, cpu) / time("mac", "exp(x)", 10_000_000, there)

nbText: &"""
A graphics card, a GPU, was made to compute the colour of millions of points on a screen at once. It does so with thousands of small workers, and what they compute need not be a colour. Since today narry can hand them its arrays:
a *backend* is the part of narry that holds an array's numbers and computes with them, and with `backend = bkGpu` the numbers live in the GPU's memory and are computed there. One source works on a Mac and on Linux, on Nim 2 and on Nimony, the new Nim compiler.

What came out:

- **The whole test suite passes on it**, on GitHub's Mac, which has Apple's GPU, and on a Linux machine that has no GPU, where a program imitates one with the processor.
- **It pays on large arrays that stay there.** On that Mac, `exp` of ten million numbers takes {ms(time("mac", "exp(x)", 10_000_000, there))} ms instead of {ms(time("mac", "exp(x)", 10_000_000, cpu))}, {int(round(faster))} times less. An addition of two arrays never wins.
- **Waiting is the expensive part.** Asking the GPU for one number takes about a millisecond, whatever the number. The backend therefore waits only when the program reads a number.
- **Bringing the numbers along for a single operation is a loss** at every size we tried, except for the product of two large tables.
"""

nbText: """
## A program that uses it

Only the first array says where it lives. What is computed from it stays there:
"""
nbText: "```nim\n" & part("first.nim", "import narry", "echo sqrt") & "\n```"
nbText: "It printed, on a Linux machine whose GPU is imitated by the processor (`llvmpipe` is the name of the program that does it):"
nbText: "```text\n" & table[1 .. 5].join("\n") & "\n```"
nbText: """
Look at the two lines of counts. A *kernel* is a small program for the GPU, a *list* is a row of kernels handed to it together, a *room* is a piece of its memory, and `byProcessor` counts what the processor had to answer. After the line that computes `y`, or seems to, there are nine kernels and **no waits**: the program had only written down what it wanted. `echo y` had to show a number, so the list was handed to the GPU, and the program waited
once. The last line is the same formula on the processor, and here the two agree to the last digit.

## What a GPU wants to be told

A **kernel** is run by a crowd of workers at the same time. Each worker knows one thing, its number, and does the work of one item. This is the kernel of `x + y`, in WGSL, the language of WebGPU:
"""
nbText: "```c\n" & part("texts.txt", "@compute", "}") & "\n```"
nbText: """
`id` is the worker's number, `all_a` and `all_b` are the numbers of `x` and `y`, `zs` is the answer, and `told` is a row of 48 whole numbers that narry fills for each run: how many items there are, where each array starts and how far it steps. The number of items is `told[0]`. The arrays `x` and `y` and the answer start at `told[4]`, `told[5]` and `told[7]`, and step by `told[8]`, `told[9]` and `told[11]`. The workers come in groups of 64, and when they stand in several rows, `told[1]` is how many are in a row. The kernel itself knows no size, so it is
compiled once and serves every array. That matters, because compiling one takes longer than running it.

[WebGPU](https://www.w3.org/TR/webgpu/) is a standard made for browsers, and [wgpu-native](https://github.com/gfx-rs/wgpu-native) is a library that offers it to ordinary programs. It speaks to a Mac through Metal and to
Linux through Vulkan, so narry needs no code of its own for either. Nearly everything the backend does is one of four kernels with a formula put in: one that goes item by item, one that folds many numbers into one, such as a sum, one for the matrix product, and one that fills an array with a single number. The formula is a piece of text that narry writes into the kernel before the GPU compiles it. Here it is `a + b`, in the last line. For `tanh(x)` the last line is `zs[iz] = c_tanh(a);`, and our function `c_tanh` is written above the kernel.

## When does it compute?
"""
nbMermaid("""sequenceDiagram
  participant P as Your program
  participant L as The list
  participant G as The GPU
  P->>L: sin(x)
  P->>L: its square
  P->>L: the mean
  Note over P: goes on at once
  P->>G: echo y: hand over the list
  G-->>P: one number, after about 1 ms""", "Operations are written on a list. Only reading a number waits. The list is handed over then, or when it holds 256 kernels.")
nbText: """
narry already has a backend that writes operations down and computes them later, `bkTape` ([A recording that remembers](../a-recording-that-remembers/)). The plan was to let the GPU run what `bkTape` had written down. While building it we saw that WebGPU keeps such a list by itself:
kernels are written on it, in order, and handed over together. A second list, narry's own, would have done nothing more for now, so there is none.

What this gives, compared with the tape, is simplicity. A step of the tape never changes, so a write there makes a new step for the whole array, and each part of an array has to remember how it is read from the whole. An array on the GPU is a place in its memory, and a kernel that writes there is on the list. If you write into the array, that is one more kernel on the list, after the ones that read the old numbers. The GPU goes through
the list in order, so everybody sees what they should.

A list of our own will be needed to join several operations into a single kernel. That is the [next step](../../roadmap/).

## An array is a way to read a room

On the processor a narry array has always been two things: a row of numbers, and a way to read them (a shape, how far each axis steps, where it starts). `x.T` is the same row read another way. The GPU's array is made in the same way, and its row of numbers is in a room of the GPU's memory. For an array of up to 65,536 items `here` also keeps the numbers that were read, so that reading them again does not wait:
"""
nbText: "```nim\n" & part("gpu_that_day.nim", "type", "    way: CpuArray") & "\n```"
nbText: """
`way` is an array of the CPU backend *with no numbers in it*. All the rules of slices, transposes and broadcasting are in the CPU backend, tested with thousands of NumPy's answers, and the GPU backend calls them as they are. `withWay(a, way)` is an array on the same room as `a`, with another way to read it, and `canFail` marks a procedure that may raise an error:
"""
nbText: "```nim\n" & part("gpu_that_day.nim", "proc permute*", "proc permute*") & "\n" & part("gpu_that_day.nim", "proc slice*", "proc slice*") & "\n```"
nbText: """
So a view, which is the same numbers read another way, costs the GPU nothing, not even a line on the list.

A `Room` is a piece of the GPU's memory with one owner. When the last array that reads it is gone, Nim destroys the `Room`, and the piece of memory is kept for the next array of about that size. A test does `x = x + 1.0` a thousand
times and checks that not one new piece was asked for. In JavaScript, where many programs for WebGPU are written, a garbage collector decides when an array is given back, and it does not know how much of the GPU's memory the array holds. So a GPU library there has to work around it: TensorFlow.js asks the program to call `dispose` or `tidy`. In Nim the language gives the memory back by itself.

## A sum, by a crowd

Item by item is easy for a crowd. A sum is not, because every number has to meet every other. The backend plays a tournament: each worker adds up to 128 numbers, then the answers are added in the same way, until one is left.
"""
nbMermaid("""flowchart TD
  A[numbers 1 to 128] --> W1((worker 1))
  B[129 to 256] --> W2((worker 2))
  C[257 to 300] --> W3((worker 3))
  W1 --> S((worker 1))
  W2 --> S
  W3 --> S
  S --> Z[the sum]""", "Three hundred numbers take two rounds. Ten million take four.")
nbText: """
128 is not a random choice. NumPy adds in blocks of up to 128, and a worker adds its block in NumPy's own order. The order counts: a `float32` has seven digits, each addition rounds, and another order rounds in other places. So
short sums usually have NumPy's digits, and long ones can differ in the last.

## What goes back to the processor

A backend must answer every request, or half of narry does not work on it. What has no kernel yet takes a detour: the numbers come back, the CPU backend answers, the answer goes to the GPU. The whole of `sort` is this line, where `byProcessor` brings the numbers back and `sent` sends the answer:
"""
nbText: "```nim\n" & part("gpu_that_day.nim", "proc sort*", "proc sort*") & "\n```"
nbText: """
| On the GPU | By the processor, for now |
| --- | --- |
| arithmetic, comparisons, all the functions of one or two numbers | `sort`, `argsort`, `searchsorted` |
| `sum`, `prod`, `max`, `min`, `any`, `all`, and `mean`, `std` made of them | `argmax`, `argmin`, `cumulativeSum` |
| the matrix product, `concat`, `stack`, `where` | picking and writing at a list of positions |
| every view, every write through brackets, a mask on the left | powers of whole numbers, products of tables of bools |

The answer is right either way, and slow in the second column, because each of these is a wait and two trips. `gpuCounts().byProcessor` says how often it happened, so a slow program can be asked why.

## Are the answers right?

We test them with the 6,494 of our stored cases from NumPy that fit in 32 bits, and with narry's 43 test files. Functions such as `exp` and `sin` are the ones we wrote ourselves in [A right answer in float32](../a-right-answer-in-float32/), because the GPU's own do not know what
a NaN is and lose digits in places where NumPy does not. There are three differences from NumPy, and the tests allow these and no more:

- A **function** such as `sin` may be 4 units in the last place away from the exact answer, as decided in that post. (One unit in the last place is the distance from a `float32` to the next one.)
- A **sum** of many numbers may differ in the last place, because of the order. How far it may be depends on the numbers added, without their signs, and not on the sum: the test allows one part in 2^23 of the sum of the sizes, however many numbers there are. For 1,000,000 - 999,999 that is an error of about 0.24, a rounding of 1,999,999, and not a rounding of 1.
- **Below 1.2e-38** an answer may be 0 where NumPy has a tiny number, because Apple's GPU has nothing smaller than that but 0. We knew it from the research, and still the first run on GitHub's Mac failed there: the imitation on Linux keeps those tiny numbers, so nothing had warned us. This is why both machines are in the tests.

The Mac had one more surprise, and it was not about the GPU. narry's own CPU tests were not run on a Mac at each change until now, and four of their 19,356 cases failed there: Apple's C library gives `exp` and `log1p` another last digit than Linux's. `logaddexp(a, b)` is log(exp(a) + exp(b)), computed as the larger of the two numbers plus a `log1p`. When the larger one is negative the two parts can
nearly cancel, so what is left is small and an error in that digit is large beside it. NumPy on a Mac has the same difference. The tests now compare the error of that function with the size of its largest argument, on a Mac only.

The rule for sums is a choice that a later step could make differently, so it is in [decision 0121](../../decisions/#0121-a-gpu-is-a-backend-that-a-program-asks-for-and-only-reading-waits).

## From which size does it win?

We timed the same line of narry on the CPU backend, which uses one core, and on the GPU, in `float32`. The program is `sizes.nim`, in the fold at the end; it ran twice on GitHub's Mac, an Apple M1, before this page was built. There are three ways to count, and they tell different stories:

- **there**: the numbers are in the GPU's memory already, and the program waits for the answer;
- **copied**: they come from the processor and the answer goes back;
- **many**: a row of 64 operations (16 on the largest arrays) with a single wait at the end, and the time of one of them.
"""

block:
  type Row = object
    what, there, many, copied: string
  proc rows(machine: string): seq[Row] =
    for what in ["x + y", "exp(x)", "sin(x)", "sum(x)", "sqrt(mean((x - y) ^ 2))", "x ∙ y"]:
      let square = what == "x ∙ y"
      result.add Row(what: "`" & what & "`", there: about(wins(machine, what, there), square), many: about(wins(machine, what, many), square),
                     copied: about(wins(machine, what, copied), square))
  let t = tabella(rows("mac")):
    tabHeader "On GitHub's Mac, the GPU wins from", "how many items an array must have; never: not at 10 million either, the largest we tried"
    colsLabel {"what": "", "there": "there, one wait", "many": "many, one wait", "copied": "copied"}
    fmtMarkdown "what"
    colsAlign(alRight, ["there", "many", "copied"])
    colsWidth {"what": "34%", "there": "22%", "many": "22%", "copied": "22%"}
    optCssTheme()
  nbTable t

proc chart(): string =
  ## Time against size for exp(x) on the Mac, both in powers of ten.
  const (left, right, top, bottom) = (46.0, 330.0, 14.0, 236.0)
  proc px(n: float): float = left + (log10(n) - 2) / 5 * (right - left)
  proc py(us: float): float = bottom - (log10(us) + 1) / 6 * (bottom - top)
  proc one(x: float): string = formatFloat(x, ffDecimal, 1)
  for (us, words) in [(0.1, "0.1 µs"), (1.0, "1 µs"), (10.0, "10 µs"), (100.0, "0.1 ms"), (1000.0, "1 ms"), (10_000.0, "10 ms"), (100_000.0, "0.1 s")]:
    result.add &"""<line x1="{one(left)}" x2="{one(right)}" y1="{one(py(us))}" y2="{one(py(us))}" stroke="var(--line)"/><text x="{one(left - 5)}" y="{one(py(us) + 4)}" text-anchor="end" font-size="10">{words}</text>"""
  for (n, words) in [(100, "100"), (1000, "1,000"), (10_000, "10,000"), (100_000, "0.1 M"), (1_000_000, "1 M"), (10_000_000, "10 M")]:
    result.add &"""<text x="{one(px(float(n)))}" y="{one(bottom + 16)}" text-anchor="middle" font-size="10">{words}</text>"""
  var y = bottom + 38
  for (way, words, colour, dash) in [(cpu, "the processor, one core", "var(--primary)", ""), (there, "GPU, one wait", "var(--secondary)", ""),
                                     (many, "GPU, one wait for 64 operations", "var(--success)", ""), (copied, "GPU, the numbers copied there and back", "var(--secondary)", "4 4")]:
    var points: seq[string]
    for n in lengths: points.add one(px(float(n))) & "," & one(py(time("mac", "exp(x)", n, way)))
    let line = "stroke=\"" & colour & "\" stroke-width=\"2.5\" fill=\"none\"" & (if dash.len > 0: " stroke-dasharray=\"" & dash & "\"" else: "")
    result.add "<polyline points=\"" & points.join(" ") & "\" " & line & "/>"
    result.add &"""<line x1="{one(left)}" x2="{one(left + 26)}" y1="{one(y - 4)}" y2="{one(y - 4)}" {line}/><text x="{one(left + 34)}" y="{one(y)}" font-size="11">{words}</text>"""
    y += 18
  result = &"""<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 346 {int(y)}" role="img" aria-label="Time of exp(x) against its size, on the processor and on the GPU" fill="currentColor">{result}</svg>"""
nbSvg(chart(), "`exp(x)` on GitHub's Mac. Each line of the grid is ten times the one below, and lower is faster.")

nbText: &"""
Below a hundred thousand numbers the GPU's time hardly changes with the size: it is all waiting. With many operations and one wait that cost is shared, and `exp` wins from about {about(wins("mac", "exp(x)", many), false)} numbers instead of {about(wins("mac", "exp(x)", there), false)}.

For `x + y` the GPU gains nothing. The work is so small that both spend their time reading memory, and this Mac's processor and GPU read the same memory. `exp` asks for twenty operations on each number it reads, and there the crowd counts.

**The trip is slower than it has to be, and that is narry's doing.** `x.to(bkGpu)` goes through a row of `float64`, the form in which any backend can hand its numbers to any other. We timed the parts of the trip on the Linux machine: moving ten million numbers there and
back takes {ms(whole * 1000)} ms, and only {ms(itself * 1000)} of them are spent between processor and GPU. The rest is turning 32 bits into 64 and back. Copying directly, without `float64`, is planned in the step that fits a model on a GPU, where the data goes in once.

Two warnings about these numbers. GitHub's Mac is a part of a shared machine, and about a quarter of its times moved by more than a third between our two runs; the table keeps the better one. And the CPU backend computes on one core, by choice, because [narry's own backends stay small](../../decisions/#0088-our-own-backends-need-nothing-and-stay-small): against a library that uses all the cores, the GPU's lead would be smaller.

On the Linux machine the "GPU" is four cores of the processor. On the largest arrays it is faster than one core at `exp` and `sin` and at nothing else. That says nothing about graphics cards: the imitation is there to test.

**The matrix product is the weak spot.** Two tables of side 1,000 take {ms(time("mac", "x ∙ y", 1000, there))} ms on the Mac's GPU and {ms(time("mac", "x ∙ y", 1000, cpu))} with narry's loops on the processor. So the GPU wins, but against slow loops: narry's fast
matrix product is written for Intel's and AMD's processors, and this Mac has neither. Our kernel is the textbook's, each worker reading a row and a column from far away in memory. A better one is [a step of its own](../../roadmap/).

## What a wait costs

A program can wait in two ways. It can go to sleep and be told when the GPU is done, or it can ask again and again. For one number, multiplied by two and read back, half of the waits took less than this:

| | is told | asks again and again |
| --- | --- | --- |
| GitHub's Mac | {ms(waits["mac|is told"])} ms | {ms(waits["mac|asks again and again"])} ms |
| Linux, a GPU imitated by the processor | {ms(waits["linux|is told"])} ms | {ms(waits["linux|asks again and again"])} ms |

Being told is more than four times slower on the Mac: the program has fallen asleep and must be woken. So the backend asks for up to 2 milliseconds, and sleeps after that, since then the work is long and the difference small. `gpuPatience` sets another limit.

Even so, in a millisecond the processor adds several million numbers. A loop that looks at one number in each round, to know whether to stop, pays that millisecond in each round. That will be the first question of the step that fits a model on a GPU.

## Nimony too

In the research before this step, a trial called WebGPU from Nim directly, with its records full of pointers and callbacks, which Nim 2 and Nimony write differently, and Nimony did not take it. The backend has that part in C now, one file (`through_wgpu.c`) with sixteen functions for Nim, which take and give
only numbers, texts and addresses. Both compilers call it alike. The C file also holds everything the backend has to remember between calls, because Nimony refuses a global variable that two threads could reach at once.
"""

type Cost = tuple[job, words: string]
var costs: seq[Cost]
for line in readFile(here / "ci.txt").splitLines:
  if line.len > 0 and not line.startsWith("#"):
    let p = line.split(" | ")
    costs.add (p[0], p[1])
nbText: """
## What it costs to keep it working

Every change to the library is now tested on a GPU too, so an array function that does not work there is caught the same day. On GitHub's free machines, on each run:

| Job | Time |
| --- | --- |
""" & (block:
  var lines = ""
  for (job, words) in costs: lines.add &"| {job} | {words} |\n"
  lines)

nbText: """
## What this changes for narry

- There is a backend `gpu` in the package. A program asks for it, as for the backend that uses Arraymancer, another array library for Nim; nobody else notices. [The page Backends](../../backends/) says how, and [decision 0121](../../decisions/#0121-a-gpu-is-a-backend-that-a-program-asks-for-and-only-reading-waits) why it is made this way.
- The tests have the three differences above as a rule for backends that compute in 32 bits, in one procedure, `nearOnGpu`.
- Next come one kernel for a whole formula, which will make `sqrt(mean((x - y) ^ 2))` read its numbers once instead of three times, and a matrix product worthy of a GPU.

Not tried: a real Mac that is not shared, an NVIDIA or AMD card, and Windows, where we tested only the functions and not the backend.

## Sources

- The [WebGPU](https://www.w3.org/TR/webgpu/) and [WGSL](https://www.w3.org/TR/WGSL/) standards, and the headers of [wgpu-native](https://github.com/gfx-rs/wgpu-native) 29.0.1.1, which the script `tools/gpu.sh` fetches.
- [Mesa's llvmpipe](https://docs.mesa3d.org/drivers/llvmpipe.html), the GPU imitated by a processor.
- NumPy's sum in blocks of 128 is in [`loops_utils.h.src`](https://github.com/numpy/numpy/blob/main/numpy/_core/src/umath/loops_utils.h.src).
- The posts [A GPU for narry](../a-gpu-for-narry/), [A right answer in float32](../a-right-answer-in-float32/) and [A backend with no float64](../a-backend-with-no-float64/).
"""

nbSave
