<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The plan for a GPU

```yaml
did:
  - {kind: found, part: gpu, what: "A GPU wins when it gets much work and is asked for few answers"}
```

## Point

The next phase of narry puts an array on a GPU, through WebGPU (26 December 2026). Three trials came before the plan: a recording that remembers what it computed, how right a GPU's functions are, and a model fitted in `float32`. The plan: ten steps, eight side quests.

## Facts

- A GPU wins when it gets much work and is asked for few answers, because waiting for an answer is slow: 0.4 to 1.2 ms on GitHub's shared Mac.
- The tape writes operations down and runs them when a number is read. Today it forgets what it computed on the way, so in a walk of 40 steps, a step of our optimiser takes 12.6 ms on average. If it keeps the numbers of arrays that the program still holds, it takes 0.12 ms (0.06 with no tape). So no *compute this now* is needed.
- On Apple's GPU the worst answer near 1 of `log` is 666,408 units in the last place away; `tanh(100)` is NaN; `NaN == NaN` is true. Our own `log` and `tanh` are at most 2.0 and 3.2 units away. Our `log` takes a third longer.
- The GPU that Linux plays on the processor, in our CI, has other errors.
- Nine logistic regressions in `float32` on the processor give the classes of `float64`, for the five new points each was asked about. Seven are as close to the best answer. Two stop early because the loss stands still; one of these, with very uneven columns, ends a tenth away from the best coefficients.
- `zeros(3)` on a backend without 64 bits: `float32`, and a whole number `int32`. A dtype that is named is never changed. Pietro said yes (decision 0115).
- Stretches: before the GPU; a first backend that answers everything, slowly; one kernel for a whole formula, and a matrix product; models that learn, and a web page; the milestone.
- Milestone M6 now says: answers in `float32`, and two programs by name, the logistic regression and the PCA.
- Risks: a GPU may never win for a fit; times on the shared Mac move; Nimony may not compile the way to WebGPU.

## Terms

- Kernel (shader in graphics): the small program that a GPU runs for each number.
- Tape: narry's backend that records operations and runs them later.
- Unit in the last place: the distance from a float to the next one.

## Not known

- What joining a formula in one kernel is worth on a Mac: 10.0 and 9.6 ms in one run, 13.7 and 6.3 in the next. On the GPU played by the processor: 47 ms against 10.
- From which size a GPU wins a fit.

## Links

- Data: `trial.nim`, `linux.txt`, `mac.txt`, `remembers.txt`, `fit32.txt`, `plan.json`, beside this file
- [A GPU for narry](https://pietroppeter.github.io/narry/devlog/a-gpu-for-narry/)
- [Decision 0115](https://pietroppeter.github.io/narry/decisions/)
