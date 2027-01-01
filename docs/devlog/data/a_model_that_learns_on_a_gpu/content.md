<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A model that learns on a GPU

```yaml
did:
  - {kind: faster, part: examples, what: "A logistic regression on a GPU waits once for each look at the loss: a large fit takes 80 ms in place of 320"}
  - {kind: faster, part: gpu, what: "An array moves between GPU and processor straight from memory to memory"}
  - {kind: fixed, part: examples, what: "In float32 the optimiser no longer stops early when the loss cannot tell a small step"}
```

## Point

narry's logistic regression ran on a GPU from the start, slowly, because its optimiser waited for a number from the GPU many times in each step. Now the table stays on the GPU, the optimiser is on the processor, and each look at the loss is one wait.

## Facts

- Times are milliseconds for a whole fit in `float32` on GitHub's Mac, best of six.
- 100,000 rows, 32 columns, 8 classes: 80 on the GPU (320 before), 337 with narry's loops on the processor, scikit-learn 217 with NumPy and 158 with PyTorch on the same GPU.
- 1,000 rows, 2 classes, nine steps: 124 waits before, 12 now. A wait is about a millisecond. The processor still wins there, 0.5 against 16.
- L-BFGS makes up to twenty small products in a step, and needs each answer before the next. With everything on the GPU each was a wait. scikit-learn also keeps SciPy's optimiser on the processor.
- The slopes and the loss come back in one array.
- `to` between GPU and processor now copies memory.
- In `float32` a step near the lowest point can lower the loss by less than its last digit, and the optimiser stopped. When the loss moves by no more than 16 units of its last digit, its change is now taken from the slopes at both ends of the step. Only in `float32` (decision 0124).
- The fit with uneven columns stopped at step 26, 102 parts in 1,000 from the best coefficients. Now: 47 steps, 0.02 parts. scikit-learn in `float32`: 39 steps, 2.8 parts.
- With 32 columns and 2 classes the GPU wins between 100,000 and a million rows. With 8 classes it is level with narry's loops at 10,000 and 4.2 times faster at 100,000.
- PyTorch is slower than narry up to 100,000 rows with 32 columns, and faster at a million (783 against 1001, 8 classes).
- PCA, unchanged: with 100,000 rows or more the GPU is two to three times faster than narry's loops, and NumPy is the fastest in every line. With 1,000 rows and 256 columns narry needs 103 ms and NumPy 8.4. narry takes singular values there, in plain Nim on the processor; scikit-learn was told to use the covariances.

## Terms

- Loss: how surprised the model is by the true classes. Slopes: how the loss changes with each coefficient.
- L-BFGS: the optimiser of scikit-learn and of narry's example.
- Backend: where an array's numbers live and who computes with them.

## Not known

- NVIDIA and AMD cards, and a Mac that is not shared, were not tried. Times can move by a third between runs, and by half for small tables.

## Links

- [The plan for a GPU](https://pietroppeter.github.io/narry/devlog/the-plan-for-a-gpu/), [An array in a GPU](https://pietroppeter.github.io/narry/devlog/an-array-in-a-gpu/), decision 0124
- `fits.nim`, `mac.txt`, `walk.nim`, `nine.nim`
