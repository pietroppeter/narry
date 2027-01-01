<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Why arrays?

```yaml
did:
  - {kind: found, part: guide, what: "In Nim, speed is not the reason for an array: do not sell it"}
  - {kind: open, part: cpu, what: "Another way to store numbers in JavaScript, not timed yet"}
```

## Point

In Python the usual reasons for an array, speed and memory, hold. In Nim they mostly do not, because a `seq[float]` is already one block and its loop is compiled. There an array is for four other things: a shape that is always a rectangle, one operation for the whole array, parts without a copy, and numbers that other code accepts.

## Facts

- A million floats in Python: 32.4 MB in a list, 8.0 MB in a NumPy array. Multiplying two: 38.9 ms and 1.1 ms, so NumPy is 35 times faster.
- Summing 2000 by 2000 floats in Nim, in ms (lower is better), seq of seqs then one block:
  - C, row by row 2.3 and 2.5; column by column 25.7 and 8.1.
  - JavaScript, row by row 12.7 and 18.9; column by column 55.0 and 29.5.
- One block is faster by columns, because the next number is a fixed jump ahead in the same block, with no pointer to read first.
- Five explanations, a reason each: VanderPlas (numbers in one block), NumPy's guide (the loop is compiled), van der Walt and others (a part is a view), Iverson and Rougier (one line for the whole array), Harris and others (libraries exchange the same array).
- Julia and Fortran have compiled loops and whole-array operations too, so speed is not the whole answer.
- The example is twelve temperatures: three days, four readings a day. The figure draws them in memory in three layouts and counts the pointers followed.
- A toy array of 81 lines, in whole numbers and two dimensions, runs on the page. It refuses a wrong shape, subtracts with one loop, describes a column as a start, a jump and a count, and C's `qsort` sorts it.
- A `seq` is enough for things that are not numbers, for a row that grows, and for one dimension and a loop.
- For narry: do not sell speed over a seq; make an array from a seq in one call and refuse rows of different lengths; measure a typed array in JavaScript before choosing; keep timings in a file.

## Terms

- Pointer: the address of something elsewhere in memory.
- View: a part of an array that describes the same memory, without a copy.
- Stride: the jump from one item to the next along an axis.
- Typed array: JavaScript's block of plain numbers.
- Nimony: the new Nim compiler. There `xs.add ys` with two seqs does not compile, and `xs & ys` does.

## Not known

- Why one block is slower row by row in JavaScript, and whether a typed array would be faster.
- Not read: Hugunin's paper of 1995 on Numeric, and the Fortran 90 standard.

## Links

- `measured.json`, `grid.nim`, `memory.nim`, beside this file
- [Pictures of an array](https://pietroppeter.github.io/narry/devlog/pictures-of-an-array/)
- [The Array API standard](https://pietroppeter.github.io/narry/devlog/the-array-api-standard/)
