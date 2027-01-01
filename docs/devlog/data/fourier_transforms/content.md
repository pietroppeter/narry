<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Fourier transforms

```yaml
did:
  - {kind: added, part: solvers, what: "The fourteen functions of the standard's fft extension, for any length, as exact as NumPy's"}
  - {kind: open, part: solvers, what: "Transforms of many rows are slower than NumPy's"}
```

## Point

narry has the fourteen functions of the Array API standard's `fft` extension, in plain Nim, outside the backends, for any length. They are as exact as NumPy's, and mostly slower, except on short signals when compiled to C.

## Facts

- 2,156 stored cases agree with NumPy on every backend, on Nim, Nimony and JavaScript.
- Exactness, against the definition summed with 80-bit numbers, for lengths 1 to 256 and five up to 1,024: the farthest answer is 3.4 roundings of its largest number away, NumPy's 3.3.
- The tests allow 8 roundings of the largest number of the answer, because every number is a sum over the whole signal.
- Method: Stockham's passes, which cut a length by 4, 2, 3, 5 or an odd prime up to 50. A longer prime uses Bluestein's chirp: a convolution, done with transforms of a length of at least 2n - 1 made of 2, 3 and 5.
- Real signals of even length are folded: even places as real parts, odd places as imaginary ones.
- Up to 16 signals go through the passes together, so a C compiler can do several numbers at a time. A signal has the same bits alone and among others.
- Nanoseconds a number, less is better (Nim 2 with gcc, NumPy, JavaScript in Node), one thread: complex `fft` of 8: 87.7, 291, 358; of 1,024: 10.1, 8.3, 56; of a million: 33.2, 22.6, 89; 125 rows of 512: 8.4, 2.7, 34; `rfft` of those rows: 3.9, 1.4, 19; `rfftn` of 512 by 512: 7.9, 3.8, 27.
- Many signals along rows is the widest gap: 1.6 of the 8.4 ns copy numbers out of the backend and back.
- Three gains found by timing. Reading four signals at a time, not 16, avoids clashes in the cache: a quarter faster. Telling gcc that rows do not overlap (`noalias`), and letting it check more pairs of rows: up to a quarter. One copy fewer in JavaScript: nearly half the time.
- `fftn(x, axes, s)` has `axes` before `s`; NumPy has `s` first. With NumPy's order, `fftn(x, axes = [1, 2])` stops Nimony's compiler. Pietro chose `axes` first on 26 December 2026. An axis named twice fails; NumPy transforms it twice.

## Terms

- Rounding: the relative precision of a float, 2.2e-16.
- Pass: one walk over the signal that cuts it by a small factor.
- Chirp: a wave whose pitch keeps rising.

## Not known

- Why NumPy's transforms of many rows are faster. Perhaps the number of passes: a pass that cuts in eight would make 512 take three, not five. Not tried.
- An ARM processor, `float32` beyond NumPy's cases, signals longer than a million.

## Links

- [Decision 0103](https://pietroppeter.github.io/narry/decisions/)
- `src/narry/fourier.nim`, `src/narry/waves.nim`, `tests/test_fourier.nim`
- `measure.sh`, `speed.json`, `accuracy.py`, `accuracy.json`
