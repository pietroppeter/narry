<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# narry 0.3: the complete library

```yaml
did:
  - {kind: added, part: python, what: "GPU, random numbers and vectorize from Python"}
  - {kind: added, part: functions, what: "vectorize"}
  - {kind: faster, part: cpu, what: "Large products on Nimony and on a Mac"}
  - {kind: open, part: cpu, what: "No threads, and slow large sorts"}
```

## Point

narry 0.3.0 came out on 28 December 2026, a day and a half after 0.2.0. It has the whole Array API standard, one version for Nim and for Python, arrays on a GPU, and `vectorize`.

## Facts

- 225 of 226 names of the standard (222 in 0.2.0). The one left out is `__array_namespace__`, which makes no sense in Nim.
- Names can still change until 1.0.
- Tried on five systems before the release (one for 0.2.0): Linux and macOS on Intel and ARM, and Windows. scikit-learn's 770 tests for arrays that are not NumPy's pass.
- Python came with 0.2.1, which already had NumPy's random numbers, `ny.draw`, `solve_triangular` and `cho_solve`. New in 0.3: `ny.bincount`, `ny.vectorize`, the GPU (`pip install "narry[gpu]"`), PyScript, and a playground of seven programs.
- GPU: worth it for large products (1,500 by 1,500 on a Mac: 24 ms, 395 on the processor) and long formulas on large arrays, slower for small arrays. Numbers have 32 bits, because WebGPU has none of 64.
- `vectorize(f, x)` calls a function of one number for each number of an array, as fast as a loop typed by hand in Nim. In Python it runs at Python's speed.
- Typical (geometric mean) of fourteen programs, time over NumPy's on one thread, below 1 is faster. Cloud: Nim 2 1.2, Nimony 1.4, Python 2.2, browser 8.1. Mac: 1.4, 1.6, 2.1, 8.3, and its GPU 0.92 (`float32`, thirteen programs).
- Compiled with Nim, narry is faster than NumPy on small arrays. It loses most on large sorts and, on the Mac, on the matrix product. From Python small arrays are slow.
- Faster since 0.2: the product of large tables, two to three times on Nimony (Intel), up to 1.6 with Nim 2 on a Mac (2.4 for a tall table with few columns); the largest of a long `float32` row, two to three times.
- A 0.2 program needs no change that we know of: the 97 examples of the 0.2.0 user guide print the same on C and on JavaScript. In a 0.2.1 page that uses the GPU, `arrive` is now `fetch`. `full(5, 0.5)` works.
- 119 commits since 0.2.0, 153 posts (105), 19,356 calls compared with NumPy.
- Missing: threads in narry's own backend, fast large decompositions and sorts, 64 bits on a GPU. Labels and sparse tables are not planned as part of the array.
- The figure is a snow globe with a town in it, computed in the browser. Its water flows through the houses.
- The page is about 0.3.0. Its introduction lists the small releases after it, and their sections are at its end.
- 0.3.1 (31 December 2026): arrays drawn side by side stand on one line, and programs that use Arraymancer inside narry are faster on average.
- 0.3.2 (1 January 2027) adds `narry/picture` (`savePicture`, a pixel for each number), `meshgrid(x, y)` beside the list, and a README in the installed package.
- 0.3.3 (2 January 2027) is in American spelling: `colors =`, `grays`, `lkGray`, `lkColor`. Only `colours =` stops compiling. In ten of twelve well known libraries more than nine in ten of the words that differ are American (NumPy 95%); ggplot2 and colour are British.

## Terms

- Backend: the part of narry that holds the numbers and computes.
- Nimony: the new Nim compiler.

## Not known

- What the pages leave out for a newcomer: none had read them.

## Links

- `at_release.json`, beside this file: the numbers of the release
- [Milestone M7](https://pietroppeter.github.io/narry/devlog/milestone-seven/)
- [How fast is narry?](https://pietroppeter.github.io/narry/devlog/how-fast-is-narry/)
