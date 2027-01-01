<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# QR, eigenvalues and singular values

```yaml
did:
  - {kind: added, part: solvers, what: "qr, eigh, eigvalsh, svd, svdvals, pinv and matrixRank, in plain Nim, right on 128 hard tables"}
```

## Point

narry has `qr`, `eigh`, `eigvalsh`, `svd`, `svdvals`, `pinv` and `matrixRank`, in plain Nim, written once for every backend, for Nim 2, Nimony and JavaScript. Right on hard tables, slower than NumPy on large. True of 25 December 2026.

## Facts

- All 128 hard tables pass the judge on the three targets. The farthest answer is 3.1 roundings from perfect; the limit is 30. The 2 tables that NumPy's `svd` refuses (a NaN, an infinity) are refused.
- `pinv` and `matrixRank` have one right answer and agree with NumPy's on 22 tables each. Three tables with a value close to the limit are left out.
- LAPACK is not called: narry follows its routines without blocks. Mirrors leave two or three diagonals, then small turns, which mix two rows, remove the numbers beside the main one. `qr` is the mirrors alone.
- A number beside the diagonal counts as nothing beside the largest of the table, or beside its two neighbours. With the first question alone the walk never ended on one table.
- Each table is first divided by a power of two, so that squares do not overflow, and a NaN is looked for, because a walk would never end on it.
- Time over NumPy's, one thread (under 1, narry is faster): with 10 columns 0.2 to 0.8; with 200, `svd` 2.4, `eigh` 2.4, `qr` 2.5. LAPACK applies mirrors in blocks and uses divide and conquer for the vectors; ours does neither.
- Nimony takes about what Nim 2 takes. JavaScript takes 4.5 times as long as C for `svd` at 200 columns.
- The first version in JavaScript took 10 times as long for that `svd`. Nim copies a seq assigned from a call through one function for every type, so the engine kept floats as objects, slower in a loop. `hand` gives an array on without a copy. Without index checks, on C `qr` went from 4.6 to 2.5 times NumPy's time.
- The sign of a vector is left as it falls (decision 0092). The parts keep the standard's capitals, `svd(x).U` (decision 0097; Pietro agreed the day after).
- `matrixNorm` now has `2`, `-2` and `"nuc"`, within 8 units in the last place of NumPy's.

## Terms

- Singular values: how much a table stretches along each axis, between two turns.
- Mirror: a reflection that empties a column but for one number.
- Rounding: the epsilon of the dtype, times the number of rows or columns, times how large the table's numbers are (1 where vectors are checked for right angles).

## Not known

- Why NumPy is slower on small tables: probably the way to LAPACK and back, not measured.

## Links

- `run.json`, `first_run.json` and `judged.nim`, beside this file
- [When are two decompositions the same?](https://pietroppeter.github.io/narry/devlog/when-two-decompositions-are-the-same/), the judge and the hard tables
- [What to borrow for speed](https://pietroppeter.github.io/narry/devlog/what-to-borrow-for-speed/)
