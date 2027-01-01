<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A backend with no float64

```yaml
did:
  - {kind: added, part: requests, what: "A backend says which dtypes it holds, and a dtype nobody named is the backend's own"}
  - {kind: added, part: tests, what: "half, a test backend with no number of 64 bits"}
  - {kind: fixed, part: examples, what: "The logistic regression and the optimiser compute in the dtype of their data"}
```

## Point

Most graphics cards have no `float64`, and WebGPU has no number of 64 bits. Now each backend says which dtypes it holds, and where nobody named a dtype narry uses the backend's own: `zeros(3)` is `float32` there. A dtype that the program names is never changed: it fails, and the message lists what there is. Pietro accepted this as decision 0115.

## Facts

- `half` is a test backend. It computes with the CPU backend and holds only `bool`, `int32`, `uint32` and `float32`, so a wrong answer there is narry's fault and not a graphics card's.
- Of 56 formulas collected from scikit-learn, SciPy and textbooks, 51 run on `half` unchanged, at worst 1 part in 5 million from NumPy's answers. Four need complex numbers, one names `float64`.
- Of 19,356 cases (calls with NumPy's answer), 6,494 can be asked of `half`, and all pass, with two units in the last place allowed for rounding. The others are about dtypes it lacks.
- narry chose 64 bits in many places: new arrays, `arange`, whole numbers divided, sums of bools, positions (`argsort`, masks), `int32` with `float32`, random numbers.
- `fitted` gives a backend's own dtype for one that narry chose; `checkHeld` fails for one that was named.
- `linspace`, `arange`, `eye` and the random whole numbers have two forms now, with and without `dtype`. With a default of `dtFloat64` a procedure could not tell whether the program had named it.
- The logistic regression and the optimiser now compute in the dtype of their data, as scikit-learn does. In `float32` eight of nine fits take as many steps as scikit-learn in `float64`.
- The ninth, with columns of very different sizes, stops after 26 steps and not 45: a step lowers the loss from 0.44603097 to 0.44603095, which `float32` cannot tell apart. Its probabilities are off by about 1 in 2,000. The remedy is to bring the columns to one scale.
- Cost on the CPU backend: at most about 35 ns on a call with three numbers.

## Terms

- **Backend**: the part of narry that stores the arrays and computes with them.
- **Named dtype**: one that the program writes, such as `dtFloat64`.
- **Loss**: a number that says how wrong the predictions are; a fit lowers it.

## Not known

- No graphics card was used.
- What a fit should say when its digits run out is left to a later step.

## Links

- Decision 0115: https://pietroppeter.github.io/narry/decisions/#0115-a-backend-without-64-bits-makes-float32-when-no-dtype-is-asked-for
- Default dtypes in the standard: https://data-apis.org/array-api/latest/API_specification/data_types.html#default-data-types
- The plan for a GPU: https://pietroppeter.github.io/narry/devlog/the-plan-for-a-gpu/
