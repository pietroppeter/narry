## The ways to run a formula that was typed while the program runs, of the post *Type a formula, see its landscape*.
import std/math
import narry
import formula

# ---- one: the list is read once, and every step is an operation on whole arrays

proc overArrays*(f: Formula; x, y: Array; t = 0.0): Array {.raises: ArrayError.} =
  ## `x` is a row and `y` a column, so narry broadcasts them to a table when a step needs both.
  var pile: seq[Array] = @[]
  for s in f.steps:
    if s.op in twoToOne:
      let b = pile.pop
      let a = pile.pop
      pile.add(case s.op
        of opAdd: a + b
        of opSubtract: a - b
        of opMultiply: a * b
        of opDivide: a / b
        of opPower: a ^ b
        of opMin: minimum(a, b)
        else: maximum(a, b))
    elif s.op in oneToOne:
      let a = pile.pop
      pile.add(case s.op
        of opNegate: -a
        of opSquare: square(a)
        of opSin: sin(a)
        of opCos: cos(a)
        of opTan: tan(a)
        of opAsin: asin(a)
        of opAcos: acos(a)
        of opAtan: atan(a)
        of opSinh: sinh(a)
        of opCosh: cosh(a)
        of opTanh: tanh(a)
        of opExp: exp(a)
        of opLog: log(a)
        of opSqrt: sqrt(a)
        of opAbs: abs(a)
        of opFloor: floor(a)
        else: sign(a))
    else:
      pile.add(case s.op
        of opX: x
        of opY: y
        of opT: asarray(t, backend = backend(x))
        of opR: sqrt(square(x) + square(y))
        of opA: atan2(y, x)
        else: asarray(s.value, backend = backend(x)))
  result = broadcastTo(pile[0], broadcastShapes(x.shape, y.shape))

# ---- two: the list is read again for every number

proc signOf(v: float): float = (if v > 0.0: 1.0 elif v < 0.0: -1.0 else: v)

# Nim's `min(NaN, 0.5)` is 0.5: a comparison with a NaN is false, so the NaN is lost. An array's `minimum` keeps it.
proc smaller(a, b: float): float = (if a != a or b != b: a + b elif b < a: b else: a)
proc larger(a, b: float): float = (if a != a or b != b: a + b elif b > a: b else: a)

type Height* = proc (x, y: float): float {.closure, raises: [].}

proc heightOf*(f: Formula; t = 0.0): Height =
  ## The formula as a function of two numbers, for `vectorize`: a closure, which holds the steps and a pile to work on.
  let steps = f.steps
  var pile = newSeq[float](mostDeep + 1)
  result = proc (x, y: float): float {.closure, raises: [].} =
    var top = -1
    for i in 0 ..< steps.len:
      case steps[i].op
      of opNumber: (inc top; pile[top] = steps[i].value)
      of opX: (inc top; pile[top] = x)
      of opY: (inc top; pile[top] = y)
      of opT: (inc top; pile[top] = t)
      of opR: (inc top; pile[top] = sqrt(x * x + y * y))
      of opA: (inc top; pile[top] = arctan2(y, x))
      of opNegate: pile[top] = -pile[top]
      of opSquare: pile[top] = pile[top] * pile[top]
      of opSin: pile[top] = sin(pile[top])
      of opCos: pile[top] = cos(pile[top])
      of opTan: pile[top] = tan(pile[top])
      of opAsin: pile[top] = arcsin(pile[top])
      of opAcos: pile[top] = arccos(pile[top])
      of opAtan: pile[top] = arctan(pile[top])
      of opSinh: pile[top] = sinh(pile[top])
      of opCosh: pile[top] = cosh(pile[top])
      of opTanh: pile[top] = tanh(pile[top])
      of opExp: pile[top] = exp(pile[top])
      of opLog: pile[top] = ln(pile[top])
      of opSqrt: pile[top] = sqrt(pile[top])
      of opAbs: pile[top] = abs(pile[top])
      of opFloor: pile[top] = floor(pile[top])
      of opSign: pile[top] = signOf(pile[top])
      of opAdd: (dec top; pile[top] = pile[top] + pile[top + 1])
      of opSubtract: (dec top; pile[top] = pile[top] - pile[top + 1])
      of opMultiply: (dec top; pile[top] = pile[top] * pile[top + 1])
      of opDivide: (dec top; pile[top] = pile[top] / pile[top + 1])
      of opPower: (dec top; pile[top] = pow(pile[top], pile[top + 1]))
      of opMin: (dec top; pile[top] = smaller(pile[top], pile[top + 1]))
      of opMax: (dec top; pile[top] = larger(pile[top], pile[top + 1]))
    pile[0]
