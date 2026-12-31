## "Growing a snowflake: the missing tile is on a side quest, and every hop makes the crystal grow."
import ../troupe

func rod(px, py, ax, ay, bx, by, r: float): float =
  ## Distance from (px, py) to a rod from a to b of radius r.
  let (pax, pay, bax, bay) = (px - ax, py - ay, bx - ax, by - ay)
  let h = clamp((pax * bax + pay * bay) / (bax * bax + bay * bay), 0, 1)
  hypot(pax - bax * h, pay - bay * h) - r

func crystal(size: float): Shape =
  ## Six arms, from one: the plane is folded on a twelfth of the circle.
  let width = 0.045 + 0.02 * size
  result = proc (x, y, z: float): float =
    let sixth = PI / 3
    var a = arctan2(y, x)
    a = abs(a - sixth * floor(a / sixth + 0.5))
    let far = hypot(x, y)
    let (px, py) = (far * cos(a), far * sin(a))
    var d = min(rod(px, py, 0, 0, size, 0, width), far - (0.12 + 0.05 * size))
    for i in 1 .. 3:
      let at = size * (0.25 + 0.22 * i.float)
      let l = (size - at) * 0.55
      d = min(d, rod(px, py, at, 0, at + l * cos(sixth), l * sin(sixth), width * 0.8))
    let h = 0.05 - 0.02 * far
    hypot(max(d + 0.03, 0), max(abs(z) - h, 0)) + min(max(d + 0.03, abs(z) - h), 0) - 0.03

proc build(ctx: Ctx): Live =
  let fit = proc (a: float) = ctx.camera.frame(a, target = [0.05, 0.85, 0], dir = [0.0, 0.22, 1], width = 5.4, height = 3.05)
  fit(ctx.aspect)
  snowField(ctx.scene)
  hills(ctx.scene)
  firs(ctx.scene, [(-2.7, -1.9, 1.5), (-1.7, -3.4, 1.4), (3.0, -1.9, 1.3)])
  let flakes = snowfall(ctx.scene)
  let sign = text("GROWING A SNOWFLAKE", [glass], size = 0.22, style = "slab", seed = 5, spacing = 0.18)
  sign.at = [0.0, 0.0, 0.9]
  ctx.scene.add sign

  let stand = piece(blend(0.06, cylinder(0, 0.06, 0, 0.36, 0.06, 0.04), cone(0, 0.08, 0, 0.16, 0.04, 0.4)),
                    [-0.45, -0.05, -0.45, 0.45, 0.5, 0.45], glass, opts(seed = 4, dents = 3))
  stand.at = [0.95, 0.0, 0.0]
  ctx.scene.add stand
  const stages = 6
  var grown: seq[Obj]
  for s in 1 .. stages:
    let size = 0.2 + 0.6 * s.float / stages
    let reach = size + 0.15
    let m = piece(crystal(size), [-reach, -reach, -0.1, reach, reach, 0.1], snow,
                  opts(seed = 70 + s, lumps = 0.4, dents = 1, detail = 64, floating = true, shine = 0.6))
    m.at = [0.95, 0.4 + size, 0.0]
    m.rotation.z = PI / 2
    ctx.scene.add m
    grown.add m

  let tile = newTile(gold, 44)
  ctx.scene.add tile.body
  let home: Vec3 = [-0.9, 0.0, 0.1]
  live(proc (t: float) =
    flakes.fall(t + 5)
    var hops = @[leap(0.0, 0.5, [-2.2, 0.0, 0.1]), leap(0.5, 0.5, home)]
    for i in 0 ..< 5: hops.add leap(1.0 + 0.5 * i.float, 0.5, home, 0.35)
    hops.add leap(4.0, 0.5, home, 0.7)
    tile.body.follow([-3.8, 0.0, 0.1], hops, t)
    let stage = clamp(int(t / 0.5) - 2, 0, stages - 1)      # one more stage each time the tile lands
    for i, m in grown: m.visible = i == stage
    tile.lids 1
    tile.look(0.9, 0.15 * stage.float)
    tile.blinks(t, 3.75)
  , fit)

clayScene(shot(5), build)
