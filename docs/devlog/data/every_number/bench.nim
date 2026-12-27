## Nanoseconds a number, the best of many runs: a function of one number over an array, with `vectorize`, with a loop
## typed by hand and, where there is one, with functions of arrays. measure.sh runs it on the three targets.
import std/monotimes
when defined(nimony): import std/[syncio, math]
else: import std/math
import narry
import ../which_piece_of_scipy/gamma
include narry/compat/canfail

proc now(): float =
  when defined(nimony): result = float(getMonoTime().ticks)
  else: result = float(ticks(getMonoTime()))

proc report(name: string; n: int; ns: float) = echo name, " | ", n, " | ", round(ns * 1000.0) / 1000.0

template best(name: string; n: int; body: untyped) =
  block:
    var least = 1.0e30
    var spent = 0.0
    while spent < 4.0e8:
      let t = now()
      body
      let took = now() - t
      spent = spent + took
      if took < least: least = took
    report(name, n, least / float(n))

proc bump(t: float): float =
  ## 1 in the middle, 0 from 1 on, and smooth.
  if abs(t) >= 1.0: result = 0.0
  else: result = exp(1.0 - 1.0 / (1.0 - t * t))

proc bumpWithArrays(x: Array): Array {.canFail.} =
  let inside = abs(x) < 1
  let t = where(inside, x, 0.0)
  result = where(inside, exp(1.0 - 1.0 / (1.0 - t * t)), 0.0)

proc polynomial(t: float): float = (t * 2.0 + 1.0) * t - 3.0

proc byHand(x: Array): Array {.canFail.} =
  let numbers = toFloats(x)
  var answers: seq[float] = @[]
  for t in numbers: answers.add bump(t)
  result = asarray(answers)

proc polynomialByHand(x: Array): Array {.canFail.} =
  let numbers = toFloats(x)
  var answers: seq[float] = @[]
  for t in numbers: answers.add polynomial(t)
  result = asarray(answers)

proc main() {.canFail.} =
  let (shapes, waits) = (linspace(1.5, 6.0, 4)[_, newaxis], linspace(0.1, 9.0, 7))
  if not toBool(all(vectorize(gammainc, shapes, waits) == gammaincLoop(shapes, waits))): echo "ERROR not the same bits"
  for n in [100, 100_000]:
    let x = linspace(0.01, 45.0, n)
    let a = full([n], 4.0)
    best("gammainc, vectorize", n): discard vectorize(gammainc, a, x)
    best("gammainc, by hand", n): discard gammaincLoop(a, x)
    best("gammainc, arrays", n): discard gammainc(a, x)
    let t = linspace(-1.5, 1.5, n)
    best("bump, vectorize", n): discard vectorize(bump, t)
    best("bump, by hand", n): discard byHand(t)
    best("bump, arrays", n): discard bumpWithArrays(t)
    best("polynomial, vectorize", n): discard vectorize(polynomial, t)
    best("polynomial, by hand", n): discard polynomialByHand(t)
    best("polynomial, arrays", n): discard (t * 2.0 + 1.0) * t - 3.0

try: main()
except: echo "it failed"
