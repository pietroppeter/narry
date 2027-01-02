<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Where each function lives

```yaml
did:
  - {kind: rule, part: rules, what: "Four questions give each function one home: narry, SciPy's side or scikit-learn's side"}
```

## Point

Two libraries are to follow narry: algy, after SciPy, and learny, after scikit-learn (working names). In Python these libraries repeat each other. The post lists every public name of SciPy and scikit-learn, compares twelve doubles (one of them is all of linear algebra, one all the Fourier transforms), and gives each name one home by four questions.

## Facts

- The questions, in order; the first yes decides. Does the array standard name it? narry. Is it much slower written outside narry, and does somebody call it? narry. Does it learn from a table of samples? learny. Does SciPy still want it? algy. Otherwise it is left out.
- learny may use algy and narry, algy may use narry, never the other way round.
- A name lives in one library with all its forms (Pietro's rule): `eigh(a, b)` goes to narry, beside `eigh(a)`.
- Of SciPy's 1,764 names, 40 go to narry, 1,523 to algy, 40 to learny, 161 nowhere. Of scikit-learn's 524, 422 stay with learny, 18 go to algy, 84 are its own tools.
- NumPy and SciPy share 15 names of linear algebra and 18 of Fourier transforms. With their defaults only `cholesky` and `qr` differ.
- For two points 5 centimeters apart on a map in meters, SciPy says 0.050 and scikit-learn 0.088, because scikit-learn's faster formula (one matrix product) loses digits when points are near each other and far from zero.
- Written outside narry as plain loops, `median` takes 1.2 ms (NumPy 1.2) and `bincount` 0.20 ms (NumPy 0.11), so both go to algy. LU of a 1,000 by 1,000 table takes 144 ms as a loop and 34 ms inside `solve`, which uses narry's matrix product, so LU belongs in narry.
- Distances stay out of narry: a loop takes 88 ms, SciPy's `cdist` 61, scikit-learn's formula 19 (2,000 rows by 2,000, 50 columns). A GPU could change this.
- Of 182 scikit-learn models, 112 accept a sparse table, and all take an ordinary one, so learny does not wait for sparse tables.
- A Nim module can export what it imports, so algy can offer narry's `solve` as the very same procedure. A program that uses all three sketches prints the same on Nim 2, Nimony and JavaScript. SciPy deprecated its own such names in 1.4.
- Pietro accepted this on 26 December 2026 (decision 0114).

## Terms

- LU: a table, its rows reordered, written as a product of two triangles, the inside of `solve`.
- Sparse table: keeps only the numbers that are not zero.

## Not known

- A loop on a GPU was not timed; the timings are on Nim 2 only, on one machine.
- Other parts of SciPy may hide a slow function.

## Links

- Decisions 0114 and 0111; `homes.json`, `same.json` and `sparse.json` in the post's data folder
