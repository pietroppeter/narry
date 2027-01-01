<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Where a fit spends its time

```yaml
did:
  - {kind: faster, part: cpu, what: "In JavaScript the fit of 1,797 digits takes 209 ms in place of 1,026"}
  - {kind: faster, part: examples, what: "The loss and its slope compute their exponentials once"}
```

## Point

We timed the requests that a logistic regression makes to narry's backend, from 100 to 100,000 rows. Two causes of slowness were ours and are fixed. What is left on C is the matrix product, then `exp`, so borrowed code would help there. In a browser it would not, for this program.

## Facts

Times are for whole fits, `float64`, one virtual machine, one thread. Lower is faster.

- The 1,797 digits (ten classes, 64 columns) take 54 ms on C, scikit-learn 44. With ten classes and 100,000 rows scikit-learn is 2.3 times faster. With two classes the two are even at 100,000 rows, and narry is ahead on fewer.
- Both take the same number of steps in every fit, so the work is the same.
- JavaScript: the digits went from 1026 to 209 ms. The product's inner loop had eight calls to the procedure `plain`, more than the engine writes into one function. A template now writes the operation into the loop, for `float64`. Raising the engine's limit instead took the old program, on 1,000 rows, from 178 to 41 ms.
- The loss and its slope computed the same exponentials twice. `logsumexpAndSoftmax` and `logaddexpAndExpit` compute them once. With ten classes and 10,000 rows a fit on C takes 20% less time than in version 0.1.0.
- After the fixes the product is 57% of the digits' fit on C. Sorting (`uniqueValues`) is at most 7%.
- OpenBLAS's product takes 18% to 42% off a fit with ten classes, at best 4% off one with two, which it makes slower at 100,000 rows. With ten classes its product alone is 2.0 to 3.6 times faster than ours, on square tables of side 400 it was 15 times.
- `exp` of libmvec (Linux only) takes 10% off the digits and 18% off 100,000 rows with ten classes. A loop in plain Nim gives about half of that, at most 1 unit in the last place from the C library's `exp`; libmvec is up to 3 away.
- In JavaScript a product in WebAssembly, copies included, is about as fast as the fixed one with ten classes, and slower with two. `exp` there is slower.
- `max` over rows of ten is 7% of the digits' fit on C: ours to fix, on the roadmap.

## Terms

- **Fit**: the part of the program that learns the coefficients.
- **Loss**: the number a fit makes small; its slope says how it changes with each coefficient.
- **Stopwatch backend**: `watch.nim`, which passes each request to the CPU backend and times it.

## Not known

- Not timed: Nimony, `float32` in JavaScript, sparse rows, decompositions, Firefox and Safari, BLAS's function for a table and a column.

## Links

- [A logistic regression like scikit-learn's](https://pietroppeter.github.io/narry/devlog/a-logistic-regression-like-scikit-learns/)
- [The price of a small array](https://pietroppeter.github.io/narry/devlog/the-price-of-a-small-array/)
- [Roadmap](https://pietroppeter.github.io/narry/roadmap/)
