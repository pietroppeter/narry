## The procedures of the library that the post shows, as they were on 25 December 2026 (commit 72e94e6), copied from
## `factors.nim` and, for `tableAt`, from `decompositions.nim`. This file is read by the page and never compiled.

proc floats(n: int): seq[float] =
  ## `n` zeros, in an array that an engine keeps as plain floats.
  hand(result, unwritten[float](n))
  let r = rowToWrite(result)
  var k = 0
  while k < n:
    r[k] = 0.0
    k = k + 1

proc give(dest: var Grid; source: Grid) =
  ## `dest = source` without a copy of the numbers, also where `dest` is a `var` parameter.
  dest.rows = source.rows
  dest.cols = source.cols
  dest.w = source.w
  hand(dest.at, source.at)

proc turn(a: Row[float]; xo, yo, n: int; c, s: float) {.inline.} =
  ## Turns two rows towards each other: x = c x + s y, y = c y - s x.
  var k = 0
  while k < n:
    let x = a[xo + k]
    let y = a[yo + k]
    a[xo + k] = c * x + s * y
    a[yo + k] = c * y - s * x
    k = k + 1

proc reflect(m: Mirrors; k: int; a: var Grid; fromCol: int; conjugate: bool; work: var seq[float]) =
  ## Mirror `k` on the columns of `a` from `fromCol` on: a = a - tau v (vᴴ a), with the conjugate of tau when asked.
  let re = m.re[k]
  let im = if conjugate: -m.im[k] else: m.im[k]
  if re == 0.0 and im == 0.0: return
  let w = a.w
  let n = (a.cols - fromCol) * w
  let x = rowToWrite(a.at)
  let v = rowOf(m.v.at)
  let t = rowToWrite(work)
  var j = 0
  while j < n:
    t[j] = 0.0
    j = j + 1
  var i = m.first + k
  while i < a.rows:
    let p = (k * m.v.cols + i) * w
    addTimes(t, 0, x, (i * a.cols + fromCol) * w, n, w, v[p], (if w == 2: -v[p + 1] else: 0.0))
    i = i + 1
  i = m.first + k
  while i < a.rows:
    let p = (k * m.v.cols + i) * w
    let vr = v[p]
    let vi = if w == 2: v[p + 1] else: 0.0
    addTimes(x, (i * a.cols + fromCol) * w, t, 0, n, w, -(re * vr - im * vi), -(re * vi + im * vr))
    i = i + 1

proc gone(d, e: seq[float]; k: int; nothing: float): bool {.inline.} =
  ## Whether the number beside the diagonal after place `k` is nothing: beside the whole table, or beside its two neighbours.
  abs(e[k]) <= nothing or abs(e[k]) <= 2.0 * eps * (abs(d[k]) + abs(d[k + 1]))

proc tableAt(s: Stack; k: int; by: var float): Grid =
  ## Table `k`, divided by a power of two, `by`, that brings its largest number near one: no digit changes, and no
  ## square of a number of it is infinite, or nothing.
  result = newGrid(s.rows, s.cols, s.w)
  let n = s.rows * s.cols * s.w
  var top = 0.0
  var j = 0
  while j < n:
    let x = s.v.f[k * n + j]
    result.at[j] = x
    if x > top: top = x
    if -x > top: top = -x
    j = j + 1
  by = 1.0
  if top > 0.0:
    while top >= 2.0:
      top = top * 0.5
      by = by * 2.0
    while top < 1.0:
      top = top * 2.0
      by = by * 0.5
    j = 0
    while j < n:
      result.at[j] = result.at[j] / by
      j = j + 1
