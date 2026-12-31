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

narry, our array library for Nim, can compute on the GPU of whoever reads a web page, and the numbers of the answer are then in the GPU's memory. A page that stops to wait for them does not scroll and does not answer a tap. So a program asks for them with `await`, which lets the page go on until they are here.
narry's word for that was `await arrive(y)`, for an array `y` (the project numbers its decisions, and this is [0125](../../decisions/#0125-in-a-page-the-gpu-is-the-same-backend-and-numbers-come-at-once-or-later)).
Pietro, narry's author, was not sure of the word: is there a better one, and what do the others say? We, the coding agents that build narry with him, read the names in nine libraries and tried three candidates in one program.

- **Nobody says `arrive`.** Of nine libraries, {calledRead()} say `read`, and most of the others name what you get: `data`, `getData`, `getArrayBufferAsync`, `jsAsync`.
- **They all hand you the numbers. Our word does not.** It brings them beside the array, into the memory of the page, and gives nothing back, so that the rest of the program stays as it is. That is why a name taken from the others does not fit by itself.
- **JAX has almost our action**, in Python programs and not in a page: `x.copy_to_host_async()`. It starts the copy and does not say when the numbers are here. Ours does: the line after `await` runs when they are. TensorFlow.js and ONNX Runtime do the same as ours silently, when you ask for the numbers.
- **Pietro chose `fetch`**, which we recommended: `await fetch(y)`. It says that something far away is brought here. `read` and `ready` were the other two candidates.
- `await gpuReady()`, the other word that narry has for a page, opens the GPU. It is fine as it is.

## The same line in three words

This program is in Nim, and `backend = bkGpu` puts its array on the GPU. It computes there, asks for the numbers while the page goes on, and prints them. Only the line in the middle changes, and a program needs one of the three. Without any of them `echo y` still prints the numbers, but the page stands still until they are there.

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

It matters most in a loop that draws, where the page has to stay alive between two pictures. Here `water` computes the heights of some waves on the GPU, and `paint` turns the numbers into colours, as in the figure of [A GPU in a page](../a-gpu-in-a-page/):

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

*Later* means that the page goes on meanwhile, and each of these comes after `await`. *At once* means that it stands still. `b` is a piece of the GPU's memory, `t` and `x` are arrays, and `kernel` is a function that GPU.js has made for the GPU.

| | later | at once |
| --- | --- | --- |
{rows(["later", "once"])}
**Later is the normal way.** Most have no other for WebGPU. three.js can also read a picture made with WebGL at once, with `readRenderTargetPixels`, and its documentation says to use `readRenderTargetPixelsAsync` "whenever possible".

**Most libraries with both ways tell them apart in the name, and they do not agree on how.** three.js marks the one that lets the page go on: `Async`. TensorFlow.js marks the one that stops the page: `dataSync`. jax-js has a pair of each kind, `js` with `jsAsync` and `data` with `dataSync`. luma.gl marks both. ONNX Runtime, Babylon.js, TypeGPU and PlayCanvas need no mark, because they have one way only.

In GPU.js the name is the same, and a setting chooses the way: today a call answers at once unless you ask otherwise. But GPU.js is changing sides. In its next major version every call will answer later, and its README explains why:

> We owe you the apology because the original synchronous design was not forward-thinking, and we should have started async in the first place. A GPU is an asynchronous device: you hand it work, and the results are ready later.

narry keeps both, because every program written for a computer reads at once, and it should run in a page as it is. WebGPU does not hand numbers over at once in a page, so narry goes around it, as TensorFlow.js and jax-js do: the GPU paints the numbers as a picture, and a page may read a picture at once.
That is slower, and the page stands still meanwhile ([A GPU in a page](../a-gpu-in-a-page/) tells how).

WebGPU itself needs three steps where a library needs one: `await buffer.mapAsync(GPUMapMode.READ)`, then `buffer.getMappedRange()`, then `buffer.unmap()`. To *map* is to let the processor see that memory. No name in the table has the word; luma.gl has it in a second way to read, `mapAndReadAsync`.

## What you have after the line

The names differ less than what they do. There are three actions, and it helps to keep them apart.

| | who | what you have afterwards |
| --- | --- | --- |
| **Hand me the numbers** | nearly all of them | a plain list of numbers; the array is as before |
| **Tell me when the work is done** | `blockUntilReady` in jax-js, `onSubmittedWorkDone` in WebGPU | no numbers in the page: they are computed, and are still on the GPU |
| **Bring them here, I will read them later** | `fetch` in narry, `copy_to_host_async` in JAX | the same array, and reading it costs nothing (in JAX it may be faster) |

Two libraries do the third while they do the first. After `await t.data()` TensorFlow.js keeps a copy beside the tensor, so `t.print()` no longer waits. After `await t.getData()` ONNX Runtime changes the tensor's `location` from `gpu-buffer` to `cpu`. In their words the numbers are *downloaded*.

JAX says it best, in the documentation of its function:

> This may speed up a future on-host access to the array's contents.

This third action suits narry because the numbers are read in many ways: `echo y`, `toFloat(y)`, `values(y)`, an `if`. All of them go on working, and none needs a second form for a page. What is computed from `y` afterwards is another array, on the GPU again, and needs a `fetch` of its own.

## The candidates

### `fetch`

`await fetch(y)` says that `y` is far away and is brought here. In a page the word already goes with `await`, and already means *ask for something that is elsewhere, and go on meanwhile*.

Against it: that word is the browser's own, for files. `await fetch("data.csv")` gives the file back, and ours gives nothing back. A reader may think of the network for a moment. For the compiler there is no trouble: Nim tells the two functions called `fetch` apart by what is between the
brackets, a text or an array, and we used both in one program.

### `read`

It is the most common word, and whoever comes from Babylon.js or TypeGPU knows it.

Against it: there it gives you the numbers. A line that says `await read(y)` and throws the answer away looks like a mistake, and the next line reads `y` again.

### `ready`

`await ready(y)` goes well with `await gpuReady()`: one word to learn in place of two. And like TensorFlow.js's `await tf.ready()`, it gives nothing back, and nobody expects it to.

Against it: for jax-js, *ready* means that the work is done, not that the numbers are here. That is *Tell me when the work is done*, the second action of the table above, and narry may want a word for it one day. three.js had one, `waitForGPU()`, and
[took it out](https://github.com/mrdoob/three.js/issues/32012) in October 2025, because its description promised more than it did: "the CPU waits for the GPU to complete its operation". Inside, it only awaited WebGPU's `onSubmittedWorkDone`.

### The ones we left out

- `arrive`: nobody uses it, and it has the wrong subject. The numbers arrive; the program does not *arrive* them.
- `download`: the word of TensorFlow.js and ONNX Runtime in their explanations. In a page a download is a file that lands in a folder.
- `valuesAsync`: clear, but it promises the values, and it would need a brother for each way to read.
- `copyToHostAsync`: exact, and long. *Host* is a word for who already knows GPUs.

## The other word, `gpuReady`

A program in a page calls `await gpuReady()` once, before its first array on the GPU. This is what the nine call that step:

| | opening the GPU, after `await` |
| --- | --- |
{rows(["open"])}
`init` is the most common, `ready` is TensorFlow.js's, and WebGPU itself has two steps, `requestAdapter` and `requestDevice`. ONNX Runtime and GPU.js open the GPU by themselves with the first work.

**We would keep `gpuReady`.** A bare `init` in Nim says nothing about what it starts, and `await gpuReady()` reads as what happens: wait until the GPU is ready. A browser may also take the GPU back, for example when a phone is short of memory. Then the program calls the same line again to open it, and `init` twice would be odd.
"""

nbNote(&"""
The three words were tried in one program, `names.nim`, in a browser: each beside Nim's own `read` and the browser's own `fetch` (`std/jsfetch`). It compiles, and each brings the numbers. narry counts how many times it had to stop the page to wait for the GPU (`gpuCounts().waits`). Printing the array after any of the three words adds nothing to that count, and without them it adds one. This is what the program said:

```text
{said}
```

The names were read in the packages that npm serves, not only in the documentation, and `libraries.json` says in which file each one is.

**Not checked:** a real GPU and other browsers. The program ran in Chromium on Linux, with SwiftShader, a program that plays a GPU on the processor. We did not run the nine libraries. We looked at the ones we know of, and there are others.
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
- three.js, [*waitForGPU*, issue 32012](https://github.com/mrdoob/three.js/issues/32012), October 2025, and the method with its description in
  [the version before](https://github.com/mrdoob/three.js/blob/r180/src/renderers/common/Renderer.js).
- JAX, [`copy_to_host_async`](https://docs.jax.dev/en/latest/_autosummary/jax.Array.copy_to_host_async.html). We quote the text in its [source](https://github.com/jax-ml/jax/blob/main/jax/_src/basearray.py).
- [WebGPU](https://www.w3.org/TR/webgpu/), the standard: `mapAsync`, `onSubmittedWorkDone`.
- Nim, [`std/jsfetch`](https://nim-lang.org/docs/jsfetch.html).
- The post [A GPU in a page](../a-gpu-in-a-page/), where the two words come from.
"""

nbSave
