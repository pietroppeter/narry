## devlog: 27 Dec 2026 11:00 research.26 | Words for a GPU in a page | Nine libraries that use a GPU on the web, from three.js to jax-js: what each calls fetching numbers back, and three candidates for narry's own word.
## kind: research
import std/[json, os, strformat, strutils, sequtils]
import nimib
import ../blocks

nbInit
nb.usePost()

let here = docsDir / "devlog" / "data" / "words_for_a_gpu_in_a_page"
let libraries = parseFile(here / "libraries.json")["libraries"].getElems

proc code(x: JsonNode): string =
  if x.getStr.len == 0: "none" else: "`" & x.getStr.replace("await ", "").replace("renderer.getArray", "getArray") & "`"
proc week(x: JsonNode): string =
  ## Downloads in a week, as a person says them.
  let n = x["week"].getInt
  if n >= 1_000_000: &"{n / 1_000_000:.1f} million" else: insertSep($n, ',')
proc rows(columns: openArray[string]): string =
  for x in libraries:
    result.add "| [" & x["name"].getStr & "](" & x["home"].getStr & ") | " & columns.mapIt(if it == "week": week(x) else: code(x[it])).join(" | ") & " |\n"
proc calledRead(): int = libraries.countIt("read" in it["later"].getStr)

let said = readFile(here / "names.txt").splitLines.filterIt(it.startsWith("[") or it.startsWith("times") or it.startsWith("the browser")).join("\n").multiReplace((" 0.0001234", "\n 0.0001234"), ("print: ", "print:\n  "), (", after", ",\n  after"), (", with none", ",\n  with none"), ("program: ", "program:\n  "))

nbText: &"""
## The short version

In a web page the numbers of an array on the GPU come back only later, and `await arrive(y)` was how narry asked for them ([decision 0125](../../decisions/#0125-in-a-page-the-gpu-is-the-same-backend-and-numbers-come-at-once-or-later)).
Pietro was not sure of the word: is there a better one, and what do the others say?

- **Nobody says `arrive`.** Of nine libraries, {calledRead()} say `read`, and most of the others name what you get: `data`, `getData`, `getArrayBufferAsync`, `jsAsync`.
- **They all hand you the numbers. Our word does not.** It brings them beside the array and gives nothing back, so that the rest of the program stays as it is. That is why a name taken from the others does not fit by itself.
- **JAX has exactly our action**, on big computers and not in a page: `x.copy_to_host_async()`. TensorFlow.js and ONNX Runtime do it silently, when you ask for the numbers.
- **Pietro chose `fetch`**, which we recommended: `await fetch(y)`. It says that something far away is brought here. `read` and `ready` were the other two candidates.
- `await gpuReady()`, the other word, is fine as it is.

## The same line in three words

A program computes on the GPU, asks for the numbers while the page goes on, and prints them. Only the line in the middle changes.

```nim
import narry, narry/pages

proc main() {{.async.}} =
  await gpuReady()
  let x = linspace(-3.0, 3.0, 1000,
                   backend = bkGpu)
  let y = exp(-(x ^ 2))

  await fetch(y)      # the first candidate
  await read(y)       # or the second
  await ready(y)      # or the third

  echo y
```

It matters most in a loop that draws, where the page has to stay alive between two pictures:

```nim
while playing:
  let picture = water(x, y, time)
  await fetch(picture)
  paint(values(picture))
```

## Who uses a GPU in a page

There are three kinds of them, and they need the numbers back for different reasons.

- **Engines that draw: three.js, Babylon.js, PlayCanvas.** The GPU computes a picture and shows it, so the numbers hardly ever come back. When they do, it is a small thing: what is under the mouse, or the answer of a computation that moves particles. three.js has two ways to
  draw, an older one through WebGL and a newer one through WebGPU, and only the newer one computes.
- **Tools close to the GPU: luma.gl, TypeGPU, GPU.js.** They make a piece of the GPU's memory, which is called a *buffer*, easy to write and to read. GPU.js turns a function of JavaScript into a program for the GPU.
- **Libraries of arrays: TensorFlow.js, ONNX Runtime Web, jax-js.** These are the closest to narry. An array lives on the GPU, and sooner or later a person wants to see it.

Under all of them is the browser, with WebGL (2011) or WebGPU (2023).

| | downloads in a week |
| --- | --- |
{rows(["week"])}
The downloads are npm's, from 20 to 26 December 2026. Machines that build programs count too, so take them as an order of size.

## What they call it

*Later* means that the page goes on meanwhile, and each of these comes after `await`. *At once* means that it stands still. `b` is a piece of the GPU's memory, `t` and `x` are arrays.

| | later | at once |
| --- | --- | --- |
{rows(["later", "once"])}
**Later is the normal way.** Most have no other for WebGPU. three.js can also read a picture made with WebGL at once, with `readRenderTargetPixels`, and its documentation says to use `readRenderTargetPixelsAsync` "whenever possible".

**The mark goes on one of the two, and they do not agree on which.** three.js, luma.gl and jax-js mark the one that waits: `Async`. TensorFlow.js marks the one that stops the page: `dataSync`. The rest need no mark, because they have one way only.

GPU.js is changing sides. Its next version will answer only later, and its README explains why:

> We owe you the apology because the original synchronous design was not forward-thinking, and we should have started async in the first place. A GPU is an asynchronous device: you hand it work, and the results are ready later.

narry keeps both, because every program written for a computer reads at once, and it should run in a page as it is.

WebGPU itself needs three steps where a library needs one: `await buffer.mapAsync(GPUMapMode.READ)`, then `buffer.getMappedRange()`, then `buffer.unmap()`. To *map* is to let the processor see that memory. No library passes the word on to its users.

## What you have after the line

The names differ less than what they do. There are three actions, and it helps to keep them apart.

| | who | what you have afterwards |
| --- | --- | --- |
| **Hand me the numbers** | nearly all of them | a plain list of numbers; the array is as before |
| **Tell me when the work is done** | `blockUntilReady` in jax-js, `onSubmittedWorkDone` in WebGPU | nothing here: the numbers exist, and are still on the GPU |
| **Bring them here, I will read them later** | `fetch` in narry, `copy_to_host_async` in JAX | the same array, and reading it costs nothing |

Two libraries do the third while they do the first. After `await t.data()` TensorFlow.js keeps a copy beside the tensor, so `t.print()` no longer waits. After `await t.getData()` ONNX Runtime changes the tensor's `location` from `gpu-buffer` to `cpu`. In their words the numbers are *downloaded*.

JAX says it best, in the documentation of its function:

> This may speed up a future on-host access to the array's contents.

It suits narry because the numbers are read in many ways: `echo y`, `toFloat(y)`, `values(y)`, an `if`. All of them go on working, and none needs a second form for a page.

## The candidates

### `fetch`

`await fetch(y)` says that `y` is far away and is brought here. In a page the word already goes with `await`, and already means *ask for something that is elsewhere, and go on meanwhile*.

Against it: that word is the browser's own, for files. `await fetch("data.csv")` gives the file back, and ours gives nothing back. A reader may think of the network for a moment. For the compiler there is no trouble: Nim tells the two apart by what is between the
brackets, and we tried both in one program.

### `read`

It is the most common word, and whoever comes from Babylon.js or TypeGPU knows it.

Against it: there it gives you the numbers. A line that says `await read(y)` and throws the answer away looks like a mistake, and the next line reads `y` again.

### `ready`

`await ready(y)` goes well with `await gpuReady()`: one word to learn in place of two. And like TensorFlow.js's `await tf.ready()`, it gives nothing back, and nobody expects it to.

Against it: for jax-js, *ready* means that the work is done, not that the numbers are here. That is the second action of the table, and narry may want a word for it one day. three.js had one, `waitForGPU()`, and
[took it out](https://github.com/mrdoob/three.js/issues/32012) in October 2025, because its description promised more than it did.

### The ones we left out

- `arrive`: nobody uses it, and it has the wrong subject. The numbers arrive; the program does not *arrive* them.
- `download`: the word of TensorFlow.js and ONNX Runtime in their explanations. In a page a download is a file that lands in a folder.
- `valuesAsync`: clear, but it promises the values, and it would need a brother for each way to read.
- `copyToHostAsync`: exact, and long. *Host* is a word for who already knows GPUs.

## The other word, `gpuReady`

| | opening the GPU, after `await` |
| --- | --- |
{rows(["open"])}
`init` is the most common, `ready` is TensorFlow.js's, and WebGPU itself has two steps, `requestAdapter` and `requestDevice`. ONNX Runtime and GPU.js open it by themselves with the first work.

**We would keep `gpuReady`.** A bare `init` in Nim says nothing about what it starts, and `await gpuReady()` reads as what happens: wait until the GPU is ready. It also comes again after a browser has taken the GPU back, and `init` twice would be odd.
"""

nbNote(&"""
The three words were tried in one program, `names.nim`, in a browser: each beside Nim's own `read` and the browser's own `fetch` (`std/jsfetch`). It compiles, each brings the numbers, and nothing waits afterwards. This is what it said:

```text
{said}
```

The names were read in the packages that npm serves, not only in the documentation, and `libraries.json` says in which file each one is.

**Not checked:** the program ran in Chromium on Linux, with a program that plays a GPU. We did not run the nine libraries. We looked at the ones we know of, and there are others.
""", nkDone, "What was checked, and what was not")

nbNote("""
Which word brings the numbers of an array over from the GPU: `fetch`, `read` or `ready`? We recommend `fetch`.

**Pietro's answer** (27 December 2026): `fetch`. It is in `narry/pages` now, and on the page [Backends](../../backends/).
""", nkQuestion, "For Pietro")

nbText: """
## What this changes for narry

- `arrive` is `fetch` in `narry/pages`, on the page [Backends](../../backends/) and in decision 0125. Version 0.2.1 still has the old word, in a module that it calls an experiment.
- The code of two posts, [A GPU in a page](../a-gpu-in-a-page/) and [The game of life, on a GPU](../the-game-of-life-on-a-gpu/), says `fetch` too: it runs on the library of today.
- The action stays as it is, and gives nothing back. A version that hands the array back, for `echo await fetch(y)`, was tried and dropped: Nim then refuses the plain line `await fetch(y)` unless `discard` stands before it.

## Sources

- The packages on npm, at the versions we read: """ & libraries.mapIt("`" & it["package"].getStr & "` " & it["version"].getStr).join(", ") & """. Each library's name in the tables leads to its home.
- three.js, [*waitForGPU*, issue 32012](https://github.com/mrdoob/three.js/issues/32012), October 2025.
- JAX, [`copy_to_host_async`](https://docs.jax.dev/en/latest/_autosummary/jax.Array.copy_to_host_async.html). We quote the text in its [source](https://github.com/jax-ml/jax/blob/main/jax/_src/basearray.py).
- [WebGPU](https://www.w3.org/TR/webgpu/), the standard: `mapAsync`, `onSubmittedWorkDone`.
- Nim, [`std/jsfetch`](https://nim-lang.org/docs/jsfetch.html).
- The post [A GPU in a page](../a-gpu-in-a-page/), where the two words come from.
"""

nbSave
