<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# How array loops get fast

```yaml
did:
  - {kind: found, part: cpu, what: "Loops over plain rows, and answers written over arrays nobody holds, can bring narry near NumPy's time"}
```

## Point

narry can be about as fast as NumPy on arithmetic with two changes: loops over plain rows, checked once, and answers written over an array that nobody else holds. A prototype of both, in a copy of the library, shows it.

## Facts

Nanoseconds an item, on C, `-d:release`; less is better.

- A million floats, today → prototype (NumPy): `a + b * c` 4.3 → 1.9 (1.6); twelve operations 31 → 8.0 (7.5).
- `a + b` on a thousand: 2.1 → 0.54, 3.8 times faster. One operation on ten items does not gain (about 280 ns a call).
- Two things stop gcc from doing several items at a time: a check at each index, and reading through a reference. Removing only one is not enough: 1.2 with both, 0.19 with neither.
- AVX-512 saves a third of `a + b` in the nearest cache, nothing on larger arrays. `exp` is different: narry 5.5, NumPy 3.8 with its baseline instructions, 0.78 with AVX-512.
- Others avoid the temporary in three ways. Reuse: NumPy, ndarray, Lean, Koka. Blocks: NumExpr, MonetDB/X100. One joined loop: Eigen, Julia, Laser when compiled; XLA, PyTorch when run.
- Twelve operations by hand, a million floats: new arrays 16, reuse 8.1, blocks of 1024 3.2, joined 1.4. By hand in a browser, reuse is a little faster than blocks.
- Reuse: an operator takes its operands as `sink` and asks the count of references. Thirteen cases gave right numbers on Nim 2 and Nimony. They miss `maximum(t, t + a)`, which gives wrong numbers on Nim 2.
- JavaScript keeps no count, so nothing is reused there.
- In a browser typed arrays and WebAssembly gain little on a million floats; WebAssembly pays off for bytes. Bytes added through BigInt take 40, straight 1.9.

## Proposed (decision 0054; Pietro said yes, 25 December 2026)

1. Loops over plain rows, checked once in every build.
2. Operators write over an operand nobody else holds.
3. `+=` in place.
4. Blocks of 1024 for the backend that records.

Not now: a loop written by a macro, vector instructions by hand, typed arrays or WebAssembly in the reference backend, threads.

## Terms

- Temporary: the array made for `b * c` in `a + b * c`.
- Plain row: the address of the numbers, taken once before the loop.
- Joined loop: one loop for several operations.

## Not known

- The prototype was not built with Nimony or for JavaScript. Only gcc, one Intel processor and Chromium. Threads were not measured; what XLA, PyTorch and X100 gain was only read.

## Links

- `one_loop.nim`, `chains.nim`, `reuse.nim`, `prototype.diff`, `measure.sh`, `measured.json`, here
- [What does `a + b * c` cost?](https://pietroppeter.github.io/narry/devlog/what-does-a-plus-b-times-c-cost/)
- [An array nobody can name](https://pietroppeter.github.io/narry/devlog/an-array-nobody-can-name/)
- [NumPy's `temp_elide.c`](https://github.com/numpy/numpy/blob/v2.5.5/numpy/_core/src/multiarray/temp_elide.c)
