<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Milestone M5, and a look back at linear algebra

```yaml
did:
  - {kind: added, part: solvers, what: "Both extensions of the standard are there: linear algebra and Fourier transforms"}
```

## Point

On 26 December 2026 narry, an array library for Nim, had both extensions of the Array API standard, linear algebra (25 names) and Fourier transforms (14), in plain Nim, on every backend and in a browser. A linear regression and a PCA, programs in `examples/` written with it, give scikit-learn's answers.

## Facts

- 222 of the standard's 226 names are done. Three wait for a way to hand memory to another library, and `__array_namespace__` has no use in Nim.
- The proof on the page: our coefficients and directions are within 1 rounding of the exact ones. All 770 of scikit-learn's own tests that use the array standard pass.
- On tables of 200 rows (400 for `matmul`) narry on C takes 1.7 to 5.1 times NumPy's time for the six functions of the table, and 6.6 for `eig`, so NumPy is faster. On ten rows narry is faster in nearly every line.
- Nothing was borrowed for speed: it would help large tables only, and most programs have small ones (decision 0093).
- The phase opened with 11 steps and closed with 31, with nine side quests. Two of those found mistakes in the library that no test had.
- What went badly: `eig` gave 105 twice and eighteen zeros in place of 1 to 20, and the judge of decompositions let it through, because a wrong small value disappears beside a large number. Two changes to shared loops made `a + b` six times slower in a browser and `-a` three times slower on C. A planned step kept its text after its reason was gone. Old posts broke when the library changed. Planned side quests went from 28 to 81 in two days.
- The clean-up of side quests left 50 of 61.
- CI: 328 runs, 53 cancelled, 10 failed, none on `main`. The job that tests what a program can add on Nim went from a median of 111 seconds to 333 and became the slowest, so it is split in two.
- New rules: a change to a shared loop runs the whole benchmark; a decision rewrites the steps it changes; a dated post reads its own copies.
- Next: phase 5, arrays on a GPU through WebGPU; phase 6, the complete library for Nim and Python.

## Terms

- Decomposition: a table taken apart into simpler ones.
- Rounding: the relative step of a float, 2.2e-16, times how much a table enlarges an error.
- Judge: the program that says whether a decomposition is right.

## Not known

- How much it matters that solvers take numbers out of a GPU.
- For Pietro, that day: decisions 0100 (`eig` in complex numbers) and 0077 (versions), and the tag of 0.2.0.

## Links

- `phase.json`, `history.json`, `ci.json`, `times.json`, here
- [Eigenvalues that were lost](https://pietroppeter.github.io/narry/devlog/eigenvalues-that-were-lost/)
- [A PCA and a line](https://pietroppeter.github.io/narry/devlog/a-pca-and-a-line/)
