<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Array libraries in JavaScript

```yaml
did:
  - {kind: found, part: cpu, what: "Of eight array libraries of JavaScript timed beside narry, numpy-ts is the one to wrap as a backend"}
```

## Point

JavaScript has many array libraries, of three kinds: views over a typed array, arrays inside WebAssembly memory, and handles to memory on a graphics card. Eight were timed beside narry in Node. The one to wrap as a second backend is numpy-ts, with jax-js after it for the graphics card.

## Facts

Times are nanoseconds a number on one core, lower is better.

- The language gives the typed array, from WebGL in 2010: a block of bytes and a view. Shape, strides and broadcasting are left to libraries. Vector instructions (2017) and operator overloading (2023) were given up.
- ndarray: `data`, `shape`, `stride`, `offset`, no arithmetic; its companion cwise writes loops while the program runs. stdlib is closest to NumPy's model. numpy-ts has 476 of 507 NumPy functions by its own count, with kernels compiled from Zig. TensorFlow.js has no `float64`.
- Memory: a typed array is collected; numpy-ts frees through a `FinalizationRegistry`; TensorFlow.js wants `dispose` or `tidy`, jax-js references counted by hand. Nim calls no destructor behind a reference in JavaScript, so narry cannot wrap those two without a registry of its own.
- npm, 26 December 2026: packages that name ndarray 749, math.js 3,016, ml-matrix 311, NumJs 58, stdlib's ndarray 39, numpy-ts 5, jax-js 5.
- `a + b` on ten numbers: narry and math.js 0.4 µs a call, numpy-ts 1.4, jax-js 20. A sum of ten is slow in narry: 118 against ndarray's 12.
- `a + b` on a million: numpy-ts 0.85, narry 5.97, narry in C 0.82, a loop by hand 2.4 to 2.6.
- TensorFlow.js in WebAssembly is faster still in three of the five cases, in `float32`.
- numpy-ts is 4.3 to 10.4 times as fast as narry in JavaScript at the largest size; its product at a side of 300 takes 0.15, as narry in C.
- Making a typed array costs about half a microsecond; computing on it is not faster than on an `Array`.
- For a sum of a million numbers only stdlib and narry give NumPy's digits.
- numpy-ts is chosen because it is faster in all five cases, answers at once and frees its memory. Against it: a year old, one author.

## Terms

- Typed array: numbers of one kind in one block of bytes.
- Backend: the part of narry that holds the numbers and computes.
- `seq`: Nim's list, an ordinary `Array` in JavaScript.

## Not known

- No browser and no graphics card was used; Pyodide was not run.
- Why narry loses time on a million numbers, and why its `exp` is slow.
- Why math.js and ml-matrix are slow for `a + b`.
- Pietro had not yet said which backend comes first.

## Links

- [Where a fit spends its time](https://pietroppeter.github.io/narry/devlog/where-a-fit-spends-its-time/)
- `bench.mjs`, `measured.txt`, `npm.json`, `counts.json`
