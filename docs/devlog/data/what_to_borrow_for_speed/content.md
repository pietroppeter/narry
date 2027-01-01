<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# What to borrow for speed

```yaml
did:
  - {kind: found, part: solvers, what: "Few programs have tables so large that OpenBLAS would help, so nothing is borrowed for speed"}
```

## Point

Our plain linear algebra falls behind NumPy's on large tables, because NumPy uses OpenBLAS. Few programs have such tables, and much of the gap was ours to close. Pietro chose to borrow nothing for speed for now (decision 0093, 25 December 2026).

## Facts

Milliseconds, `float64`, random tables, one thread of one Intel server; lower is faster. "Ours" are trial programs, not the library.

- scikit-learn's 281 examples decompose 438,370 tables (systems of equations included). 179, in 13 examples, have more than 200 columns and rows. Those take 32% of the time spent in decompositions, and all decompositions together 1.5% of the gallery's time.
- Eigenvectors of a symmetric table of 500 columns: OpenBLAS 27; NumPy's own plain copy of LAPACK (`lapack_lite`) 120; the plan's trial 186; ours in another order (`wider.nim`) 98; with registers of four numbers 74.
- What is fast in OpenBLAS is the matrix product: at 500 columns NumPy's copy takes 14 times as long for it. So LAPACK without a fast BLAS would bring little.
- The new order: for each mirror one trip through half of the table, not two through all of it; mirrors applied 32 at a time as a matrix product; the turns written down and done later on strips of 16 columns. The last idea is Van Zee and others', 2014.
- 2,000 equations: OpenBLAS 135; ours on any processor 686; with registers of eight numbers 393.
- Four threads: the product at 500 is 2.6 times faster, the eigenvectors 1.4; a system of 200 equations gains nothing.
- In a browser, NumPy runs on its plain copy too. Compiled to WebAssembly (90 KB) it takes 140 at 500 columns, and the plan's trial in JavaScript 657. The new order was not tried there.
- Not worth borrowing: a Fourier transform, `exp` on vectors, Intel's MKL.
- A program on the Arraymancer backend can already ask an installed LAPACK.
- Four ways: nothing, another backend, a switch in our backend, a copy inside (170,000 lines of C).
- Pietro's answers: three to five times slower is fine for now; send nobody elsewhere yet; nothing in a browser. The question comes back when someone asks, or with ready-made libraries.

## Terms

- BLAS: small jobs, such as a product of two tables. LAPACK: large jobs (systems, eigenvalues), built on BLAS.
- OpenBLAS: a fast BLAS with a LAPACK inside.
- Kernel: the inner loop, written for one family of processors.
- Mirror: a reflection. Turn: a mix of two neighbouring rows.

## Not known

- Other processors, a Mac among them, and tables that are not random.
- The singular values in the new order.
- Products, and what compiled code asks of BLAS directly, were not counted.

## Links

- `measured.json`, `gallery.json`, `wider.nim`, `solve.nim`, `measure.sh`, beside this file
- [Decision 0093](https://pietroppeter.github.io/narry/decisions/#0093-nothing-is-borrowed-for-speed-yet)
- [The plan for linear algebra](https://pietroppeter.github.io/narry/devlog/the-plan-for-linear-algebra/)
