<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# One tiny change, and ten roots fly away

```yaml
did:
  - {kind: found, part: solvers, what: "eigvals gave a wrong answer without an error for the polynomial with the roots 1 to 20"}
```

## Point

Wilkinson's polynomial has the roots 1 to 20. Changing its coefficient −210 by 0.00000012 makes ten of the roots complex. The same twenty numbers, kept as the eigenvalues of a symmetric table, hardly move. narry's `eigvals`, compiled to JavaScript, computes every root of the figure in the reader's browser. The quest also found that narry's `eigvals` gave a wrong answer here, without an error.

## Facts

- The change is 2⁻²³, the first binary digit that Wilkinson's machine, which kept 30, had to drop from a number near 210.
- After it, one root ends 2.83 away from the nearest starting place. The first pair of roots meets after a change of 1.4 ten-billionths. Roots leave the line in pairs, because the coefficients are real.
- How fast a root r moves: −r¹⁹ divided by the product of its distances from the other roots. The fastest is 16, at 2.4 billion per unit of change.
- With 10.5 taken from every root, the distances are the same and the largest speed is 71, because r¹⁹ grows with the distance from zero. The same change then moves the roots by 8.5 millionths at most.
- Roots at ½, ¼, ⅛ … stay (0.41 millionths), although they crowd together. So do twenty on a circle (0.0060 millionths) and the symmetric table (0.0032 millionths).
- For a symmetric table no eigenvalue moves farther than the change (Weyl).
- The roots are the eigenvalues of the companion table. Most of its eigenvectors point almost the same way, so it is sensitive. Those of a symmetric table stand at right angles.
- `eigvals` answered eighteen zeros and 105 twice for the companion table as it is: its numbers go from 1 to over 13 billion billions, and the ones were lost beside the largest.
- Our judge let the answer pass, because it counts errors beside the size of the table.
- LAPACK balances the table first: a column is multiplied by a power of two and the row of the same place divided by it. The largest number falls to 256 and the roots come back, to within a few hundredths.
- Toh and Trefethen: without balancing, a small change in the table can move these eigenvalues 10³¹ times more.

## Terms

- Companion table: minus the coefficients in the first row, ones under the diagonal.
- Eigenvalue: a number by which a table stretches some arrow without turning it.
- Balancing: bringing the numbers of a table to about one size without changing its eigenvalues.

## Not known

- The toy `balanced` was tried on these tables only.
- With 64-bit floats, narry's roots for 1 to 20 are up to 0.14 from the ones computed with 60 digits, just where pairs meet.

## Links

- `roots.nim`, `check.nim`, `oracle.py` (60 digits), here
- [Wilkinson's polynomial](https://en.wikipedia.org/wiki/Wilkinson%27s_polynomial)
- [Toh and Trefethen, 1994](https://people.maths.ox.ac.uk/trefethen/publication/PDF/1994_61.pdf)
- [The eigenvalues of any table](https://pietroppeter.github.io/narry/devlog/the-eigenvalues-of-any-table/)
- [The repair](https://pietroppeter.github.io/narry/devlog/eigenvalues-that-were-lost/), later
