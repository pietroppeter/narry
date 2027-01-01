<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Products, diagonals and norms

```yaml
did:
  - {kind: added, part: solvers, what: "diagonal, trace, outer, cross, matrixPower, vectorNorm and matrixNorm"}
```

## Point

narry has seven more functions of the standard's linalg extension, the ones that need no decomposition: `diagonal`, `trace`, `outer`, `cross`, `matrixPower`, `vectorNorm`, `matrixNorm`. `diagonal(A)` is a view that can be written: `diagonal(A) += 0.1` changes `A`. True of 25 December 2026.

## Facts

- One step along a diagonal is one row down and one column to the right, so its stride is the sum of the two strides. Nothing is copied.
- The backends got one new request, `diagonal`, because no other request could add two strides. A reshape and a slice do it only when the table lies in reading order. The tape, which has no views, records that slice, and a write through a diagonal fails there.
- NumPy's `diagonal` is read-only: it gave a copy up to 1.8, and a silent change of meaning would have changed the tables of old programs. Pietro chose that narry's is written through (decision 0095), as its other views are; the diagonal of a broadcast or read-only array is not. `copy(diagonal(A))` gives one of its own.
- scikit-learn 1.10.0 has 16 lines that write a diagonal by stepping `n + 1` through the flat table.
- A write into the diagonal of a copy (`diagonal(B[mask])[0] = 1`) is refused.
- The other six functions needed no request of their own: `trace` is a sum of that view, `outer` a product that broadcasts, `cross` six products and three differences.
- `matrixPower` squares the table again and again: the tenth power takes four products. Same products and order as NumPy.
- `vectorNorm` over several axes adds in NumPy's order, so the last bits are NumPy's. As in NumPy, the length of `[3e200, 4e200]` is `inf`, because the squares overflow; divide by 1e200 first, and multiply the answer back.
- 2,645 new cases from NumPy pass on Nim 2, Nimony and JavaScript, on both backends. Same bits for sums, diagonals and the common norms; within 4 units in the last place for a norm through a power, 8 for powers of floats.
- scikit-learn's tests on narry had stopped at `diagonal` 27 times, at `trace` 13, at `outer` 6.
- `np.fill_diagonal(A, 0)` is `diagonal(A)[_] = 0`.

## Terms

- Request: something the functions ask of a backend, the part that stores the arrays and computes.
- Decomposition: a table written as a product of simpler ones.
- Tape: a backend that records first and computes later.

## Not known

- How fast the seven are: not timed yet.
- Not there: norms `2`, `-2` and `"nuc"`, which need singular values, and negative powers, which need the inverse.

## Links

- `diagonals.py` and `diagonals.txt`, beside this file
- [Decision 0095](https://pietroppeter.github.io/narry/decisions/#0095-a-diagonal-is-a-view-and-is-written-through)
- [Fortran 90, the array language in plain sight](https://pietroppeter.github.io/narry/devlog/fortran-90-in-plain-sight/), which found the diagonal as a stride
- [narry for Python](https://pietroppeter.github.io/narry/devlog/narry-for-python/), the tests of scikit-learn
