## A function of one number over a whole array: `vectorize`, on every backend.
import std/[assertions, math]
import narry
import narry/defaults
include narry/compat/canfail

proc bump(t: float): float = (if abs(t) >= 1.0: 0.0 else: exp(1.0 - 1.0 / (1.0 - t * t)))
proc bump(x: Array): Array {.canFail.} = vectorize(bump, x)
proc even(t: int): bool = t mod 2 == 0
proc digits(t: int): int = (if t < 10: 1 else: 1 + digits(t div 10))
proc third(t: int): float = float(t) / 3.0
proc opposite(t: bool): bool = not t
proc turn(z: Complex[float]): Complex[float] = complex(-z.im, z.re)
proc size2(z: Complex[float]): float = z.re * z.re + z.im * z.im
proc away(a, b: float): float = sqrt(a * a + b * b)
proc raised(t: float; n: int): float =
  result = 1.0
  for i in 0 ..< n: result = result * t
proc clip(x, lo, hi: float): float = max(lo, min(hi, x))

proc same(a, b: Array; dtype: DType): bool {.canFail.} =
  dtype(a) == dtype and shape(a) == shape(b) and toBool(all(a == b))

proc checks(backend: Backend) {.canFail.} =
  let long = held(dtFloat64, backend)
  let f = (if long: dtFloat64 else: dtFloat32)
  let i = (if long: dtInt64 else: dtInt32)
  let x = asarray([-1.5, 0.0, 0.5], f, backend)
  # one argument: each kind of number in, each kind out, and the backend kept
  let bumped = bump(x)
  assert backend(bumped) == backend and dtype(bumped) == f and shape(bumped) == @[3]
  assert toBool(all(abs(bumped - asarray([0.0, 1.0, 0.7165313105737893], f, backend)) < 1.0e-6))
  let n = asarray([[7, 10], [123, 4000]], i, backend)
  assert same(vectorize(even, n), asarray([[false, true], [false, true]], backend), dtBool)
  assert same(vectorize(digits, n), asarray([[1, 2], [3, 4]], i, backend), i)
  assert same(vectorize(third, asarray([3, 6], i, backend)), asarray([1.0, 2.0], f, backend), f)
  assert same(vectorize(opposite, asarray([true, false], backend)), asarray([false, true], backend), dtBool)
  # precision follows the arrays of floats, not the plain numbers
  assert dtype(vectorize(bump, asarray([0.5], dtFloat32, backend))) == dtFloat32
  assert dtype(vectorize(away, asarray([0.5], dtFloat32, backend), 2.0)) == dtFloat32
  # whole numbers and bools may go to a function that takes floats
  assert same(vectorize(away, asarray([3, 0], i, backend), asarray([4, 1], i, backend)), asarray([5.0, 1.0], f, backend), f)
  # broadcasting, a view, a plain number on each side, and two types at once
  let column = asarray([[3.0], [5.0], [8.0]], f, backend)
  assert same(vectorize(away, column, asarray([4.0, 0.0], f, backend))[0], asarray([5.0, 3.0], f, backend), f)
  assert shape(vectorize(away, column, asarray([4.0, 0.0], f, backend))) == @[3, 2]
  assert same(vectorize(raised, 2.0, asarray([0, 3, 5], i, backend)), asarray([1.0, 8.0, 32.0], f, backend), f)
  assert same(vectorize(raised, asarray([2, 3], i, backend), 2), asarray([4.0, 9.0], f, backend), f)
  assert same(vectorize(digits, n.T), asarray([[1, 3], [2, 4]], i, backend), i)
  assert same(vectorize(clip, x, -1, 0.25), asarray([-1.0, 0.0, 0.25], f, backend), f)
  # nothing in, nothing out, and the dtype all the same
  assert shape(vectorize(even, zeros([0, 2], i, backend))) == @[0, 2]
  assert dtype(vectorize(even, zeros([0, 2], i, backend))) == dtBool
  # a function that holds something from around it
  let k = 3.0
  let scaled = proc (t: float): float {.closure.} = t * k
  assert same(vectorize(scaled, asarray([1.0, 2.0], f, backend)), asarray([3.0, 6.0], f, backend), f)
  # a float never becomes a whole number without a word
  when failuresCanBeCaught:
    assert fails(vectorize(digits, x))
    assert fails(vectorize(opposite, n))
    assert fails(vectorize(away, zeros([2], f, backend), zeros([3], f, backend)))
  if held(dtComplex128, backend):
    let z = asarray([complex(1.0, 2.0), complex(0.0, -1.0)], backend)
    assert same(vectorize(turn, z), z * complex(0.0, 1.0), dtComplex128)
    assert same(vectorize(size2, z), asarray([5.0, 1.0], backend), dtFloat64)
    assert dtype(vectorize(turn, x)) == dtComplex128
    when failuresCanBeCaught: assert fails(vectorize(bump, z))

proc numbersAlone() {.canFail.} =
  let one = vectorize(digits, 512)
  assert ndim(one) == 0 and toInt(one) == 3
  assert same(vectorize(digits, asarray([5, 250], dtUint8)), asarray([1, 3]), dtInt64)
  # two backends in one call are a mistake
  when failuresCanBeCaught: assert fails(vectorize(away, asarray([1.0], bkCpu), asarray([1.0], bkTape)))

proc main() {.canFail.} =
  for backend in Backend: checks(backend)
  numbersAlone()

when failuresCanBeCaught:
  try: main()
  except ArrayError as e: assert false, e.msg
else: main()
