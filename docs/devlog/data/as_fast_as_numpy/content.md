<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Is narry as fast as NumPy?

```yaml
did:
  - {kind: added, part: bench, what: "The benchmark: 176 operations timed beside NumPy"}
  - {kind: found, part: cpu, what: "narry is mostly faster than NumPy on ten numbers, and often even or slower on a million"}
```

## Point

176 operations timed beside NumPy (one thread each). On ten items narry is mostly faster, on a million often even and often slower. The largest single reason to be slower is vector instructions; one large loss was a missing `inline` of ours.

## Facts

Ratios are narry's time over NumPy's, so less than 1 means narry is faster. Even is within 1.25.

- 10 items: 158 faster, 10 even, 8 slower, typical 0.53. 1,000: 71, 40, 65, typical 1.1. A million: 17, 83, 76, typical 1.8.
- On ten items the price is the call: `a + b` takes 169 ns, 298 in NumPy, which is called from Python.
- On a million, `+ - * /` and `sum(a)` are even, because both wait for memory.
- Faster on a million: tables with rows of ten (`sum(t, axis = 1)` 2.4 times), `a[m]` 2.9 times (no test to guess), `cumulativeSum` 3.9 times (reason not looked for).
- NumPy picks the widest vector instructions when it starts; narry is compiled once for any processor. With NumPy's newest ones off, `exp` goes from 5.7 to 1.2 and `sinh` from 14 to 1.1; `tanh` stays at 1.96. Sorting goes from 14 to 1.4 only with the oldest ones.
- Matrix product, side 400: NumPy is 5.8 times faster on one thread, 16 times with four.
- A build for newer processors (vectors of four) halves `floor`, and does not help `exp`.
- `single`, which rounds to `float32`, is in another C file on Nim 2, so each item waited for a call. With `{.inline.}` the `float32` product of side 100 goes from 2.0 to 0.068 ns, 29 times faster (NumPy 0.014).
- `sqrt(a)` goes from 1.6 to 0.84 ns with a loop for items that follow each other (NumPy 0.81). `sqrt` of `float32` lost with it. This loop and `inline` were only tried here.
- Slow for reasons read in our code, not timed: `repeat` 29, `round` 22, `all` 18, `arange` 12, `nonzero` 9.2.
- Typical ratio at 10, 1,000 and a million: Nimony 0.38, 1.0, 2.0; JavaScript 1.1, 7.0, 13. In JavaScript `int64` `i + j` is 59, `a + b` 5.9.
- Nimony is much slower than Nim 2 at `a // b` and `abs(s)`.

## Terms

- Vector instruction: one instruction that computes several numbers.
- Typical: the geometric mean of the ratios.
- Cache: the small fast memory of a processor, here 48 KB and 2 MB a core.

## Not known

Processors of Apple or of a phone; why the running sum is faster; memory used. A shared machine: the middle case moved by 51% between passes, so the fastest round counts.

## Links

- `bench.json`, `first.json`, `reasons.json`, `reasons.sh`, `masks.nim`, `masks.py`, here
- [Benchmark](https://pietroppeter.github.io/narry/benchmark/)
- [Every loop over plain rows](https://pietroppeter.github.io/narry/devlog/every-loop-over-plain-rows/)
- [How array loops get fast](https://pietroppeter.github.io/narry/devlog/how-array-loops-get-fast/)
- [The price of a small array](https://pietroppeter.github.io/narry/devlog/the-price-of-a-small-array/)
