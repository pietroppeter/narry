## A number with more digits than a float64: a whole part and 168 binary places, about 50 decimals, in eight pieces of 24 bits.
## Each piece is a whole number in a float, because a float is exact up to 2^53 on every target, JavaScript included.
import std/math

const
  pieces* = 8
  base = 16777216.0        # 2^24

type Long* = object
  neg*: bool
  at*: array[pieces, float]   ## at[0] is the whole part, at[1] counts 2^-24, at[2] counts 2^-48, and so on

proc long*(x: float): Long =
  ## A float64, exactly (down to the last piece).
  var rest = abs(x)
  result = Long(neg: x < 0.0)
  for i in 0 ..< pieces:
    let whole = floor(rest)
    result.at[i] = whole
    rest = (rest - whole) * base

proc toFloat*(a: Long): float =
  result = 0.0
  for i in countdown(pieces - 1, 0): result = result / base + a.at[i]
  if a.neg: result = -result

proc smaller(a, b: Long): bool =
  ## Whether a is nearer to zero than b.
  for i in 0 ..< pieces:
    if a.at[i] != b.at[i]: return a.at[i] < b.at[i]
  false

proc addTo*(r: var Long; a, b: Long; minus = false) =
  ## r = a + b, or a - b.
  let bNeg = b.neg != minus
  if a.neg == bNeg:
    var carry = 0.0
    for i in countdown(pieces - 1, 0):
      var s = a.at[i] + b.at[i] + carry
      carry = 0.0
      if i > 0 and s >= base:
        s -= base
        carry = 1.0
      r.at[i] = s
    r.neg = bNeg
  else:
    let turned = smaller(a, b)
    var borrow = 0.0
    for i in countdown(pieces - 1, 0):
      var s = (if turned: b.at[i] - a.at[i] else: a.at[i] - b.at[i]) - borrow
      borrow = 0.0
      if s < 0.0:
        s += base
        borrow = 1.0
      r.at[i] = s
    r.neg = (if turned: bNeg else: not bNeg)

proc multiplyTo*(r: var Long; a, b: Long) =
  ## r = a * b, as at school: each piece by each piece. What falls below the last piece is dropped. `r` is not `a` nor `b`.
  var carry = 0.0
  for k in countdown(pieces, 0):          # one piece more than is kept, for its carry
    var sum = carry
    for i in max(0, k - pieces + 1) .. min(k, pieces - 1): sum += a.at[i] * b.at[k - i]
    if k == 0: r.at[0] = sum
    else:
      carry = floor(sum / base)
      if k < pieces: r.at[k] = sum - carry * base
  r.neg = a.neg != b.neg

proc `+`*(a, b: Long): Long =
  result = Long()
  addTo(result, a, b)
proc `-`*(a, b: Long): Long =
  result = Long()
  addTo(result, a, b, minus = true)
proc `*`*(a, b: Long): Long =
  result = Long()
  multiplyTo(result, a, b)

proc text*(a: Long; decimals: int): string =
  ## In decimals, cut and not rounded.
  var x = a
  result = (if a.neg: "-" else: "") & $int(x.at[0])
  if decimals > 0: result.add '.'
  for d in 1 .. decimals:
    x.at[0] = 0.0
    var carry = 0.0
    for i in countdown(pieces - 1, 1):
      let s = x.at[i] * 10.0 + carry
      carry = floor(s / base)
      x.at[i] = s - carry * base
    result.add char(ord('0') + int(carry))

proc parseLong*(s: string): Long =
  ## A decimal text such as "-0.7436438870371587", with no exponent.
  result = Long()
  var i = 0
  let neg = s.len > 0 and s[0] == '-'
  if neg: i = 1
  var whole = 0.0
  while i < s.len and s[i] >= '0' and s[i] <= '9':
    whole = whole * 10.0 + float(ord(s[i]) - ord('0'))
    inc i
  if i < s.len and s[i] == '.':
    for j in countdown(s.len - 1, i + 1):         # from the last digit: add it, divide everything by ten
      if s[j] < '0' or s[j] > '9': continue
      result.at[0] = float(ord(s[j]) - ord('0'))
      var rest = 0.0
      for k in 0 ..< pieces:
        let v = result.at[k] + rest * base
        result.at[k] = floor(v / 10.0)
        rest = v - result.at[k] * 10.0
  result.at[0] = whole
  result.neg = neg
