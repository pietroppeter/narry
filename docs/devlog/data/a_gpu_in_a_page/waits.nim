## The same loop as `loop.nim`, for a program compiled to WebAssembly (`waits.sh`). There Nim knows when an array is not used any more, and
## a program that reads a number may be put to sleep by the page (`waits.js`). `loop` is written as on a Mac: nothing in it knows that it is in a page.
import narry, narry/backends/gpu

proc loop(items, turns: int32): float {.exportc, raises: [].} =
  ## Turns of a formula, a number read every ten.
  try:
    var x = ones([int(items)], backend = bkGpu)
    for k in 1 .. int(turns):
      x = x * 0.5 + 1.0
      if k mod 10 == 0: result = toFloat(item(sum(x), []))
  except ArrayError as e:
    echo e.msg
    result = -1.0

proc bell(items: int32): float {.exportc, raises: [].} =
  ## One formula, and its sum.
  try:
    let x = linspace(-3.0, 3.0, int(items), dtype = dtFloat32, backend = bkGpu)
    result = toFloat(item(sum(exp(-(x * x))), @[]))
  except ArrayError as e:
    echo e.msg
    result = -1.0

proc rooms(): int32 {.exportc.} = int32(gpuCounts().rooms)
