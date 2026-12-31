## "Home at last: the fourth tile, yellow like every side quest, lands in its place and turns purple, and the four are narry's logo."
## The name drops in beside it. Before that, a pause: the three at home are asleep, and we read how many side quests go by.
import ../troupe

const
  pause = 4.0                    ## seconds before the last tile comes back; everything after it only moves by this much
  others = 39                    ## the finished side quests of narry (42 in docs/data/roadmap.json on 29 December 2026), less the 3 in the film

proc build(ctx: Ctx): Live =
  let fit = proc (a: float) = ctx.camera.frame(a, target = [0.0, 0.85, 0.2], dir = [0.0, 0.16, 1], width = 7.8, height = 3.3)
  fit(ctx.aspect)
  # the firs stand at the edges, so that nothing green is behind the Zs or the name
  home(ctx.scene, [(-4.6, -1.9, 1.35), (-5.1, -3.3, 1.75), (5.2, -3.3, 1.75), (4.75, -1.9, 1.35)])
  let flakes = snowfall(ctx.scene, 44)

  let left = -2.55
  let right = left + pitch
  let three = [newTile(glass, 41), newTile(glass, 42), newTile(glass, 43)]
  let places: array[3, Vec3] = [[left, 0.0, 0.0], [right, 0.0, 0.0], [left, pitch, 0.0]]
  for t in three: ctx.scene.add t.body
  let last = newTile(gold, 44, lids = porphyry)       # it only blinks when it is home
  last.body.add piece(capsule([0.0, 0.33, 0.22], [0.0, 0.3, 0.56], 0.06, 0.014), [-0.1, 0.2, 0.12, 0.1, 0.43, 0.64], carrot,
                      opts(seed = 9, floating = true))           # it kept the carrot
  # how it turns purple: the same clay cut at a height, purple under it and yellow over it, sculpted once for each pose
  const Levels = 6
  let h = side / 2
  var turning: seq[Obj]
  for k in 1 .. Levels:
    let cut = side * k.float / Levels.float
    let both = newGroup()
    let whole = box(0, h, 0, h, h, 0.2, 0.1)
    let bounds = [-h - 0.1, -0.08, -0.32, h + 0.1, side + 0.1, 0.32]
    if k == Levels: both.add piece(whole, bounds, porphyry, opts(seed = 44, dents = 3, detail = 56, floating = true))
    else:
      both.add piece(intersect(whole, box(0, cut - 1, 0, 1, 1, 1, 0.0)), bounds, porphyry, opts(seed = 44, dents = 3, detail = 56, floating = true))
      both.add piece(intersect(whole, box(0, cut + 1, 0, 1, 1, 1, 0.0)), bounds, gold, opts(seed = 44, dents = 3, detail = 56, floating = true))
    last.body.add both
    turning.add both
  let yellow = last.body.children[0]
  ctx.scene.add last.body

  let word = text("NARRY", [glass, glass, glass, glass, glass], size = 0.8, seed = 3)
  word.at = [1.2, 0.86, 0.0]
  ctx.scene.add word
  let line = text("FUN WITH ARRAYS", [porphyry], size = 0.28, style = "slab", seed = 5, spacing = 0.18)
  line.at = [1.2, 0.3, 0.0]
  ctx.scene.add line

  let count = text($others, [gold], size = 0.8, seed = 12)
  count.at = [1.2, 0.86, 0.0]
  ctx.scene.add count
  let later = text("SIDE QUESTS LATER", [gold], size = 0.28, style = "slab", seed = 13, spacing = 0.18)
  later.at = [1.2, 0.3, 0.0]
  ctx.scene.add later

  # Zs rise from the two sleepers with free air beside them, two at a time, and grow
  var zs: seq[Obj]
  for i in 0 ..< 4:
    let z = text("Z", [mix(glass, sky, 0.35)], size = 0.3, seed = 20 + i)
    zs.add z
    ctx.scene.add z
  const
    lands = 2.0
    wakes = [0.9, 0.15, 0.5]     # when each of the three opens its eyes
  live(proc (now: float) =
    flakes.fall(now + 20)
    let t = now - pause          # below 0 it is still the pause
    # the number drops in, the words come one letter at a time, and all go before the tile comes
    for i, l in count.children:
      let u = (now - 0.75 - 0.25 * i.float) / 0.33
      l.visible = u > 0 and now < 3.5
      l.position.y = 2.6 * max(0.0, 1 - u)
      squash(l, if u >= 1 and u < 1.3: 0.8 elif u > 0 and u < 1: 1.1 else: 1.0)
    for i, l in later.children: l.visible = now >= 1.5 + 0.04 * i.float and now < 3.5
    last.body.visible = t >= 0
    # the last tile comes back from the right, and everybody feels it land
    last.body.follow([4.4, 0.0, 0.0], [leap(0.0, 0.5, [2.6, 0.0, 0.0], 0.6), leap(0.5, 0.5, [0.9, 0.0, 0.0], 0.6),
                                       leap(1.0, 0.25, [0.5, 0.0, 0.0], 0.15), leap(1.25, lands - 1.25, [right, pitch, 0.0], 0.7),
                                       leap(4.5, 0.5, [right, pitch, 0.0], 0.35)], t)
    for i, tile in three:
      var hops: seq[Leap]
      if i != 1: hops.add leap(4.5, 0.5, places[i], if i == 2: 0.35 else: 0.0)
      tile.body.follow(places[i], hops, t)
      if t >= lands and t < lands + 0.17: squash(tile.body, 0.9)
      if t < 0: squash(tile.body, 1.0 + 0.025 * sin(TAU * (now / 2.0 + 0.2 * i.float)))      # asleep, they breathe
      tile.lids(if t < wakes[i]: 0.1 else: 1.0)                       # they had fallen asleep, and wake up one by one
      if t < 1: tile.look(0.9, 0.0)
      elif t < lands: tile.look(0.8, 0.5)
      elif t < 3: tile.look(if i == 1: 0.0 else: 0.9, if i == 2: 0.0 else: 0.9)
      else: tile.look(0, 0)
      tile.blinks(t, 3.0, 5.6)
    for i, z in zs:
      let who = 1 + i mod 2          # the right one, and the one on top
      let u = frac(0.4 * now + 0.5 * (i div 2).float + 0.3 * who.float)
      z.visible = t < wakes[who]
      let size = 0.35 + 0.65 * u
      z.scale.set(size, size, size)
      let mouth: Vec3 = [[right + 0.52, 0.6, 0.2], [left + 0.5, pitch + 0.75, 0.2]][who - 1]
      z.at = [mouth[0] + 0.3 * u, mouth[1] + (if who == 2: 0.5 else: 0.75) * u, mouth[2]]
    # it turns purple from the foot up, a level for each pose, as soon as it is home
    let level = clamp(int(floor((t - lands) * 12 + 0.5)), 0, Levels)
    yellow.visible = level == 0
    for i, clay in turning: clay.visible = level == i + 1
    last.lids 1
    if t < lands: last.look(-0.9, 0.2) elif t < 3: last.look(-0.6, -0.6) else: last.look(0, 0)
    last.blinks(t, 3.0, 5.6)
    # the letters drop in, a quarter of a second apart
    for i, l in word.children:
      let u = (t - 3.0 - 0.25 * i.float) / 0.33
      l.visible = u > 0
      l.position.y = 2.6 * max(0.0, 1 - u) 
      squash(l, if u >= 1 and u < 1.3: 0.8 elif u > 0 and u < 1: 1.1 else: 1.0)
    for i, l in line.children: l.visible = t >= 5.0 + 0.04 * i.float
  , fit)

clayScene(shot(8 + pause), build)
