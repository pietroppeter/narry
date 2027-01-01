<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The plan for linear algebra

```yaml
did:
  - {kind: found, part: solvers, what: "Plain Nim is close to LAPACK on small tables, so plain versions come first"}
```

## Point

The next phase of narry builds two extensions of the Array API standard, linear algebra and Fourier transforms (25 December 2026): 39 names, 37 still to build. A trial of `eigh` shows that plain Nim is close to LAPACK on small tables. So plain versions come first, and what to borrow is decided later, for large tables only.

## Facts

- Our `eigh` (Householder, then QL), beside NumPy on one thread, values and vectors: at 10 columns 0.005 ms against 0.011, so ours is faster; at 50, 1.2 times NumPy's time; at 200, 4.3 times; at 500, 5.9 times. LAPACK works in blocks that fit the processor's fast memory; ours reads the whole table again for each reflection.
- Jacobi's method, about thirty lines, is slower: 82 ms at 200 columns, against 13 for Householder.
- In JavaScript ours takes three to four times as long as in C, from 50 columns on (at 10 columns the engine was still warming up).
- The eigenvalues are NumPy's to 12 decimals. Of 50 vectors, 24 point the other way, and both answers are right. So decompositions must be compared by what they satisfy (the parts multiplied give the table back), and that research comes first.
- 136 of scikit-learn's tests stop today because a name of linear algebra is missing: 46 wait for `diagonal`, `trace` and `outer`, and 89 for `svd`, `eigh`, `eigvalsh`, `qr` and `pinv`.
- Six stretches: what a right answer is; the decompositions; use them (a PCA and a linear regression); Fourier transforms and the eigenvalues of any table; make it fast; close with milestone M5.
- Every name of the two extensions belongs to a step, and the page checks it. `eig` and `eigvals` had none.
- Milestone M5 now asks a fast version only of what is borrowed, and counts two models beside the names.
- Risks: a solver right on random tables and wrong on real ones; plain versions polished in vain; a first dependency that nobody decided.
- Pietro, 26 December 2026: the side quests are too few, at least twice as many.

## Terms

- Decomposition: a table written as simpler movements, one after the other.
- Eigenvectors: directions along which a table only stretches. Eigenvalues: by how much.
- To borrow: to call somebody else's fast code, such as LAPACK, the library that NumPy calls.
- Triangle: a table with zeros on one side of the diagonal.

## Not known

- The trial is one machine, one decomposition and random tables. The SVD may fall behind NumPy at a smaller size.
- The years of the methods, how LAPACK works in blocks and which table PCA decomposes are general knowledge, not checked.

## Links

- Data: `eigen.nim`, `eigen.py`, `eigen.json`, `plan.json`, beside this file
- [Two ways from here](https://pietroppeter.github.io/narry/devlog/two-ways-from-here/)
- [What linear algebra and Fourier transforms are for](https://pietroppeter.github.io/narry/devlog/what-linear-algebra-is-for/)
