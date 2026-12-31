## The new loop of `max` and `min` as it was when this post was written: a piece of src/narry/backends/cpu/folds.nim.

proc quickLargest*[T: Plain](op: BinaryOp; first: T; x: Row[T]; i, n: int): T {.noinline.} =
  ## `laneLargest` for a long row of floats on C. What makes a float slow there is the question whether what is kept is
  ## a NaN, asked at each number. Here `lanes` keeps the larger ones as if there were no NaN, which is one instruction
  ## of a processor, and `strange` remembers a NaN if one went by: then the careful loop goes over the row again.
  ## The two loops of 32 are apart, and their length is written in them, so that every C compiler sees what they are.
  ## Not for WebAssembly: Emscripten's clang (23.0.0git, in Pyodide 314) stops with an error of its own on it.
  template folding(theOp: BinaryOp) =
    var lanes {.noinit.}: array[manyLanes, T]
    var strange {.noinit.}: array[manyLanes, T]
    for t in 0 ..< manyLanes:
      lanes[t] = x[i + t]
      strange[t] = x[i + t]
    var k = 0
    while k + manyLanes <= n:
      for t in 0 ..< manyLanes:
        when theOp == bMaximum: lanes[t] = (if lanes[t] > x[i + k + t]: lanes[t] else: x[i + k + t])
        else: lanes[t] = (if lanes[t] < x[i + k + t]: lanes[t] else: x[i + k + t])
      for t in 0 ..< manyLanes:
        strange[t] = (if x[i + k + t] == x[i + k + t]: strange[t] else: x[i + k + t])
      k = k + manyLanes
    for t in 0 ..< manyLanes:
      if strange[t] != strange[t]: return laneLargest(theOp, first, x, i, n)
    result = first
    for t in 0 ..< manyLanes: result = plain(theOp, result, lanes[t])
    while k < n:
      result = plain(theOp, result, x[i + k])
      k = k + 1
  if op == bMaximum: folding(bMaximum)
  else: folding(bMinimum)

