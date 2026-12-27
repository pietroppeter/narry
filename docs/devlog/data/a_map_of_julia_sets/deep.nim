## The Mandelbrot set and the Julia sets at any depth, one point at a time: one path followed with many digits, and every point of a
## picture as a small distance from it. The shader deep.wgsl does the same on a GPU, in float32.
import std/math
import digits

const far* = 65536.0        ## a path that is farther than 256 from the middle (this is its square) has left for good

type
  Path* = object
    ## Where a path goes, turn by turn, as ordinary floats. The digits were needed to follow it, not to say where it is.
    x*, y*: seq[float]

  Paths* = object
    ## What a picture needs: the path of `c` from 0 and, for a Julia set seen elsewhere than around 0, the path of its middle.
    x*, y*: seq[float]
    start*, zero*: int      ## where the points of the picture begin, and where the path from 0 does
    last*, zeroLast*: int   ## the last place of each

  Seen* = object
    ## What is known of a point: the turns it stayed, with a fraction, or -1; how far the set is, in pixels; which way is uphill.
    turns*, distance*, ux*, uy*: float

proc follow*(zx, zy, cx, cy: Long; limit: int): Path =
  ## The path of z = z * z + c from (zx, zy), with all the digits, until it leaves or for `limit` turns.
  result = Path(x: @[toFloat(zx)], y: @[toFloat(zy)])
  var x = zx
  var y = zy
  var xx = Long()
  var yy = Long()
  var xy = Long()
  var d = Long()
  for n in 1 .. limit:
    multiplyTo(xx, x, x)
    multiplyTo(yy, y, y)
    multiplyTo(xy, x, y)
    addTo(d, xx, yy, minus = true)
    addTo(x, d, cx)
    addTo(d, xy, xy)
    addTo(y, d, cy)
    let fx = toFloat(x)
    let fy = toFloat(y)
    result.x.add fx
    result.y.add fy
    if fx * fx + fy * fy > far: break

proc paths*(fromZero: Path): Paths =
  ## For the Mandelbrot set, whose points all begin at 0, and for a Julia set seen around 0.
  Paths(x: fromZero.x, y: fromZero.y, last: fromZero.x.len - 1, zeroLast: fromZero.x.len - 1)

proc paths*(middle, fromZero: Path): Paths =
  ## For a Julia set whose picture has its middle elsewhere.
  Paths(x: middle.x & fromZero.x, y: middle.y & fromZero.y, start: 0, zero: middle.x.len,
        last: middle.x.len - 1, zeroLast: middle.x.len + fromZero.x.len - 1)

proc look*(p: Paths; julia: bool; right, up, pixel: float; limit: int): Seen =
  ## The point that is `right` and `up` from the middle of the picture, whose pixels are `pixel` wide.
  var (dx, dy) = (0.0, 0.0)               # how far this point's path is from the one we know
  var (cx, cy) = (right, up)
  let unit = (if julia: 1.0 else: pixel)
  var (sx, sy) = (0.0, 0.0)               # the slope: how fast the path moves when the point does
  if julia:
    (dx, dy) = (right, up)
    (cx, cy) = (0.0, 0.0)
    sx = unit
  var m = p.start
  var last = p.last
  var zx = p.x[m] + dx
  var zy = p.y[m] + dy
  for n in 1 .. limit:
    let slope = 2.0 * (zx * sx - zy * sy) + (if julia: 0.0 else: unit)
    sy = 2.0 * (zx * sy + zy * sx)
    sx = slope
    let ax = 2.0 * p.x[m] + dx            # d = (2 Z + d) d + c
    let ay = 2.0 * p.y[m] + dy
    let next = ax * dx - ay * dy + cx
    dy = ax * dy + ay * dx + cy
    dx = next
    inc m
    zx = p.x[m] + dx
    zy = p.y[m] + dy
    let size = zx * zx + zy * zy
    if size > far:
      let r = sqrt(size)
      let s = max(sqrt(sx * sx + sy * sy), 1e-300)
      let (ux, uy) = ((zx * sx + zy * sy) / (r * s), (zy * sx - zx * sy) / (r * s))
      return Seen(turns: float(n) + 1.0 - log2(ln(size) / ln(far)), distance: 2.0 * r * ln(r) / s * (unit / pixel), ux: ux, uy: uy)
    if julia and abs(sx) + abs(sy) < 1e-16: break       # it is being pulled into a cycle: it will never leave
    if size < dx * dx + dy * dy or m == last:           # nearer to 0 than to the path: go on beside the path from 0
      dx = zx
      dy = zy
      m = p.zero
      last = p.zeroLast
  Seen(turns: -1.0)
