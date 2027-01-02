<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Eigenvalues that were lost

```yaml
did:
  - {kind: fixed, part: solvers, what: "eig and eigvals are right for tables that mix very large and very small numbers"}
  - {kind: added, part: referee, what: "Hard tables with their exact eigenvalues"}
```

## Point

`eigvals` and `eig` gave wrong eigenvalues, with no error, for some tables that mix very large and very small numbers. They now balance the table first, as LAPACK does under NumPy, and the tests compare with exact eigenvalues. 26 December 2026.

## Facts

- The table of the polynomial with the roots 1 to 20 should have the eigenvalues 1 to 20. narry answered 0 eighteen times and 105 twice. Now each is right within about a tenth, as NumPy's are.
- Two more tables failed: a triangle with 10³⁰ under its diagonal, and a large turn beside a small one. Both are now right.
- The cause is rounding. A float keeps about 16 digits, so 1e19 + 1 is 1e19, and the solver took for zero 18 of the 19 ones that define the polynomial's table, because a rounding of its largest number, 1.4e19, is above 3,000.
- Balancing multiplies a column by a power of two and divides the row of the same number by it, until the two are about the same size. The eigenvalues do not change, and a power of two costs no digit.
- `balance` first sets aside eigenvalues that can be read off, so a triangle is solved exactly.
- It counts the number on the diagonal. Without it, a table that needs nothing can be spoiled (James, Langou and Lowery, 2014).
- What counts as zero is now decided for each separate part of the table, not beside the whole.
- The old test put the eigenvalues back and allowed a difference in proportion to the largest number: well over a thousand here, so 0 for 1 passed. The exact eigenvalues are now computed with 120 digits, and each has its own allowance, 30 roundings.
- Seven new tables joined the tests. The old solver fails on six of them, by 900,000 to 3 · 10²⁷ roundings.
- Cost: about 0.2 microseconds on tables of 3 columns, a sixth of the time, nothing from 10 on.
- Balancing can make eigenvectors a little worse: for the roots 1, 10, up to 100,000 they are 17 roundings off, less than one without it, and NumPy's are 88 off.
- No released version has the mistake: `eig` is newer than 0.1.2.

## Terms

- Eigenvalue: how many times longer a table makes an arrow whose direction it keeps.
- Rounding: how far one eigenvalue can move when the numbers of the table are cut to 16 digits, times the number of rows.

## Not known

- The other examples of the 2014 paper were not run, nor the benchmark.
- `eigh` and `svd` are not balanced, in LAPACK either: their smallest values can still be wrong.

## Links

- `before.txt`, `numpy.txt`, `speed.txt` and `asked.nim`, here
- [One tiny change, and ten roots fly away](https://pietroppeter.github.io/narry/devlog/roots-that-fly/), where the mistake was found
- [On matrix balancing and eigenvector computation](https://arxiv.org/abs/1401.5766)
