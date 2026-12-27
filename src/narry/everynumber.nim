## A function of one number, for a whole array: `vectorize(f, x)` calls `f` once for each number of `x`, as NumPy's
## `vectorize` does. It is for what the functions of arrays say badly: a formula with a choice in it, a sum that stops
## when its terms are small enough, a function from another module.
##
## It is plain Nim, the same on every backend and on the three targets: the numbers leave the backend, the function
## runs on them, and the answers go back. The function is a value, called through its address, so it can come from
## anywhere and can hold what it needs from around it.
import dtypes, complexnumbers, values, shapes, backend, functions, defaults
import compat/[failing, handing]
include compat/canfail

# What a function of one number takes and gives is known where a program uses it, and only there.
when defined(nimony):
  {.pragma: checkedLater, untyped.}
  {.pragma: raisesAsF.}
else:
  {.pragma: checkedLater.}
  {.pragma: raisesAsF, effectsOf: f.}     # so a program marked `{.raises: ArrayError.}` can call it: `f` says what else may be raised

type
  Given = object
    ## What a program put after the function: an array, or one number.
    isNumber: bool      # `x` is then an array with no axes, on the CPU
    x: Array

  Column = object
    ## The numbers of one argument in reading order, held as the function takes them. `step` is 0 for one number.
    f: seq[float]
    i: seq[int]
    step: int

proc given(x: Array): Given = hand(result, Given(isNumber: false, x: x))
proc given(x: float): Given {.canFail.} = hand(result, Given(isNumber: true, x: asarray(x, bkCpu)))
proc given(x: int): Given {.canFail.} = hand(result, Given(isNumber: true, x: asarray(x, bkCpu)))
proc given(x: bool): Given {.canFail.} = hand(result, Given(isNumber: true, x: asarray(x, bkCpu)))
proc given(x: Complex[float]): Given {.canFail.} = hand(result, Given(isNumber: true, x: asarray(x, bkCpu)))

type Plan = object
  ## What the arguments say together: the shape they broadcast to, where the answer goes, and its dtype if it is floats.
  shape: seq[int]
  numbers: int
  home: Backend
  precise: DType

proc plan(xs: seq[Given]): Plan {.canFail.} =
  var shapes: seq[seq[int]] = @[]
  var home = defaultBackend
  var precise = dtBool
  for x in xs:
    if x.isNumber: continue
    if shapes.len == 0: home = backend(x.x)
    elif backend(x.x) != home:
      fail("vectorize: one array is on " & $home & " and another on " & $backend(x.x))
    shapes.add shape(x.x)
    let d = dtype(x.x)
    if isRealFloat(d) or isComplex(d):
      let part = (if d == dtFloat32 or d == dtComplex64: dtFloat32 else: dtFloat64)
      if precise == dtBool or part == dtFloat64: precise = part
  var together: seq[int] = @[]
  for s in shapes: together = broadcastShapes(together, s)
  if precise == dtBool: precise = fitted(dtFloat64, home)
  hand(result, Plan(shape: together, numbers: size(together), home: home, precise: precise))

proc column(x: Given; p: Plan; wanted: DType): Column {.canFail.} =
  ## An argument as the function takes it: a dtype goes where NumPy lets it go without a word, from bools to whole
  ## numbers to floats to complex numbers, and never back.
  hand(result, Column(f: @[], i: @[], step: (if x.isNumber: 0 else: 1)))
  var v = emptyValues(dtBool, @[0])
  if x.isNumber or shape(x.x) == p.shape: hand(v, values(x.x))
  else: hand(v, values(broadcastTo(x.x, p.shape)))
  let have = kind(v.dtype)
  case kind(wanted)
  of dkComplex:
    if have == dkComplex: hand(result.f, v.f)
    else:
      for t in v.f: (result.f.add t; result.f.add 0.0)
      for t in v.i: (result.f.add float(t); result.f.add 0.0)
      for t in v.u: (result.f.add float(t); result.f.add 0.0)
  of dkFloat:
    if have == dkComplex: fail("vectorize: the function takes a float, and the array holds complex numbers")
    if have == dkFloat: hand(result.f, v.f)
    else:
      for t in v.i: result.f.add float(t)
      for t in v.u: result.f.add float(t)
  of dkSigned, dkUnsigned:
    if have == dkFloat or have == dkComplex:
      fail("vectorize: the function takes a whole number, and the array holds " & $v.dtype)
    for t in v.i: result.i.add int(t)
    for t in v.u: result.i.add int(t)
  of dkBool:
    if have != dkBool: fail("vectorize: the function takes a bool, and the array holds " & $v.dtype)
    for t in v.i: result.i.add int(t)

proc heldAs(T: typedesc[float]): DType = dtFloat64
proc heldAs(T: typedesc[int]): DType = dtInt64
proc heldAs(T: typedesc[bool]): DType = dtBool
proc heldAs(T: typedesc[Complex[float]]): DType = dtComplex128

proc numberAt(T: typedesc[float]; c: Column; k: int): float {.inline.} = c.f[k * c.step]
proc numberAt(T: typedesc[int]; c: Column; k: int): int {.inline.} = c.i[k * c.step]
proc numberAt(T: typedesc[bool]; c: Column; k: int): bool {.inline.} = c.i[k * c.step] != 0
proc numberAt(T: typedesc[Complex[float]]; c: Column; k: int): Complex[float] {.inline.} =
  complex(c.f[2 * k * c.step], c.f[2 * k * c.step + 1])

proc keep(v: var Values; x: float) {.inline.} = v.f.add x
proc keep(v: var Values; x: int) {.inline.} = v.i.add int64(x)
proc keep(v: var Values; x: bool) {.inline.} = v.i.add (if x: 1'i64 else: 0'i64)
proc keep(v: var Values; x: Complex[float]) {.inline.} =
  v.f.add x.re
  v.f.add x.im

proc answers(p: Plan; d: DType): Values =
  ## Room for the answers. Floats are as precise as the arrays of floats that went in.
  var kept = fitted(d, p.home)
  if d == dtFloat64: kept = p.precise
  elif d == dtComplex128: kept = (if p.precise == dtFloat32: dtComplex64 else: dtComplex128)
  hand(result, Values(dtype: kept, shape: p.shape, f: @[], i: @[], u: @[]))
  if d == dtFloat64: hand(result.f, newSeqOfCap[float](p.numbers))

template called1(A, R, f, x: untyped): Array =
  let all: seq[Given] = @[given(x)]
  let p: Plan = plan(all)
  let xs: Column = column(all[0], p, heldAs(A))
  var v: Values = answers(p, heldAs(R))
  var k: int = 0
  while k < p.numbers:
    keep(v, f(numberAt(A, xs, k)))
    k = k + 1
  asarray(v, p.home)

template called2(A, B, R, f, x, y: untyped): Array =
  let all: seq[Given] = @[given(x), given(y)]
  let p: Plan = plan(all)
  let xs: Column = column(all[0], p, heldAs(A))
  let ys: Column = column(all[1], p, heldAs(B))
  var v: Values = answers(p, heldAs(R))
  var k: int = 0
  while k < p.numbers:
    keep(v, f(numberAt(A, xs, k), numberAt(B, ys, k)))
    k = k + 1
  asarray(v, p.home)

template called3(A, B, C, R, f, x, y, z: untyped): Array =
  let all: seq[Given] = @[given(x), given(y), given(z)]
  let p: Plan = plan(all)
  let xs: Column = column(all[0], p, heldAs(A))
  let ys: Column = column(all[1], p, heldAs(B))
  let zs: Column = column(all[2], p, heldAs(C))
  var v: Values = answers(p, heldAs(R))
  var k: int = 0
  while k < p.numbers:
    keep(v, f(numberAt(A, xs, k), numberAt(B, ys, k), numberAt(C, zs, k)))
    k = k + 1
  asarray(v, p.home)

proc vectorize*[A, R, X](f: proc (a: A): R; x: X): Array {.canFail, checkedLater, raisesAsF.} =
  ## Calls `f`, a function of one number, once for each number of `x`, in reading order, and gives an array of the
  ## answers: NumPy's `vectorize`. A function of two or three numbers takes two or three arrays, which broadcast, and
  ## a plain number stands in place of any of them.
  ##
  ## `f` takes and gives `float`, `int`, `bool` or `Complex[float]`, and that says the dtype of the answer: a function that
  ## gives a bool makes an array of bools. Floats are as precise as the arrays that went in, so `float32` gives
  ## `float32`. An array of whole numbers may go to a function that takes a float, and never the other way.
  ##
  ## `f` is called one number at a time, so a formula made of a few additions is faster with the operators. It is for
  ## a formula with a choice in it, a sum that knows when to stop, a function from another module.
  ##
  ## Where several functions share the name of `f`, the one of floats is taken. For another one, put it in a
  ## procedure of its own name: a compiler cannot tell which is meant.
  ##
  ## ```nim
  ## proc bump(t: float): float =
  ##   if abs(t) >= 1: 0.0 else: (1 - t * t) * (1 - t * t)
  ## echo vectorize(bump, asarray([-1.0, -0.5, 0.0, 0.5, 2.0]))
  ##
  ## proc common(a, b: int): int =          # the largest number that divides both
  ##   result = a
  ##   var rest = b
  ##   while rest != 0:
  ##     let next = result mod rest
  ##     result = rest
  ##     rest = next
  ## echo vectorize(common, asarray([[12], [35]]), asarray([8, 10]))
  ## echo vectorize(common, asarray([6, 9, 14]), 21)
  ##
  ## # one line gives your function a form for arrays, with its own name
  ## proc bump(x: Array): Array {.raises: ArrayError.} = vectorize(bump, x)
  ## echo dtype(bump(asarray([0.5], dtFloat32)))
  ## ```
  ## ```text
  ## [0.0, 0.5625, 1.0, 0.5625, 0.0]
  ## [[4, 2], [1, 5]]
  ## [3, 3, 7]
  ## dtFloat32
  ## ```
  result = called1(A, R, f, x)

proc vectorize*[A, B, R, X, Y](f: proc (a: A; b: B): R; x: X; y: Y): Array {.canFail, checkedLater, raisesAsF.} =
  result = called2(A, B, R, f, x, y)

proc vectorize*[A, B, C, R, X, Y, Z](f: proc (a: A; b: B; c: C): R; x: X; y: Y; z: Z): Array {.canFail, checkedLater, raisesAsF.} =
  result = called3(A, B, C, R, f, x, y, z)

# The same for floats alone. A compiler that is told the types picks the right one of several functions with one name, so
# `vectorize(sin, x)` works, and a function and its form for arrays can share a name.
proc vectorize*[X](f: proc (a: float): float; x: X): Array {.canFail, checkedLater, raisesAsF.} =
  result = called1(float, float, f, x)

proc vectorize*[X, Y](f: proc (a, b: float): float; x: X; y: Y): Array {.canFail, checkedLater, raisesAsF.} =
  result = called2(float, float, float, f, x, y)

proc vectorize*[X, Y, Z](f: proc (a, b, c: float): float; x: X; y: Y; z: Z): Array {.canFail, checkedLater, raisesAsF.} =
  result = called3(float, float, float, float, f, x, y, z)

when defined(nimony):
  # a function that holds something from around it is another type there
  proc vectorize*[A, R, X](f: proc (a: A): R {.closure.}; x: X): Array {.canFail, checkedLater.} =
    result = called1(A, R, f, x)

  proc vectorize*[A, B, R, X, Y](f: proc (a: A; b: B): R {.closure.}; x: X; y: Y): Array {.canFail, checkedLater.} =
    result = called2(A, B, R, f, x, y)

  proc vectorize*[A, B, C, R, X, Y, Z](f: proc (a: A; b: B; c: C): R {.closure.}; x: X; y: Y; z: Z): Array {.canFail, checkedLater.} =
    result = called3(A, B, C, R, f, x, y, z)

  proc vectorize*[X](f: proc (a: float): float {.closure.}; x: X): Array {.canFail, checkedLater.} =
    result = called1(float, float, f, x)

  proc vectorize*[X, Y](f: proc (a, b: float): float {.closure.}; x: X; y: Y): Array {.canFail, checkedLater.} =
    result = called2(float, float, float, f, x, y)

  proc vectorize*[X, Y, Z](f: proc (a, b, c: float): float {.closure.}; x: X; y: Y; z: Z): Array {.canFail, checkedLater.} =
    result = called3(float, float, float, float, f, x, y, z)
