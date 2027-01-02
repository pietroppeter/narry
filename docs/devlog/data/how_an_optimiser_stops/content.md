<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# How an optimizer stops

```yaml
did:
  - {kind: found, part: examples, what: "scikit-learn's optimizer stops far from the lowest point, but always near the same place, so ours can be held to it"}
```

## Point

Research before narry's logistic regression. scikit-learn's optimizer, L-BFGS, stops far from the lowest point of the loss, but always at nearly the same place. So a fit of ours can be held to 1e-6 of scikit-learn's coefficients, when it converges.

## Facts

- Nine logistic regressions were fitted. In the seven that converged within 100 steps, scikit-learn's coefficients are 0.0002 to 0.24 from the lowest point, as its default tolerance (no slope over 0.0001) allows.
- On four settings of one processor they differ by less than 1e-8. Each step is computed from the ones before by the same arithmetic, so a last-bit difference stays small in a short walk. In a walk of about 300 steps it grows: *digits* at a tolerance of 1e-8 ends 8e-5 apart.
- L-BFGS remembers the last ten steps and how the slope changed over each. One remembered step takes the test valley from 1,197 steps to 43, and a hard fit from 13,382 to 27.
- SciPy's version uses a small matrix and a Cholesky decomposition because it allows bounds. Without bounds the textbook's two loops are the same formula. On the fits that converged they took as many steps as SciPy's, and the coefficients differ by at most 3e-10 times the largest one. narry writes the two loops.
- The search along a direction is ported from SciPy. With a simpler one, four of the seven fits end in the same place, and *digits* ends 0.07 from SciPy's answer.
- A small slope means near only where the ground is curved. Distance is at most about the slope times the *reach*, the largest row sum, without signs, of the inverse of the second derivatives.
- Two fits ran out of steps. Both have columns of very different sizes. On raw breast cancer the coefficients are off by 28, and 18 of 569 predictions differ from the lowest point's.
- In narry, on Nim, Nimony and JavaScript, six of the fits take scikit-learn's number of steps, and those that converge end within 3e-12 of its coefficients.

## How a fit is compared (decision 0069)

1. The loss and its gradient at one given point.
2. scikit-learn's own answer: as many steps, give or take one, and coefficients within 1e-6 of the largest. Pietro said yes to this line.
3. The lowest point: within twice the slope times the reach.
4. A fit that runs out of steps must only run out in the original too.

## Terms

- Gradient: the slope in each direction.
- Converged: stopped by a rule before the limit of steps.

## Not known

- Other processors than one Intel Xeon; sample weights, sparse data, fits without a penalty.
- narry on scikit-learn's own data sets.

## Links

- `stop.json`, `walk.nim`, `search.nim`, here; decision 0069.
- SciPy's `lbfgsb.c`; Liu and Nocedal, 1989; Byrd, Nocedal and Schnabel, 1994.
