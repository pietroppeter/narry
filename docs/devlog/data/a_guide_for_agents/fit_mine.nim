## The case fit, ported by the thread that writes the guide, before there was one: its last version.
import std/math
import narry
when defined(nimony): import std/syncio

proc huber(r, d: float): float =
  if abs(r) <= d: 0.5 * r * r else: d * (abs(r) - 0.5 * d)

proc zeta(s: float): float =
  result = 0.0
  var n = 1.0
  var sign = 1.0
  while true:
    let term = sign / pow(n, s) * exp(-0.05 * n)
    result += term
    if abs(term) < 1e-12: return
    n += 1
    sign = -sign

proc main() {.raises: ArrayError.} =
  let x = linspace(0, 4, 9)
  let y = asarray([1.1, 1.9, 3.2, 3.9, 30.0, 6.1, 6.8, 8.2, 8.9])
  let A = stack([x, onesLike(x)], axis = 1)
  var w = ones(9)
  var beta = zeros(2)
  var r = y
  for _ in 0 ..< 30:
    let weighted = (A * w[_, newaxis]).T
    try: beta = solve(weighted ∙ A, weighted ∙ y)
    except NoAnswerError: beta = zeros(2)
    r = y - A ∙ beta
    w = where(abs(r) <= 1, 1.0, 1 / maximum(abs(r), 1e-12))
  echo round(beta * 1e5) / 1e5
  echo round(vectorize(huber, r, 1.0) * 1e4) / 1e4
  echo round(vectorize(zeta, asarray([[1.0, 2.0], [0.5, 3.0]])) * 1e8) / 1e8
  let bad = r > 5
  y[bad] = (A ∙ beta)[bad]
  echo sum(bad), " ", round(y * 1e3) / 1e3

try: main()
except ArrayError as e: echo e.msg
