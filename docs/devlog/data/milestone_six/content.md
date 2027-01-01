<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Milestone M6, and a look back at the GPU

```yaml
did:
  - {kind: added, part: gpu, what: "narry's tests pass on a GPU, and two models learn there with the processor's answers"}
```

## Point

M6 is reached: narry's test suite passes with its arrays on a GPU, on Linux and a Mac, and a logistic regression and a PCA learn there with the answers they give on the processor. A button lets a reader run that proof on their own GPU.

## Facts

- A program asks for the GPU by putting its rows there: `X.to(bkGpu)`.
- Each step of the regression: the GPU computes the loss and its slopes from all the rows, the processor chooses the next coefficients.
- The proof: 20 small tables, in `float32`. The GPU's answers and the processor's differ by at most about 0.00001 of the largest number, where 0.001 is allowed.
- A fit on GitHub's Mac, 8 classes and 32 columns, processor against GPU (lower is faster): 4.2 and 29 ms at 1,000 rows, 30 and 32 at 10,000, 337 and 80 at 100,000. With 2 classes the GPU needs more than 100,000 rows to win; the PCA about 100,000 rows of 32 columns. Small tables lose because each wait for the GPU costs about a millisecond.
- The suite runs for the dtypes a GPU has: `bool`, `int32`, `uint32`, `float32`. A function may be 4 units of the last digit away, and a sum of more than 128 numbers one.
- The phase: 55 merges in about twelve hours on 26 December, 12 steps besides this post, 7 side quests.
- Went well: obstacles were removed first; a slow and right version checked the fast ones; every push was tried on a real GPU; one program ran everywhere through WebGPU.
- Went badly: the first timings measured the wait; Chrome's compiler on a Mac spoiled `exp`; a cache of ten million lines was nearly merged; old posts stopped building when an example changed; one step took three hours, part of them waiting for an answer.
- CI: 174 runs, 35 cancelled, 8 failed, all on pull requests. A push waits about five minutes.
- New rules: read `git diff --stat` before a push; try the GPU's functions in Chrome on a Mac; a dated post keeps its own copy of the examples' code; proposed decisions go to Pietro as a numbered list.
- Phase 6 has 16 planned steps, too many for its goal.
- Pietro decided: reading numbers in a page works both ways, `values(y)` at once and `await fetch(y)` later (decision 0125).

## Terms

- Kernel: the small program that a GPU's workers run.
- WebGPU: the standard, made for browsers, through which narry reaches a GPU.
- Side quest: a playful or curious post beside the steps.

## Not known

- NVIDIA and AMD cards, Windows, and phones have not been tried.
- Whether 40 side quests that waited through two clean-ups stay on the list: a question for Pietro.

## Links

- [A model that learns on a GPU](https://pietroppeter.github.io/narry/devlog/a-model-that-learns-on-a-gpu/)
- [One kernel for a whole formula](https://pietroppeter.github.io/narry/devlog/one-kernel-for-a-whole-formula/)
- [A GPU in a page](https://pietroppeter.github.io/narry/devlog/a-gpu-in-a-page/)
