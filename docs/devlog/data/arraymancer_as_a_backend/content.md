<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Arraymancer as a backend

```yaml
did:
  - {kind: added, part: arraymancer, what: "A backend that keeps its numbers in Arraymancer's tensors, with NumPy's answers"}
```

## Point

A narry array can keep its numbers in an Arraymancer tensor. Every answer is still NumPy's, large matrix products are much faster and every core can be used; on one thread a third of the operations are slower. True of 25 December 2026: later posts changed the speeds, and since 28 December numbers are no longer copied to the CPU backend and back.

## Facts

- An array and a tensor share their numbers in both directions, without a copy (`asTensor`, `fromTensor`).
- Arraymancer does the storage, the loops over floats and `int64`, the threads and the product of floats. narry does what is computed for each number, `sum`, `max` and `min`, and small products. Everything else goes to narry's CPU backend, on a copy.
- Arraymancer's own `sum` is not used: it adds from left to right, NumPy adds in pairs, and the last digits differ.
- Matrix product at side 400, beside narry's CPU backend: 3.0 times faster for `float64` and 34 for `float32` on one thread, 7.6 and 83 on four cores. Most of the 34 was a slow loop of narry's, mended the same day; then 1.5.
- NumPy's `float64` product is still 1.5 times faster on one thread, because it uses wider vector instructions.
- 176 operations on a million items, beside the CPU backend: 11 faster, 105 even, 60 slower, typical time 1.3 times (geometric mean, below 1 is faster). On four cores 89, 45, 42 and 0.65. On ten items 1.8 times, with threads 3.1.
- Slower where numbers are copied (`z * z` 6.6 times) and where they are apart in memory (2.7 times). `sqrt` and `full` are faster, by their loop.
- Mistakes on the way: a C file of 74 MB, a tensor without axes taken as empty, a benchmark that timed the wrong backend, 400 tiny products each prepared on its own.
- It cannot: run on Nimony or JavaScript, have more than 6 axes without `-d:LASER_MAXRANK=8`, use threads with Nim's checks on, compile a product for two float types (so `float32` goes through `float64`), or be fast on an Apple processor.
- Decision 0084, accepted by Pietro: it ships in 0.1.2 inside narry's package. Nothing in narry imports it and narry does not require Arraymancer. The other way was a package of its own.

## Terms

- Backend: the part of narry that holds the numbers and computes with them.
- Request: an operation that narry asks of a backend.
- Nimony: the new Nim compiler.

## Not known

- Why `sign` is 9.4 times slower on one thread.

## Links

- `run.json`, `first_look.json` and `arraymancer_that_day.nim` (the backend of that day), beside this file
- [Is Arraymancer slower than NumPy?](https://pietroppeter.github.io/narry/devlog/is-arraymancer-slower-than-numpy/)
- [Backends](https://pietroppeter.github.io/narry/backends/), how to use it
- [Decisions](https://pietroppeter.github.io/narry/decisions/)
