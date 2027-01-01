## The town of *A 3D town made only with arrays* set in the globe of *What happens in a snow globe*: where the land and the roofs are in the glass, how a flake
## comes to rest on them, and which flakes are behind a hill. Plain Nim, on rows of floats, as heap.nim beside the globe.
import std/math
import narry except round
import ../a_town_of_arrays/[town, view]
import ../what_happens_in_a_snow_globe/[globe, heap]

const
  tilt* = 0.38               ## how far the reader looks down on the town
  size* = 0.78               ## the radius of the plate, beside the globe's
  below* = 0.56              ## how far the plate lies under the middle of the globe
  cells = 180                ## the table of heights is this wide
  floors = [1, 2, 1, 1, 2]   ## of the five patterns of a house

type Plate* = object
  tops: seq[float]           ## how high the land is, with what stands on it: (north, east), a square around the plate
  rest*: seq[float]          ## for each flake, from 0 in the water to 1 for one that has lain still for a while
  hidden*: seq[bool]         ## for each flake, whether a hill or a house is before it

let (st, ct) = (math.sin(tilt), math.cos(tilt))

proc inGlass*(corners: Array): Array {.raises: ArrayError.} =
  ## Corners of the town, a row for each, as places in the glass: x to the right, y up, z towards the reader.
  (corners * size - asarray([0.0, 0.0, below])) ∙ eye(0.0, tilt)

proc down*(): Array {.raises: ArrayError.} = asarray([0.0, -ct, -st])   ## where things fall when the town stands upright

proc newPlate*(t: Town; flakes: int): Plate {.raises: ArrayError.} =
  result = Plate(tops: newSeq[float]((cells + 1) * (cells + 1)), rest: newSeq[float](flakes), hidden: newSeq[bool](flakes))
  let z = toFloats(t.land.z)
  for r in 0 .. cells:
    for c in 0 .. cells:
      var (x, y) = (2.0 * float(c) / float(cells) - 1.0, 2.0 * float(r) / float(cells) - 1.0)
      let far = hypot(x, y)
      if far > 0.99: (x, y) = (x * 0.99 / far, y * 0.99 / far)
      # the surveyor pushed a square sheet into a circle: this is the way back
      let (a, b, q) = (2.0 + x * x - y * y, 2.0 - x * x + y * y, 2.0 * sqrt(2.0))
      let u = 0.5 * (sqrt(max(0.0, a + q * x)) - sqrt(max(0.0, a - q * x)))
      let v = 0.5 * (sqrt(max(0.0, b + q * y)) - sqrt(max(0.0, b - q * y)))
      let (i, j) = ((v + 1.0) / 2.0 * float(tiles), (u + 1.0) / 2.0 * float(tiles))
      let (i0, j0) = (max(0, min(tiles - 1, int(i))), max(0, min(tiles - 1, int(j))))
      let (di, dj) = (i - float(i0), j - float(j0))
      let k = i0 * posts + j0
      result.tops[r * (cells + 1) + c] = (z[k] * (1.0 - dj) + z[k + 1] * dj) * (1.0 - di) + (z[k + posts] * (1.0 - dj) + z[k + posts + 1] * dj) * di
  # what stands on the land, each from its own pattern in shapes.nim
  proc raised(tops: var seq[float]; things: Things; wide: float; high: proc (which: int; x, y: float): float {.raises: [].}) {.raises: ArrayError.} =
    let (at, big, angle) = (toFloats(things.at), toFloats(things.size), toFloats(things.angle))
    for k in 0 ..< big.len:
      let (x0, y0, reach) = (at[3 * k], at[3 * k + 1], wide * big[k])
      for r in max(0, int((y0 - reach + 1.0) * cells / 2)) .. min(cells, int((y0 + reach + 1.0) * cells / 2) + 1):
        for c in max(0, int((x0 - reach + 1.0) * cells / 2)) .. min(cells, int((x0 + reach + 1.0) * cells / 2) + 1):
          let (dx, dy) = ((2.0 * float(c) / float(cells) - 1.0 - x0) / big[k], (2.0 * float(r) / float(cells) - 1.0 - y0) / big[k])
          let (cs, sn) = (math.cos(angle[k]), math.sin(angle[k]))
          let up = high(k, dx * cs + dy * sn, dy * cs - dx * sn)
          let place = r * (cells + 1) + c
          if up > 0.0: tops[place] = max(tops[place], at[3 * k + 2] + up * big[k])
  let kinds = t.kinds
  result.tops.raised(t.houses, 0.95, proc (which: int; x, y: float): float {.raises: [].} =
    if abs(x) < 0.72 and abs(y) < 0.55: 0.55 * float(floors[kinds[which]]) + 0.59 - 1.15 * abs(y) else: 0.0)
  result.tops.raised(t.nave, 1.7, proc (which: int; x, y: float): float {.raises: [].} =
    if abs(x + 1.13) < 0.37 and abs(y) < 0.37: 3.5 - 3.9 * max(abs(x + 1.13), abs(y))
    elif abs(x) < 1.08 and abs(y) < 0.60: 1.69 - 1.48 * abs(y)
    else: 0.0)
  result.tops.raised(t.trees, 0.36, proc (which: int; x, y: float): float {.raises: [].} = 1.5 - 4.0 * hypot(x, y))

when not defined(nimony):
  {.push checks: off.}

proc top(p: Plate; x, y: float): float {.inline.} =
  ## The height at a place, on a straight line between the four around it.
  let (c, r) = (max(0.0, min(float(cells) - 0.001, (x + 1.0) * float(cells) / 2.0)), max(0.0, min(float(cells) - 0.001, (y + 1.0) * float(cells) / 2.0)))
  let (c0, r0) = (int(c), int(r))
  let (dc, dr) = (c - float(c0), r - float(r0))
  let k = r0 * (cells + 1) + c0
  (p.tops[k] * (1.0 - dc) + p.tops[k + 1] * dc) * (1.0 - dr) + (p.tops[k + cells + 1] * (1.0 - dc) + p.tops[k + cells + 2] * dc) * dr

proc catch(p: var Plate; h: var Heap; least: float) =
  ## Every flake that is in the land or in a house comes out by the nearest way, and friction holds it there.
  let n = h.x.len div 3
  let clear = 0.35 * h.wide / size
  const cell = 2.0 / float(cells)
  for i in 0 ..< n:
    let (kx, ky, kz) = (i, n + i, 2 * n + i)
    # from the glass to the town and back is one turn, so what is added there is added here
    var x = h.x[kx] / size
    var y = (h.x[ky] * st - h.x[kz] * ct) / size
    var z = (h.x[ky] * ct + h.x[kz] * st + below) / size
    var caught = false
    for turn in 1 .. 3:
      let deep = p.top(x, y) + clear - z
      if deep <= 0.0: break
      caught = true
      if deep > 0.25:        # far inside, as only happens before the first step
        z += deep
        break
      let (gx, gy) = ((p.top(x + cell, y) - p.top(x - cell, y)) / (2.0 * cell), (p.top(x, y + cell) - p.top(x, y - cell)) / (2.0 * cell))
      let part = deep / (1.0 + gx * gx + gy * gy)
      x -= gx * part
      y -= gy * part
      z += part
    if caught:
      h.touches[i] = 1.0
      let (nx, ny, nz) = (x * size, (y * st + z * ct) * size - below * ct, (z * st - y * ct) * size - below * st)
      let (dx, dy, dz) = (nx - h.was[kx], ny - h.was[ky], nz - h.was[kz])
      let far = sqrt(dx * dx + dy * dy + dz * dz)
      if far < 6.0 * least: (h.x[kx], h.x[ky], h.x[kz]) = (h.was[kx], h.was[ky], h.was[kz])
      else: (h.x[kx], h.x[ky], h.x[kz]) = (nx, ny, nz)
    # one that lies on the land, or on others that do
    let lies = h.touches[i] > 0.0 and z - p.top(x, y) < 0.10
    p.rest[i] = if lies: min(1.0, p.rest[i] + 0.02) else: max(0.0, p.rest[i] - 0.15)
    # look towards the reader: is something higher on the way?
    p.hidden[i] = false
    for k in 1 .. 26:
      let far = 0.018 * float(k * (k + 6)) / 8.0
      let (ey, ez) = (y - ct * far, z + st * far)
      if x * x + ey * ey > 1.0 or ez > 0.75: break
      if p.top(x, ey) > ez + 0.012:
        p.hidden[i] = true
        break

when not defined(nimony):
  {.pop.}

proc land*(g: var Globe; p: var Plate) {.raises: ArrayError.} =
  ## After a step of the globe: the town catches what fell on it.
  p.catch(g.heap, 0.1 * g.falls * step)
  g.x = reshape(asarray(g.heap.x), shape(g.x))

proc lying*(p: Plate): float =
  ## How much of the snow is on the ground, from 0 to 1.
  for r in p.rest: result += r
  result = result / float(p.rest.len)

type Paper* = object
  xy*: seq[float]            ## four corners for each face, in radii of the globe, y downwards
  order*: seq[int]           ## the faces that are seen, the far ones first

proc paper*(s: Scene): Paper {.raises: ArrayError.} =
  ## Where each face falls on the picture: `seen` of the town, with the eye of the globe.
  let all = inGlass(s.mesh.corners)
  let nearer = 1.0 + 0.10 * all[_, 2]
  let flat = stack([all[_, 0] * nearer, -(all[_, 1] * nearer)], 1)
  let count = shape(s.mesh.faces)[0]
  let points = take(flat, s.mesh.faces.reshape([-1]), 0).reshape([count, 4, 2])
  let (a, b) = (points[_, 2, _] - points[_, 0, _], points[_, 3, _] - points[_, 1, _])
  let facing = a[_, 0] * b[_, 1] - a[_, 1] * b[_, 0] < 0.0
  let table = eye(0.0, tilt)
  let near = s.mesh.middle ∙ table[_, 2] + s.mesh.reach + where(s.mesh.reach > 0.0, 0.035, 0.0) + 1e-5 * astype(s.mesh.turns, dtFloat64)
  let order = argsort(near)
  Paper(xy: toFloats(points), order: toInts(order[facing[order]]))
