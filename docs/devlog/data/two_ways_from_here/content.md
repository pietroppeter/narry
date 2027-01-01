<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Two ways from here

```yaml
did:
  - {kind: added, part: records, what: "The plan to use the library on real programs before linear algebra"}
```

## Point

On 25 December 2026, after phase 2, either linear algebra or using the library could come next. We proposed to use it first: write a logistic regression in scikit-learn's style and a piece of SciPy, compare the answers, and list what was missing. Pietro chose it the same day ("using", decision 0066). The post gives both orders, the reasons, and the plan of the phase.

## Facts

- Linear algebra first gives the two extensions of the standard (39 names, 2 done) and risks building functions nobody calls. Using it first gives proof on real code and a list of gaps, and risks finding that the pieces need a decomposition after all.
- In scikit-learn's own Python, 44 of 280 files call linear algebra or a Fourier transform. Nine names of the standard's `linalg` get nearly all the calls to it. The norm, `svd` and `eigh` are called most, `solve` less; `cross`, `eig` and `matrixPower` never. Ten names it calls are not in the standard, such as a triangular solve.
- Of our 57 formulas, 55 run with NumPy's values.
- One step of a logistic regression on 20,000 rows of 50 numbers takes 2.62 ms, against 1.00 ms for NumPy (lower is better).
- Against the proposal: SciPy's L-BFGS-B, the optimiser of scikit-learn's regression, uses a small Cholesky decomposition. We can write a small one, or the textbook form without bounds.
- Times as long as NumPy, on C (higher is worse): product of two 400 by 400 matrices 15, `uniqueValues` 11, `nonzero` 8.9, `abs` of a complex number 6.2, `exp` 5.5. `exp` and the matrix product are the real candidates for borrowed code.
- What to borrow, the first dependency, waits for the profile of a real fit.
- The plan, in four stretches: know what to compare with (how an optimiser stops, which piece of SciPy, stored answers); build the optimiser and the piece of SciPy; the regression and its profile; the milestone post with the list of what was missing.
- Linear algebra should then start with `svd` and `eigh`, and add a triangular solve and a least squares.
- This phase is phase 3 and ends with M4; linear algebra is phase 4 and ends with M5.

## Terms

- **To borrow**: to call fast code somebody else has written.
- **BLAS**: a library of fast matrix products, such as OpenBLAS.
- **L-BFGS-B**: SciPy's optimiser, which remembers its last few steps; B is for bounds.
- **Nimony**: the new Nim compiler.

## Not known

- Which piece of SciPy, and what to borrow: later decisions for Pietro.
- scikit-learn's Cython files were not counted, so the true counts can only be higher.
- That L-BFGS without bounds needs only products of vectors is general knowledge, not checked.

## Links

- [Milestone M3](https://pietroppeter.github.io/narry/devlog/milestone-three/)
- [Every loop over plain rows](https://pietroppeter.github.io/narry/devlog/every-loop-over-plain-rows/)
- [Decision 0066](https://pietroppeter.github.io/narry/decisions/#0066-the-library-is-used-on-scikit-learn-and-scipy-before-linear-algebra-is-built)
