<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Two machines, one benchmark

```yaml
did:
  - {kind: found, part: bench, what: "A gap with NumPy measured on one machine is not a fact about the library"}
```

## Point

The same benchmark, narry beside NumPy, on a cloud machine with an Intel processor and on a Mac (M3 Pro). On a million items narry goes from 1.8 times NumPy's time in the cloud to the same time on the Mac. A gap measured on one machine is not a fact about the library. True of 25 December 2026: later posts mended several of the slow loops.

## Facts

- Times are a multiple of NumPy's, on one thread; below 1 narry is faster. "Even" is within a factor of 1.25.
- 176 operations on a million items: cloud 18 faster, 83 even, 75 slower; Mac 70, 61, 45. On ten items the typical time is 0.54 (cloud) and 0.65 (Mac).
- 22 mathematical functions (`exp`, `asin`, `sinh`...) make 38% of the change. In the cloud NumPy uses Intel's newest vector instructions; without them, and on the Mac, nearly all of these functions are even.
- `float32`: `f + g` takes 6.9 times NumPy's time on the Mac, because each number waits for a call to a procedure without `inline`. With `inline` it takes 0.11 ns instead of 0.79, as in NumPy; tried that day, not yet in the library.
- On the Mac simple arithmetic is faster in narry at a million items (`a + b` 0.21 ns against 0.42). `a + b` is about even at 10,000 and slower at 10 million (1.3 against 0.57).
- Arraymancer as narry's backend, beside narry's CPU backend, one thread, `float64` product of side 400: 3.2 times faster in the cloud, 2.6 times slower on the Mac. Its fast kernels are for Intel's and AMD's processors only.
- On the Mac NumPy's product comes from Apple's library Accelerate: 23 times faster than ours, against 4.8 times in the cloud.
- Slow on both machines: `round`, `any`, `all`, `arange`, `repeat`, `nonzero`, sorting, `conj`, the `float32` sum. Slow mostly on the Mac: `max`, `min`, `signbit`.
- Processor and C compiler change together, so we cannot always say which did it.
- Every answer was NumPy's on both machines.

## Terms

- Arraymancer: an array library for Nim.
- Backend: the part of narry that stores the arrays and computes with them.
- Kernel: the innermost piece of a matrix product.
- Typical time: the geometric mean over the 176 operations.

## Not known

- Why NumPy is slower on large answers on the Mac. Our guess: it pays for fresh memory each time, and narry reuses the piece it has just freed. Not tested.
- Why narry is slower than NumPy at 10 million items there, and why `max` and `signbit` are slow there.
- Arraymancer with threads on a Mac.

## Links

- `cloud.json`, `mac.json` and `reasons_mac.json`, beside this file
- [Is narry as fast as NumPy?](https://pietroppeter.github.io/narry/devlog/as-fast-as-numpy/), how the timing is done
- [Arraymancer as a backend](https://pietroppeter.github.io/narry/devlog/arraymancer-as-a-backend/)
- [Benchmark](https://pietroppeter.github.io/narry/benchmark/)
