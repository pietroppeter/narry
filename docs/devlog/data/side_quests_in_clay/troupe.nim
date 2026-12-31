## The cast and the set of the film "Side quests": tiles with eyes, firs, snow, and a way to say "hop there, then there".
## The four tiles are narry's logo, a 2 by 2 array: three of blue glass, and one of porphyry, top right, which is yellow while it is away.
import plastilina, palette
export plastilina, palette

const
  side* = 0.8                    ## a tile
  pitch* = side + 0.07           ## from one tile to the next

type
  Tile* = ref object
    body*: Obj                   ## origin at the foot, so it squashes on the floor
    eyes*: seq[Obj]              ## open
    shut*: seq[Obj]              ## and closed: a lid of the tile's own clay, with a line of lashes
  Leap* = object
    ## One hop: when, how long, where it lands, how high.
    at*, dur*: float
    to*: Vec3
    height*: float

proc newTile*(color: Color, seed: int, lids = color): Tile =
  result = Tile(body: newGroup())
  let h = side / 2
  result.body.add piece(box(0, h, 0, h, h, 0.2, 0.1), [-h - 0.1, -0.08, -0.32, h + 0.1, side + 0.1, 0.32], color,
                        opts(seed = seed, dents = 3, detail = 56, floating = true))
  for x in [-0.15, 0.15]:
    let e = eye(0.105)
    e.at = [x, 0.5, 0.2]
    result.body.add e
    result.eyes.add e
    let lid = newGroup()
    lid.add piece(ellipsoid(0, 0, 0, 0.112, 0.106, 0.08), [-0.16, -0.16, -0.13, 0.16, 0.16, 0.13], mix(lids, 0xffffff, 0.12),
                  opts(seed = seed + 5, detail = 90, lumps = 0.4, dents = 0, floating = true))
    lid.add piece(coil([[-0.085, 0.0, 0.055], [-0.045, -0.036, 0.075], [0.0, -0.049, 0.079], [0.045, -0.036, 0.075], [0.085, 0.0, 0.055]], 0.0135),
                  [-0.12, -0.09, 0.01, 0.12, 0.04, 0.12], coal, opts(seed = 3, detail = 160, lumps = 0, dents = 0, floating = true))
    lid.at = [x, 0.5, 0.2]
    lid.visible = false
    result.body.add lid
    result.shut.add lid

proc look*(t: Tile, right, up: float) =
  ## Turns the eyes: -1 .. 1 each way.
  for e in t.eyes: e.rotation.set(-0.75 * up, 0.85 * right, 0)

proc lids*(t: Tile, open: float) =
  ## 1 is awake, 0.1 is asleep.
  for e in t.eyes: e.visible = open > 0.5
  for e in t.shut: e.visible = open <= 0.5

proc blinks*(t: Tile, now: float, at: varargs[float]) =
  for b in at:
    if now >= b and now < b + 0.16: t.lids(0.1)

func leap*(at, dur: float, to: Vec3, height = 0.5): Leap = Leap(at: at, dur: dur, to: to, height: height)

proc follow*(o: Obj, start: Vec3, leaps: openArray[Leap], t: float) =
  ## Poses `o` at time `t` of a chain of hops: an arc to each place, stretched in the air, squashed as it lands.
  var here = start
  var stretch = 1.0
  for l in leaps:
    if t < l.at: break
    let p = (t - l.at) / l.dur
    if p >= 1:
      here = l.to
      stretch = if t - l.at - l.dur < 0.1: 0.8 elif t - l.at - l.dur < 0.2: 1.06 else: 1.0
    else:
      let q = clamp((p - 0.15) / 0.85, 0, 1)      # it crouches first
      for k in 0 .. 2: here[k] += (l.to[k] - here[k]) * q
      here[1] += l.height * 4 * q * (1 - q)
      stretch = if p < 0.15: 0.82 else: 1.0 + 0.14 * abs(1 - 2 * q)
      break
  o.at = here
  squash(o, stretch)

proc firs*(scene: Obj, places: openArray[(float, float, float)]) =
  ## Firs at (x, z), each with its own height: three layers of branches on a trunk.
  let branches = blend(0.05, cone(0, 0.3, 0, 0.62, 0.2, 0.75), cone(0, 0.8, 0, 0.5, 0.14, 0.7), cone(0, 1.3, 0, 0.36, 0.05, 0.75))
  for i, (x, z, h) in places:
    let fir = newGroup()
    fir.add piece(branches, [-0.8, 0.15, -0.8, 0.8, 2.2, 0.8], mix(malachite, sky, 0.18), opts(seed = 30 + i, detail = 20))
    fir.add piece(cylinder(0, 0.15, 0, 0.13, 0.25, 0.03), [-0.25, -0.15, -0.25, 0.25, 0.45, 0.25], twig, opts(seed = 30 + i, detail = 24))
    let s = (h + 0.15) / 2.05
    fir.scale.set(s, s, s)
    fir.rotation.y = 1.3 * i.float
    fir.at = [x, 0.0, z]
    scene.add fir

proc field(c: Color): Obj {.importjs: """(() => { const m = new __THREE.Mesh(new __THREE.CircleGeometry(7.5, 96).rotateX(-Math.PI / 2),
  Object.assign(__kit.clay(#, { detail: 0.8, scale: 1.6, shine: 0.1, boil: 0 }), { polygonOffset: true, polygonOffsetFactor: -2, polygonOffsetUnits: -4 }));
  m.receiveShadow = true; m.position.y = 0.006; return m; })()""".}
  ## A flat field of snow: its far edge is the horizon.

proc snowField*(scene: Obj) =
  let ground = field(snow)
  ground.scale.set(2.4, 1, 1)
  scene.add ground

proc mountains*(scene: Obj) =
  ## Low and pale, far behind: one ridge of three peaks with snow on the tops, sculpted once and used three times.
  let rock = piece(blend(0.25, cone(-1.5, -0.5, 0, 1.9, 0.12, 1.8), cone(0.2, -0.5, 0.1, 2.05, 0.12, 2.2), cone(1.7, -0.5, 0, 1.8, 0.12, 1.6)),
                   [-3.6, -0.6, -2.2, 3.7, 2.1, 2.3], mix(glass, sky, 0.76), opts(seed = 71, detail = 14, dents = 2))
  let caps = piece(blend(0.05, cone(-1.5, 0.83, 0, 0.66, 0.16, 0.6), cone(0.2, 1.08, 0.1, 0.74, 0.16, 0.76), cone(1.7, 0.7, 0, 0.62, 0.16, 0.53)),
                   [-2.5, 0.5, -1.1, 2.7, 2.2, 1.2], snow, opts(seed = 72, detail = 18, dents = 2))
  for (x, z, width, height) in [(-5.3, -5.0, 1.0, 1.0), (0.3, -5.6, -1.0, 0.8), (5.5, -5.0, 1.05, 1.0)]:
    let m = newGroup()
    m.add rock.clone
    m.add caps.clone
    m.rotation.y = if width < 0: PI else: 0.0       # the middle one is seen from behind
    m.scale.set(abs(width), height, 0.8)
    m.at = [x, 0.0, z]
    scene.add m

proc hills*(scene: Obj) =
  ## Round hills of snow, for the side quests: even quieter than the mountains.
  let hill = piece(ellipsoid(0, 0, 0, 3.0, 1.0, 1.4), [-3.3, -0.3, -1.7, 3.3, 1.2, 1.7], mix(glass, sky, 0.88), opts(seed = 73, detail = 14, dents = 2))
  for (x, z, size) in [(-5.6, -5.0, 1.0), (-1.4, -5.7, 0.8), (2.4, -5.4, 0.95), (6.4, -5.0, 1.1)]:
    let h = hill.clone
    h.scale.set(size, size, size)
    h.at = [x, 0.0, z]
    scene.add h

proc house*(scene: Obj, x, z: float, turn = 0.35) =
  ## A small house with snow on its roof, a door, a window and a chimney.
  let h = newGroup()
  h.add piece(box(0, 0.36, 0, 0.6, 0.4, 0.45, 0.04), [-0.7, -0.1, -0.55, 0.7, 0.85, 0.55], mix(twig, sky, 0.35), opts(seed = 81, dents = 2, detail = 30))
  # the gable, and a thick sheet of snow on each side of the roof
  let gable = proc (x, y, z: float): float = max(abs(z) - 0.44, max(0.72 - y, (y - 0.72 + 0.68 * abs(x) - 0.5) * 0.82))
  h.add piece(gable, [-0.8, 0.6, -0.55, 0.8, 1.35, 0.55], mix(twig, sky, 0.35), opts(seed = 82, detail = 30))
  let sheet = proc (x, y, z: float): float = max(abs(z) - 0.56, max(abs(x) - 0.8, abs(y - 1.26 + 0.68 * abs(x)) * 0.82 - 0.08))
  h.add piece(sheet, [-0.95, 0.5, -0.7, 0.95, 1.5, 0.7], snow, opts(seed = 83, detail = 36))
  h.add piece(box(0.35, 1.25, -0.1, 0.09, 0.25, 0.09, 0.02), [0.2, 0.9, -0.25, 0.5, 1.6, 0.05], twig, opts(seed = 84, detail = 40))
  h.add piece(box(-0.22, 0.27, 0.46, 0.13, 0.26, 0.03, 0.02), [-0.42, -0.05, 0.38, -0.02, 0.6, 0.54], glass, opts(seed = 85, detail = 50))
  h.add piece(box(0.25, 0.42, 0.46, 0.12, 0.12, 0.03, 0.02), [0.06, 0.22, 0.38, 0.44, 0.62, 0.54], marble, opts(seed = 86, detail = 50))
  h.rotation.y = turn
  h.at = [x, 0.0, z]
  scene.add h

proc home*(scene: Obj, firsAt: openArray[(float, float, float)]) =
  ## The background of the first and the last shot: the mountains, and two firs at each edge.
  snowField(scene)
  mountains(scene)
  firs(scene, firsAt)

type Snowfall* = seq[Obj]

proc snowfall*(scene: Obj, count = 36): Snowfall =
  ## One flake sculpted, then cloned.
  let flake = piece(sphere(0, 0, 0, 0.045), [-0.07, -0.07, -0.07, 0.07, 0.07, 0.07], snow, opts(seed = 20, floating = true, detail = 70))
  for i in 0 ..< count:
    let f = flake.clone
    let s = 0.6 + 0.8 * frac(sin(i.float * 12.9898) * 43758.5453)
    f.scale.set(s, s, s)
    scene.add f
    result.add f

proc fall*(flakes: Snowfall, t: float, width = 8.0, top = 4.2) =
  for i, f in flakes:
    let r = frac(sin(i.float * 78.233) * 9631.17)
    let p = frac(t * (0.16 + 0.1 * r) + r)
    f.at = [width * (frac(r * 7.31) - 0.5) + 0.12 * sin(TAU * p * 2 + r * 9), top * (1 - p), -1.6 + 1.9 * frac(r * 3.7)]

proc shot*(seconds: float, focus = 0.5, band = 0.45, blur = 1.3): Meta =
  meta(seconds = seconds, light = "snow", backdrop = sky, floor = 0xeef3f8, focus = focus, band = band, blur = blur, loop = false,
       size = (1920, 1080), setSize = 16)
