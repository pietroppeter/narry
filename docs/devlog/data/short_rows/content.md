<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Short rows

```yaml
did:
  - {kind: faster, part: cpu, what: "max along many short rows: rows of two take 0.59 ns a number in place of 5.48"}
  - {kind: faster, part: cpu, what: "In JavaScript products and sums of float32 and of small whole numbers no longer fall far behind float64"}
```

## Point

`max(z, axis = 1)` on many short rows was slow on C because a processor guessed the answer of an `if` at every number, and was often wrong. The new loop takes a number of each of 128 rows in turn: nothing to guess. In JavaScript, products and sums of `float32` and of whole numbers of up to 32 bits no longer fall far behind `float64`. The bits are the same.

## Facts

Times are nanoseconds a number, lower is better; C is gcc, JavaScript is Node, on an Intel Xeon in the cloud.

- `max(z, axis = 1)`, `float64`: rows of two 5.48 before, 0.59 after; rows of ten 2.12 and 0.54, NumPy 3.44; rows of 200 0.56 and 0.43 (NumPy 0.46).
- The sign of a guess is a time that depends on the numbers. Rows of ten: random 1.99, sorted 1.10 with the old loop; 0.55 and 0.52 with the new one.
- In the new loop C compares two or four numbers in one instruction. Each row still meets its numbers in order, so NaN and the two zeros come out as before. Rows of 32 numbers or more keep the old loop, which has eight running answers.
- A plain loop from row to row replaced a counter for any number of axes: the sum of rows of ten takes 0.45, before 0.72.
- JavaScript: Nim writes each operation into the loop for every dtype, because an engine puts only so many small procedures into one function. A product of `float32` tables takes 1.41 a multiplication, before 11.37.
- JavaScript: up to a million whole numbers of at most 32 bits are added in a float, exactly, and then once into the 64-bit BigInt. `sum` of `int32` takes 1.02, before 18.87.
- The first version gave the loop from row to row to every operation: `-a` on 1,000 numbers took three times as long and the root of `float32` twice, because gcc stopped computing several at once. On C only largest, smallest and sum of floats keep it.
- A fit of ten classes and 10,000 rows of 64 `float64`: 71 ms on C, before 76; 329 ms in JavaScript, before 338.
- Operations that were not meant to change: at most about 15% slower with clang and JavaScript; with gcc about a fifth on floats in this run, up to a third.

## Terms

- Guess: a processor starts instructions before it knows which way an `if` goes; a wrong guess throws away about fifteen steps.
- BigInt: JavaScript's integer of any size.
- `eachRun`: the plain loop from row to row (`buffers.nim`).

## Not known

- Why gcc's float operations were slower with the new library in this run: their loops did not change.
- The times on a Mac, and a fit in `float32` in a browser.

## Links

- [Where a fit spends its time](https://pietroppeter.github.io/narry/devlog/where-a-fit-spends-its-time/)
- `tests/test_short_rows.nim`, `measure.sh`, `measured.json`, `guess.txt`
