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
    eyes*: seq[Obj]
  Leap* = object
    ## One hop: when, how long, where it lands, how high.
    at*, dur*: float
    to*: Vec3
    height*: float

proc newTile*(color: Color, seed: int): Tile =
  result = Tile(body: newGroup())
  let h = side / 2
  result.body.add piece(box(0, h, 0, h, h, 0.2, 0.1), [-h - 0.1, -0.08, -0.32, h + 0.1, side + 0.1, 0.32], color,
                        opts(seed = seed, dents = 3, detail = 56, floating = true))
  for x in [-0.15, 0.15]:
    let e = eye(0.105)
    e.at = [x, 0.5, 0.2]
    result.body.add e
    result.eyes.add e

proc look*(t: Tile, right, up: float) =
  ## Turns the eyes: -1 .. 1 each way.
  for e in t.eyes: e.rotation.set(-0.75 * up, 0.85 * right, 0)

proc lids*(t: Tile, open: float) =
  ## 1 is awake, 0.1 is asleep.
  for e in t.eyes: e.scale.set(1, open, 1)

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
  ## Firs at (x, z), each with its own height.
  for i, (x, z, h) in places:
    let fir = blend(0.05, cone(0, 0.15, 0, 0.42, 0.04, h), cylinder(0, 0.1, 0, 0.08, 0.12, 0.03))
    let m = piece(fir, [-0.55, -0.05, -0.55, 0.55, h + 0.3, 0.55], 0x6f9a86, opts(seed = 30 + i, dents = 2))
    m.at = [x, 0.0, z]
    scene.add m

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
       size = (1920, 1080), setSize = 7)
