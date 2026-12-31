## "Three blue tiles hop in and make an array of 2 by 2. One is missing."
import ../troupe

proc build(ctx: Ctx): Live =
  let fit = proc (a: float) = ctx.camera.frame(a, target = [0.1, 0.95, 0], dir = [0.0, 0.22, 1], width = 5.0, height = 2.8)
  fit(ctx.aspect)
  home(ctx.scene, [(-3.05, -1.9, 1.35), (-3.0, -3.3, 1.75), (3.1, -3.3, 1.75), (3.15, -1.9, 1.35)])
  let flakes = snowfall(ctx.scene)

  let left = -pitch / 2
  let right = pitch / 2
  let tiles = [newTile(glass, 41), newTile(glass, 42), newTile(glass, 43)]     # bottom left, bottom right, top left
  for t in tiles: ctx.scene.add t.body
  let ask = text("?", [porphyry], size = 0.55, seed = 8)
  ctx.scene.add ask

  live(proc (t: float) =
    flakes.fall(t)
    tiles[0].body.follow([-3.6, 0.0, 0.0], [leap(0.0, 0.5, [-2.0, 0.0, 0.0]), leap(0.5, 0.5, [left, 0.0, 0.0])], t)
    tiles[1].body.follow([3.8, 0.0, 0.0], [leap(0.5, 0.5, [2.1, 0.0, 0.0]), leap(1.0, 0.5, [right, 0.0, 0.0])], t)
    tiles[2].body.follow([-3.6, 0.0, 0.0], [leap(1.0, 0.5, [-1.8, 0.0, 0.0]), leap(1.5, 0.5, [left, pitch, 0.0], 0.7)], t)
    for tile in tiles:
      tile.lids 1
      tile.look(0, 0)
    if t >= 2.5 and t < 4:                       # everyone looks at the hole
      tiles[0].look(0.7, 0.8)
      tiles[1].look(0, 1)
      tiles[2].look(1, 0)
    for i, tile in tiles: tile.blinks(t, 2.3, 4.1 + 0.17 * i.float)
    ask.visible = t >= 3
    let u = clamp((t - 3) / 0.25, 0.05, 1)
    ask.at = [right, pitch + 0.12 + 0.04 * sin(TAU * t), 0.0]
    ask.scale.set(u, u, u)
  , fit)

clayScene(shot(5), build)
