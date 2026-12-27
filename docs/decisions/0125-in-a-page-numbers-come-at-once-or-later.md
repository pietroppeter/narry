---
title: "In a page the GPU is the same backend, and numbers come at once or later"
domain: The design of the library
status: proposed
date: 2026-12-26
touches: what a user types
look: "A page types two new words: `await gpuReady()` once, and `await arrive(y)` before it reads `y`, if it wants to stay alive meanwhile. Without the second, `values(y)` still answers, and the page stands still. The other way is to refuse, so that nobody writes a page that stutters."
---

## Context

A page may not stop and wait. A browser hands the numbers of its GPU over with a promise, for later, and in narry `values(y)`, `echo y` and `toFloat` answer at once. There is a way around it, which TensorFlow.js and jax-js both have: the GPU paints the numbers as a picture, and a page may read a picture at once. It is slower, and the page stands still meanwhile.

The second matter is memory. On C an array gives its memory back when its last user is gone. In JavaScript the browser finds that out when it likes, and only while the program pauses. TensorFlow.js asks for `tidy` and `dispose`, jax-js for a count of references kept by hand.

## Decision

- **`bkGpu` is one backend, for C and for a page**: the same kernels, the same file `gpu.nim`, and a small part of its own that talks to the browser (`gpu/page.nim` and `gpu/page.js`).
- **`await gpuReady()` comes once, before the first array.** It fails when the browser has no GPU, and opens it again when the browser took it back.
- **`values`, `echo` and every other reader answer at once**, as everywhere, through a picture. No program of narry has to be rewritten.
- **`await arrive(y)` brings the numbers over while the page goes on.** Afterwards reading `y` costs nothing. The bits are the same both ways.
- **Nobody gives memory back by hand.** A loop that pauses, with `arrive` or for the next picture, gives the browser the time to find what is not used. A loop of thousands of turns that never pauses keeps its memory until its end.
- A GPU that was taken back never answers with zeros: reading an array that was on it fails and says so.

These words are in `narry/pages`, which is internal until this is decided.

## Consequences

- What runs on a GPU on a Mac runs in a page. The tests run in both.
- A whole program compiled to WebAssembly has neither trouble: it can sleep while the page goes on, and gives memory back as on C. Browsers can do that since September 2026. It is a later way, with a C compiler for WebAssembly to install, and changes none of these words.
- `arrive` works on an array of any backend, so a program that runs on `bkCpu` too needs no `if`.
