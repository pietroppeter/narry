## Checks walk.nim: the 8 bits of a sample there and back, a convolution against its definition, a colour measured back, and above all a walk
## made from a known recipe, taken apart again: do the same steps, the same pace and the same cracks come out? Prints one line.
## targets.sh runs it on Nim, on JavaScript and on Nimony; the post runs it when the page is built.
when defined(nimony): import std/syncio
import std/math
import narry
import walk

proc sure(condition: bool; what: string) {.raises: ArrayError.} =
  if not condition: fail("check failed: " & what)

proc far(a, b: Array): float {.raises: ArrayError.} = toFloat(max(abs(a - b)))

proc plain(): Recipe =
  ## A walk that is easy to describe: a step a second, a smooth swell, between three and four cracks a step, fainter as it goes.
  result = Recipe(gap: 1.0, gapSpread: 0.05, loud: -35.0, loudSpread: 2.0, grain: 12000.0, air: -55.0, crackSpread: 2.0, knock: 3.0, rise: 0.002, fall: 0.004, snaps: 2000.0)
  for i in 0 ..< stepPoints: result.shape.add exp(-pow((stepFrom + 0.05 * float(i)) / 0.12, 2.0))
  for i in 0 ..< crackPoints: result.cracks.add (if i in 4 .. 15: 6.0 else: 0.0)
  for i in 0 ..< crackPoints div 2: result.crackLoud.add -20.0 - 0.6 * float(i)
  for k in 0 .. 2:
    for i in 0 ..< bands: result.colours[k].add -float((k + 1) * i) / 3.0

proc checkWalk*(): string {.raises: ArrayError.} =
  let rng = randomState(31)
  # every one of the 256 bytes comes back (0 has two, one with a minus)
  let bytes = concat([arange(0, 127), arange(128, 256)])
  sure far(astype(toMuLaw(fromMuLaw(bytes)), dtFloat64), astype(bytes, dtFloat64)) == 0.0, "the 8 bits"
  # replaced is a convolution, and goes round the end
  let spikes = asarray([0.0, 2.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0])
  sure far(replaced(spikes, asarray([1.0, 0.5, 0.25])), asarray([0.25, 2.0, 1.0, 0.5, 0.0, 0.0, 1.0, 0.5])) < 1e-12, "spikes and shapes"
  # onLine at the points and between them
  sure far(onLine(asarray([1.0, 3.0, 2.0]), asarray([0.0, 0.5, 1.0, 1.75])), asarray([1.0, 2.0, 3.0, 2.25])) < 1e-12, "the straight lines"
  # a tone of 440 hertz is in the third octave and nowhere else
  let tone = moments(only(sin(2.0 * PI * 440.0 * arange(rate) / float(rate)), 400.0, 800.0))
  sure abs(mean(tone).toFloat - 0.5) < 1e-3, "a tone in its octave"
  # a walk from a known recipe, taken apart
  let r = plain()
  let sound = walk(r, 40.0, rng)
  let f = find(sound)
  let got = measure(sound, f)
  sure abs(f.steps.len - 40) <= 2, "the number of steps"
  sure abs(got.gap - 1.0) < 0.04, "the pace"
  sure abs(got.loud - r.loud) < 2.0, "the loudness of a step"
  sure abs(got.air - r.air) < 1.5, "the wind"
  let heard = hear(sound, f)
  sure abs(heard.loud[3] - r.crackLoud[3]) < 2.5 and heard.loud[2] > heard.loud[6], "the loudness of the cracks along a step"
  sure heard.often[0] + heard.often[1] + heard.often[18] + heard.often[19] < 1.0, "no cracks where the recipe has none"
  sure abs(heard.knock - r.knock) < 1.5, "how much the knock changes"
  sure f.cracks.len > 90 and f.cracks.len < 180, "the number of cracks"
  let (a, b) = (asarray(got.colours[1]), asarray(r.colours[1]))
  sure far(a[6 .. ^3] - mean(a[6 .. ^3]), b[6 .. ^3] - mean(b[6 .. ^3])) < 3.0, "the colour of the crush"
  # no two walks are the same, but the same seed gives the same walk; without chance each step is the one before
  sure far(walk(r, 3.0, randomState(1)), walk(r, 3.0, randomState(1))) == 0.0, "the same seed"
  sure far(walk(r, 3.0, randomState(1)), walk(r, 3.0, randomState(2))) > 0.01, "another seed"
  let still = walk(r, 3.0, randomState(1), Layers(air: true, crush: true, cracks: true))
  sure far(still[0 ..< rate], still[rate ..< 2 * rate]) == 0.0, "no chance"
  # two walks from one recipe are near each other, and far from the wind alone
  let near = apart(looks(walk(r, 10.0, rng)), looks(walk(r, 10.0, rng)))
  let bare = apart(looks(walk(r, 10.0, rng)), looks(walk(r, 10.0, rng, Layers(air: true, chance: true))))
  sure near < 1.5 and bare > 4.0, "near and far"
  result = "walk: ok"

when isMainModule:
  try: echo checkWalk()
  except: echo "walk: failed"
