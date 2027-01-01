<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Complex arrays

```yaml
did:
  - {kind: added, part: words, what: "Arrays of complex64 and complex128, with NumPy's bits"}
```

## Point

narry has arrays of `complex64` and `complex128`, on Nim 2, on Nimony and in JavaScript. The arithmetic gives NumPy's bits, `real` and `imag` are views, and complex numbers have no order. 25 December 2026.

## Facts

- An imaginary number is typed `2'j`, Python's `2j`. One number is a `Complex[float]` of Nim's `std/complex`, but it is computed with the arithmetic of the arrays, which is NumPy's.
- A complex array keeps its numbers in the float buffer a real array has: real, imaginary, real, imaginary. So `real(z)` and `imag(z)` step by two over it and copy nothing, and adding, copying or joining use the loops for floats on one more axis of length 2.
- A quotient first divides by the larger part of the divisor, as NumPy does, because the textbook's way squares it, and 1e200 squared is infinite.
- The sign of a zero is part of an answer: it says on which side of a cut a number is.
- The mean of a `complex64` array is divided in `complex128`, as in NumPy. A sum keeps four running totals for each part, where a real sum has eight.
- 1,163 new cases of NumPy agree: the arithmetic to the bit, the functions within a few epsilons of the size of the number. 52 rows of the coverage map went to done with this step (179 of 226 are done that day).
- NumPy's product changes with the processor, so the cases come from a NumPy with the fused multiply-add turned off.
- `z < w`, `max(z)`, `sort(z)`, the `unique` functions, `isin`, `searchsorted` and a cast to a real dtype fail. Pietro said yes to this and to `2'j`, on 25 December 2026.
- In a browser (headless Chromium), making an object for each number cost most of the time. With loops on the plain floats, a product went from 300 ns a number to 17.6.
- On C, products, sums of two arrays, quotients and functions take 1.3 to 2.0 times NumPy's time, the sum of an array 5.2 and `abs` 4.4.
- A Mandelbrot picture (300 by 400 points, 50 turns), in ns a point, less is better: with one complex array 984 on C, 6,249 in a browser, 244 in NumPy; with two real arrays 1,001, 9,383 and 436.

## Terms

- Referee: the tool that compares narry with stored answers of NumPy's.
- Cut: the line where a function such as `sqrt` jumps from one answer to another.
- Epsilon: the gap between 1 and the next float.

## Not known

- Whether the bits are the same on an ARM processor.
- The speed on Nimony.
- That NumPy's wheels use the C library's `exp` is a guess.

## Links

- `measured.json`, `before.json`, `referee.txt` and `mandelbrot.nim`, here
- [Complex numbers, for two compilers and a browser](https://pietroppeter.github.io/narry/devlog/complex-numbers/), the research
- [Decisions](https://pietroppeter.github.io/narry/decisions/) 0052 and 0056
