## The landscape of land.wgsl again, in Nim: the distance from a point to everything there is, and a walk along rays. The same text
## works on one point, three floats, and on a table of points, three arrays of narry's. Written for the post *Drawing with distances*.
from std/math import sin, exp, sqrt, floor
import narry
import shapes

type Point*[T] = tuple[x, y, z: T]

# one number, with the names narry has for arrays
proc where(which: bool; a, b: float): float = (if which: a else: b)
proc clip(x, least, most: float): float = min(max(x, least), most)

proc smoothstep[T: FloatOrArray](a, b: float; x: T): T =
  let t = clip((x - a) / (b - a), 0.0, 1.0)
  t * t * (3.0 - 2.0 * t)
proc off[T: FloatOrArray](p: Point[T]; x, y, z: float): Point[T] = (p.x - x, p.y - y, p.z - z)

# ---- shapes

proc ball[T: FloatOrArray](p: Point[T]; r: float): T = sqrt(p.x * p.x + p.y * p.y + p.z * p.z) - r

proc box[T: FloatOrArray](p: Point[T]; wide, tall, deep: float): T =
  let (x, y, z) = (abs(p.x) - wide, abs(p.y) - tall, abs(p.z) - deep)
  let (a, b, c) = (maximum(x, 0.0), maximum(y, 0.0), maximum(z, 0.0))
  sqrt(a * a + b * b + c * c) + minimum(maximum(x, maximum(y, z)), 0.0)

proc cone[T: FloatOrArray](p: Point[T]; high, wide: T): T =
  let long = sqrt(high * high + wide * wide)
  maximum((sqrt(p.x * p.x + p.z * p.z) * high + (p.y - high) * wide) / long, -p.y)

proc stick[T: FloatOrArray](p: Point[T]; a, b: Point[float]; r: float): T =
  let (x, y, z) = (b.x - a.x, b.y - a.y, b.z - a.z)
  let along = clip(((p.x - a.x) * x + (p.y - a.y) * y + (p.z - a.z) * z) / (x * x + y * y + z * z), 0.0, 1.0)
  ball((p.x - a.x - along * x, p.y - a.y - along * y, p.z - a.z - along * z), r)

# ---- the ground

proc ridge[T: FloatOrArray](x: T): T = 1.0 - abs(sin(x))

proc height*[T: FloatOrArray](x, z: T): T =
  let r = sqrt(x * x + z * z)
  let small = 0.10 * sin(0.5 * x + 0.3 * z) + 0.08 * sin(0.7 * z - 0.2 * x + 1.0)
  let hills = smoothstep(9.0, 42.0, r) * (2.6 + 1.7 * sin(0.13 * x + 0.06 * z + 1.0) + 1.4 * sin(0.12 * z - 0.08 * x))
  let lake = 3.6 * exp(-((x - 3.0) * (x - 3.0) + (z - 25.0) * (z - 25.0)) / 130.0)
  let peaks = 17.0 * ridge(0.031 * x + 0.012 * z + 0.4) + 11.0 * ridge(0.043 * z - 0.027 * x + 1.1) +
    5.0 * ridge(0.09 * x + 0.07 * z) + 2.2 * ridge(0.21 * z - 0.16 * x) + 0.9 * ridge(0.45 * x + 0.31 * z)
  small + hills - lake + smoothstep(55.0, 150.0, r) * peaks

proc ground[T: FloatOrArray](p: Point[T]): T =
  (p.y - height(p.x, p.z)) * (0.75 - 0.25 * smoothstep(50.0, 90.0, sqrt(p.x * p.x + p.z * p.z)))

# ---- what stands on it

proc snowman*[T: FloatOrArray](p: Point[T]; k: float): T =
  softJoin(softJoin(ball(p.off(0.0, 0.62, 0.0), 0.75), ball(p.off(0.0, 1.62, 0.0), 0.52), k), ball(p.off(0.0, 2.36, 0.0), 0.36), k)

proc nose[T: FloatOrArray](p: Point[T]): T =
  let none = 0.0 * p.x
  cone((p.x, -0.3 - p.z, p.y - 2.36), none + 0.5, none + 0.075)

proc coal[T: FloatOrArray](p: Point[T]): T =
  let eyes = ball((abs(p.x) - 0.13, p.y - 2.48, p.z + 0.33), 0.045)
  minimum(eyes, minimum(ball(p.off(0.0, 1.85, -0.47), 0.05), ball(p.off(0.0, 1.55, -0.53), 0.05)))

proc arms[T: FloatOrArray](p: Point[T]): T =
  let q = (x: abs(p.x), y: p.y, z: p.z)
  minimum(stick(q, (0.42, 1.75, 0.0), (1.25, 2.2, -0.1), 0.035), stick(q, (1.0, 2.06, -0.07), (1.12, 2.36, -0.05), 0.025))

proc cabin[T: FloatOrArray](p: Point[T]): T =
  let (x, z) = (p.x - 9.5, p.z - 8.5)
  let q = (x: 0.8 * x - 0.6 * z, y: p.y - 0.1, z: 0.6 * x + 0.8 * z)
  let slope = 0.6 * abs(q.z) + 0.8 * (q.y - 3.5)
  let walls = maximum(box(q.off(0.0, 1.5, 0.0), 2.1, 2.0, 1.6), slope + 0.1)
  let slab = maximum(maximum(abs(slope) - 0.14, abs(q.x) - 2.5), 1.95 - q.y)
  minimum(walls, minimum(slab, box(q.off(1.2, 3.4, 0.5), 0.22, 0.7, 0.22)))

proc trees[T: FloatOrArray](p: Point[T]): tuple[one, others: T] =
  let (i, j) = (floor(p.x / 6.0 + 0.5), floor(p.z / 6.0 + 0.5))
  let others = maximum(maximum(3.7 - maximum(abs(p.x - 6.0 * i), abs(p.z - 6.0 * j)), p.y - 13.0), 14.7 - sqrt(p.x * p.x + p.z * p.z))
  let (a, b) = (sin(i * 2.4 + j * 5.7), sin(i * 4.1 - j * 3.3 + 1.0))
  let (x, z) = (6.0 * i + a, 6.0 * j + b)
  let base = height(x, z)
  let r = sqrt(x * x + z * z)
  let high = 3.2 + 0.9 * b
  let q = (x: p.x - x, y: p.y - base - 0.3, z: p.z - z)
  let none = 0.0 * high
  let tree = minimum(cone(q, 0.62 * high, none + 1.25), minimum(cone((q.x, q.y - 0.28 * high, q.z), 0.5 * high, none + 1.0),
    cone((q.x, q.y - 0.55 * high, q.z), 0.42 * high, none + 0.72)))
  (where((r < 16.0) or (r > 75.0) or (base < 0.3) or (a + b < -0.7), 1e9, tree), others)

proc measure*[T: FloatOrArray](p: Point[T]; k: float): tuple[free, real: T] =
  ## How far a step may safely go, and the nearest thing that was really measured.
  let t = trees(p)
  let snow = softJoin(ground(p), snowman(p, k), 0.35)
  let real = minimum(minimum(snow, t.one), minimum(minimum(nose(p), minimum(coal(p), arms(p))), cabin(p)))
  (minimum(real, t.others), real)

proc land*[T: FloatOrArray](p: Point[T]; k = 0.25): T = measure(p, k).free
