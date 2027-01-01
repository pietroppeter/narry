<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Are sparse tables worth it?

```yaml
did:
  - {kind: found, part: requests, what: "narry gets no sparse arrays: most of what models ask of a sparse table is a product"}
```

## Point

A sparse table keeps only the numbers that are not zero, and where they are. Words in texts need one; categories, graphs of neighbours and systems on a grid have a plainer way. A third of scikit-learn's models that accept a sparse table ask it for little more than products, so narry gets no sparse arrays, and a few models of the later libraries will accept one.

## Facts

Measured with scikit-learn and SciPy; the product, the photograph and our regression also with narry, where the sparse table is a toy.

Times are on one thread; lower is better.

- Memory: a sparse table is smaller below two thirds filled (`float64`).
- Time: on narry the sparse product is faster below 26% to 42% filled. On one core it wins below 10% in every product measured; NumPy on four cores needs about 5% for twenty columns.
- Words: 11,314 messages by 101,631 words are 9.2 GB full, 13 MB sparse. With 4,000 words the full table learns 8 times slower (15 s and 1.9 s) and 62% of the answers are right, not 69%.
- Categories: for 76,324 stays in hospital the full table takes 52 s, the sparse one 1.4 s. Each stored number is 1, so positions are enough (14 MB, not 43). Two ways without new columns did better, faster.
- Neighbours: the search gives two arrays of 5,620 by 10. The smallest eigenvalues take 44 ms by products, 11 s on the full table (without the eigenvectors there), by another method.
- Systems: 273,280 equations from a photograph take narry 0.16 s by conjugate gradients, with slices for the table. A mesh needs one.
- scikit-learn: 95 of 112 models finished on both tables; 79 were faster on the sparse one, 2 slower; 14 did not learn the same.
- There 328 places ask whether a table is sparse, and 12% of the tests mention one.
- 37 models ask for products (some also for sums of squares), 53 look inside the table, 22 pass it on.
- Our logistic regression accepted a sparse table after 22 changed lines, none in the arithmetic: 9.2 s on all the words, scikit-learn 12 s.
- No sparse backend: most operations fill the table; models need one; a product would mix two backends.
- Pietro, 26 December 2026: a few models, those that only multiply. Nothing is built until the first model is given texts (decision 0118).

## Terms

- CSR: a sparse table kept row by row.
- algy, learny: working names of the libraries after narry, after SciPy and scikit-learn.
- Conjugate gradients: solves a system by products.

## Not known

- `float32`, tables with many more rows, GPUs, real meshes, and a graph or a sparse system on narry.

## Links

- [Decision 0118](https://pietroppeter.github.io/narry/decisions/#0118-sparse-tables-come-in-by-two-products)
- [Where each function lives](https://pietroppeter.github.io/narry/devlog/where-each-function-lives/)
- `table.nim`, `positions.nim`, `products.nim`
