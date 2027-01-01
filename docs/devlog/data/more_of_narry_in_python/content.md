<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# More of narry in Python

```yaml
did:
  - {kind: added, part: python, what: "Random numbers, drawings, and solvers for triangles in the Python package"}
  - {kind: fixed, part: solvers, what: "A triangle with a zero on its diagonal gives the error of the numbers, not of a wrong call"}
```

## Point

Before its first release, narry's Python package gets what narry has beyond the Array API standard, because Pietro decided that everything useful goes in (decision 0130). This is the first half: random numbers, drawings, solvers for triangles and small tools. Arrays on a GPU come next.

## Facts

- `ny.random.RandomState(42)` is NumPy's older generator, the one scikit-learn uses, with NumPy's names, arguments and numbers. All 397 stored cases come back right; normal and exponential draws may differ in the last digits, because they go through a logarithm.
- There is no hidden generator, so no `ny.random.normal()`: a program makes its own.
- A million numbers in one call, narry and NumPy, less is better: `random_sample` 12 and 8 ms, `normal` 26 and 19, `randint` 20 and 8, `permutation` 30 and 15. One number at a time: 13 µs against 0.25, because each call's arguments cross from Python to Nim as text.
- An array on the last line of a notebook cell is shown as a drawing (`_repr_svg_`). `ny.draw(x, memory=True, mark=...)` adds the memory and marks items; `ny.draw_text` draws with letters. A picture of a million numbers takes 17 ms, because only the two ends of a large array are drawn.
- A name that NumPy or SciPy has is spelled as they spell it. So `ny.linalg.solve_triangular` reads the upper half unless `lower=True`, as SciPy's does; narry's in Nim reads the lower half, the one `cholesky` gives. Forgetting `lower=True` after `cholesky` gives a wrong answer without an error, in SciPy too.
- `ny.ix_` takes the place of the planned `block_at`: it reads a block, writes it and adds to it. It is right in all 90 stored cases.
- `ny.strides(x)` counts items; NumPy's `x.strides` counts bytes. `ny.shares_memory` says whether two arrays share memory.
- A mistake found: a triangle with a zero on its diagonal raised the error of a wrong call. Now it is a `LinAlgError` in Python, and corrected in Nim too.
- Checked: scikit-learn's 770 tests and the standard's, with the same results as before; eight threads that draw from one generator; the same on each system in the pull request.
- narry's `examples/` stay out of the package: scikit-learn and SciPy have those models in Python.

## Terms

- Generator: makes numbers that look random, each from the ones before, the first from a seed.
- Block: the table where some rows cross some columns.

## Not known

- How the pictures look in Colab or in an editor: only Jupyter's own conversion to a page was looked at.
- A generator cannot be copied or stored with `pickle`; it says so.

## Links

- [narry in Python](https://pietroppeter.github.io/narry/in-python/)
- [Decisions 0130, 0041 and 0126](https://pietroppeter.github.io/narry/decisions/)
- `draws.py`, `draws.json`, `checks.json`, `shown.py`
