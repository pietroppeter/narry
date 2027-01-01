<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Solving a system by halves

```yaml
did:
  - {kind: added, part: solvers, what: "solve, inv, det, slogdet and cholesky, which complete the standard's linear algebra"}
```

## Point

narry, an array library for Nim, has `solve`, `inv`, `det`, `slogdet` and `cholesky`, in plain Nim, and with them the whole linear algebra extension of the standard. A table is cut in two until 16 columns are left, so most of the work of a large table is the library's own matrix product. True of 26 December 2026.

## Facts

- Times NumPy's time, one thread, 200 equations (less is better): `solve` 3.2, `inv` 1.8, `cholesky` 5.0, so NumPy is faster. With 10 equations 0.4, 0.4 and 0.5, so narry is. Pietro had accepted three to five times.
- 6309 equations, the largest system in scikit-learn's examples, take 6.8 seconds; NumPy was not timed on it. All times are from a cloud machine, with Nim 2.
- Share of the elimination's multiplications done by the product: none with 50 equations, 84 in 100 with 200, 97 with 1000. Below 20,000 multiplications the solver does a product itself, to save copies.
- The four steps: the left half becomes two triangles by the same steps; the block beside it is solved; L times U is taken from the rest; the rest goes through the same steps.
- Then the table, with its rows in the new order, is L times U: L y = b is solved from the top, U x = y from the bottom.
- The row with the largest number of a column is brought up before dividing. Without it, a first number of 1e-20 gives a wrong `x`.
- `cholesky` does half the multiplications, and fails when an eigenvalue of the symmetric table is not above zero.
- All 156 hard tables pass. An answer is put back (into the equations, or for `cholesky` as L times its transpose) and the difference counted in roundings; a determinant is compared with the exact one, from fractions. The farthest answer is 1.2 roundings away, the limit is 30.
- `det` multiplies the diagonal and keeps the power of two apart; NumPy adds logarithms. narry is nearer to the exact value 11 times of 46, NumPy 4.
- The table 1 to 9 has no inverse, but narry's `solve` answers with numbers near 1e16, because the last divisor is a rounding error. NumPy refuses it here, and answers when OpenBLAS works as on an older processor. `matrixRank` says 2.
- Filling a hole of 377 pixels with means of neighbours is one system of 377 equations; repeating the means takes 1045 turns.
- `inv` is 8.2 times faster than the inverse of Falkoff and Iverson's paper of 1967 on 200 columns.

## Terms

- Hard tables: a collection made to trip a solver.
- Rounding: size of the table × size of the answer × rows × epsilon.

## Not known

- Times on other machines, and systems larger than 6309 equations.

## Links

- `run.json`, `measured.json`, `work.nim` and `judged.nim`, beside this file; the solver is `systems_that_day.nim` there, now `src/narry/systems.nim`
- [What to borrow for speed](https://pietroppeter.github.io/narry/devlog/what-to-borrow-for-speed/)
- [Healing a picture](https://pietroppeter.github.io/narry/devlog/heal-a-picture/)
