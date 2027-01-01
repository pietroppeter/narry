<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A write that is not lost

```yaml
did:
  - {kind: added, part: typed, what: "An array of bools or of positions goes between the brackets, to read and to write"}
  - {kind: added, part: typed, what: "A write into a copy that cannot be carried back fails"}
```

## Point

An array can stand between the brackets of another: a mask of bools or a list of positions. `a[mask] += 1` changes `a`, though what a mask reads is a copy, and a write that cannot be carried back fails instead of being lost. True of 25 December 2026.

## Facts

- In Python the language reads `a[m]`, adds, and writes back. In Nim `+=` is a plain procedure and would change only the copy.
- So `+=` looks at how its left side is written. On Nim 2 a macro turns `a[m] += x` into `updatePart`, which reads the part once, computes, and writes it once. On Nimony a plugin does the same, because a macro there is not safe in a library.
- On Nimony the plugin has to be the operator itself, and a last parameter with a default value tells it which operator it is.
- `a[m][0] = 1` runs in NumPy and changes nothing. In narry it fails. Not caught: a copy handed on by a user's own procedure, `same(a[m]) += 1`.
- Two lists have names: `t.pointsAt(rows, cols)` for pairs, `t.blockAt(rows, cols)` for a block. Plain brackets with two lists fail. This is Pietro's answer (decision 0048); he also accepted the rule that a write changes the array or fails (decision 0053).
- Reading is `take` at a list of positions. Writing is a new request, `scatter`. One value through a mask is another, `writeWhere`, because a backend that records can answer it as `where(mask, value, a)`.
- On the tape, a part read before a write failed when used after it, and positions could not be written.
- The referee has 1,226 new cases, 12,904 in all. The CPU backend passes all; the tape passes the 11,706 it can answer.
- Twenty formulas of scikit-learn and SciPy are written with these brackets.
- Time for a million `float64` on C, in ms, narry against NumPy (less is better): `big < 0` 2.4 and 0.3; `big[k]` 24.5 and 6.1; `w[k] = 0` 8.1 and 5.3; `w[k] += 1` 51.3 and 12.0; positions in random order 11.1 and 2.9. NumPy is faster on every line. A mask is made into a list of positions, and `w[k] += 1` does that twice.
- Indexing without an array costs about what it did before.

## Terms

- Mask: an array of bools; it picks the items where it is true.
- View: a way to read the same numbers. Copy: numbers of its own.
- Tape: the backend that writes operations down and computes later.
- Request: one of the few operations the library asks of a backend.

## Not known

- The times on JavaScript.

## Links

- `timings.tsv`, `referee.txt`, `bench.nim` and `bench_numpy.py`, beside this file
- [An array between the brackets](https://pietroppeter.github.io/narry/devlog/indexing-with-masks/), the research
- [Decisions](https://pietroppeter.github.io/narry/decisions/) 0048 and 0053
