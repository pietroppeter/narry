<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A logistic regression like scikit-learn's

```yaml
did:
  - {kind: added, part: examples, what: "A logistic regression that takes scikit-learn's steps and ends at its coefficients"}
  - {kind: open, part: examples, what: "Row weights, a warm start and sparse rows are not written"}
```

## Point

A logistic regression written with narry, in `examples/`, takes scikit-learn's steps and ends at its coefficients. The library did not have to change.

## Facts

- Digits: 1797 pictures of 8 by 8 pixels. It learns from 1200 and is asked about 597. The same 70 steps as scikit-learn, 640 coefficients less than 2e-10 apart, the same 597 answers, 47 of them wrong (score 0.921).
- Nine small fits beside scikit-learn 1.10.0: the same number of steps, coefficients within 7e-14 on Nim. The test, which allows a millionth of the largest coefficient, passes on Nim, Nimony and JavaScript.
- Both programs stop well before the lowest point of the loss, at the same place, because of the default tolerance. With a tolerance 10,000 times smaller (284 steps, scikit-learn 291) one answer of the 597 changes, and 47 are still wrong.
- `softmax` and `logsumexp` subtract the largest score of a row first, because `exp(1000)` is too big for a float.
- The loss is not written with `log(p)`, because `p` can be 0 and that gave NaN. For two classes it is `logaddexp(0.0, z) - Y * z`.
- The optimiser has the settings that scikit-learn passes to SciPy, since others would stop somewhere else.
- The most common mistake, 10 times, is a 1 taken for a 9: the stem of these 1s is where a 9 has its right side.
- One difference: scikit-learn's logarithm of a very small probability is `-inf`. With two classes it happens early, because the other probability is taken as `1 - p`. Ours computes each logarithm from its own score and gives the number, such as -45.63.
- `fit` gives back another object (decision 0078, accepted by Pietro), so `predict` before `fit` does not compile. `model.fit(X, y)` alone on a line does not compile either.
- Awkward in the library: no classes with names; every new array must be told its backend; `asarray(x, bkTape)` needs `backend =`; `include narry/compat/canfail` for Nimony; `expit`, `logsumexp` and `softmax` were written for the third time, and are now in `examples/scipy/special.nim`.

## Terms

- Score: a row times the coefficients of a class, plus its intercept.
- Surprise: minus the logarithm of the probability given to the true class. Loss: the mean surprise plus a penalty on large coefficients (`alpha`).
- Backend: what holds an array's numbers and computes with them.

## Not known

- Whether most of the 1s taken for a 9 are by one person: a guess.
- The digits were not tried on Nimony, nor on the backend that records.
- Not written: weights, warm start, `l1_ratio`, sparse rows, other solvers. Answers are always `float64`.

## Links

- [Watch a line learn to separate points](https://pietroppeter.github.io/narry/devlog/watch-a-line-learn/), [An optimiser beside SciPy's](https://pietroppeter.github.io/narry/devlog/an-optimiser-beside-scipys/), [Where a fit spends its time](https://pietroppeter.github.io/narry/devlog/where-a-fit-spends-its-time/)
- Decisions 0069 and 0078; [the digits](https://archive.ics.uci.edu/dataset/80/optical+recognition+of+handwritten+digits), CC BY 4.0
