<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Our loops in WebAssembly

```yaml
did:
  - {kind: found, part: cpu, what: "Compiled to WebAssembly the CPU backend is right and much faster in a page, but memory there is freed too late"}
```

## Point

narry's own CPU backend, compiled to WebAssembly and called from JavaScript, gives NumPy's answers on all but one compared call and is much faster than the JavaScript of today. But arrays that live in WebAssembly are freed too late, and a long loop runs out of memory. So the proposal: no new backend, and a page's CPU backend carries two loops, the matrix product and the sort, copying the numbers in and out.

## Facts

- The whole library is 1.3 MB (224 KB to download).
- Right answers (checked in Node): 1 error in 19,311 cases of the referee (a norm of huge numbers); 40 of 42 test files pass. The causes are in musl's `pow` and in the last digit of the absolute value of a complex number.
- Corrected: `acosh` of a number below -1 is NaN with every C library.
- Times, Chromium, nanoseconds an item, less is better, today and with the numbers living in WebAssembly: product 300 × 300, 1.49 and 0.13 (11 times faster); sort of 100,000, 147 and 35 (4.2 times); `exp` of a million, 21 and 4.1 (5.1 times).
- Vector instructions: that product 2.6 times faster than without.
- numpy-ts takes 0.13 for that product and 58 for that sort. On 100 × 100 it is faster than ours (0.12 against 0.18).
- An addition of ten numbers is slower than today: about 430 ns a call against 290.
- With a copy in and out, an addition of a million numbers is 2.5 times slower than today, the product of 300 × 300 is 7.5 times faster.
- Memory (Node): adding arrays of a million numbers in one loop gave nothing back and stopped at turn 535, at 4 GB. With a pause after each turn: 496 MB; given back by hand: 23 MB.
- Cause: the collector does not see the 8 MB behind a small JavaScript object, and reports only when the program pauses.
- The two loops alone are 1,532 bytes, carried in the program as text. Copied in and out: product of 300 × 300 7.6 times faster than today, sort of 100,000 3.3 times, with the same bits as narry's plain loops. The size from which it pays is not chosen yet.
- `exp` is left out: its last digit would depend on where it is computed.

## Terms

- WebAssembly: a compact language of browsers that C and Nim compile to, with vector instructions and a memory of its own.
- Backend: the part of narry that holds the numbers and computes.
- Referee: calls with NumPy's answers.

## Not known

- Times in Firefox and Safari.
- How much a whole program gains (`solve`, `eigh`, `svd`).

## Links

- Decision 0119 (Pietro accepted it on 26 December 2026), In a page, the heavy loops come along in WebAssembly
- numpy-ts as a backend for narry
- numpy-ts by Nicolas Dupont, version 1.8.0
