<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A PCA and a line

```yaml
did:
  - {kind: added, part: examples, what: "A PCA and a linear regression with scikit-learn's answers"}
  - {kind: found, part: python, what: "scikit-learn's own tests pass on narry's arrays once a missing inverse is an error with a name"}
```

## Point

Two models of scikit-learn, a PCA (principal component analysis) and a linear regression, were written with narry, an array library for Nim, as a user would write them. Both give scikit-learn's answers, and nothing in the library had to be changed. True of 26 December 2026.

## Facts

- PCA: 178 wines with 13 measurements each become points on a plane, and the wines of three growers sit in three places, though the PCA was not told who made which.
- On the raw numbers the first direction holds 99.8% of the spread and is nearly all proline, because proline's unit is small. So each column is first measured in standard deviations from its mean. Then two directions hold 36% and 19%.
- `fit` uses `svd` of the table, or `eigh` of its covariances when there are at least ten times more rows than columns, as scikit-learn does. `eigh` is faster there and can lose half of the digits.
- A direction and its opposite are equally right. `pointed` makes the largest part positive, which is scikit-learn's rule.
- Linear regression: body mass index alone explains about a third of how far diabetes went in 442 people (the score), all ten columns a little over half. Both on the people it learned from.
- 22 small hard tables: coefficients and directions are within 8 roundings of the exact ones, times how much each table magnifies a rounding. The tests pass on Nim 2, Nimony and JavaScript, on every backend.
- Speed of a fit, compiled to C, one core, narry's time over scikit-learn's (below 1 narry is faster): PCA of 178 × 13, 0.1; of 10,000 × 20, 0.9; of 300 × 200, 2.6. Line through 10,000 × 20, 4.0, because LAPACK is faster than narry's `svd`.
- scikit-learn's own tests for other libraries' arrays: 634 passed and 136 stopped before linear algebra, 768 and 2 with it, 770 and 0 when "no inverse" is an error with a name of its own. 29 are skipped, as before.
- The last two needed `LinAlgError`: Ridge catches it and goes through the `svd`. The Python package finds it by the words of narry's message.

## Terms

- PCA: finds the directions along which the rows of a table differ most.
- Decomposition: a table written as a product of simpler ones.
- Score: the part of the ups and downs that a model explains; 1 is all, 0 is no better than the mean.
- Nimony: the new Nim compiler.

## Not known

- Whether narry should have an error that a program can tell from others: left open for the Python package.
- Left out: scikit-learn's `randomized`, `arpack` and `"mle"` for PCA; row weights, positive coefficients and sparse tables for the line.

## Links

- `examples/scikit_learn/pca.nim`, `examples/scikit_learn/linear_regression.nim`, `tests/test_linear_models.nim`; `times.json`, `tests.json` here
- [narry for Python](https://pietroppeter.github.io/narry/devlog/narry-for-python/), [A triangle, and the answer that misses least](https://pietroppeter.github.io/narry/devlog/a-triangle-and-a-least-squares/)
- [Decision 0111](https://pietroppeter.github.io/narry/decisions/#0111-solving-with-a-triangle-joins-the-library)
