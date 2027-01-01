<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Words for a GPU in a page

```yaml
did:
  - {kind: found, part: beyond, what: "The word for waiting for an array while a page goes on is fetch, after reading nine libraries"}
```

## Point

In a web page the numbers of an array on the GPU can be waited for while the page goes on. narry's word for that was `await arrive(y)`. We read what nine libraries on the web call it, tried three candidates, recommended `fetch`, and Pietro chose it.

## Facts

- The nine: three.js, Babylon.js and PlayCanvas (they draw); luma.gl, TypeGPU and GPU.js (close to the GPU); TensorFlow.js, ONNX Runtime Web and jax-js (arrays). Their names were read in the npm packages on 27 December 2026.
- Nobody says `arrive`. Four say `read` (luma.gl's is `readAsync`); most of the others name what you get: `data`, `getData`, `getArrayBufferAsync`, `jsAsync`.
- There are three actions. Nearly all hand you the numbers. Some tell you when the work is done (`blockUntilReady` in jax-js). narry brings the numbers beside the array and gives nothing back, so `echo y`, `toFloat(y)` and `values(y)` go on working unchanged.
- JAX's `copy_to_host_async` is almost narry's action: it starts the copy and does not say when it has ended. TensorFlow.js and ONNX Runtime keep the numbers beside the array too, when you ask for them.
- Later is the normal way. GPU.js answers at once by default, and will answer later in its next major version.
- `fetch`: something far away is brought here, and in a page the word already goes with `await`. Against it: it is also the browser's word for files, and that one gives the file back. Nim tells the two apart by their arguments.
- `read`: the most common, but elsewhere it gives the numbers. `ready`: goes well with `gpuReady`, but in jax-js it means that the work is done.
- `await gpuReady()`, which opens the GPU, stays. `init` is the most common word for that step.
- narry can also read at once in a page: the GPU paints the numbers as a picture, which a page may read at once. It is slower, and the page stands still.
- `names.nim` tried the three words in one program: after each, printing the array never stopped the page; without them it stopped once.
- `fetch` gives nothing back. A version that gave the array back was dropped, because Nim then refuses the plain line `await fetch(y)` without `discard`.

## Terms

- Later: after `await`, while the page goes on. At once: the page stands still.
- Buffer: a piece of the GPU's memory.

## Not known

- The program ran in Chromium on Linux, on SwiftShader in place of a GPU. The nine libraries were not run, and there are others.
- npm's downloads count machines that build programs: an order of size.

## Links

- Decision 0125 in `docs/decisions/`; the page *Backends*; the posts *A GPU in a page* and *The Game of Life on a GPU*.
