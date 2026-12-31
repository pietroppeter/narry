## devlog: 26 Dec 2026 23:45 research.25 | A GPU in a page | The same arrays on the GPU of whoever reads this page. A page may not stop and wait for a number, so how does `values` answer at once?
## kind: research
import std/[os, strformat, strutils, tables]
import nimib
import ../blocks
import data/a_gpu_in_a_page/waves
import data/what_is_a_shader/picture
import narry

nbInit
nb.usePost()

let here = docsDir / "devlog" / "data" / "a_gpu_in_a_page"

# ---- the results: what the figures said on GitHub's Mac, and the long loops there and here
var parts: Table[string, seq[seq[string]]]
block:
  var part = ""
  for line in readFile(here / "mac.txt").splitLines:
    if line.startsWith("#####"): part = line[6 .. ^1]
    elif part.len > 0 and line.len > 0:
      var cells: seq[string]
      for c in line.split({'|', '\t'}): cells.add c.strip
      parts.mgetOrPut(part, @[]).add cells
let chrome = parts["Chrome, the figures and the loops"]

proc loopOf(how, items: string): seq[string] =
  ## how, items, turns, rooms, megabytes, milliseconds, what else
  for r in chrome:
    if r.len > 5 and r[0] == how and r[1] == items: return r
  raiseAssert "no line " & how
proc timesOf(items: string): seq[string] =
  for r in chrome:
    if r.len == 4 and r[0] == items: return r
  raiseAssert "no line " & items
let (once, later) = (loopOf("nim js, once", "1000000"), loopOf("nim js, later", "1000000"))
let (still, sleeps) = (loopOf("WebAssembly, now", "1000000"), loopOf("WebAssembly, sleeps", "1000000"))
proc whole(x: string): string = $int(parseFloat(x) + 0.5)
var offs: Table[string, float]
for r in parts["exp at 88.72259521484375 in Chrome, in units of the last digit (at most 4 are allowed)"]: offs[r[0]] = abs(parseFloat(r[1]))
var kernels = 0
for r in parts["Chrome, narry's tests, after the repair of exp"]:
  if r[0].startsWith("passes"): kernels += parseInt(r[0].split("the GPU ran ")[1].split(' ')[0])

proc piece(file, first: string; last = "  },"): string =
  ## The lines of a file from the one that starts with `first` to the next that is `last`.
  var on = false
  for line in readFile(here / file).splitLines:
    if line.strip.startsWith(first): on = true
    if on: result.add line & "\n"
    if on and line == last: break
  doAssert on, "no " & first

let stillWater = block:
  let (x, y) = grid(60, 90, bkCpu)
  sheet([("waves from two stones", water(x, y, 2.0, 0.0))], 60, 90, 1, "Waves from two stones in the water")

nbText: """
narry is an array library for Nim, a compiled language: what NumPy is for Python. A *backend* is the part of narry that stores the arrays and computes with them. One of them, `bkGpu`, uses a GPU, and until now it ran only in programs outside a browser. This post brings it into a web page, and finds out how a page can read the numbers back when it may not wait for them, with the function `values` for example.

## The short version

- **narry's GPU backend runs in a web page**, on the GPU of the device you are reading on. It is the same backend as on a Mac, with the same kernels, the small programs that a GPU runs.
- A page may never stop and wait, and a GPU answers later. So a page has **two ways to read numbers**: at once, while the page stands still, or later, while it goes on. Both give the same bits.
- **A program types two new words.** `await gpuReady()` comes once, at the start. `await fetch(y)` comes before reading `y`, where the page should stay alive.
- **Memory is the weak point.** In JavaScript a long loop that never pauses keeps every array it made. A program compiled to WebAssembly does not, and it can sleep while the page goes on.
- The proposal is that a page uses the same backend as any other program, with both ways to read. It is [decision 0125](../../decisions/#0125-in-a-page-the-gpu-is-the-same-backend-and-numbers-come-at-once-or-later), and Pietro, narry's author, accepted it on 27 December 2026.

## Try it

Two stones fall into the water, and their waves cross. narry computes the height of the water at 86,400 places for every picture. The line under it says who did it: your GPU, or the processor when your browser has no way to its GPU. A short loop of the figure, in Nim too, then turns the heights into colours.
"""

nbInteractive("stones", stillWater, "**Waves from two stones, computed by narry on your GPU.** Move the slider to drop them closer together or further apart. White is still water, one colour is below it and the other above.")

nbHowMade """
The formula is the whole of `waves.nim`, and it knows nothing about a page or a GPU. The arrays `x` and `y` were made on `bkGpu`, narry's name for its GPU backend, so the rest happens there, in a few kernels. `stones` is the loop of the figure: it asks for the picture, waits for it with
`fetch`, and turns the numbers into colours.
""" & codeOf("waves.nim", "ring", "water") & codeOf("app.nim", "stones")

nbText: """
This is the formula, in Nim, as it would be typed anywhere. `Array` is narry's type for an array:
""" & codeOf("waves.nim", "ring", "water") & """

On `bkGpu`, narry only writes these operations down. When somebody asks for the numbers, it joins up to 16 operations at a time into the text of one kernel, and the browser compiles that text for the GPU. This formula has 25 operations, so it takes more than one kernel ([decision 0122](../../decisions/#0122-on-a-gpu-a-formula-is-one-kernel-with-the-bits-of-its-steps)).

## Why a page is different

**A page does one thing at a time.** The same thread runs the program, answers your finger and redraws the screen. While a program computes, nothing else happens: the page does not scroll, and a button does not answer. So a browser gives a program no way to say *stop here until it is ready*. What it gives is a **promise**: go on, and this piece of your program is called when the answer is there.

A GPU is a machine beside the processor, with memory of its own. A program hands it a list of work and goes on. When the program needs a number from the GPU's memory, it has to wait: in a program that runs on a Mac outside a browser, `values(y)` does that for a millisecond or two, and nobody notices.

In a page `values(y)` may not wait. And it cannot give a promise either, because it gives numbers: every program written with narry counts on that, and so do `echo y`, `toFloat` and the comparisons in an `if`.

"""

nbMermaid("""
sequenceDiagram
  participant You as Your finger
  participant P as The page
  participant G as The GPU
  P->>G: compute y
  Note over P: at once: stands still
  You->>P: a tap, not heard yet
  G-->>P: the numbers
  P->>G: compute y
  Note over P: later: goes on
  You->>P: a tap
  P-->>You: answers it
  G-->>P: the numbers
""", "**The two ways to read.** Above, the page stands still until the numbers are there. Below, it answers a tap in between.")

nbText: """
## What others chose

Two libraries of arrays run on the GPU of a page. We read the code they publish.

| | reading later | reading at once | who gives memory back |
| --- | --- | --- | --- |
| [TensorFlow.js](https://www.tensorflow.org/js) | `await y.data()` | `y.dataSync()` | the program: `tidy(...)`, `dispose()` |
| [jax-js](https://github.com/ekzhang/jax-js) | `await y.jsAsync()` | `y.js()` | the program: it counts the users of each array, with `x.ref` |

**Both can read at once, and both do it with a trick.** A browser refuses to hand over a GPU's memory at once, but it lets a page read a *picture* at once. So the GPU paints its numbers as if they were colours, and the page reads the picture.
Both libraries warn that it is slow.

The people who write WebGPU, the standard through which a page uses a GPU, know. They have discussed [a real way to wait](https://github.com/gpuweb/gpuweb/issues/2217) since 2021. It would be for *web workers*, the helper programs that a page can start beside itself and that have no screen to keep alive. Chrome has it
[as an experiment](https://developer.chrome.com/blog/new-in-webgpu-145).

## Numbers as colours

A pixel has four bytes: red, green, blue, and how opaque it is. A `float32` has four bytes too. So one number is one pixel, and nothing has to be converted. For example 1.5 is the bytes 0, 0, 192, 63, and as a colour that is a strong blue, mostly transparent.

Transparent is the difficulty. A browser multiplies a colour by how opaque it is, and the first three bytes would come back changed. So the picture is painted twice: once on a canvas that ignores the fourth byte, and gives the first three, and once on one that
does not, and gives the fourth. The multiplication touches only the three colours, so the fourth byte is always right there.

In narry this is some forty lines of JavaScript, because it is nothing but calls to the browser.
"""

nbFold "The code that paints numbers and reads them":
  nbText "```js\n" & piece("page_that_day.js", "now(r, at, numbers)") & "```\n"

nbText: """
One part of it is ours, the `sign`. **A browser may take the GPU back at any time**, when a phone is short of memory for example. It says so only when the page pauses, so a program that reads at once would get a picture that was never painted, and that is all zeros. We saw it
happen: a formula answered 0, with no error. Now one more pixel, the `sign`, is painted in the row below the numbers, with another value each time. If that value is not in the picture, reading fails, and says why. `await gpuReady()` then asks for the GPU again, and the arrays have to be made again.

Reading later is short, in JavaScript again. It copies the numbers to a piece of memory that the page may read (`into`), and `mapAsync` is the browser's promise that they are there:

```js
""" & piece("page_that_day.js", "async later(", "  }") & """```

## What a program types

This is a whole program in Nim. `linspace` is NumPy's, and `{.async.}` marks a procedure that may use `await`:

```nim
import narry, narry/pages

proc main() {.async.} =
  await gpuReady()                       # once; it fails when there is no GPU
  let x = linspace(-3.0, 3.0, 1_000_000, backend = bkGpu)
  let y = exp(-(x ^ 2))
  await fetch(y)                         # the page goes on meanwhile
  echo y                                 # the numbers are here

discard main()
```

`gpuReady` asks the browser for its GPU. When it fails, a program can go on with `bkCpu`, narry's backend on the processor, as the figure above does.

Without the line `await fetch(y)` the program prints the same, and the page stands still until the numbers are there. So nothing written with narry has to change to run in a page. A program becomes polite with one line, where it matters.

How long does each way take? Press the button. The formula is `exp(-(x ^ 2)) * sin(3.0 * x)`.
"""

nbInteractive("ways", "", "**What a read costs on your device**, from the formula to the numbers, the middle of six turns. The button at the end copies the results, if you want to tell us.")

nbText: &"""
On GitHub's Mac, in Chrome:

| numbers | processor | GPU, at once | GPU, later |
| --- | --- | --- | --- |
""" & (block:
  var lines = ""
  for n in ["1,000", "100,000", "1,000,000"]: lines.add "| " & timesOf(n).join(" | ") & " |\n"
  lines) & """

**For a thousand numbers the processor wins by far**, as in a program outside the browser: a trip to the GPU costs some milliseconds whatever it carries. For a million the GPU wins, and reading later takes less than half the time of reading at once, which has to paint the numbers twice and read two pictures.

## Who gives the memory back

Nim usually compiles a program to C, and there it knows when an array has no users left, and gives its memory back on the spot. A program compiled to JavaScript leaves that to the browser, which looks for forgotten objects when it likes. And it tells a program what it found only while the program pauses, so only then can narry take back the GPU's memory behind a forgotten array.

For ordinary memory this is fine. For a GPU it is not, because the browser sees a small object and not the megabytes behind it. Take a loop that changes an array of a million numbers a thousand times, and reads a sum every ten turns:

```nim
for k in 1 .. 1000:
  x = x * 0.5 + 1.0
  if k mod 10 == 0: echo sum(x)
```

""" & &"""
`nim js` is Nim's compiler to JavaScript, which made the figures of this page. On GitHub's Mac, in Chrome:

| the same loop | pieces of memory asked for | together | time | the page meanwhile |
| --- | --- | --- | --- | --- |
| `nim js`, reading at once | {once[3]} | {whole(once[4])} MB | {once[5]} ms | stands still |
| `nim js`, with `await fetch` | {later[3]} | {whole(later[4])} MB | {later[5]} ms | goes on |
| WebAssembly, reading at once | {still[3]} | {whole(still[4])} MB | {still[5]} ms | stands still |
| WebAssembly, sleeping | {sleeps[3]} | {whole(sleeps[4])} MB | {sleeps[5]} ms | goes on |

**The first line is a gigabyte for a loop that needs {whole(still[4])} MB.** A computer survives it. A phone may close the page. The program of the second line has `await fetch(sum(x))` before each read. It pauses there, and that is enough for the browser to find the old arrays and give most of them back.

TensorFlow.js and jax-js solve this by asking the program to say when it is done with an array. We do not propose that. Forgetting one word would lose memory, or worse, free an array that is still used: that happens when a program counts users by hand and one is not counted. The rule we propose is easier to follow: **in a long loop, pause**.

## A program that can sleep

The last line of the table is the one we would like for every program in a page: little memory, and a page that goes on. **WebAssembly** is the other language that a browser runs: a compiler for C makes it, and Nim writes C. So the whole program was compiled that way, with the GPU backend as it is on a Mac. Nim gives memory back
there too, as soon as an array has no users left.

And since this autumn a WebAssembly program can wait, in Chrome, Firefox and Safari. A browser can put a WebAssembly program to sleep in the middle of a call, let the page go on, and wake it when a promise is kept. The program notices nothing:
""" & codeOf("waits.nim", "loop") & &"""

There is no `await` in it, and still {sleeps[6].replace("the page ran ", "the page did other things ").replace(" times meanwhile", " times")} during the loop. The page's side is one line, `new WebAssembly.Suspending(get)`. The same cannot work with `nim js`: only a stack of WebAssembly calls can be put to sleep, not one of JavaScript.

It is called *JavaScript Promise Integration*. Chrome has it since May 2025, Firefox since July 2026 and Safari since [September 2026](https://github.com/web-platform-dx/developer-signals/issues/521). Two things speak against it as narry's first way to run in a page:

- It needs a C compiler for WebAssembly, where `nim js` needs nothing. On Linux it is four packages.
- The program lives apart from the page. It cannot touch a button or a canvas without somebody writing the calls in between, and every page of this site is written with `nim js`.

The words that a program types would stay the same with it. So it can come later, for a long computation in a page.

## A mistake that only Chrome made

narry's tests know nothing of pages. Compiled with `nim js` and opened in Chrome on a Mac, the four that use a GPU most run {insertSep($kernels, ',')} kernels on Apple's. One number the GPU got wrong: `exp` of 88.7226, near the largest number whose exponential still fits in a `float32`, was {offs["as it was"]:.1f} units of the last digit away. At most 4 are allowed.
The same function passes on the same Mac outside the browser.

`exp` first takes the logarithm of 2 away from `x` as many times as it can, `k` times in the code below, and that has to be exact. So the logarithm is written as two numbers, a round one and a small rest, and `k` times each is taken away, one after the other. This is a line of the kernel, in WGSL, the language of WebGPU's kernels:

```c
let r = (x - k * 0.693145752) - k * 1.42860677e-6;
```

Algebra says that the two can be joined, `x - k * 0.693147181`, and the digits that the two parts were there to save are lost. Something between Chrome and the GPU does join them. That is our conclusion, because we did not see the program it wrote. What we saw is that a barrier between the two subtractions, which stops a compiler from joining them, brings the error to {offs["a barrier after the first subtraction"]:.1f}:

```c
let r = kept(x - k * 0.693145752) - k * 1.42860677e-6;
```

The library now has this barrier, outside the browser too. In narry it is called `kept`. The tests of numbers in 32 bits run in Chrome on a Mac after each change, because no other machine we have makes this mistake.
"""

nbNote("""
**Checked:** Chrome on GitHub's Mac, with Apple's GPU: both figures, the loops, and narry's test files, of which `mac.txt` keeps the four that use the GPU most. Chromium on Linux, with a program that plays a GPU: the figures, the loops, and what happens when the GPU is taken back.

**Not checked:** Safari with a GPU. GitHub's Macs run Safari in a virtual machine, where it finds none, and the first figure went on with the processor, as it should. No iPhone, no Android phone, no Firefox and no NVIDIA card has been tried. The button above is the way to find out.
""", nkDone, "What was checked, and what was not")

nbText: """
## What this changes for narry

- `bkGpu` works in a page: there `gpu.nim`, the backend's file, uses `gpu/page.nim` in place of wgpu-native, the library that gives WebGPU to programs outside a browser. It is a backend like the others, and the side quests with shaders can use it.
- The two words, `gpuReady` and `fetch`, are in [decision 0125](../../decisions/#0125-in-a-page-the-gpu-is-the-same-backend-and-numbers-come-at-once-or-later). A program finds them in `narry/pages`. The second was `arrive` until [Pietro chose `fetch`](../words-for-a-gpu-in-a-page/).
- `sh tools/page.sh TEST.nim` runs a test in a browser. Three test files run on every change (`test_page`, `test_float32` and `test_half_the_digits`), on the Mac that already runs the GPU tests.
- `exp` and `expm1` in 32 bits keep their digits whatever a driver's compiler does.
- WebAssembly for whole programs stays an idea, with its numbers written down here.

## Sources

- The WebGPU group, [*Map buffers synchronously in workers*, issue 2217](https://github.com/gpuweb/gpuweb/issues/2217), and Chrome's [*What's new in WebGPU, version 145*](https://developer.chrome.com/blog/new-in-webgpu-145).
- TensorFlow.js 4.22.0, `backend_webgpu` (Apache 2.0): `readSync`, which paints numbers twice. narry's way is the same idea, written anew.
- jax-js 0.1.30 (MIT): `SyncReader`, and in its README the rules for who owns an array.
- WebAssembly, [*JavaScript Promise Integration*](https://github.com/WebAssembly/js-promise-integration), the proposal, and [the browsers that have it](https://github.com/web-platform-dx/developer-signals/issues/521).
"""

nbAppScript "data/a_gpu_in_a_page/app.nim"

nbSave
