## "Playing life: a glider of snowballs crosses a board of the Game of Life, and the tile follows it."
## The board is an array, and narry computes every generation (life.nim, from the side quest itself).
import narry
import ../troupe, ../life

const
  rows = 7
  columns = 9
  gap = 0.42
  beat = 0.25                    # a generation

proc spot(r, c: int): Vec3 = [(c.float - (columns - 1) / 2) * gap, 0.16, (r.float - (rows - 1) / 2) * gap]

proc build(ctx: Ctx): Live =
  let fit = proc (a: float) = ctx.camera.frame(a, target = [0.0, 0.5, 0.0], dir = [0.0, 0.55, 1], width = 6.6, height = 4.3)
  fit(ctx.aspect)
  snowField(ctx.scene)
  hills(ctx.scene)
  firs(ctx.scene, [(-3.3, -1.5, 1.4), (-2.6, -3.3, 1.7), (2.9, -3.0, 1.6), (3.5, -1.2, 1.25)])
  let flakes = snowfall(ctx.scene)
  # the board: a blue plate, and a pale pad for each cell, so that the plate shows between them as a grid
  ctx.scene.add piece(box(0, 0.06, 0, columns * gap / 2 + 0.09, 0.06, rows * gap / 2 + 0.09, 0.05), [-2.2, -0.05, -1.8, 2.2, 0.2, 1.8],
                      mix(glass, sky, 0.45), opts(seed = 3, detail = 24, lumps = 0.4, dents = 0))
  let pad = piece(box(0, 0, 0, gap * 0.455, 0.045, gap * 0.455, 0.04), [-0.27, -0.1, -0.27, 0.27, 0.1, 0.27], 0xc3dbea,
                  opts(seed = 5, detail = 46, lumps = 0.5, dents = 0, floating = true))
  for r in 0 ..< rows:
    for c in 0 ..< columns:
      let p = pad.clone
      p.at = [spot(r, c)[0], 0.12, spot(r, c)[2]]
      ctx.scene.add p
  let sign = text("PLAYING LIFE", [glass], size = 0.3, style = "slab", seed = 6, spacing = 0.18)
  sign.at = [0.0, 0.0, 2.05]
  ctx.scene.add sign

  # Every generation, before the film starts.
  var generations: seq[seq[bool]]
  var world = board(rows, columns)
  place(world, glider, 0, 0)
  for g in 0 .. 19:
    var alive: seq[bool]
    for r in 0 ..< rows:
      for c in 0 ..< columns: alive.add toInt(world[r + 1, c + 1]) == 1
    generations.add alive
    world = step(world)

  let ball = piece(sphere(0, 0.18, 0, 0.18), [-0.24, -0.05, -0.24, 0.24, 0.42, 0.24], snow, opts(seed = 60, detail = 70, floating = true))
  var cells: seq[Obj]
  for r in 0 ..< rows:
    for c in 0 ..< columns:
      let b = ball.clone
      b.at = spot(r, c)
      ctx.scene.add b
      cells.add b

  let tile = newTile(gold, 44)
  ctx.scene.add tile.body
  live(proc (t: float) =
    flakes.fall(t + 10)
    let g = min(int(t / beat), generations.len - 2)
    let u = (t - g.float * beat) / beat
    for i, b in cells:
      let (was, now) = (generations[max(g - 1, 0)][i], generations[g][i])
      # a birth pops up, a death sinks, both in the first two frames of the beat
      let size = if now and was: 1.0 elif now: (if u < 0.33: 0.6 elif u < 0.66: 1.15 else: 1.0) elif was and u < 0.33: 0.45 else: 0.0
      b.visible = size > 0
      if b.visible: b.scale.set(size, size, size)
    # the tile hops behind the board, a step to the right every two generations
    var hops: seq[Leap]
    for i in 0 ..< 10: hops.add leap(2 * i.float * beat, 2 * beat, [-1.75 + 0.36 * (i + 1).float, 0.0, -2.1], 0.3)
    tile.body.follow([-1.75, 0.0, -2.1], hops, t)
    tile.lids 1
    tile.look(0.1, -0.8)
    tile.blinks(t, 2.75)
  , fit)

clayScene(shot(4.5, band = 0.6, blur = 1.0), build)
