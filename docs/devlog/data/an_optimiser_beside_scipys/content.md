<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# An optimizer beside SciPy's

```yaml
did:
  - {kind: added, part: examples, what: "L-BFGS, which takes SciPy's steps and ends in the same places"}
  - {kind: found, part: examples, what: "SciPy's L-BFGS can report success halfway when the function has no finite number, and ours goes on"}
```

## Point

L-BFGS written with narry takes SciPy's steps: as many steps and as many looks, ending in the same place. It differs on purpose where the function has no number (infinity or NaN). There SciPy can stop halfway and report success, and narry's turns back and arrives.

## Facts

- `examples/scipy/optimize.nim` (152 lines) and `search.nim` (137, a port of SciPy's C). The program calls the function and hands the height and the gradient to `tell`.
- Compared with SciPy 1.18.1: eleven walks, with the reason for stopping, steps, looks, heights and last place. 32 searches along a direction, 246 looks, at the same places to nine digits.
- Nine regressions, at two tolerances, take as many steps as scikit-learn's. At the default tolerance their coefficients are within 1e-12 of scikit-learn's.
- All of it on Nim, Nimony and JavaScript; the walks and fits on both backends.
- `x - log(x)` from 10, with infinity at 0 and below: SciPy looks at 10, 9, 5, -35, 5 and reports convergence at 5. The lowest point is 1. The curve through an infinity gives a length that is NaN, `fmax(NaN, 0)` makes it 0, and standing still counts as arriving.
- With NaN in place of infinity, SciPy arrives near 1 from 10, and finds no way down from (30, 2).
- Of eight SciPy methods only L-BFGS-B reports success away from the lowest point. TNC stays at 10 and says it failed. SciPy 1.14.1 stops at 5 too.
- narry's rule: a look without a number was too far, so the next is half as far. It arrives in 18 looks. A start without a number ends the walk (`lost`).
- Pietro's answer: ours may differ, since this is an example and it looks like a bug of SciPy's.
- Time of a step without the function, less is better: 650 coefficients 37 µs, SciPy 41, JavaScript 176; 100,000 coefficients 4.3 ms, SciPy 7.1, JavaScript 30.8.
- On the backend that records, a step takes 12.0 ms in a walk of 40 steps, against 0.06 on the CPU backend, about 200 times slower, because it computes earlier steps again. Reading places and gradients out brings it to 6.5 ms.

## Terms

- Look: one place where the function is asked. Step: a move the optimizer accepts.
- Gradient: the array of the slopes.

## Not known

- Whether other versions of SciPy than 1.18.1 and 1.14.1 stop at 5.
- Whether SciPy's tracker has an issue about infinity and this method: we found none, in a search that was not exhaustive.
- A wrong gradient can look like a success, in SciPy and here.

## Links

- `no_number.json`, `other_methods.json`, `speed_*.txt`, `measure.sh`, here
- [How an optimizer stops](https://pietroppeter.github.io/narry/devlog/how-an-optimiser-stops/), the method from scratch
- Decisions 0069 and 0075
- [SciPy's C code](https://github.com/scipy/scipy/blob/v1.18.1/scipy/optimize/src/lbfgsb.c), issue [6264](https://github.com/scipy/scipy/issues/6264)
