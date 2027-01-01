<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# An array between the brackets

```yaml
did:
  - {kind: found, part: typed, what: "Masks are common in scikit-learn and SciPy, and libraries disagree on what two lists between the brackets mean"}
```

## Point

narry cannot run `a[a < 0] = 0` yet. This post reads how other libraries index with arrays, counts what scikit-learn and SciPy write, tries nineteen formulas in a try-out, and proposes decision 0048.

## Facts

- Libraries that take a mask between brackets spell it as NumPy does. MLX has only the write.
- Writing one value through a mask can be recorded: `a[m] = 0` is `where(m, 0, a)`. Reading `a[m]` cannot, because its length is the number of trues.
- For a read inside `jit`, JAX refuses. Dask goes on with a shape of `nan`. narry's `nonzero`, `uniqueValues` and `repeat` already stop, compute and go on, and the try-out does the same for a mask.
- Counted in 201 files of scikit-learn and 341 of SciPy, tests left out: 1,650 uses of a mask, 913 reads and 737 changes (55 of them `a[m] += x`). 636 reads keep the shorter array, 251 write it back through the same mask, 26 fold it at once. The counts are too low: a mask that arrives as an argument is missed, unless its name says "mask".
- Two arrays of positions: NumPy and the standard take pairs, Julia, R and MATLAB a block. The code counted has 49 pairs and 10 calls of `ix_`.
- `x[0, :, [0, 1]]` on shape (2, 3, 4) has shape (2, 3) in NumPy, not (3, 2).
- `a[m] += x` with a plain `+=` changes a copy and is lost. A macro (Nim 2) or a plugin (Nimony) can see the brackets; the whole rewrite was not tried.
- The nineteen formulas give NumPy's numbers to the last bit on Nim, Nimony and JavaScript. Fourteen also ran on the backend that records: ten without stopping, four after counting a mask.
- `where` computes both branches for every item, so it does not replace a mask when one branch is expensive.
- `…` (one character) is a valid name in Nim; `...` is not an expression.

## The proposal, and the answer

- Bools are a mask, integers are positions, floats fail. The answer is a copy, on its own axis. `a[m] += x` must work or fail, never be lost. The ellipsis is `…`, or `ellipsis`.
- The post proposed pairs for two arrays. Pietro chose neither (25 December 2026): two lists between the brackets are refused, and `pointsAt` (pairs) and `blockAt` (block) name the two meanings.

## Terms

- Mask: an array of bools between the brackets.
- Backend: the part of narry that holds an array's numbers and works on them.
- `bkTape`: a toy backend that records operations and computes when the numbers are read.

## Not known

- Speed was not measured. Of MATLAB's documents only one page was read.

## Links

- [Decision 0048](https://pietroppeter.github.io/narry/decisions/)
- [NEP 21](https://github.com/numpy/numpy/blob/65f89ed/doc/neps/nep-0021-advanced-indexing.rst)
- `picks.nim`, `formulas_try.nim`, `usage.py`, `rules.py`
