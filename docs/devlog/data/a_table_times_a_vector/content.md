<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A table times a vector

```yaml
did:
  - {kind: faster, part: cpu, what: "A tall table on its side times a vector takes NumPy's time in place of twelve times as much, with the same bits"}
```

## Point

A tall table on its side times a vector, `X.T ∙ g`, took twelve times NumPy's time and now takes the same time, with every bit of every answer as before. Fitting a model repeats this product. True of 25 December 2026.

## Facts

- 100,000 rows of 20, `float64`, one thread, nanoseconds a multiplication (less is better): `X.T ∙ g` 3.37 before, 0.29 now, NumPy 0.29. `X ∙ w` 0.48, 0.39 and 0.31.
- First reason: `X.T` is the memory of `X` read the other way, and the old loop made one sum at a time, reading one number in twenty. Now each row of memory is added to all the sums in one walk, at most 1,024 sums together.
- Second reason: an addition takes about four ticks of the clock, and the next one of the same sum must wait for it. Now eight rows go together, each with its own sum.
- The order of the additions of each sum never changes, so the bits do not. `bits.nim` compares them before and after with gcc, and after with clang and in JavaScript.
- A few columns on the right: a sum for each item up to 6 columns on C and 16 in a browser. With more columns the loop for tables is used as before, and NumPy takes about half our time or less.
- `X.T` times a few columns is computed as `(G.T ∙ X).T` when `X.T` has eight rows or more, which reads `X` row after row.
- In a browser `X.T ∙ g` went from 10.9 to 1.25 ns, for `float64` only. The first version used the new loops up to 512 columns, and a product of side 100 became ten times slower, because an engine takes about 30 ms to make a long function fast.
- scikit-learn's `LogisticRegression` on narry: 69 ms, from 124; on NumPy through the same path 38.
- Still slower than NumPy: a 100 × 100 table times a vector (0.32 against 0.18), because NumPy keeps several running sums for one row, which is another order; and three long sums (0.41 against 0.34).

## Terms

- Table on its side: a transposed table, whose rows are spread over the memory.
- Thin product: one with a vector or a table of a few columns.
- Wide product: the product of two large tables, the step after this one.

## Not known

- The times on a Mac.

## Links

- `measured.json`, `columns.json`, `fit_before.json`, `fit_after.json` and `bits.nim`, beside this file
- [What a backend brings](https://pietroppeter.github.io/narry/devlog/what-a-backend-brings/), which found the slow product
- [A matrix product that fits the cache](https://pietroppeter.github.io/narry/devlog/a-product-that-fits-the-cache/), on the loop for tables
- [A product as wide as the processor](https://pietroppeter.github.io/narry/devlog/a-product-as-wide-as-the-processor/), the next step
