## Rays that walk through the landscape of land.nim, two ways: a table of rays with narry, all of them a step at a time, and a
## loop, one ray after the other. Then the light on what they met, for the picture that narry draws in the post.
from std/math import sin, cos
import narry
import land

const
  far* = 260.0
  most* = 160
  eyeTurn = 0.0
  eyeLift = 2.6

type Rays* = object
  start*: Point[float]
  way*: Point[Array]     ## one direction for each pixel, as three rows

proc length(p: Point[Array]): Array = sqrt(p.x * p.x + p.y * p.y + p.z * p.z)

proc raysOf*(rows, columns: int): Rays =
  ## The eye of the page's figure: on a circle around the snowman, looking across it.
  let start = (x: -8.2 * sin(eyeTurn), y: eyeLift, z: -8.2 * cos(eyeTurn))
  let down = (1.9 - start.y) / sqrt(asarray([start.z * start.z + (1.9 - start.y) * (1.9 - start.y)]))[0].toFloat
  let level = sqrt(asarray([1.0 - down * down]))[0].toFloat
  # the eye looks along z, so right is x, and up leans back by as much as the look goes down
  let x = reshape(broadcastTo((2.0 * (arange(columns) + 0.5) - float(columns)) / float(rows), [rows, columns]), [-1])
  let y = reshape(broadcastTo(expandDims((float(rows) - 2.0 * (arange(rows) + 0.5)) / float(rows), 1), [rows, columns]), [-1])
  var way = (x: x, y: 1.75 * down + level * y, z: 1.75 * level - down * y)
  let long = length(way)
  Rays(start: start, way: (way.x / long, way.y / long, way.z / long))

proc along(r: Rays; gone: Array; way: Point[Array]): Point[Array] =
  (r.start.x + gone * way.x, r.start.y + gone * way.y, r.start.z + gone * way.z)

type Walked* = object
  gone*: Array        ## how far each ray went
  asked*: int         ## how many distances were asked for

proc walkAll*(r: Rays): Walked =
  ## Every ray asks at every step. One that has met something stands still.
  var gone = zerosLike(r.way.x)
  for step in 1 .. most:
    let free = land(along(r, gone, r.way))
    let walking = logicalAnd(free >= 0.0007 * gone + 0.0005, gone < far)
    result.asked += gone.size
    if not toBool(any(walking)): break
    gone = gone + where(walking, free, 0.0)
  result.gone = gone

proc walkThose*(r: Rays): Walked =
  ## Only the rays that still walk ask: the table gets shorter as they arrive.
  result.gone = zerosLike(r.way.x)
  var gone = result.gone
  var which = arange(gone.size)
  var way = r.way
  for step in 1 .. most:
    let free = land(along(r, gone, way))
    result.asked += gone.size
    let walking = logicalAnd(free >= 0.0007 * gone + 0.0005, gone < far)
    result.gone[which] = gone
    if not toBool(any(walking)): return
    gone = (gone + free)[walking]
    which = which[walking]
    way = (way.x[walking], way.y[walking], way.z[walking])
  result.gone[which] = gone

proc walkOne*(start, way: Point[float]; steps: var int): float =
  ## One ray, on plain numbers.
  for step in 1 .. most:
    let free = land((x: start.x + result * way.x, y: start.y + result * way.y, z: start.z + result * way.z))
    inc steps
    if free < 0.0007 * result + 0.0005 or result >= far: return
    result += free

proc walkLoop*(r: Rays): tuple[gone: seq[float]; asked: int] =
  let (x, y, z) = (toFloats(r.way.x), toFloats(r.way.y), toFloats(r.way.z))
  result.gone = newSeq[float](x.len)
  for i in 0 ..< x.len: result.gone[i] = walkOne(r.start, (x: x[i], y: y[i], z: z[i]), result.asked)

proc clay*(r: Rays; gone: Array): Array =
  ## The light of a lamp up on the left on a landscape of one gray stuff: 0 is black and 1 white.
  let p = along(r, gone, r.way)
  let e = 0.0006 * gone + 0.001
  let n = (x: land((p.x + e, p.y, p.z)) - land((p.x - e, p.y, p.z)), y: land((p.x, p.y + e, p.z)) - land((p.x, p.y - e, p.z)),
           z: land((p.x, p.y, p.z + e)) - land((p.x, p.y, p.z - e)))
  let lamp = (x: -0.55, y: 0.55, z: -0.63)
  let light = maximum((n.x * lamp.x + n.y * lamp.y + n.z * lamp.z) / length(n), 0.0)
  where(gone < far, 0.12 + 0.85 * light, 0.05)
