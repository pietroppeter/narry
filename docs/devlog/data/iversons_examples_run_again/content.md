<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Iverson's examples, run again

```yaml
did:
  - {kind: found, part: typed, what: "24 one-line APL programs of Iverson's lecture written in narry give the lecture's answers"}
```

## Point

Kenneth Iverson's Turing lecture of 1979 is a chain of one-line APL programs with their answers printed, and he hoped that others would treat the same topics in other languages. We wrote 24 of them in narry, and every answer agrees with the lecture's.

## Facts

- 11 examples are the same line with other signs. 7 need one more idea, a table of every pair, which narry writes with `newaxis` and broadcasting. 6 take another road.
- Some take another road because APL's reductions, running reductions and matrix products accept any function, and narry, like the Array API standard, has a fixed list; others because factorials, binomials, or a roll with a shift for each row are missing. For a matrix product, broadcasting can do the same and costs memory: shortest roads between 100 towns first build a table of a million numbers.
- APL lists start from 1. The lecture writes `⍳` 178 times (a few of them with its other meaning, to look up a position), and 61 times puts `¯1+` before it to start from 0.
- A chart compares the length of the programs in words, our own rough measure.
- narry had no matrix inverse on that day. The Gauss-Jordan program from the APL\360 paper of 1967, translated line by line, inverts a Hilbert matrix of 4 by 4: the matrix times its inverse is the identity to within 1e-10.
- Kerner's method finds the roots of a polynomial from four guesses. narry ends with 7, 5, 2, 3, in the order the lecture prints.
- Running the lines found three errors in the web copies: a digit and a number in the lecture, both right in the printed pages, and a multiplication in the paper of 1967 that should be a division.
- For narry: `src/` does not change. The user guide shows the table of every pair. Factorials and binomials are missing and are not in the standard. No operators that take functions, because a backend could not run a function it does not know.

## Terms

- `⍳5`: the list 1 2 3 4 5. `+/`: a sum. `+\`: a running sum.
- Outer product: every item of one list with every item of another, with any function.
- Inner product: two functions, as in `p+.×q`, which is `sum(p * q)`.
- Reference backend: the part of narry that stores the numbers and computes. The other backend, the tape, records operations and computes later.

## Not known

- Whether the wrong sign is in the printed report of 1967: it was not seen in print.
- The APL lines were not run.
- Not translated: permutations, graphs, and the proofs of section 4.

## Links

- `iverson.nim`, `examples.nim`, `check.nim`, `rec.apl`, beside this file
- [Notation as a Tool of Thought](https://www.jsoftware.com/papers/tot.htm)
- [The APL\360 Terminal System](https://www.jsoftware.com/papers/APL360TerminalSystem.htm)
- [The first arrays](https://pietroppeter.github.io/narry/devlog/the-first-arrays/)
