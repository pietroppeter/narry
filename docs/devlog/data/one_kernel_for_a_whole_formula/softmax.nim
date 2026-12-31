## The formula `softmax` of formulas/formulas.nim, as it was on 26 December 2026. The post quotes it; it is not run from here.
proc softmax*(Z: Array): Array {.canFail.} =
  let e = exp(Z - max(Z, axis = 1, keepdims = true))
  result = e / sum(e, axis = 1, keepdims = true)
