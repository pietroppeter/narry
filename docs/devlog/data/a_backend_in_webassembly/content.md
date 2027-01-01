<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# numpy-ts as a backend for narry

```yaml
did:
  - {kind: found, part: requests, what: "A backend outside the library, numpy-ts wrapped, passes every test of narry in JavaScript"}
  - {kind: found, part: cpu, what: "In a browser a matrix product in WebAssembly is more than nine times faster than narry's own"}
```

## Point

We wrapped numpy-ts, NumPy's functions for JavaScript with loops in WebAssembly, as a backend of narry, an array library for Nim, whose programs can be compiled to JavaScript. It passes narry's tests, makes a matrix product more than nine times faster in a browser, and gives NumPy's answers because every request that numpy-ts answers differently goes to narry's own loops.

## Facts

- The backend is one file outside the library. Only the name of the backend changes in a program built with `nim js`.
- It gives NumPy's answer on all 16,853 cases compared, and all 34 test files pass.
- In a browser, narry's default backend / wrapped / numpy-ts alone, nanoseconds an item, lower is better: product of 100 by 100, 1.73 / 0.18 / 0.14; `exp` of a million, 22 / 9.7 / 7.1; `a + b` of a million, 4.1 / 2.7 / 0.99.
- On ten numbers it is up to 7 times slower. Arrays of fewer than 1,000 items use narry's loops, because on very small ones a call of numpy-ts costs more, and its memory comes back late.
- narry's loops read a typed array as if it were a `seq`, so they work on WebAssembly's memory without a copy. Bools are copied. An answer that is an array is copied in once.
- By itself, numpy-ts misses NumPy's answer in 813 of 11,792 cases as it is, and in 877 with its WebAssembly loops at every size. The causes: NaN lost, very large angles, the sign of zero, shifts as wide as the number, hard complex numbers, the order of a sum.
- Two functions also give wrong numbers on views: `astype`, and the product of floats. The referee missed the second; an identity on random tables found it.
- The sum and the sort of floats stay with narry's loops, so they are not faster.
- Memory is one block of 256 MB. The collector does not see what an array holds there, so the block was full after 27 answers of a million items. Then numpy-ts uses JavaScript's memory: the same numbers, 2.71 ns an item instead of 1.21. `dispose` avoids this, but nobody can call it for a narry program.
- For narry: `src/` did not change. A backend of ours in WebAssembly must solve memory first, and the product is the function to want.

## Terms

- Referee: narry's collection of calls with what NumPy answered.
- Typed array: JavaScript's window on a block of memory.
- View: another shape and strides on the same memory.

## Not known

- Firefox and Safari were not tried, and CI does not run this backend.
- Memory was measured only in Node.
- A later version than numpy-ts 1.8.0 may answer differently.

## Links

- `numpyts.nim`, `closeness.txt`, `measured.txt`, `memory.txt`, `checked.txt`, beside this file
- [numpy-ts](https://github.com/dupontcyborg/numpy-ts), by Nicolas Dupont
- [Array libraries in JavaScript](https://pietroppeter.github.io/narry/devlog/array-libraries-in-javascript/)
- [Backends](https://pietroppeter.github.io/narry/backends/)
