## Checks the landscape: a table of points gives the bits of one point at a time, on every backend; and the free ball around a point
## is really free. With `points` it writes points and distances for check.js, which asks the GPU's version of the same formulas.
import std/[random, strformat, strutils]
from std/math import sqrt
import narry
import land, shapes

type Table = tuple[x, y, z: seq[float]]

proc somewhere(many: int): Table =
  ## Points near the snowman, among the trees and in the mountains.
  var r = initRand(32)
  for i in 0 ..< many:
    let s = [4.0, 20.0, 80.0, 190.0][i mod 4]
    let (x, z) = (r.rand(-s .. s), r.rand(-s .. s))
    result.x.add x
    result.y.add height(x, z) + r.rand(0.0 .. 1.0) * s / 4.0
    result.z.add z

proc sameBits*(many = 20_000): float =
  ## The largest difference between the table and one point at a time.
  let t = somewhere(many)
  for backend in Backend:
    let all = toFloats(land((x: asarray(t.x, backend = backend), y: asarray(t.y, backend = backend), z: asarray(t.z, backend = backend))))
    for i in 0 ..< many: result = max(result, abs(all[i] - land((x: t.x[i], y: t.y[i], z: t.z[i]))))

proc unsafe*(many = 400_000): tuple[asked, inside: int; deepest: float] =
  ## Goes from each point as far as its distance allows, any way, and counts the times it ends inside something.
  let t = somewhere(many)
  var r = initRand(7)
  for i in 0 ..< many:
    let p = (x: t.x[i], y: t.y[i], z: t.z[i])
    let free = land(p)
    if free <= 0.0: continue
    inc result.asked
    let (a, b, c) = (r.gauss, r.gauss, r.gauss)
    let far = 0.999 * free / sqrt(a * a + b * b + c * c)
    let there = measure((x: p.x + far * a, y: p.y + far * b, z: p.z + far * c), 0.25).real
    if there < -1e-4 * free:
      inc result.inside
      result.deepest = max(result.deepest, -there)

when isMainModule:
  import std/os
  if paramCount() > 0 and paramStr(1) == "points":
    let t = somewhere(4096)
    for i in 0 ..< t.x.len: echo &"{t.x[i]} {t.y[i]} {t.z[i]} {land((x: t.x[i], y: t.y[i], z: t.z[i]))}"
  else:
    echo "table and point | ", sameBits()
    let u = unsafe()
    echo &"free balls | {u.asked} | {u.inside} | {u.deepest:.2f}"
