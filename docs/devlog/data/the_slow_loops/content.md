<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The slow loops, one reason each

```yaml
did:
  - {kind: faster, part: cpu, what: "Six causes of slow loops are gone: the typical operation on a million numbers went from 1.8 to 1.5 times NumPy's time"}
```

## Point

Six reasons made operations slow, each mended in plain Nim, with the same bits. On a million items the typical operation went from 1.8 to 1.5 times NumPy's time; 75 operations were slower than NumPy, now 58.

## Facts

Nanoseconds an item, a million items, Nim 2 with gcc 13 on the cloud machine, lower is better: before, after, NumPy.

- A call in the loop. `single`, which rounds to `float32`, was in another C file, so each number waited for a call. With `{.inline.}`: `sum(f)` 1.1, 0.14, 0.18; the product of two tables of side 400 1.9, 0.071, 0.013. Nimony did not have the problem.
- A choice in the loop. A processor guesses each `if`. `round` now adds 2 to the 52 and takes it away, which leaves the whole number, half to even: 12, 0.57, 0.56. `copysign` 7.9, 0.84, 0.84; `conj` 12, 1.1, 1.1.
- One item waiting for another. `ones` and `full` copied each item from the one before: `ones` 2.1, 0.28, 0.28.
- Reading on when the answer is known. `any` and `all` now count in blocks of 128 and look between blocks: `any` of only `false` 0.26, 0.067, 0.014.
- A C compiler that does not see bytes in a bool. gcc 13 turns bools around one at a time; as bytes, `1 - x`, many at a time: `not m` 0.22, 0.031, 0.040.
- A list to throw away. `repeat` made a list of positions, now it copies a view with a stride of 0: 43, 4.7, 1.2. `arange` 3.4, 0.84, 0.28: still written twice.
- Nimony gains in the same places, except from `inline`, which it did not need. In JavaScript only work that is no longer done shows: `repeat` 446, 20.
- Slower in the new run, and looked at: sorting 1,000 items on Nimony (same machine code at another address), `signbit` in a browser (put back since), random normal numbers there (the timing program).
- Left out: a loop for `max` that keeps a NaN apart goes from 0.46 to 0.39 with clang and from 0.32 to 1.4 with gcc.
- Largest gaps left: sorting and `exp`.

## Terms

- Even: within a factor of 1.25 of NumPy's time.
- Typical: the geometric mean of the times over NumPy's.
- Stride: the step in memory between two items.

## Not known

- Why NumPy's `any` and `all` are five times faster.
- Why some other timings got worse: the largest is `a + b` on ten million items in a browser, 10 to 37.
- The Mac's times after this step.
- Small differences mean nothing: from pass to pass half of the operations moved by up to 31% (first run) and 7% (second).

## Links

- [Is narry as fast as NumPy?](https://pietroppeter.github.io/narry/devlog/as-fast-as-numpy/), [Two machines, one benchmark](https://pietroppeter.github.io/narry/devlog/two-machines-one-benchmark/)
- `before.json`, `after.json`, `tried.json`, `bools.c`, `two_builds.sh`
