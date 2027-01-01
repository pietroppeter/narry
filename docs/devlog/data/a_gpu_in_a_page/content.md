<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A GPU in a page

```yaml
did:
  - {kind: added, part: gpu, what: "The GPU backend runs in a web page, and numbers are read at once or with await fetch"}
  - {kind: fixed, part: gpu, what: "exp keeps its last digits in Chrome on a Mac"}
  - {kind: open, part: gpu, what: "Safari with a GPU, phones and NVIDIA cards are not tried"}
```

## Point

narry is an array library for Nim. Its GPU backend, `bkGpu`, runs in a web page on the reader's GPU, with the kernels it has on a Mac. Numbers are read at once, while the page stands still, or later, while it goes on. Decision 0125, accepted on 27 December 2026.

## Facts

- A page runs its program, its buttons and its screen on one thread, so it may not wait, and a browser gives a GPU's memory only by a promise. `values(y)` must have them when it returns.
- Reading at once: the GPU paints the numbers as pixels (four bytes each), and the page reads the picture. It paints twice, because the fourth byte is opacity and changes the others. TensorFlow.js and jax-js read through a picture too, and warn that it is slow.
- One more pixel, different each time, shows whether the browser took the GPU back; without it the answer would be zeros.
- A program types `await gpuReady()` once, and `await fetch(y)` where the page should stay alive. Without `fetch` it prints the same.
- GitHub's Mac, Chrome, a million numbers: processor 62 ms, GPU at once 49, GPU later 20. A thousand: 0.3, 6.6 and 4.9, so the processor wins.
- A loop of 1,000 turns on a million numbers asks for 1,115 MB of the GPU's memory with `nim js` reading at once, 76 with `await fetch`, 13 in WebAssembly. JavaScript finds unused arrays only when the program pauses. So: in a long loop, pause.
- WebAssembly gives memory back at once, and can sleep while the page goes on (JavaScript Promise Integration: Chrome since May 2025, Firefox since July 2026, Safari since September 2026). It needs a C compiler, and cannot touch the page by itself. It stays an idea.
- In Chrome on a Mac, `exp` of 88.7226 was 4.6 units of the last digit away, and 4 are allowed: something joined two subtractions that must stay apart. A barrier between them, `kept`, brings it to 0.6.

## Terms

- Promise: a browser's way to say that a piece of the program is called when an answer is there.
- `nim js`: Nim's compiler to JavaScript.

## Not known

- Safari with a GPU, an iPhone, an Android phone, Firefox, an NVIDIA card: none was tried.
- Which program between Chrome and the GPU joins the subtractions.

## Links

- `mac.txt`, `memory.txt`, `page_that_day.js`, `app.nim`, `waits.nim`, beside this file
- [Decision 0125](https://pietroppeter.github.io/narry/decisions/#0125-in-a-page-the-gpu-is-the-same-backend-and-numbers-come-at-once-or-later)
