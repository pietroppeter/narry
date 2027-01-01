<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The first thirty functions

```yaml
did:
  - {kind: added, part: functions, what: "The first 44 names, written once from fourteen requests"}
  - {kind: added, part: cpu, what: "Floats are added in NumPy's order"}
```

## Point

On 24 December 2026 narry got 44 new names, most of them chosen by how many of 44 Python libraries use them, with what a logistic regression needs. They are written once, from fourteen basic requests that each backend answers. The hard part was to add floats in exactly NumPy's order.

## Facts

- Of the first 75 names of the ranking, 41 were built in this step, 23 were there, 7 are outside the Array API standard and 4 wait (`newaxis`, `finfo`, `tile`, `argmax`).
- The referee compared 4,897 cases, 68,982 values, with NumPy 2.5.5 on both backends and found no error. The targets are Nim 2, Nimony and JavaScript.
- `mean` is a sum and a division, `stack` a reshape and a join, `diff` two slices and a subtraction. So a new backend writes the requests and gets every function.
- A sum of floats depends on the order of the additions. NumPy adds in pairs, along the axis with the smallest stride first. When summed rows do not follow each other in memory, it first copies them into a row of up to 8,192 items.
- That last rule was found by experiment, with a model in Python: without it, 326 of 2,915 random views differ from NumPy; with it, none, and none of 59 bigger cases.
- `matmul` of floats is the one new thing not compared bit for bit, because NumPy's own answer changes with the machine: 82 values differ, by at most 2 units in the last place; 4 are allowed.
- narry's choices: `uniqueValues` is sorted, `empty` holds zeros, `sort` returns a new array.
- The tape backend now records every request and runs on the CPU backend. `nonzero`, `uniqueValues` and `repeat` with an array of counts cannot be recorded, because the shape of their answer depends on the numbers.
- Nimony does not match a concept's requirement with a `seq[Self]` parameter, so `join` is in no concept.
- A small logistic regression on twelve flowers runs on the page.
- Pietro decided on brackets: Nim's syntax and meaning, `..` with its end, `^1` for the last, `_` for a whole axis.

## Terms

- **Request**: a basic operation that a backend must answer.
- **Concept**: a list of procedures that a type must have, checked when compiling.
- **Tape**: a backend that writes operations down and computes when the numbers are read.
- **Folded axis**: one that is summed over.
- **Referee**: the program that compares narry with NumPy.

## Not known

- How fast the new functions are: nothing was timed.
- Whether NumPy adds in the same order on another machine than ours (x86-64).

## Links

- [Where arrays are used](https://pietroppeter.github.io/narry/devlog/where-arrays-are-used/), the ranking
- [The reference CPU backend](https://pietroppeter.github.io/narry/devlog/the-reference-cpu-backend/), the step before
- `summation.py`, `list.py`, `brackets.nim`, `referee.txt`
- Decisions 0004, 0009, 0018, 0025, 0026, 0027
