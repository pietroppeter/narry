<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# narry 0.2: unboxing linear algebra and Fourier transforms

```yaml
did:
  - {kind: added, part: solvers, what: "Linear algebra and Fourier transforms"}
  - {kind: faster, part: cpu, what: "The matrix product uses wide registers"}
  - {kind: fixed, part: solvers, what: "eigvals no longer gives wrong numbers without an error"}
  - {kind: added, part: typed, what: "Lists in plain brackets, and like = x"}
```

## Point

narry 0.2.0 came out on 26 December 2026, nineteen hours after 0.1.2. It added linear algebra and the Fourier transforms, less typing, faster matrix products and a new name: nimarray became narry. True of that day, except the section on 0.2.1.

## Facts

- 222 of the 226 names of the standard (185 in 0.1.2). Missing: three that share memory with another library, and `__array_namespace__`, which makes no sense in Nim.
- Linear algebra is plain Nim, on every backend. Nothing was borrowed for speed: few of scikit-learn's examples take large tables apart, and Pietro accepted slower large decompositions for now.
- With 200 columns `eigh` takes 2.7 times NumPy's time, `svd` 2.8, `eig` 6.0.
- `eigvals` once gave eighteen zeros and 105 twice in place of 1 to 20, with no error. A side quest found it. No release had it.
- All fourteen `fft` names, for any length.
- Plain brackets (`zeros([2, 3])`), `like = x`, and a plain number where the standard allows one.
- Time over NumPy's, one thread, Intel, Nim 2, below 1 is faster, 0.1.2 then 0.2: product of two tables of side 400, 4.8 and 1.5 (`float32` 5.4 and 1.6); table times vector 4.6 and 1.9; largest of each row of ten 0.77 and 0.18. The typical operation on a million numbers: 1.5 and 1.4.
- On Nim 2, on Intel and AMD, the product uses wide registers; elsewhere the old loop stays. Same bits.
- A first `-d:release` build takes 16 seconds (41 before), on four cores.
- In a browser, products and sums of `float32` and of whole numbers up to 32 bits are no longer far behind `float64`. `int64` still is.
- A 0.1 program changes the name. `asarray([1, 300], dtInt8)` now fails. The 78 examples of the 0.1.2 guide work with only the name changed.
- 19,356 calls compared with NumPy (14,157), of which 2,815 may be a few roundings away.
- 0.2.1, a day later: `pip install narry`, a GPU backend with 32 bits, DLPack (225 names), ready-made libraries. A 0.2.0 program needs no change.
- The figure writes a snow crystal of 61 by 61 numbers as a sum of parts (`svd`) or of waves (`rfftn`), with the same count of numbers. With 488 numbers, parts are off by 55% and waves by 42%. Waves win while numbers are few.

## Terms

- Backend: the part of narry that holds the numbers and computes.
- Part: a column times a row.
- Decomposition: a table taken apart into simpler ones.
- Side quest: a small detour beside the main work, playful or historical.

## Not known

- Eckart and Young's paper was not read.
- The two benchmark runs were on different Intel machines: compare only the ratios.

## Links

- `at_release.json` and `bench.json`, beside this file
- [Changelog of 0.2.0](https://github.com/pietroppeter/narry/blob/02d7a6b91fd0594e83acca57fa616ad45abd33b1/CHANGELOG.md)
