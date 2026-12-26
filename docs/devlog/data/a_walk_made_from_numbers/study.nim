## Measures the whole recording (recording.sh fetches it) and writes recipe.json: the recipe, the clicks a second of the crush (found by trying),
## and how far walks made from it are from the real one, beside how far pieces of the real one are from each other. Some minutes.
##   nim r -d:release --path:src docs/devlog/data/a_walk_made_from_numbers/study.nim FOLDER
import std/[os, json, math, algorithm]
import narry
import walk

proc floats(path: string): Array =
  ## A file of 32-bit floats as an array.
  let text = readFile(path)
  var numbers = newSeq[float32](text.len div 4)
  copyMem(addr numbers[0], addr text[0], 4 * numbers.len)
  var wide = newSeq[float](numbers.len)
  for i, v in numbers: wide[i] = float(v)
  asarray(wide)

func short(x: float; places = 1000.0): float = round(places * x) / places
func short(x: seq[float]; places = 100.0): seq[float] =
  for v in x: result.add short(v, places)
func middle(x: seq[float]): float = sorted(x)[x.len div 2]

const piece = 10                # seconds
let all = floats(paramStr(1) / "walk.f32")
let sound = all[2 * rate ..< 115 * rate]      # without the fades at the two ends
let found = find(sound)
var r = measure(sound, found)
let grainy = graininess(found)
echo found.steps.len, " steps, ", found.cracks.len, " cracks, graininess ", grainy

# the grain: the number of clicks a second whose crush jumps as much as the real one
var tried: seq[array[2, float]]
for clicks in [250.0, 500.0, 1000.0, 2000.0, 4000.0, 8000.0, 24000.0]:
  r.grain = clicks
  tried.add [clicks, graininess(find(walk(r, 60.0, randomState(5))))]
  echo tried[^1][0], " ", tried[^1][1]
var best = 0
for i in 1 ..< tried.len:
  if abs(tried[i][1] - grainy) < abs(tried[best][1] - grainy): best = i
r.grain = tried[best][0]

# pieces of ten seconds. Those with an even number correct the recipe, the others judge it
var real, teach, judge: seq[Array]
for i in 0 ..< 113 div piece:
  real.add looks(sound[i * piece * rate ..< (i + 1) * piece * rate])
  if i mod 2 == 0: teach.add real[^1] else: judge.add real[^1]
let taught = mean(stack(teach), axis = 0)

proc madeLooks(r: Recipe; seed: int; parts = everything): Array =
  ## The mean looks of six walks of ten seconds.
  var some: seq[Array]
  for k in 0 ..< 6: some.add looks(walk(r, float(piece), randomState(100 * seed + k), parts))
  mean(stack(some), axis = 0)

proc judged(r: Recipe; parts: Layers): float =
  ## How far eight walks of ten seconds are from the pieces that judge: the middle of them all.
  var far: seq[float]
  for seed in 1 .. 8:
    let made = looks(walk(r, float(piece), randomState(seed), parts))
    for x in judge: far.add apart(made, x)
  middle(far)

var rounds = @[judged(r, everything)]
for k in 1 .. 5:
  r = corrected(r, taught, madeLooks(r, k))
  rounds.add judged(r, everything)
echo "rounds ", rounds

# how far: every piece against the others, then walks with more and more layers
var each: seq[float]
var among: seq[float]
for i in 0 ..< real.len:
  var mine: seq[float]
  for j in 0 ..< real.len:
    if i != j: mine.add apart(real[i], real[j])
  each.add mine.sum / float(mine.len)
  among.add mine
echo "piece by piece ", short(each)
var ways = newJArray()
for (name, parts) in [("air", Layers(air: true, chance: true)), ("air and crush", Layers(air: true, crush: true, chance: true)), ("everything", everything)]:
  let far = judged(r, parts)
  ways.add %*{"parts": name, "far": short(far)}
  echo name, " ", far
let typicalPiece = each.find(min(each))
echo "real beside real ", middle(among), " from ", min(among), " to ", max(among), "; the clip starts at ", 2 + typicalPiece * piece
echo short(toFloats(mean(stack(real), axis = 0) - madeLooks(r, 9)), 10.0)

# the calm and the moments of the two loudness pictures, and the whole recipe
writeFile(currentSourcePath.parentDir / "recipe.json", pretty(%*{
  "about": "What study.nim measured on the whole recording: the recipe of the walk, and how far sounds are from each other, in decibels",
  "steps": found.steps.len, "crackCount": found.cracks.len, "graininess": short(grainy), "tried": tried,
  "realFar": short(middle(among)), "realFarthest": short(max(among)), "ways": ways, "rounds": short(rounds, 1000.0), "clipFrom": 2 + typicalPiece * piece,
  "recipe": {"gap": short(r.gap), "gapSpread": short(r.gapSpread), "loud": short(r.loud, 10.0), "loudSpread": short(r.loudSpread, 10.0),
    "shape": short(r.shape), "grain": r.grain, "air": short(r.air, 10.0), "cracks": short(r.cracks), "crack": short(r.crack, 10.0),
    "crackSpread": short(r.crackSpread, 10.0), "fade": short(r.fade, 10000.0),
    "colours": [short(r.colours[0], 10.0), short(r.colours[1], 10.0), short(r.colours[2], 10.0)]}}) & "\n")
