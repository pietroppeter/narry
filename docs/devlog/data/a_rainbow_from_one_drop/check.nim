## Checks rainbow.nim on every backend and both dtypes of floats: against the formulas of the books, against what must hold for any
## light, and with two drops whose rainbow must be nothing. Prints a line for each thing it asked. targets.sh runs it on Nim, in
## JavaScript and on Nimony; the post runs it when the page is built.
when defined(nimony): import std/syncio
from std/math import sqrt, arcsin, arccos, PI
import narry
import narry/defaults
import ../rays_through_a_glass_ball/tracer
import colours, rainbow

proc sure(condition: bool; what: string) {.raises: ArrayError.} =
  if not condition: fail("check failed: " & what)

proc largest(x: Array): float {.raises: ArrayError.} = toFloat(max(abs(x)))

proc formulaBow*(index: float; bounces: int): float =
  ## Where the bow stands, from the formula of the books: the height at which the turn of a ray stops changing, and its turn there.
  let k = float(bounces)
  let height = sqrt(1.0 - (index * index - 1.0) / (k * (k + 2.0)))
  let turn = 2.0 * arcsin(height) - 2.0 * (k + 1.0) * arcsin(height / index) + k * PI
  abs(PI - turn) / degree

proc checkRainbow*(): seq[string] {.raises: ArrayError.} =
  ## Every check, and what was asked.
  result = @[]
  sure largest(waterIndex(asarray(waves)) - asarray(waterIndex20)) < 1e-8, "the index of water"
  result.add "the index of water: the numbers of the package iapws, for 36 colours"
  for index in waterIndex20:
    for bounces in [1, 2]:
      sure abs(bow(index, bounces) - formulaBow(index, bounces)) < 1e-4, "where the bow stands"
  result.add "both bows, 36 colours: the traced rays turn back where the formula says"
  var tables = 0
  let want = skyTable({offTheDrop, oneBounce, twoBounces}, zeros([1]), rays = 1000)
  for backend in Backend:
    for dtype in [dtFloat64, dtFloat32]:
      if not held(dtype, backend): continue
      let like = zeros([1], dtype, backend)
      let near = if dtype == dtFloat64: 1e-12 else: 2e-3
      let heights = evenly(500, like)
      # all the light that meets a drop leaves it again, after some number of bounces
      var left = 1.0 - share(heights, 1.333, 0)
      for bounces in 1 .. 60: left = left - share(heights, 1.333, bounces)
      let cosOut = sqrt(1.0 - heights * heights)
      let cosIn = sqrt(1.0 - heights * heights / (1.333 * 1.333))
      let across = ((cosOut - 1.333 * cosIn) / (cosOut + 1.333 * cosIn)) ^ 2
      let upright = ((1.333 * cosOut - cosIn) / (1.333 * cosOut + cosIn)) ^ 2
      left = left - ((1.0 - across) ^ 2 + (1.0 - upright) ^ 2) / 2.0
      sure largest(left[_, 0 .. 480]) < near, "no light is lost"
      # the light off the outside is the share that the tracer of the glass ball gives
      let rays = sunlight(heights)
      let drop = Ball(radius: 1.0)
      sure largest(meet(rays, distance(rays, drop), drop, 1.333).share - share(heights, 1.333, 0)) < near, "the mirror"
      let got = asarray(toFloats(skyTable({offTheDrop, oneBounce, twoBounces}, like, rays = 1000)))
      sure largest(reshape(got, [-1]) - reshape(want, [-1])) < (if dtype == dtFloat64: 1e-9 else: 0.05), "the same sky"
      inc tables
  result.add "light: none is lost, and the mirror is the glass ball's"
  result.add "the sky: the same on every backend and dtype, " & $tables & " times"
  # a drop that bends nothing sends nothing back
  sure largest(skyTable({offTheDrop, oneBounce, twoBounces}, zeros([1]), rays = 500, sameForAll = 1.0)) == 0.0, "index 1"
  result.add "a drop that bends nothing (index 1): a sky with no light in it"
  # water that bends every colour alike makes a bow with no colour
  let white = skyTable({oneBounce, twoBounces}, zeros([1]), rays = 500, sameForAll = 1.333)
  sure largest(max(white, axis = 1) - min(white, axis = 1)) < 2e-5 * toFloat(max(white)), "a white bow"
  result.add "a drop that bends every colour alike: a bow, and it is white"

when isMainModule:
  proc main() {.raises: ArrayError.} =
    for line in checkRainbow(): echo line
  try: main()
  except ArrayError as e: echo e.msg
