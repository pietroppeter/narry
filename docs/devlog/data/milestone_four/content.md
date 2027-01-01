<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Milestone M4, and a look back at using the library

```yaml
did:
  - {kind: found, part: typed, what: "Two pieces of scikit-learn and SciPy needed no change in the library, and showed six awkward lines"}
```

## Point

M4 is reached: a logistic regression in scikit-learn's style and SciPy's `scipy.optimize.elementwise`, both written with narry, give the originals' answers. No function was missing and no number was wrong. What the phase found is how the library feels to use: six awkward lines, all in the first minutes of a program.

## Facts

- Regression: nine fits on each of two backends take as many steps as scikit-learn and end within 1e-12 of its coefficients.
- `findRoot`: 18 cases, 2,030 numbers, all with SciPy's bits on this page. The tests compare 69 cases of all four functions, on Nim, Nimony and JavaScript. The recording backend cannot: it does not write at a list of positions.
- The two pieces (956 lines) needed no change in `src/`.
- Learning 1,797 handwritten digits: 54 ms, scikit-learn 44 ms, one thread (lower is better).
- The phase: 37 merges in under four hours on 25 December, 12 of them claims.
- `src/` changed four times, among them faster `float64` loops in a browser (that fit 4.9 times faster there).
- The awkward lines: `asarray([1.0, 2.0])` does not compile; the backend cannot be the second argument; each new array must be told its backend; a user's function does not take plain numbers; no value means *not given*; Nimony needs a file from `compat`.
- Three new steps on the roadmap.
- Went well: trying before choosing; two stored answers for each fit (where scikit-learn stops, and the lowest point); measuring first, which avoided borrowing a WebAssembly product for nothing.
- Went badly: 0.1 was released before the list was read; the testers were agents who know the library; `expit` and `softmax` were written three times.
- CI: 153 runs, 25 cancelled, none failed, but the jobs became slower. The tests of each compiler now run on two machines, and the pages are built without stack traces.
- New rules: before a release, decide each awkward line; before borrowing something fast, find out why ours is slow; what a second example needs moves to a shared module.

## Terms

- Usage phase: phase 3, in which the library was used to find what it lacked.
- `bkCpu` computes at once; `bkTape` records, and computes when a number is read.
- Claim: a merge that says on the roadmap whose a step is.
- C ABI: what makes the library callable from C.

## Not known

- Whether the library is pleasant for a stranger.
- How much the split of CI saves: only two runs were seen.
- For Pietro: whether the C ABI step comes before linear algebra, and whether Python calls a C library with `ctypes` (decision 0073) or uses nimpy.

## Links

- [Where a fit spends its time](https://pietroppeter.github.io/narry/devlog/where-a-fit-spends-its-time/)
- [A logistic regression like scikit-learn's](https://pietroppeter.github.io/narry/devlog/a-logistic-regression-like-scikit-learns/)
- [Many searches at once](https://pietroppeter.github.io/narry/devlog/many-searches-at-once/)
- [narry for Python](https://pietroppeter.github.io/narry/devlog/narry-for-python/)
