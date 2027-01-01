<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# When are two decompositions the same?

```yaml
did:
  - {kind: added, part: referee, what: "A judge that asks what a right decomposition must satisfy, and tables that break a solver"}
```

## Point

A decomposition (`eigh`, `svd`, `qr`, `cholesky`, `eig`) has more than one right answer, so narry's answers cannot be compared with NumPy's number by number. So we first wrote a judge that asks what a right answer must satisfy, and collected tables that break a solver.

## Facts

- Three things are free: the sign of a vector; the directions in a plane, when two values are equal or almost equal; the last digits.
- NumPy 2.5.5 on the same tables, with the instructions of four processors beside those of Haswell (2013): 90 of 1824 vectors changed, 52 of 456 with those of Skylake (2017). All are right. 82 had another direction, 8 only another sign.
- What the judge asks: the parts give the table back; the vectors have length one and stand at right angles; the values are in order and near NumPy's. For `eig`: the table times the vectors is the vectors times the values, each vector has length one, and the sums of the values and of their squares.
- Distances are counted in roundings, as in LAPACK's tests: divided by the size of the table, its rows or columns, and epsilon. The limit is 30. NumPy's farthest answer is 3.3; LAPACK's tests allow 50.
- NumPy's eigenvalues and singular values are at most 0.3 roundings from the true ones, computed with fifty digits, over 34 tables.
- We wrote the checks of three test suites again in Nim. Of 49 right answers, NumPy's checks refuse 11 and SciPy's 2. Of 10 wrong ones, NumPy's miss 3, SciPy's 5, and the standard's tests all 10.
- Why: NumPy asks 11 digits of each number, also of one that should be 0; SciPy allows a fixed distance; checking only the table times the vectors does not notice a vector given twice.
- 175 cases (a call and NumPy's answer) for five decompositions; in 11 NumPy refuses the table. The judge accepts 8 other right answers and refuses 18 wrong ones, on Nim, Nimony and JavaScript.
- The plan's two trial solvers (Jacobi, and Householder with QL) are right on all the finite `float64` tables of `eigh` but the one near 1e300 and the one near 1e-300: they square numbers. Dividing the table by a power of two first mends both.
- narry leaves the sign as it falls, as NumPy does. scikit-learn's `svd_flip` would have left 83 vectors different in place of 90. Pietro agreed (decision 0092).

## Terms

- Eigenvectors: the directions along which a symmetric table only stretches; eigenvalues: by how much.
- `svd_flip`: makes the largest number of each vector positive.

## Not known

- Other processors than Intel's and AMD's. Julia's and Arraymancer's tests were read, not run.

## Links

- `tools/decompositions.nim` (the judge), `tools/decompositions.py` (the tables), `tests/decomposition_answers.nim`
- Decision 0092; the post *The plan for linear algebra*
