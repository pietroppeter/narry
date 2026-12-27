## The case fit, ported by a helper that had the guide: its first version, which ran on both compilers.
import std/math
import narry
when defined(nimony): import std/syncio

proc huber(r: float): float =                    # one number, d = 1
  let d = 1.0
  result = if abs(r) <= d: 0.5 * r * r else: d * (abs(r) - 0.5 * d)

proc zeta(s: float): float =                     # a sum that stops when its terms are small
  result = 0.0
  var n = 1
  var sign = 1.0
  while true:
    let term = sign / pow(float(n), s) * exp(-0.05 * float(n))
    result += term
    if abs(term) < 1e-12: return result
    n += 1
    sign = -sign

proc rounded(x: Array, digits: int): Array {.raises: ArrayError.} =
  let scale = pow(10.0, float(digits))
  result = round(x * scale) / scale

proc main() {.raises: ArrayError.} =
  let x = linspace(0, 4, 9)
  var y = asarray([1.1, 1.9, 3.2, 3.9, 30.0, 6.1, 6.8, 8.2, 8.9])
  let A = stack([x, onesLike(x)], axis = 1)
  var w = ones(9)
  var beta = zeros(2)
  var r = y
  for step in 1 .. 30:                           # a line that one far point cannot pull
    let weighted = (A * w[_, newaxis]).T
    try:
      beta = solve(weighted ∙ A, weighted ∙ y)
    except NoAnswerError:
      beta = zeros(2)
    r = y - A ∙ beta
    w = where(abs(r) <= 1, 1.0, 1 / maximum(abs(r), 1e-12))
  echo rounded(beta, 5)
  echo rounded(vectorize(huber, r), 4)
  echo rounded(vectorize(zeta, asarray([[1.0, 2.0], [0.5, 3.0]])), 8)
  let bad = r > 5
  y[bad] = (A ∙ beta)[bad]
  echo toInt(sum(bad)), " ", rounded(y, 3)

try: main()
except ArrayError as e: echo "failed: ", e.msg
