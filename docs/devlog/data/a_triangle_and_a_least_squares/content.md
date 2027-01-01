<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A triangle, and the answer that misses least

```yaml
did:
  - {kind: added, part: examples, what: "solveTriangular, choSolve and lstsq, right to the last digits"}
  - {kind: found, part: solvers, what: "Solving a triangle is slow outside the library, so it should move in"}
```

## Point

SciPy's `solve_triangular`, `cho_solve` and `lstsq`, which scikit-learn calls and the Array API standard lacks, written with narry as a user would. All are right to the last digits. `lstsq` loses nothing outside the library; the two that solve triangles are slow there, so the post proposes to put them in narry, and Pietro said yes. True of 26 December 2026.

## Facts

- 53 cases on Nim 2, Nimony and JavaScript, compared with exact answers made with 120 digits. The farthest is 0.80 roundings away (SciPy: 0.90), where 1 is what one rounding of the given numbers can do. One case, a zero on the diagonal, must fail and does.
- A triangle is solved by halves: the first unknowns are found, taken out of the other equations, and a smaller triangle is left.
- Example: a Gaussian process guesses a day's temperature from eight readings; the 194 numbers are scikit-learn's to 13 decimals.
- `solve(tril(a), b)` is wrong on some triangles. For 0.001 x = 0.001 and x + 0.001 y = 1e18 it says x = 0, not 1, because it divides by the largest number of a column first. Going down the rows keeps every unknown.
- A mix, `solve` for the last 16 rows, was 6.4 times faster with 200 equations, and 4 million roundings wrong on one hard triangle.
- `lstsq` is a dozen lines on `svd`. The normal equations are faster and lose twice as many digits: with 9 powers of t, 1 digit right against 6.
- `lstsq` gives the orbit of Ceres that an earlier post found with `pinv`.
- Microseconds with 200 equations, one thread, less is better: a triangle 634 (SciPy 23), from a Cholesky factor 1062 (SciPy 65), `solve` from the start 792, the solver inside the library 11. So outside the library, keeping the factor gains nothing until there are several hundred equations. The cost is small arrays, about 3 microseconds for each unknown, not arithmetic.
- `lstsq` beside SciPy's time: 0.4 (20 by 3), 0.6 (100 by 5), 5.0 (1000 by 20). A `qr` first would take 0.64 of `svd`'s time at 1000 by 20.
- Decision 0111, accepted 26 December 2026: `solveTriangular` and `choSolve` join narry, `lstsq` stays an example. The other way was to leave them outside, right and slow.

## Terms

- Cholesky factor: the triangle L for which `L ∙ L.T` is the table.
- Least squares: the numbers whose misses, squared and added up, are least.
- `svd`: the singular value decomposition, the directions a table stretches along, and by how much.

## Not known

- Times on Nimony, and on other machines than the cloud one, whose processor was not written down.

## Links

- `ways.nim`, `ways.txt`, `times.json`, `theirs.py`, beside this file; `examples/scipy/linalg.nim`
- [Decision 0111](https://pietroppeter.github.io/narry/decisions/#0111-solving-with-a-triangle-joins-the-library)
- [Solving a system by halves](https://pietroppeter.github.io/narry/devlog/solving-a-system-by-halves/)
