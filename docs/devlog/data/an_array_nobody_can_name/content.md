<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# An array nobody can name

```yaml
did:
  - {kind: faster, part: typed, what: "In a formula such as a + b * c the sum is written over the product, so one array is made and not two"}
  - {kind: found, part: typed, what: "On Nim 2 writing over an operand handed over with sink gave wrong numbers without an error"}
```

## Point

On C and on Nimony, the sum in `a + b * c` is now written over the product, so one array is made and not two. The first way to do it gave wrong numbers without an error on Nim 2, so there only an operand without a name is written over. True of 25 December 2026.

## Facts

- On a million `float64`, C, `-d:release`, nanoseconds an item (less is better): `a + b * c` 2.0, from 5.6, NumPy 1.7; twelve operations 8.2, from 40, NumPy 8.2; `a += b` 0.63, from 5.0.
- The loops now run over plain rows, without a check for each index. The two ends of each run are checked once. The old checks kept the C compiler from doing several items at a time.
- The mistake: operators took operands as `sink` and wrote over one with a single owner. In `maximum(t, t + a)`, Nim 2 lends `t` to `maximum` and gives it to `+` in the same line. A loan is not counted, so `+` wrote over it. Nimony keeps `t`, so there the first way stands.
- The rule on Nim 2: an operand is written over only when it is written as a call (`{call}`), such as `b * c`. The owners are counted as well, because a call can answer with an array that somebody holds.
- What it costs on Nim 2: after `let t = b * c`, `t + a` makes a new array. `t += a` makes none.
- `a += b` computes over `a`. When both share numbers at different places, `b` is copied first.
- The recording backend keeps an array as one step that names the steps it reads, and runs steps 1,024 items at a time. Four generations of the Game of Life take 0.29 ms, from 2,063, when the tape doubled or worse at every turn.
- In a browser only the operators in place make no array. `a + b * c` is 3.8 times faster there, from the loops.
- Not faster: short runs. `table - column` with rows of five is about as before on C and slower on Nimony (4.2 against 2.2 at a thousand items).
- Decision 0058, accepted by Pietro.

## Terms

- `sink`: a parameter that is handed over to the procedure and not lent.
- Run: items at equal steps in memory.
- Tape: the list of operations that the recording backend runs when a number is read.

## Not known

- Whether other versions of Nim than 2.4.4 have the same danger. Only gcc and an Intel processor were tried, and no program with threads.

## Links

- `measured.json`, `tape_growth.txt`, `toy.nim` (the mistake) and `lend.nim` (the attempts), beside this file
- [How array loops get fast](https://pietroppeter.github.io/narry/devlog/how-array-loops-get-fast/), the research
- [Decision 0058](https://pietroppeter.github.io/narry/decisions/#0058-only-an-operand-the-program-cannot-name-is-written-over)
