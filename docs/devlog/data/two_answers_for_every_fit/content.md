<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Two answers for every fit

```yaml
did:
  - {kind: added, part: referee, what: "Two answers for each fit: where scikit-learn stopped, and the lowest point"}
```

## Point

A logistic regression written with narry will be compared with scikit-learn's. scikit-learn stops before the lowest point of the loss, so its coefficients alone would make a better fit look wrong. The files therefore keep two answers for each fit: where scikit-learn stopped, and the lowest point.

## Facts

- `tools/fits.py` asked scikit-learn 1.10.0 and SciPy 1.18.1 and wrote three files in `reference/` (it writes more today): nine logistic regressions, `L-BFGS-B` on three functions, and `expit`, `log_expit` and `logsumexp`. CI never runs it.
- With its default `tol`, 1e-4, scikit-learn stops 3.5e-5 to 3.6e-4 of the largest coefficient away from the lowest point (a ninth fit is cut short on purpose). With `tol` 1e-8 no fit is more than 4.9e-8 away.
- The lowest point comes from Newton's method with 50 digits (mpmath), rounded once at the end.
- Plain gradient descent written with narry, 200 steps, ends 6e-16 from the lowest point and 3.6e-4 from scikit-learn's answer.
- With other processor instructions the default fits move by at most 8.0e-14, about a billion times less than they stop short, and take the same steps. With `tol` 1e-8 one fit moves by 4.0e-8, when OpenBLAS uses all that the machine has. The lowest points do not move by a bit.
- Each fit also keeps why scikit-learn stopped, the slope left, and `reach`: near the lowest point no coefficient is farther away than about `reach` times the largest slope.
- narry computes scikit-learn's loss at a given point to the last bit in all nine fits. Slopes and probabilities differ in the sixteenth digit.
- The programs live in `examples/` and use only what a user may import (decision 0067). Pietro agreed on 25 December 2026, with no plan to move them.
- Found awkward: reading the one number of `sum(x)`, and `asarray([1.0, 2.0])`, which did not compile without `@`.

## Terms

- Loss: how badly some coefficients explain the rows; a fit makes it small.
- `alpha`: the strength of the penalty for large coefficients.
- `tol`: the optimiser stops when no slope is larger.

## Not known

- Another C library and ARM processors were not tried: this was one machine with parts turned off.
- That SciPy's walks move more (4.9e-10) because of flat valleys is a guess.
- How close a fit must be is not in the files. Each test says it.

## Links

- `machines.py`, `machines.json`, `walk.nim`, here
- [Decision 0067](https://pietroppeter.github.io/narry/decisions/)
- [How an optimiser stops](https://pietroppeter.github.io/narry/devlog/how-an-optimiser-stops/)
- [LogisticRegression](https://scikit-learn.org/stable/modules/generated/sklearn.linear_model.LogisticRegression.html)
