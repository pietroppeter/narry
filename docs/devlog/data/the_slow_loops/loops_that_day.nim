## Three procedures as they were when this post was written: `roundHalfEven` of src/narry/kernels.nim, `spread` of
## src/narry/backends/cpu.nim and `eachRepeated` of src/narry/functions.nim.

proc roundHalfEven*(a: float): float {.inline.} =
  ## The nearest whole number, and of two that are as near, the even one: 0.5 becomes 0, 1.5
  ## becomes 2, 2.5 becomes 2. It is how NumPy and Python round, and not how Nim's `round`
  ## does (away from zero). The sign of a zero is kept: -0.2 becomes -0.0.
  ##
  ## ```nim
  ## echo round(asarray(@[0.5, 1.5, 2.5, -0.2]))
  ## ```
  ## ```text
  ## [0.0, 2.0, 2.0, -0.0]
  ## ```
  # From 2 to the 52 on, a float64 has no digit left for a fraction. So adding that much to a smaller
  # number rounds it, to the even one of two as near, and taking it away again leaves the
  # whole number: an addition and a subtraction, and nothing to choose for each item.
  let size = abs(a)
  let whole = (size + wholeFrom) - wholeFrom
  result = withSignOf((if size < wholeFrom: whole else: size), a)       # a NaN stays one

proc spread[T](z: var seq[T]; v: T) =
  ## The same number in every place.
  let row = rowToWrite(z)
  let n = z.len
  var k = 0
  while k < n:
    row[k] = v
    k = k + 1

proc eachRepeated(x: Array; times, ax: int): Array {.canFail.} =
  ## Every element as many times: read `times` times over along an axis of its own, which takes no
  ## memory, then copied into numbers of its own.
  if times < 0: fail("an element repeated " & $times & " times")
  let each = expandDims(x, ax + 1)
  var s = shape(each)
  s[ax + 1] = times
  let read = copy(broadcastTo(each, s))
  s = shape(x)
  s[ax] = s[ax] * times
  result = reshape(read, s)
