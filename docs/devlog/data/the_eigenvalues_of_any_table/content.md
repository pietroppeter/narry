<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The eigenvalues of any table

```yaml
did:
  - {kind: added, part: solvers, what: "eig and eigvals for any square table, with answers in complex numbers"}
```

## Point

narry, an array library for Nim, has `eig` and `eigvals`, for any square table, in plain Nim. A table that is not symmetric can turn vectors, so the answers are always complex, and one solver in complex numbers serves real and complex tables. True of 25 December 2026.

## Facts

- Times NumPy's time, one thread, 200 columns (less is better): `eig` 5.2, `eigvals` 2.8, so NumPy is faster. With 10 columns 0.8 and 0.6, so narry is.
- Why `eig` is slower beside NumPy than `eigh` (2.5): a real table is computed as a complex one, twice the arithmetic; each sweep turns whole rows and columns, not three diagonals; LAPACK walks with several shifts at a time, in blocks.
- A quarter turn has the eigenvalues `i` and `-i`. The distance of an eigenvalue from zero is how much the table stretches its vector, the angle how much it turns it.
- Three steps: mirrors make the table almost a triangle, with one diagonal left under the main one; the QR walk with a shift removes that diagonal; the vectors of the triangle are found from the bottom up and turned back. `eigvals` stops at the triangle.
- The shift is a guess at an eigenvalue from the last two rows. For a table that turns it is complex.
- For two equal eigenvalues the solver divides by a number of the size of a rounding, in place of zero.
- LAPACK has a second solver for real tables, which stays in real numbers and is longer. With one solver a real table is left with dust, so an imaginary part within 4 roundings of the table's size is set to zero, with those of its vector (decision 0100, which Pietro accepted on 26 December 2026).
- All 17 hard tables of that day pass; the farthest answer is 4.6 roundings away, the limit is 30. Two hold a NaN or an infinity, and fail as in NumPy.
- The judge asks that the table times a vector is the vector times its value, that vectors have length one, and that the values and their squares add up to what the table says.
- For a symmetric table `eigh` is the one to call: real numbers, in order, 11 times faster at 200 columns.
- scikit-learn never calls `eig`.

## Terms

- Mirror: a Householder reflection, which empties a column below a chosen place.
- Hessenberg table: a triangle with one more diagonal under it.
- Dust: tiny imaginary parts on numbers that should be real.

## Not known

- Tables larger than 14 columns, except in the benchmark, where 200 eigenvalues are compared by the sum of their sizes.

## Links

- `run.json` and `judged.json`, beside this file; the solver is `schur_that_day.nim` there, now `src/narry/schur.nim`
- [Eigenvalues and singular values](https://pietroppeter.github.io/narry/devlog/qr-eigenvalues-and-singular-values/), for mirrors and `eigh`
- [When are two decompositions the same?](https://pietroppeter.github.io/narry/devlog/when-two-decompositions-are-the-same/), for the judge
