## "Drawing with distances: a snowman without a head. The tile has an idea."
import ../troupe

proc build(ctx: Ctx): Live =
  let fit = proc (a: float) = ctx.camera.frame(a, target = [0.0, 1.05, 0], dir = [0.0, 0.2, 1], width = 5.8, height = 3.35)
  fit(ctx.aspect)
  snowField(ctx.scene)
  hills(ctx.scene)
  house(ctx.scene, -2.35, -3.5)
  firs(ctx.scene, [(-3.6, -2.6, 1.5), (-1.05, -4.3, 1.4), (2.3, -2.6, 1.6), (3.1, -1.7, 1.25)])
  let flakes = snowfall(ctx.scene)
  let sign = text("DRAWING WITH DISTANCES", [glass], size = 0.2, style = "slab", seed = 7, spacing = 0.18)
  sign.at = [0.0, 0.0, 0.9]
  ctx.scene.add sign

  let man = newGroup()
  man.at = [0.5, 0.0, 0.0]
  man.add piece(blend(0.12, sphere(0, 0.46, 0, 0.5), sphere(0, 1.08, 0, 0.36)), [-0.65, -0.05, -0.65, 0.65, 1.55, 0.65], snow, opts(seed = 7, dents = 3))
  for (y, z) in [(0.46, 0.5), (0.72, 0.43)]:
    let b = piece(sphere(0, 0, 0, 0.05), [-0.08, -0.08, -0.08, 0.08, 0.08, 0.08], coal, opts(seed = 9, floating = true))
    b.at = [0.0, y, z]
    man.add b
  # the scarf: once around the neck, and one end hangs down
  man.add piece(blend(0.03, torus(0, 1.39, 0, 0.27, 0.09), capsule([0.15, 1.36, 0.25], [0.23, 0.96, 0.4], 0.072, 0.08)),
                [-0.45, 0.8, -0.45, 0.45, 1.58, 0.58], glass, opts(seed = 10, detail = 60, floating = true))
  var arms: seq[Obj]
  for s in [-1.0, 1.0]:
    let arm = newGroup()
    arm.at = [s * 0.3, 1.1, 0.0]
    arm.add piece(blend(0.03, capsule([0.0, 0.0, 0.0], [s * 0.6, 0.28, 0.0], 0.035, 0.025), capsule([s * 0.43, 0.2, 0.0], [s * 0.52, 0.42, 0.02], 0.022, 0.018)),
                  [min(0.0, s * 0.75) - 0.08, -0.1, -0.1, max(0.0, s * 0.75) + 0.08, 0.55, 0.12], twig, opts(seed = 12, floating = true))
    man.add arm
    arms.add arm
  ctx.scene.add man

  let tile = newTile(gold, 44)
  let nose = piece(capsule([0.0, 0.0, 0.0], [0.0, -0.03, 0.34], 0.06, 0.014), [-0.1, -0.12, -0.08, 0.1, 0.1, 0.42], carrot, opts(seed = 9, floating = true))
  tile.body.add nose
  ctx.scene.add tile.body
  live(proc (t: float) =
    flakes.fall(t + 15)
    tile.body.follow([-3.6, 0.0, 0.0], [leap(0.0, 0.5, [-2.2, 0.0, 0.0]), leap(0.5, 0.5, [-1.0, 0.0, 0.0]),
                                        leap(1.5, 0.5, [0.5, 1.42, 0.0], 0.8)], t)
    tile.lids 1
    if t < 1: tile.look(0.6, 0) elif t < 1.5: tile.look(0.8, 0.9) else: tile.look(0, 0)
    tile.blinks(t, 1.2, 3.7)
    # the carrot falls into place half a second after the tile
    nose.visible = t >= 2.25
    nose.at = [0.0, 0.33 + 1.6 * max(0.0, 1 - (t - 2.25) / 0.25), 0.22]
    # and the snowman waves
    let w = if t > 2.6: 0.45 * sin((t - 2.6) * TAU / 0.67) else: 0.0
    arms[0].rotation.z = -w
    arms[1].rotation.z = w
    man.rotation.z = 0.12 * w
  , fit)

clayScene(shot(4.5), build)
