## The proof of M6: the two models of examples/ learn on the GPU and on the processor, from the same rows in float32, and the answers are
## compared. The rows are the ones that scikit-learn learned from (reference/scikit_learn/). `app.nim` runs it in the page, and with `isMainModule` it is a
## program: sh tools/gpu.sh r docs/devlog/data/milestone_six/learn.nim
import narry
import ../../../../tools/referee
import ../../../../tests/answers
import ../../../../examples/scikit_learn/logistic_regression
import ../../../../examples/scikit_learn/pca
import ../../../../reference/scikit_learn/logistic_regression as theirFits
import ../../../../reference/scikit_learn/pca as theirClouds

type
  Learned* = object
    ## What one case gave: how many rows and columns, the steps of the fit there and here, and how far apart the two answers are, as a part of
    ## the largest number of the answer.
    label*: string
    rows*, columns*, steps*, stepsHere*: int
    apart*: float

let fits* = parseReference(logisticRegressionCases).cases
let clouds* = parseReference(pcaCases).cases

proc rows(c: RefCase; name: string; backend: Backend): Array {.raises: ArrayError.} =
  let x = given(c, name, bkCpu)
  to((if dtype(x) == dtFloat64: astype(x, dtFloat32) elif dtype(x) == dtInt64: astype(x, dtInt32) else: x), backend)

proc apart(there, here: Array): float {.raises: ArrayError.} =
  let there = to(there, bkCpu)
  toFloat(max(abs(there - here))) / toFloat(max(abs(here)))

proc learnRegression*(c: RefCase): Learned {.raises: ArrayError.} =
  ## Fits the regression of a case twice.
  let settings = logisticRegression(alpha = arg(c, "alpha").floatValue, fitIntercept = arg(c, "intercept").boolValue,
                                    tol = arg(c, "tol").floatValue, maxIter = arg(c, "maxSteps").intValue)
  let there = settings.fit(rows(c, "X", bkGpu), rows(c, "y", bkGpu))
  let here = settings.fit(rows(c, "X", bkCpu), rows(c, "y", bkCpu))
  let size = shape(given(c, "X", bkCpu))
  Learned(label: c.label, rows: size[0], columns: size[1], steps: there.nIter, stepsHere: here.nIter, apart: apart(there.coef, here.coef))

proc learnDirections*(c: RefCase): Learned {.raises: ArrayError.} =
  ## Finds the directions of a case twice, and how much of the spread each holds.
  let there = pca().fit(rows(c, "X", bkGpu))
  let here = pca().fit(rows(c, "X", bkCpu))
  let size = shape(given(c, "X", bkCpu))
  Learned(label: c.label, rows: size[0], columns: size[1], apart: max(apart(there.explainedVariance, here.explainedVariance), apart(there.components, here.components)))

when isMainModule:
  proc main() {.raises: ArrayError.} =
    for c in fits:
      let l = learnRegression(c)
      echo "regression | ", l.label, " | ", l.rows, " | ", l.columns, " | ", l.steps, " | ", l.stepsHere, " | ", l.apart
    for c in clouds:
      let l = learnDirections(c)
      echo "pca | ", l.label, " | ", l.rows, " | ", l.columns, " | 0 | 0 | ", l.apart
  try: main()
  except ArrayError as e: quit(e.msg)
