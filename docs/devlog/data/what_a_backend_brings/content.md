<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# What a backend brings

```yaml
did:
  - {kind: found, part: requests, what: "Another array under scikit-learn brings 10 to 45 times on a GPU, and little on the same processor"}
```

## Point

scikit-learn and SciPy can compute on arrays that are not NumPy's. On a GPU that brings about 10 to 45 times for scikit-learn's own code; on the same processor it brings little, and can cost. narry's fit is slower than NumPy's mostly because of one product, which our own loop does badly. (25 December 2026.)

## Facts

- Three ways to change what computes: another BLAS under NumPy; another array handed to scikit-learn (the Array API standard, experimental); another library with the same names, such as cuML.
- Published gains of the second way, by the people who build it: `LinearDiscriminantAnalysis` 45× with PyTorch on a GPU and 1.9× with PyTorch on a processor; `RidgeCV` 10×, beside one core; a pipeline 15×; `Ridge` up to 12×.
- About 25 of some 200 scikit-learn estimators accept other arrays. Of SciPy's 1,175 public functions, 405 say they take a PyTorch tensor, 196 of those on a GPU, and 612 say nothing.
- Our test, no GPU, one thread, six functions, PyTorch beside NumPy: `Ridge` 2.2× and `LinearDiscriminantAnalysis` 1.9× as fast (a singular value decomposition, most likely Intel's MKL); four even or slower.
- narry 0.1.2, a logistic regression on 100,000 × 20, one thread: 132 ms, NumPy 45. The two matrix products take 78 of the 132, and other functions of narry 45. `X.T @ g` takes 6.9 ms against NumPy's 0.6, about 12 times as long; `X @ w` 0.8 against 0.6.
- The numbers of `X.T` lie in the order of `X`, so our loop jumps twenty numbers at each step. narry's Arraymancer backend gives this product to the same loop, so it does not help.
- The compiled loss is not the reason: NumPy without it takes 42 ms.
- Who switched replaced the library: rapids-singlecell (52 minutes to under half a minute, by its authors; 15× for one step, by an independent group), TomocuPy (20 to 30 times), and Capital One, bunq and TGen, by NVIDIA's claims.
- `cuml.accel` runs scikit-learn programs unchanged: median training 5.8 times faster; of 168 timings, 66 at least 10 times faster and 43 slower.
- New step: *A table on its side, times a vector*.
- Pietro, 26 December 2026: a GPU focus for phase 5 might make sense, after a research step on GPUs.

## Terms

- Backend: what does the computing under a program.
- BLAS: the library that does NumPy's matrix products.
- Fit: the training of a model.

## Not known

- Whether some organization uses scikit-learn or SciPy on another array: we found none that says so.
- How much of the slow product is the order of the loop.
- NumPy with MKL was not tried; NVIDIA's customers' pages were not read.

## Links

- Scripts and measurements: beside this file
- [narry for Python](https://pietroppeter.github.io/narry/devlog/narry-for-python/)
- [Python Array API Standard, SciPy 2023](https://proceedings.scipy.org/articles/gerudo-f2bc6f59-001)
- [scikit-learn's list](https://scikit-learn.org/dev/modules/array_api.html)
