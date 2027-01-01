## The second figure: the same town, one step at a time. What a step has not brought yet has size 0, so it is there and cannot be seen.
import std/strutils
import narry
import town, view

type Stage* = object
  title*, who*: string
  code*: string        ## the narry that makes what is new, as it stands in the program; an empty line between two pieces
  hour*, snowing*: float

const trades* = [
  Stage(title: "Hills: a Fourier transform", who: "Random numbers are taken apart into waves, the short waves are made weaker, and the waves are put together again. The lowest tenth of the land is a lake.",
        code: "let noise =\n  rng.standardNormal([posts, posts])\n\nirfftn(rfftn(noise) * size,\n  [0, 1], [posts, posts])", hour: 13.0, snowing: 0.0),
  Stage(title: "Plots: a random draw with weights", who: "Red is where it is good to live: flat, dry, near the middle. Each family draws one place, and a good place is drawn more often.",
        code: "let post = rng.choice(posts * posts,\n  p = (free / total).reshape([-1]))", hour: 13.0, snowing: 0.0),
  Stage(title: "Houses: one matrix product", who: "Five patterns of a house. One product makes each of them larger or smaller and turns it, for all its copies at once.",
        code: "let placed = (\n  corners[newaxis, _, _] *\n  t.size[_, newaxis, newaxis]) ∙\n  turn +\n  t.at[_, newaxis, _]", hour: 13.0, snowing: 0.0),
  Stage(title: "Paths: the smallest of eight neighbours", who: "Every place asks its eight neighbours how long the walk to church is, and keeps the smallest answer, until nothing changes. From every place on one red line the walk takes equally long. Where many people pass, there is a path.",
        code: "ways = stack(around) + step\n\nlet sooner =\n  minimum(time, min(ways, 0))", hour: 13.0, snowing: 0.0),
  Stage(title: "Firs: 190 draws at once", who: "A second table of waves says where firs are likely, so they stand in groups.",
        code: "let at = rng.choice(posts * posts,\n  [many], replace = false,\n  p = p / sum(p))", hour: 13.0, snowing: 0.0),
  Stage(title: "Lamps: broadcasting, and a sum", who: "Every face of the town is put beside every lamp. Each lamp gives light, less the farther it is, and the sum is how bright the face is.",
        code: "let apart = at[_, newaxis, _] -\n  sources[newaxis, _, _]\n\nsum(strength /\n  (sum(apart ^ 2, 2) + 0.0012), 1)", hour: 19.0, snowing: 0.0),
  Stage(title: "Snow: a comparison, and a mix of two colours", who: "`up` says how much a face looks up. Snow stays on roofs and meadows, not on walls.",
        code: "var cover = clip(amount -\n  1.55 * (1.0 - up), 0.0, 1.0)\n\npaint = paint * (1.0 - cover) +\n  p.colour(snow) * cover", hour: 19.0, snowing: 1.0)]

proc gone(t: Things): Things {.raises: ArrayError.} = Things(at: t.at, size: 0.0 * t.size, angle: t.angle)

proc upTo*(whole: Town; stage: int): Town {.raises: ArrayError.} =
  result = whole
  if stage < 2:
    result.nave = gone(whole.nave)
    result.houses = gone(whole.houses)
  if stage < 3: result.trodden = 0.0 * whole.trodden
  if stage < 4: result.trees = gone(whole.trees)
  if stage < 5: result.lamps = gone(whole.lamps)
  result.things = furnish(result.kinds, result.nave, result.houses, result.trees, result.lamps)

proc bands*(time: Array): Array {.raises: ArrayError.} =
  ## The same time on the way, like the lines of height on a map: lines around the church, far apart where walking is easy.
  clip(1.6 - abs(remainder(time, 0.4) - 0.2) * 12.0, 0.0, 1.0) * 0.8

proc shown*(t: Town; s: Scene; p: Palette; stage: int): Array {.raises: ArrayError.} =
  ## The colours of a stage, with the numbers that the step works with painted on the land.
  result = lit(t, s, p, trades[stage].hour, trades[stage].snowing)
  if stage == 1: result = marked(result, sqrt(t.wish / max(t.wish)), p)
  if stage == 3: result = marked(result, where((t.walks.time < 1.5) and not t.land.water, bands(t.walks.time), 0.0) * (1.0 - t.trodden), p)

proc inWords*(shown: proc (code: string): string): string =
  ## What the second figure says before its script runs, or without it. The script takes each step's words and code from here, so the code
  ## keeps the colours it was given when the page was built.
  result = "<ol>"
  for s in trades: result.add "<li><p class=\"app-note\"><b>" & s.title & ".</b> " & s.who.replace("`up`", "<code>up</code>") & "</p>" & shown(s.code) & "</li>"
  result.add "</ol>"
