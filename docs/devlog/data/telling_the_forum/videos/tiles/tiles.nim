## "Tiles": narry code is typed, and small square tiles do what it says. A film written with nimshot and drawn by Bloodshot.
##
## Nothing here is animated by hand from a drawing: narry runs inside the film. It says which number stands on every tile, where a
## tile goes when the array is transposed, how the memory is read, where a matrix sends a circle, what a picture is made of, how two drums move, which pitches are in a wave, and how long
## each point of the Mandelbrot set stays. The film only moves the tiles there.
## It ends on narry's logo, a 2 by 2 array with one tile of another colour.
import std/[math, strutils, tables]
import narry, nimshot, ridges
from a_picture_in_few_numbers/pictures import bay          # two side quests of narry, from docs/devlog/data
from two_drums_that_sound_the_same/pairs import sevens

# ------------------------------------------------------------------ narry's colours, by candlelight (docs/theme.nim)
let
  paper = rgb(0x15, 0x16, 0x1A)
  ink = rgb(0xEC, 0xEA, 0xE4)
  porphyry = rgb(0xD6, 0x8B, 0xE0)
  glass = rgb(0x6F, 0xC3, 0xEC)
  gold = rgb(0xEB, 0xC4, 0x4E)
  muted = rgb(0x8E, 0x8D, 0x8C)
  dark = rgb(0x14, 0x15, 0x19)

# ------------------------------------------------------------------ the arrays
type Places = seq[(float, float)]     ## for each tile, its row and its column

proc numbers(m: Array): seq[float] = values(astype(reshape(m, [-1]), dtFloat64)).f

proc places(m: Array): Places =
  ## Tile k carries the number k of `a`. Where is it in m? argsort answers for all the tiles at once.
  let at = argsort(reshape(m, [-1]))
  let columns = m.shape[1]
  for p in numbers(at): result.add (float(p.int div columns), float(p.int mod columns))

let
  a = arange(24).reshape([4, 6])
  home = places(a)
  turned = places(a.T)
  plain = numbers(a)
  # the first column and the first row of each, to walk along
  walks = [numbers(a[_, 0 .. 0]), numbers(a[0 .. 0, _]), numbers(a.T[_, 0 .. 0]), numbers(a.T[0 .. 0, _])]
  hops = [a.strides[0], a.strides[1], a.T.strides[0], a.T.strides[1]]
  # two views of a, a column and the square in the corner: the column stretches over the square, and the sum is a new array
  b = a[0 .. 1, 0 .. 0]
  c = a[0 .. 1, 4 .. 5]
  d = b + c
  squares = [numbers(b), numbers(c), numbers(d)]
proc said(m: Array): string = "shape " & ($m.shape)[1 .. ^1] & "  strides " & ($m.strides)[1 .. ^1]
let sayLine = said(arange(24))
let sayA = said(a)
let sayT = said(a.T)
let sayB = "two views of a, shapes " & ($b.shape)[1 .. ^1] & " and " & ($c.shape)[1 .. ^1]
let columns = [b.shape[1], c.shape[1], d.shape[1]]
b[0, 0] = 99                                  # through the view, into the memory of a
let written = numbers(a)
doAssert written[0] == 99 and numbers(b)[0] == 99
doAssert numbers(d) == squares[2]                # the sum has memory of its own, and nothing changed there

# A circle that a matrix makes an ellipse, and the directions in which it only stretches.
let
  angle = 2*pi * arange(72) / 72
  circle = stack([cos(angle), sin(angle)], axis = 1)
  stretch = asarray([[1.5, 0.6], [0.6, 0.9]])
  (stretches, axes) = eigh(stretch)
  round0 = numbers(circle)
  oval = numbers(matmul(circle, stretch))
  axis0 = numbers(axes.T)
  factor = numbers(stretches)

# A picture of 36 by 48, from the side quest "A picture in few numbers", and the sums of its first k parts.
const Ks = [1, 2, 3, 5, 8, 14, 36]
var sums: seq[seq[float]]
block:
  let picture = bay()[0 .. _ | 2, 0 .. _ | 2]
  let (u, s, vt) = svd(picture, fullMatrices = false)
  for k in Ks:
    let part = u[_, 0 ..< k] * s[0 ..< k]
    sums.add numbers(clip(matmul(part, vt[0 ..< k, _]), 0.0, 1.0))

# Two drums, from the side quest "Two drums that sound the same": their points, their tones, and the shapes in which they move.
const Modes = [0, 3, 8]
type Skin = object
  x, y, tones: seq[float]
  shapes: array[Modes.len, seq[float]]
var skins: array[2, Skin]
for which in 0 .. 1:
  let drum = sevens(which, 8)
  let (i, j) = (drum.i, drum.j)
  let far = abs(i[_, newaxis] - i) + abs(j[_, newaxis] - j)
  let (w, v) = eigh(4.0*(far == 0) - 1.0*(far == 1))
  skins[which].x = numbers(i - (min(i) + max(i)) / 2)
  skins[which].y = numbers((min(j) + max(j)) / 2 - j)
  skins[which].tones = numbers(sqrt(w[0 ..< 14]))
  for n, mode in Modes: skins[which].shapes[n] = numbers(v[_, mode] / max(abs(v[_, mode])))
for n in 0 ..< 14: doAssert abs(skins[0].tones[n] - skins[1].tones[n]) < 1e-9     # Kac asked, and this is the answer

# A slow wave and a quick one, and which pitches are in them.
let
  ticks = arange(256) / 256
  s = sin(2*pi * 2*ticks) + 0.5*sin(2*pi * 12*ticks)
  f = rfft(s)
  slow = numbers(sin(2*pi * 2*ticks))
  wave = numbers(s)
  pitches = numbers(abs(f))
  clean = numbers(irfft(where(abs(f) > 100, f, 0)))

# The Mandelbrot set, one array of counts for each turn: the four lines that the film types.
const (Rows, Cols, Turns) = (40, 56, 24)
var stays: seq[seq[float]]
block:
  let x = linspace(-2.2, 1.0, Cols)
  let y = linspace(1.14, -1.14, Rows).reshape([Rows, 1])
  var zr, zi = asarray(0.0)
  var stayed = zeros([Rows, Cols])
  stays.add numbers(stayed)
  for turn in 1 .. Turns:
    (zr, zi) = (zr*zr - zi*zi + x, 2.0*zr*zi + y)
    stayed = stayed + (zr*zr + zi*zi <= 4.0)
    stays.add numbers(stayed)

# A snow crystal: the model of the side quest "How snow crystals grow" (Reiter, 2005), with nothing added from outside. An array of
# numbers, the water in each cell. It is a grid of hexagons as well: row r stands r/2 cells further to the right, and a cell has six neighbours.
const
  Mid = 40
  Wide = 2 * Mid + 1
  Around = [(0, 1), (0, -1), (1, 0), (-1, 0), (1, -1), (-1, 1)]
  Tip = 28              # how far the arms get
  Damp {.strdefine.} = "0.70"      # the water in every cell at the start: another amount grows another crystal
let start = parseFloat(Damp)
proc around(x: Array): Array =
  ## The sum of the six neighbours of every cell.
  result = zeros(shape(x))
  for (i, j) in Around: result = result + roll(roll(x, i, 0), j, 1)
var waters: seq[seq[float]]
block:
  var water = full([Wide, Wide], start)
  water[Mid, Mid] = 1.0
  waters.add numbers(water)
  while numbers(water)[Mid * Wide + Mid + Tip] < 1:
    let ice = water >= 1.0
    let edge = ice or around(ice) > 0
    let air = where(edge, 0.0, water)
    water = where(edge, water, 0.0) + air/2 + around(air)/12
    waters.add numbers(water)
let Steps = waters.high
func cell(r, c: int): int = (r + Mid) * Wide + c + Mid
func far(r, c: int): int = (abs(r) + abs(c) + abs(r + c)) div 2
proc airy(step, r, c: int): bool =
  ## Whether a cell gives water away: it is no ice, and touches none.
  if waters[step][cell(r, c)] >= 1: return false
  for (i, j) in Around:
    if waters[step][cell(r + i, c + j)] >= 1: return false
  true
type Cells = seq[(int, int)]
proc iceAfter(step: int): Cells =
  for r in -Tip - 2 .. Tip + 2:
    for c in -Tip - 2 .. Tip + 2:
      if far(r, c) <= Tip + 2 and waters[step][cell(r, c)] >= 1: result.add (r, c)
let crystal = iceAfter(Steps)
let young = [iceAfter(Steps div 6), iceAfter(Steps div 4)]
echo "crystal: ", crystal.len, " cells of ice, tip ", max(block: (var f: seq[int]; for (r, c) in crystal: f.add far(r, c); f)), "; young ", young[0].len, " ", young[1].len
echo "steps: ", waters[1][cell(0, 1)], " ", waters[2][cell(0, 1)], " ", waters[3][cell(0, 1)], " ", waters[4][cell(0, 1)]
var freezes = 1                              # the step at which the first neighbour is ice
while waters[freezes][cell(0, 1)] < 1: inc freezes
proc short(x: float): string =
  ## At most three decimals, and at least two.
  result = formatFloat(x, ffDecimal, 3)
  if result[^1] == '0': result.setLen result.len - 1
let given = start / 12                       # what a cell of air gives to each neighbour
doAssert abs(waters[1][cell(0, 1)] - (start + 3 * given)) < 1e-9
echo "freezes at step ", freezes, ", of ", Steps

# ------------------------------------------------------------------ the timeline (seconds)
const
  tCode = 0.4
  tA = 1.0            # let a = ...
  tDeal = 1.5         # as soon as arange(24) is typed: the tiles come down in one row
  tRe = 3.6           # .reshape([4, 6])
  tMemory = 4.3       # the row goes down and becomes the memory, and its tiles fly into 4 rows of 6
  tDown = 6.6         # the strides of a: down a column the memory is walked 6 at a time
  tAcross = 8.6       # and along a row 1 at a time
  tT = 11.0           # a.T: the memory stays still
  tDownT = 13.0       # its strides: the same two walks, the other way round
  tAcrossT = 15.0
  More = 8.7          # what the opening takes more than in the first film: everything after it moves on
  tX = 8.7 + More            # let b, a column of a
  tY = 10.2 + More           # let c, the square in its corner
  tSum = 12.2 + More         # let d, their sum
  tOwn = 15.0 + More         # which has a memory of its own
  tWrite = 17.4 + More       # b[0, 0] = 99, and a has it too, but not d
  tClear = 20.9 + More
  tTri = 21.1 + More         # a matrix stretches a circle
  tTriEnd = 31.3 + More
  tSvd = 43.6 + More         # a picture from its strongest parts
  tParts = tSvd + 4.4
  tSvdEnd = 52.8 + More
  tDrum = 53.0 + More        # two drums, and the shapes in which they move
  tBeat = tDrum + 4.4
  tModes = tBeat + 2.8       # first each drum is hit once, and then we see three of its shapes
  tDrumEnd = 64.8 + More
  tWave = 31.5 + More        # Fourier
  tPitches = 37.1 + More
  tClean = 40.2 + More
  tWaveEnd = 43.4 + More
  tSet = 65.0 + More         # the Mandelbrot lines
  tTurn = 69.4 + More        # and its turns
  tSetEnd = 73.4 + More
  tSnow = 73.6 + More        # the array of water, close up
  tLean = tSnow + 3.2 # its squares become hexagons
  tRule = tLean + 1.9 # the lines of the model
  tFlow = tRule + 3.3 # the first step, slowly
  tGrow = tFlow + 6.9 # all the others, and we go away from it
  tGrown = tGrow + 5.6
  tFold = tGrown + 1.6  # the air flies into four tiles, and the snowflake flies on
  tFour = tFold + 1.4
  tName = tFour + 2.7   # the logo moves aside for the name
  tPrompt = tName + 3.5 # and the last thing to do is typed
  tEnd = tPrompt + 6.8
  Quick = 36.0        # letters a second in the Fourier lines
  Quicker = 45.0      # and in the linear algebra

# ------------------------------------------------------------------ text, a letter at a time
const Code = 19              # the size of the code, in points
var letters: Table[(char, int), Label]       # nimshot measures labels before the first frame, so all are declared here
for size in [15, 17, Code]:
  for c in '!' .. '~': letters[(c, size)] = label($c, size.float, FaceMono)
const titles = [("ARRAYS", 0.1, tClear), ("LINEAR ALGEBRA", tTri - 0.1, tTriEnd), ("FOURIER TRANSFORM", tWave - 0.1, tWaveEnd),
                ("FUN WITH IMAGES", tSvd - 0.1, tSvdEnd), ("FUN WITH SOUND", tDrum - 0.1, tDrumEnd), ("FUN WITH MATH", tSet - 0.1, tSetEnd), ("FUN WITH SNOW", tSnow - 0.1, tFold + 0.3)]
var amounts: seq[Label]                      # 0.00 to 1.30, one label for each number that a cell can show
for n in 0 .. 130: amounts.add label(formatFloat(n / 100, ffDecimal, 2), 15, FaceMono)
const prompt = "Do something fun and scientific with Nim and narry (use nimib ;)"
let orPrompt = label("or prompt your agent:", 18, FaceMedium)
proc advance(size: int): float = letters[('0', size)].width

proc square(k: int): int =
  ## Which of the two views number k is in: 0 for b, 1 for c, or -1.
  for q in 0 .. 1:
    for v in squares[q]:
      if v.int == k: return q
  -1
proc inViews(k: int; fill: Color; t: Time): Color =
  ## The colour of number k once the views are there: gold for b, purple for c.
  let q = square(k)
  if q < 0: fill else: mix(fill, [gold, porphyry][q], 0.85 * ramp(t, [tX, tY][q] + 1.0, 0.3))

func inkOf(line: string): seq[int] =
  ## A very small highlighter: 0 plain, 1 keyword, 2 number, 3 sign.
  result = newSeq[int](line.len)
  var i = 0
  while i < line.len:
    var j = i
    if line[i] in Letters:
      while j < line.len and line[j] in Letters + Digits: inc j
      if line[i ..< j] in ["let", "import"]:
        for k in i ..< j: result[k] = 1
    elif line[i] in Digits:
      while j < line.len and line[j] in Digits + {'.'}: inc j
      for k in i ..< j: result[k] = 2
    else:
      if line[i] in {'+', '*', '-', '=', '<', '|', '^', '_', ':'}: result[i] = 3
      inc j
    i = j

proc typed(name, line: string; x, y: float; t, start: Time; a, live: float; speed = 28.0) =
  ## `line`, typed from `start` at `speed` letters a second. `live` is 1 while it is the line at work, and it fades to a half after.
  let shades = inkOf(line)
  let step = advance(Code)
  for i, c in line:
    let born = start + i.float / speed
    if t < born or c == ' ': continue
    let base = [ink, porphyry, gold, glass][shades[i]]
    text(name & $i, letters[(c, Code)], x + i.float * step, y, base.alpha(a * (0.42 + 0.58 * live) * ramp(t, born, 0.06)))
  let done = start + line.len.float / speed
  if t >= start and t < done + 0.35:
    let n = min(int((t - start) * speed), line.len)
    panel(name & "-caret", 0, x + n.float * step + 1, y, 9, 23, glass.alpha(0.8 * a * (1 - ramp(t, done + 0.15, 0.2))))

proc number(name: string; i: int; v: float; cx, cy: float; size: int; c: Color) =
  let s = $int(v)
  let step = advance(size)
  for k, d in s:
    text(name & $i & "." & $k, letters[(d, size)], cx + (k.float - s.len / 2) * step, cy - size.float * 0.62, c)

# ------------------------------------------------------------------ the stage
const
  CodeX = 44.0
  Cell = 42.0
  Pitch = 48.0
  MidX = 706.0
  MidY = 262.0
let
  words = [label("Nim 2", 21, FaceMedium), label("Browser", 21, FaceMedium), label("Nimony", 21, FaceMedium), label("Python", 21, FaceMedium)]
  wordmark = label("narry", 104, FaceBold)
  tagline = label("Fun with arrays, everywhere", 25, FaceMedium)
  installs = [label("nimble install narry", 17, FaceMono), label("uv add narry", 17, FaceMono)]

proc at(p: (float, float); rows, cols: int): (float, float) =
  (MidX + (p[1] - (cols - 1) / 2) * Pitch, MidY + (p[0] - (rows - 1) / 2) * Pitch)
proc lerp(a, b: (float, float); u: float): (float, float) = (a[0] + (b[0] - a[0]) * u, a[1] + (b[1] - a[1]) * u)

const
  Grain = 6.0                 ## how wide a tile of the settled snow is
  Mountain {.strdefine.} = "First"
let
  white = rgb(0xF6, 0xF9, 0xFC)      # fresh snow by night: white, and a little blue in its own shade, never grey
  snowBlue = rgb(0x9F, 0xC6, 0xE4)

proc invented(peaks: openArray[(float, float, float, float)]; seed: int): seq[float] =
  ## A ridge of 160 columns: each peak is (where, how high, how steep on its left, on its right), and smaller and smaller random folds on it.
  let folds = randomState(seed)
  var rough = newSeq[float](161)
  var size = 0.075
  var gap = 32
  while gap >= 1:
    var bumps: seq[float]
    for i in 0 .. 160 div gap: bumps.add size * (2 * folds.randomSample() - 1)
    for k in 0 .. 160:
      let (i, u) = (k div gap, float(k mod gap) / gap.float)
      rough[k] += bumps[i] + (if u > 0: (bumps[i + 1] - bumps[i]) * u else: 0.0)
    size *= 0.56
    gap = gap div 2
  for k in 0 ..< 160:
    var up = 0.0
    for (at, high, left, right) in peaks:
      let away = abs(k.float - at) / 160
      up = max(up, high - (if k.float < at: left else: right) * pow(away, 0.85))
    result.add clamp(up + rough[k] * (0.35 + 0.65 * min(1.0, up / 0.5)), 0.02, 1.0)
proc rounded(tops: openArray[(float, float, float)]; seed: int): seq[float] =
  ## Soft hills: each is (where, how high, how wide), a bell, and a slow random wave runs over all of them.
  let wave = randomState(seed)
  let (p, q) = (6 * wave.randomSample(), 6 * wave.randomSample())
  for k in 0 ..< 160:
    var up = 0.0
    for (at, high, wide) in tops: up += pow(high * exp(-pow((k.float - at) / wide, 2)), 3)       # the higher one wins, and the valley between two stays soft
    result.add clamp(pow(up, 1 / 3) + 0.018 * sin(k.float / 6.5 + p) + 0.010 * sin(k.float / 2.9 + q), 0.02, 1.0)
proc simple(tops: openArray[(float, float, float)]; lowest: float; layer: int): seq[float] =
  ## Plain mountains: each is (where, how high, how steep), all in points of the screen, with a little roughness.
  for k in 0 ..< 160:
    let x = 960 - k.float * 6
    var up = lowest
    for (at, high, slope) in tops: up = max(up, high - abs(k.float * 6 - at) * slope)
    let rough = 7 * sin(x / 23 + 2 * layer.float) + 5 * sin(x / 9.7) + 8 * rnd(k, 50 + layer)
    result.add(if layer == 0: (up + rough) / 285 else: (up + rough - 34) / 170)
let (farRidge, nearRidge) =
  case Mountain
  of "First": (simple([(150.0, 236.0, 0.95), (268.0, 176.0, 0.8), (380.0, 196.0, 0.9), (560.0, 150.0, 0.6), (850.0, 168.0, 0.75)], 74, 0),
               simple([(-15.0, 128.0, 0.42), (190.0, 96.0, 0.36), (400.0, 112.0, 0.4), (710.0, 92.0, 0.36), (970.0, 118.0, 0.42)], 52, 1))
  of "Hills": (rounded([(-4.0, 0.52, 26.0), (38.0, 0.74, 25.0), (76.0, 0.46, 20.0), (112.0, 0.36, 24.0), (150.0, 0.44, 22.0)], 4),
               rounded([(8.0, 0.52, 30.0), (62.0, 0.40, 30.0), (104.0, 0.20, 24.0), (150.0, 0.30, 30.0)], 9))
  of "Domes": (rounded([(4.0, 0.60, 15.0), (30.0, 0.86, 17.0), (56.0, 0.66, 15.0), (80.0, 0.42, 16.0), (112.0, 0.34, 20.0), (146.0, 0.42, 18.0)], 7),
               rounded([(18.0, 0.50, 22.0), (66.0, 0.36, 24.0), (108.0, 0.20, 24.0), (152.0, 0.28, 26.0)], 3))
  of "Slope": (rounded([(0.0, 0.88, 34.0), (46.0, 0.58, 28.0), (90.0, 0.36, 26.0), (132.0, 0.32, 30.0)], 2),
               rounded([(30.0, 0.46, 34.0), (92.0, 0.26, 30.0), (156.0, 0.28, 30.0)], 5))
  of "Peaks": (invented([(9.0, 0.62, 3.0, 2.6), (24.0, 0.74, 3.4, 3.4), (41.0, 1.0, 3.6, 3.0), (60.0, 0.66, 3.6, 3.2), (76.0, 0.42, 3.0, 2.0), (120.0, 0.30, 1.2, 1.2), (148.0, 0.36, 1.4, 1.4)], 5),
               invented([(0.0, 0.42, 1.0, 1.3), (52.0, 0.30, 1.0, 1.0), (100.0, 0.18, 0.7, 0.7), (155.0, 0.26, 0.8, 0.8)], 8))
  of "Needles": (invented([(6.0, 0.5, 5.0, 4.0), (17.0, 0.8, 8.0, 5.0), (27.0, 0.72, 8.0, 6.0), (38.0, 1.0, 8.5, 5.0), (49.0, 0.78, 7.0, 6.0), (59.0, 0.6, 6.0, 5.0), (70.0, 0.42, 5.0, 3.0), (118.0, 0.28, 1.6, 1.6), (144.0, 0.32, 1.6, 1.6), (40.0, 0.52, 0.9, 1.1)], 3),
                 invented([(0.0, 0.42, 1.0, 1.3), (52.0, 0.30, 1.0, 1.0), (100.0, 0.18, 0.7, 0.7), (155.0, 0.26, 0.8, 0.8)], 8))
  of "Giant": (invented([(33.0, 1.0, 2.4, 2.5), (8.0, 0.5, 2.0, 2.0), (64.0, 0.5, 2.6, 2.2), (108.0, 0.32, 1.4, 1.2), (138.0, 0.38, 1.4, 1.4)], 12),
               invented([(0.0, 0.42, 1.0, 1.3), (52.0, 0.30, 1.0, 1.0), (100.0, 0.18, 0.7, 0.7), (155.0, 0.26, 0.8, 0.8)], 8))
  else: (@(ridges.ridges.toTable[Mountain].far), @(ridges.ridges.toTable[Mountain].near))
proc mountains() =
  ## Two ridges in small columns, far behind everything: the outline of a real mountain, seen from a real place (ridges.py),
  ## drawn taller than it is, and lower towards the right, where the arrays are.
  const Step = 6.0
  const SnowFrom = if Mountain in ["Hills", "Domes", "Slope"]: 0.55 else: 0.5
  for layer, ridge in [farRidge, nearRidge]:
    var tops, caps: seq[float]
    for k, up in ridge:
      let calm = 1 - (if layer == 0: 0.5 else: 0.4) * easeInOut(clamp((k.float * Step - 380) / 200, 0, 1))      # the right side stays low
      tops.add Step * round((if layer == 0: 285 * up * calm else: 34 + 170 * up * calm) / Step)
      caps.add(if layer == 0 and up * calm > SnowFrom: Step * (1 + round((up * calm - SnowFrom) * 11 + 1.6 * rnd(k, 60))) else: 0.0)
    # columns side by side that are alike are one shape: a frame holds at most 4,096
    for (kind, heights) in [("ridge" & $layer, tops), ("cap", caps)]:
      var k = 0
      while k < heights.len:
        var stop = k + 1
        while stop < heights.len and heights[stop] == heights[k] and tops[stop] == tops[k]: inc stop
        panel(kind, k, k.float * Step, 540 - tops[k], (stop - k).float * Step, heights[k],
              if kind == "cap": mix(paper, snowBlue, 0.13) else: mix(paper, glass, [0.05, 0.085][layer]))      # the snow on the tops, in the same dark blue
        k = stop

func depth(x: float): float =
  ## How many tiles of snow lie at x when the film ends: a few soft heaps, and never a flat line.
  max(4.6 + 2.6 * sin(x / 118 + 0.9) + 1.5 * sin(x / 47 + 2.2) + 0.8 * sin(x / 21), 1.6)
func settled(t: Time): float =
  ## How much of it is there. It settles from the first second, and faster from the crystal on.
  0.03 + 0.12 * ramp(t, 0.5, tTri) + 0.19 * ramp(t, tTri, tSnow - tTri) + 0.10 * ramp(t, tSnow, tFold - tSnow) + 0.56 * ramp(t, tFold, tEnd - 1.0 - tFold)

proc snow(t: Time) =
  ## It snows behind the code from the first frame to the last: square flakes, the larger ones nearer, brighter and faster.
  for i in 0 ..< 110:
    let near = rnd(i, 3)
    let way = 580 * rnd(i, 1) + (16 + 26 * near) * (t + 30)
    let lap = int(way / 580)
    let x = 960 * rnd(i + 7 * lap, 0) + (4 + 8 * near) * sin(t * 0.5 + 6 * rnd(i, 4))
    let y = way - lap.float * 580 - 20
    let ground = 540 - Grain * depth(x) * settled(t)
    let size = 1.6 + 2.6 * near
    let edge = clamp(min((y + 20) / 40, (ground + 6 - y) / 8), 0, 1)
    let quiet = if x < 500 and y in 50.0 .. 400.0: 0.55 * (1 - ramp(t, tFold, 0.5)) else: 0.0      # fainter between the letters of the code
    panel("snow", i + 110 * lap, x, y, size, size, white.alpha((0.14 + 0.38 * near) * edge * (1 - quiet)), radius = 0.6)

proc pile(t: Time) =
  ## The snow that has settled at the bottom. Each tile comes down the last few points and stays.
  let full = settled(t)
  for k in 0 ..< int(960 / Grain):
    let x = k.float * Grain
    let all = depth(x) + 0.9 * rnd(k, 31)
    let now = all * full * 1.12 - 0.8 * rnd(k, 32)              # the columns do not grow together
    for n in 0 ..< int(ceil(max(now, 0))):
      if n.float > all: break
      let land = easeOutCubic(clamp((now - n.float) / 0.35, 0, 1))
      let deep = clamp((min(now, all) - n.float - 1) / 6, 0, 1)
      let tone = mix(white, snowBlue, 0.12 + 0.62 * deep + 0.16 * (rnd(k * 40 + n, 33) - 0.5))
      panel("pile", k * 40 + n, x + 0.3, 540 - (n + 1).float * Grain - 14 * (1 - land), Grain - 0.6, Grain - 0.6, tone.alpha(min(1.0, 2.5 * land)), radius = 0.8)

const Reshape = ".reshape([4, 6])"       ## typed after a rest, on the line of arange(24)
const lines = [("import narry", tCode), ("let a = arange(24)", tA), ("a.T", tT), ("let b = a[0 .. 1, 0 .. 0]", tX),
               ("let c = a[0 .. 1, 4 .. 5]", tY), ("let d = b + c", tSum), ("b[0, 0] = 99", tWrite)]
let
  snowLines = [("var water = full([81, 81], " & Damp & ")", tSnow), ("water[40, 40] = 1.0", tSnow + 1.3), ("for step in 1 .. " & $Steps & ":", tRule),
               ("  let ice = water >= 1.0", tRule + 0.4), ("  let edge = ice or around(ice) > 0", tRule + 0.9), ("  let air = where(edge, 0.0, water)", tRule + 1.5),
               ("  water = where(edge, water, 0.0) +", tRule + 2.1), ("    air/2 + around(air)/12", tRule + 2.7)]
const
  circleLines = [("let t = 2*pi * arange(72) / 72", tTri), ("let circle = stack([cos(t), sin(t)],", tTri + 0.8),
                 ("                   axis = 1)", tTri + 1.65), ("let m = asarray([[1.5, 0.6],", tTri + 2.3), ("                 [0.6, 0.9]])", tTri + 2.95),
                 ("matmul(circle, m)", tTri + 3.7), ("let (w, v) = eigh(m)", tTri + 5.9)]
  svdLines = [("let (u, s, vt) =", tSvd), ("  svd(picture, fullMatrices = false)", tSvd + 0.45), ("for k in [1, 2, 3, 5, 8, 14, 36]:", tSvd + 1.6),
              ("  let p = u[_, 0 ..< k] * s[0 ..< k]", tSvd + 2.5), ("  matmul(p, vt[0 ..< k, _])", tSvd + 3.5)]
  drumLines = [("let (i, j) = (drum.i, drum.j)", tDrum), ("let dist = abs(i[_, newaxis] - i) +", tDrum + 0.8),
               ("           abs(j[_, newaxis] - j)", tDrum + 1.65), ("let (w, v) = eigh(4.0*(dist == 0) -", tDrum + 2.5),
               ("                  1.0*(dist == 1))", tDrum + 3.35)]
  fourier = [("let t = arange(256) / 256", tWave), ("let y = sin(2*pi * 2*t) +", tWave + 0.9), ("        0.5*sin(2*pi * 12*t)", tWave + 3.0),
             ("let yf = rfft(y)", tPitches), ("irfft(where(abs(yf) > 100, yf, 0))", tClean)]
const
  setSpeed = 62.0
  setLines = ["let x = linspace(-2.2, 1.0, 56)", "let y = linspace(1.14, -1.14, 40)", "          .reshape([40, 1])", "for turn in 1 .. 24:",
              "  (zr, zi) = (zr*zr - zi*zi + x,", "              2.0*zr*zi + y)", "  stayed = stayed +", "    (zr*zr + zi*zi <= 4.0)"]
func setStart(i: int): Time =
  ## When line i of the Mandelbrot set starts: as soon as the one before is typed.
  result = tSet
  for k in 0 ..< i: result += setLines[k].len.float / setSpeed + 0.06

proc code(t: Time) =
  let a = 1 - ramp(t, tClear - 0.3, 0.3)
  if a > 0:
    for i, (line, start) in lines:
      let next = if i == 0: tA elif i + 1 < lines.len: lines[i + 1][1] else: tEnd
      typed("line" & $i & "-", line, CodeX, 128 + 34 * i.float, t, start, a, 1 - ramp(t, next, 0.3))
    typed("reshape-", Reshape, CodeX + lines[1][0].len.float * advance(Code), 128 + 34, t, tRe, a, 1 - ramp(t, tT, 0.3))
  for (name, block0, first, stop, speed) in [("circle", @circleLines, tTri, tTriEnd, Quicker), ("svd", @svdLines, tSvd, tSvdEnd, Quicker), ("drum", @drumLines, tDrum, tDrumEnd, Quicker),
                                             ("fourier", @fourier, tWave, tWaveEnd, Quick), ("snowfall", @snowLines, tSnow, tFold + 0.3, setSpeed)]:
    let a = 1 - ramp(t, stop - 0.3, 0.3)
    if t < first - 0.1 or a <= 0: continue
    for i, (line, start) in block0:
      # a line that goes on under itself stays bright until the whole is done
      var k = i + 1
      while k < block0.len and (block0[k][0].startsWith("  ")): inc k
      let next = if k < block0.len: block0[k][1] else: tEnd
      typed(name & $i & "-", line, CodeX, 170 + 34 * i.float, t, start, a, 1 - ramp(t, next, 0.3), speed)
  let b = 1 - ramp(t, tSetEnd - 0.3, 0.3)
  if t > tSet - 0.1 and b > 0:
    for i, line in setLines: typed("set" & $i & "-", line, CodeX, 138 + 31 * i.float, t, setStart(i), b, 1, setSpeed)

# The titles are arrays as well: every letter is 7 rows of 5, and each 1 is a small tile that flies in.
const glyphs = {
  'A': "01110100011000111111100011000110001", 'B': "11110100011000111110100011000111110", 'C': "01110100011000010000100001000101110",
  'D': "11110100011000110001100011000111110", 'E': "11111100001000011110100001000011111", 'F': "11111100001000011110100001000010000",
  'G': "01110100011000010111100011000101111", 'H': "10001100011000111111100011000110001", 'I': "11111001000010000100001000010011111",
  'L': "10000100001000010000100001000011111", 'M': "10001110111010110101100011000110001", 'N': "10001110011010110011100011000110001",
  'O': "01110100011000110001100011000101110", 'R': "11110100011000111110101001001010001", 'S': "01111100001000001110000010000111110",
  'T': "11111001000010000100001000010000100", 'U': "10001100011000110001100011000101110", 'W': "10001100011000110101101011101110001",
  'Y': "10001100010101000100001000010000100"}.toTable
const TitleDot = 3.8
proc title(t: Time) =
  ## What each scene is about, over the code and always in the same place. Its tiles fly together, and scatter when the scene ends.
  for i, (line, start, stop) in titles:
    if t < start or t > stop + 0.05: continue
    let gone = ramp(t, stop - 0.4, 0.4)
    var k = 0
    for n, ch in line:
      if ch == ' ': continue
      for cell, bit in glyphs[ch]:
        if bit == '0': continue
        inc k
        let (row, col) = (cell div 5, cell mod 5)
        let home = (CodeX + (n * 6 + col).float * TitleDot, 46 + row.float * TitleDot)
        let lands = start + 0.45 + 0.022 * n.float + 0.12 * rnd(k, 31)
        let u = easeOutCubic(ramp(t, lands - 0.5, 0.5))
        let (away, angle) = (150 + 190 * rnd(k, 32), TAU * rnd(k, 33))
        let (x, y) = lerp((home[0] + away * cos(angle), home[1] + 90 + 0.6 * away * sin(angle)), home, u)
        let w = TitleDot * (0.9 + 0.9 * (1 - u) + 0.35 * flash(t, lands, 0.25))
        let out0 = gone * gone
        panel("title" & $i & "-", k, x + out0 * 70 * cos(angle) - w / 2, y + out0 * (30 * sin(angle) + 26) - w / 2, w, w,
              mix(porphyry, ink, 0.75 * flash(t, lands, 0.35)).alpha(ramp(t, lands - 0.5, 0.2) * (1 - gone)), radius = 0.6)

proc caption(t: Time; name, line: string; y: float; c: Color; start, stop: Time) =
  let a = min(ramp(t, start, 0.3), 1 - ramp(t, stop, 0.2))
  if a <= 0: return
  for i, d in line:
    if d != ' ': text(name & $i, letters[(d, 15)], MidX + (i.float - line.len / 2) * advance(15), y, c.alpha(a))

let axisInk = [gold, porphyry]       ## the strides: gold down, purple to the right, for a and for a.T
proc shapeLine(t: Time; s: string; start, stop: Time) =
  ## The shape of the array on the stage, under it.
  let a = min(ramp(t, start, 0.3), 1 - ramp(t, stop, 0.2))
  if a <= 0: return
  let line = if s.startsWith("shape") or s.startsWith("w "): s else: "shape " & s.strip(chars = {'@'})
  for i, c in line:
    # the two strides have the colours of their walks, once those begin
    let two = line.rfind("  strides [")
    var tone = muted
    if two >= 0 and c in Digits and line.count(',') == 2 and i > two:
      tone = mix(muted, axisInk[if i > line.rfind(','): 1 else: 0], ramp(t, (if s == sayA: tDown else: tDownT), 0.3))
    if c != ' ': text("shape" & s & $i, letters[(c, 15)], MidX + (i.float - line.len / 2) * advance(15), (if s == sayA: 384.0 else: 410.0), tone.alpha(a))

# Strides, as something to see: a step down the array, or to its right, is a hop in the memory, always of the same length.
const
  walkAt = [tDown, tAcross, tDownT, tAcrossT]
  walkEnd = [tT, tT, tX, tX]
proc hopTime(w: int): float = 1.35 / (walks[w].len - 1).float
proc walked(k: int; fill: Color; t: Time): Color =
  ## The colour of number k while a walk passes over it.
  result = fill
  for w, way in walks:
    let stop = walkAt[w] + 1.95
    if t < walkAt[w] - 0.1 or t > stop + 0.3: continue
    for n, v in way:
      if v.int == k: result = mix(result, axisInk[w mod 2], 0.9 * ramp(t, walkAt[w] + hopTime(w) * n.float, 0.12) * (1 - ramp(t, stop, 0.3)))
proc slotX(k: float): float = 480 + (k - 11.5) * 34
proc strideStage(t: Time) =
  for w, way in walks:
    let here = min(ramp(t, walkAt[w] - 0.1, 0.25), 1 - ramp(t, walkEnd[w] - 0.05, 0.25))
    if here <= 0: continue
    let c = axisInk[w mod 2]
    let sign = "+" & $hops[w]
    let steps = way.len - 1
    # an arrow beside the array, as long as the walk
    let (rows, cols) = if w < 2: (4, 6) else: (6, 4)
    let far = ramp(t, walkAt[w], hopTime(w) * steps.float)
    let first = at((0.0, 0.0), rows, cols)
    let long = Pitch * steps.float * far
    if w mod 2 == 0:
      let x = first[0] - 36
      panel("arrow", w, x - 1.5, first[1] - 1.5, 3, long + 3, c.alpha(here))
      for i in 0 .. 2: panel("head" & $w, i, x - 6 + 2 * i.float, first[1] + long + 3 * i.float, 12 - 4 * i.float, 3, c.alpha(here))
      for i, d in sign: text("sign" & $w & "." & $i, letters[(d, Code)], x - 34 + i.float * advance(Code), first[1] + Pitch * steps.float / 2 - 12, c.alpha(here))
    else:
      let y = first[1] - 34
      panel("arrow", w, first[0] - 1.5, y - 1.5, long + 3, 3, c.alpha(here))
      for i in 0 .. 2: panel("head" & $w, i, first[0] + long + 3 * i.float, y - 6 + 2 * i.float, 3, 12 - 4 * i.float, c.alpha(here))
      for i, d in sign: text("sign" & $w & "." & $i, letters[(d, Code)], first[0] + Pitch * steps.float / 2 + (i.float - 1) * advance(Code), y - 30, c.alpha(here))
    # and the same walk in the memory, hop after hop
    let quiet = here * (1 - (if w mod 2 == 0: ramp(t, walkAt[w + 1] - 0.3, 0.3) else: 0.0))
    if quiet <= 0: continue
    for n in 1 .. steps:
      let u = ramp(t, walkAt[w] + hopTime(w) * (n - 1).float, hopTime(w))
      if u <= 0: break
      let (x0, x1) = (slotX(way[n - 1]), slotX(way[n]))
      let high = if hops[w] > 1: 16.0 else: 11.0
      let dots = max(6, int((x1 - x0) / 9))
      for i in 0 .. dots:
        let s = i / dots
        if s <= u: panel("hop" & $w, n * 40 + i, x0 + (x1 - x0) * s - 1.5, 471 - high * 4 * s * (1 - s) - 1.5, 3, 3, c.alpha(quiet), radius = 0.6)
      for i, d in sign: text("hopSign" & $w & "." & $n & "." & $i, letters[(d, 15)], (x0 + x1) / 2 + (i.float - 1) * advance(15), 470 - high - 19, c.alpha(quiet * ramp(t, walkAt[w] + hopTime(w) * (n.float - 0.5), 0.15)))

proc shade(k: int): Color = mix(paper, glass, 0.38 + 0.42 * k.float / 23)
const tHit = tWrite + 0.55     ## the write lands

const RowY = 400.0            ## where the row of arange(24) is, before it is the memory of a
proc memory(t: Time) =
  ## The 24 numbers as they are kept, one after the other. They begin as the row of arange(24); after the reshape nothing here moves, whatever the array above does.
  let a = 1 - ramp(t, tClear - 0.1, 0.3)
  if t < tDeal or a <= 0: return
  for k in 0 ..< 24:
    let born = tDeal + 0.03 * k.float
    if t < born: continue
    let size = 30.0
    let p = (slotX(k.float), RowY - 30 * (1 - easeOutCubic(ramp(t, born, 0.4))) + (490 - RowY) * easeInOut(ramp(t, tMemory, 0.7)))
    let a = a * ramp(t, born, 0.2)
    var fill = walked(k, inViews(k, shade(k), t), t)
    if written[k] != plain[k]: fill = mix(fill, ink, 0.9 * flash(t, tHit, 0.5))
    panel("memory", k, p[0] - size / 2, p[1] - size / 2, size, size, fill.alpha(a), radius = 4)
    number("m", k, (if t >= tHit: written[k] else: plain[k]), p[0], p[1], 15, dark.alpha(0.92 * a))
  for i, c in "memory of a":
    if c == ' ': continue
    text("memoryWord" & $i, letters[(c, 15)], 480 - 11.5 * 34 - 15 + i.float * advance(15), 414 + 36 * easeInOut(ramp(t, tX, 0.5)), muted.alpha(a * ramp(t, tMemory + 0.6, 0.3)))

const Up = 62.0
proc sumStage(t: Time) =
  ## b + c = their sum, under the array: copies of the views come down, b stretches over the columns of c, and the sum gets a memory of its own.
  if t < tSum + 0.3 or t > tClear + 0.3: return
  let leave = 1 - ramp(t, tClear - 0.1, 0.3)
  let gone = 1 - ramp(t, tWrite - 0.1, 0.3)       # with 99 in b it is another sum
  let wide = easeInOut(ramp(t, tSum + 1.55, 0.6)) * gone       # how far b has stretched
  proc spot(q, n: int): (float, float) = (MidX + (q.float - 1) * 136 + ((n mod columns[q]).float - 0.5) * 44, 372 + ((n div columns[q]).float - 0.5) * 44)
  proc inA(k: int): (float, float) =
    result = at(home[k], 4, 6)
    result[1] -= Up
  if wide > 0.01:                                 # broadcasting: the same column again, paler, because nothing is copied
    for n, v in squares[0]:
      let p = spot(0, n)
      panel("again", n, p[0] - 19 + 44 * wide, p[1] - 19, 38, 38, mix(paper, gold, 0.42).alpha(leave * wide), radius = 5)
      number("againN", n, v, p[0] + 44 * wide, p[1], 15, mix(gold, ink, 0.4).alpha(leave * wide))
  for q in 0 .. 1:
    for n, v in squares[q]:
      let u = easeInOut(ramp(t, tSum + 0.4 + 0.5 * q.float + 0.04 * n.float, 0.7))
      if u <= 0: continue
      let p = lerp(inA(v.int), spot(q, n), u)
      let now = if t >= tHit: written[v.int] else: v
      panel("part", q * 4 + n, p[0] - 19, p[1] - 19, 38, 38, mix([gold, porphyry][q], ink, (if now != v: 0.9 * flash(t, tHit, 0.5) else: 0.0)).alpha(leave * (if q == 1: gone else: 1.0)), radius = 5)
      number("partN", q * 4 + n, now, p[0], p[1], 15, dark.alpha(0.92 * leave * (if q == 1: gone else: 1.0)))
  for i, c in "+=": text("sign" & $i, letters[(c, Code)], MidX + (i.float - 0.5) * 136 - 6, 361, ink.alpha(ramp(t, tSum + 1.2 + 0.8 * i.float, 0.2) * leave * gone))
  for n, v in squares[2]:
    let a = ramp(t, tSum + 2.2 + 0.12 * n.float, 0.2) * leave
    let p = spot(2, n)
    panel("total", n, p[0] - 19, p[1] - 19, 38, 38, ink.alpha(a), radius = 5)
    number("totalN", n, v, p[0], p[1], 15, dark.alpha(0.92 * a))
    # and a copy of it goes to a memory that belongs to d
    let u = easeInOut(ramp(t, tOwn + 0.12 * n.float, 0.7))
    if u > 0:
      let q = lerp(p, (480 + (n.float - 11.5) * 34, 424.0), u)
      let size = 38 - 8 * u
      let b = leave * ramp(t, tOwn + 0.12 * n.float, 0.05)
      panel("own", n, q[0] - size / 2, q[1] - size / 2, size, size, ink.alpha(0.92 * b), radius = 4)
      number("ownN", n, v, q[0], q[1], 15, dark.alpha(0.92 * b))
  for i, d in "memory of d":
    if d != ' ': text("ownWord" & $i, letters[(d, 15)], 480 - 11.5 * 34 - 15 + i.float * advance(15), 384, muted.alpha(leave * ramp(t, tOwn + 0.5, 0.3)))
  for q, d in "bcd":
    text("squareName" & $q, letters[(d, 15)], MidX + (q.float - 1) * 136 - (if q == 0: 22 * (1 - wide) else: 0.0) - advance(15) / 2, 417, muted.alpha(leave * ramp(t, tSum + 0.9 + 0.5 * q.float, 0.3) * (if q == 1: gone else: 1.0)))

proc tableau(t: Time) =
  ## The array of 24, from the deal to the number that is written into it.
  if t < tMemory or t > tClear + 0.3: return
  let leave = 1 - ramp(t, tClear - 0.1, 0.3)
  for k in 0 ..< 24:
    let (r, c) = (k div 6, k mod 6)
    let wave = 0.028 * (r + c).float
    var p = at(home[k], 4, 6)
    p = lerp(p, at(turned[k], 6, 4), easeInOut(ramp(t, tT + 0.35 + wave, 0.85)))
    p = lerp(p, at(home[k], 4, 6), easeInOut(ramp(t, tX + 0.1 + wave, 0.7)))
    p[1] -= Up * easeInOut(ramp(t, tX + 0.1, 0.9))          # room for the sum
    let u = easeInOut(ramp(t, tMemory + 0.1 + 0.02 * k.float, 0.8))      # from the row, where a copy stays
    if u <= 0: continue
    p = lerp((slotX(k.float), RowY), p, u)
    let a = leave
    let Cell = 30 + (Cell - 30) * u
    var fill = walked(k, inViews(k, shade(k), t), t)
    if written[k] != plain[k]: fill = mix(fill, ink, 0.9 * flash(t, tHit, 0.5))
    panel("tile", k, p[0] - Cell / 2, p[1] - Cell / 2, Cell, Cell, fill.alpha(a), radius = 5)
    let v = if t >= tHit: written[k] else: plain[k]
    number("n", k, v, p[0], p[1], 15, dark.alpha(0.92 * a))
proc ellipseStage(t: Time) =
  ## A circle of small squares, and where the matrix sends each. Along two directions it only stretches: the eigenvectors.
  let leave = 1 - ramp(t, tTriEnd - 0.3, 0.3)
  if t < tTri + 1.9 or leave <= 0: return
  let u = easeInOut(ramp(t, tTri + 4.3, 1.4))
  let b = ramp(t, tTri + 6.6, 0.4) * leave
  const R = 92.0
  for i in 0 ..< 72:
    proc spot(m: seq[float]): (float, float) = (MidX + R * m[2 * i], MidY - 10 - R * m[2 * i + 1])
    let (p, q) = (spot(round0), lerp(spot(round0), spot(oval), u))
    let come = ramp(t, tTri + 1.9 + 0.01 * i.float, 0.2) * leave
    panel("circle", i, p[0] - 2, p[1] - 2, 4, 4, muted.alpha(0.6 * come), radius = 1)
    panel("oval", i, q[0] - 4, q[1] - 4, 8, 8, glass.alpha(come), radius = 2)
  for n in 0 .. 1:
    let own = [porphyry, gold][n]
    for side in [-1.0, 1.0]:
      for i in 0 .. 34:
        let far = side * i.float / 34 * factor[n]
        panel("axis", n * 200 + (if side > 0: 100 else: 0) + i, MidX + R * far * axis0[2 * n] - 2, MidY - 10 - R * far * axis0[2 * n + 1] - 2, 4, 4, own.alpha(b), radius = 1)

const partTime = 0.62
proc pictureStage(t: Time) =
  ## The picture from its first part, then from more and more of them.
  if t < tParts or t > tSvdEnd + 0.05: return
  let leave = 1 - ramp(t, tSvdEnd - 0.3, 0.3)
  let step = min(int((t - tParts) / partTime), Ks.len - 1)
  let u = ramp(t, tParts + partTime * step.float, 0.22)
  for i in 0 ..< 36 * 48:
    let (r, c) = (i div 48, i mod 48)
    let before = if step == 0: 0.0 else: sums[step - 1][i]
    let v = before + (sums[step][i] - before) * u
    let fill = if v < 0.55: mix(mix(paper, glass, 0.08), glass, v / 0.55) else: mix(glass, ink, (v - 0.55) / 0.45)
    panel("pixel", i, MidX + (c.float - 23.5) * 8.8 - 3.9, MidY + (r.float - 17.5) * 8.8 - 3.9, 7.8, 7.8, fill.alpha(leave * ramp(t, tParts, 0.25)), radius = 1.2)

proc drumStage(t: Time) =
  ## Both drums in the same movement, purple up and blue down, and under them their tones: a gold mark for each, a row for a drum.
  if t < tDrum + 0.7 or t > tDrumEnd + 0.05: return
  let leave = 1 - ramp(t, tDrumEnd - 0.3, 0.3)
  let turn = clamp(int((t - tModes) / 1.5), 0, Modes.len - 1)
  let since = t - tModes - 1.5 * turn.float
  for which in 0 .. 1:
    let skin = skins[which]
    let middle = MidX + (which.float * 2 - 1) * 110
    let after = t - tBeat - 1.4 * which.float          # since this drum was hit
    let high = if since < 0: (if after < 0: 0.0 else: sin(TAU * 1.6 * after) * exp(-2.4 * after) * (1 - ramp(after, 1.1, 0.25))) else: cos(TAU * 0.9 * skin.tones[Modes[turn]] / skin.tones[0] * since) * min(ramp(since, 0, 0.15), 1 - ramp(since, 1.35, 0.15))
    for i in 0 ..< skin.x.len:
      let come = ramp(t, tDrum + 0.7 + 0.04 * (skin.x[i] + 11), 0.2)
      let v = skin.shapes[turn][i] * high
      let fill = mix(mix(paper, muted, 0.28), (if v > 0: porphyry else: glass), min(1.0, 1.25 * abs(v)))
      panel("skin", which * 200 + i, middle + skin.x[i] * 9.4 - 4.1, 235 + skin.y[i] * 9.4 - 4.1, 8.2, 8.2, fill.alpha(come * leave), radius = 1.5)
    for n, tone in skin.tones:
      let x = MidX - 205 + 410 * (tone - skin.tones[0]) / (skin.tones[^1] - skin.tones[0])
      let on = if since >= 0 and n == Modes[turn]: 1 - ramp(since, 1.3, 0.2) else: (if after >= 0 and since < 0: exp(-1.8 * after) else: 0.0)
      let come = ramp(t, tBeat - 0.3 + 0.03 * n.float, 0.2) * leave
      panel("tone", which * 20 + n, x - 3 - on, 378 + which.float * 24 - 2 * on, 6 + 2 * on, 16 + 4 * on, mix(mix(paper, gold, 0.45), gold, on).alpha(come), radius = 1.5)

proc fourierStage(t: Time) =
  ## A wave of 256 samples: the slow sine is traced first, then the quick one is added to it. Under it, how strong each of the first 33
  ## pitches is, 16 to a tile.
  if t < tWave + 1.6 or t > tWaveEnd + 0.05: return
  let leave = 1 - ramp(t, tWaveEnd - 0.3, 0.3)
  let u = easeInOut(ramp(t, tWave + 3.7, 1.0))
  let v = easeInOut(ramp(t, tClean + 1.4, 1.0))
  proc height(i: int): float =
    let whole = slow[i] + (wave[i] - slow[i]) * u
    165 - 58 * (whole + (clean[i] - whole) * v)
  let drawn = 256 * easeInOut(ramp(t, tWave + 1.6, 1.2))
  for i in 0 ..< 256:
    # each sample reaches the next one, so that the eye can follow the line
    let (y, z) = (height(i), height(min(i + 1, 255)))
    let a = clamp(drawn - i.float, 0, 1) * leave
    panel("sample", i, MidX + (i.float - 127.5) * 1.75 - 1.6, min(y, z) - 1.6, 3.2, abs(z - y) + 3.2, glass.alpha(a), radius = 1)
  for k in 0 ..< 33:
    let x = MidX + (k.float - 16) * 13.6
    let come = ramp(t, tPitches + 0.6 + 0.01 * k.float, 0.2) * leave
    panel("floor", k, x - 5.5, 408, 11, 3, muted.alpha(0.6 * come), radius = 1)
    let strong = pitches[k] > 100
    let gone = if strong: 0.0 else: ramp(t, tClean + 1.0, 0.4)
    for n in 0 ..< int(round(pitches[k] / 16)):
      let up = ramp(t, tPitches + 0.9 + 0.09 * n.float, 0.18)
      panel("pitch", k * 16 + n, x - 5.5, 395 - 13 * n.float + 40 * gone * gone, 11, 11, (if strong: gold else: porphyry).alpha(up * leave * (1 - gone)), radius = 2)

const
  Dot = 8.0
  Side = 118.0        # a tile of the logo
  LogoGap = 14.0
proc promptWide(): float = prompt.len.float * advance(17) + 40
proc leftEdge(): float = 480 - promptWide() / 2          ## the logo, the line over the prompt and its box all start here
proc lift(t: Time): float = 58 * easeInOut(ramp(t, tPrompt - 1.4, 0.8))    ## the logo and the name rise, to make room for the prompt
proc logoCentre(q: int; t: Time): (float, float, float) =
  ## The centre and the side of tile q of the logo (0 1 / 2 3), which moves aside and shrinks when the name comes in.
  let u = easeInOut(ramp(t, tName, 0.8))
  let side = Side - 22 * u
  let step = side + LogoGap - 3 * u
  let (cx, cy) = lerp((StageW / 2, 270.0), (leftEdge() + side + (LogoGap - 3) / 2, 262.0 - lift(t)), u)
  (cx + ((q mod 2).float - 0.5) * step, cy + ((q div 2).float - 0.5) * step, side)

proc mandelbrot(t: Time) =
  if t < tSet + 1.4 or t > tSetEnd + 0.05: return
  let leave = 1 - ramp(t, tSetEnd - 0.3, 0.3)
  let turn = clamp((t - tTurn) / 3.2 * Turns.float, 0, Turns.float)
  let k = min(int(turn), Turns - 1)
  let part = turn - k.float
  let left = MidX - (Cols - 1) / 2 * Dot
  let top = MidY - (Rows - 1) / 2 * Dot
  for r in 0 ..< Rows:
    for c in 0 ..< Cols:
      let i = r * Cols + c
      let come = ramp(t, tSet + 1.5 + 0.018 * (r + c).float, 0.3)
      if come <= 0: continue
      let v = stays[k][i] + (stays[k + 1][i] - stays[k][i]) * part
      let inside = v >= turn - 0.01                        # it has not left yet
      let fill =
        if turn <= 0: mix(paper, glass, 0.3)
        elif inside: mix(mix(paper, glass, 0.3), porphyry, min(turn / 4, 1.0))
        else: mix(mix(paper, glass, 0.1), glass, pow(v / 14, 0.7))
      let size = Dot - 1.6
      panel("dot", i, left + c.float * Dot - size / 2, top + r.float * Dot - size / 2, size, size, fill.alpha(come * leave), radius = 1.2)

# ------------------------------------------------------------------ fun with snow
const
  Close = 56.0                         ## how wide a cell is, close up
  Small = 6.5                          ## and when the whole crystal is there
  (SnowX, SnowY) = (706.0, 236.0)
  Slow = [0.0, 2.9, 4.1, 5.2, 6.3]     ## when the first four steps start, after tFlow, and when the fourth is done
proc drops(t: Time): (int, float) =
  ## Which of the slow steps is going on, and how much of it is done.
  for k in 0 .. 3:
    let at = tFlow + Slow[k]
    if t < at: return (k, 0.0)
    if t < tFlow + Slow[k + 1]: return (k, ramp(t, at, (if k == 0: 1.7 else: 0.85)))
  (4, 0.0)
proc waterAt(t: Time): (int, float) =
  ## The step the crystal is at, and the part of the next one.
  if t < tGrow:
    let (k, u) = drops(t)
    return (k, easeInOut(clamp((u - 0.35) / 0.65, 0, 1)))
  let s = 4 + (Steps - 4).float * pow(clamp((t - tGrow) / (tGrown - tGrow), 0, 1), 1.7)
  let k = min(int(s), Steps - 1)
  (k, s - k.float)
proc waterColor(v: float): Color =
  if v >= 0.9999: ink else: mix(paper, glass, 0.08 + 0.75 * v)

proc flyingFlake(name: string; cells: Cells; cx, cy, size, turn: float; c: Color) =
  ## A crystal anywhere, of any size and turned by any angle, of round grains.
  let (co, si) = (cos(turn), sin(turn))
  for i, (r, q) in cells:
    let (x, y) = ((q.float + r.float / 2) * size, r.float * size * 0.866)
    let g = size * 1.04
    panel(name, i, cx + x * co - y * si - g / 2, cy + x * si + y * co - g / 2, g, g, c, radius = g / 2)

proc snowScene(t: Time) =
  if t < tSnow + 0.8: return
  let lean = easeInOut(ramp(t, tLean, 1.4))
  let away = easeInOut(ramp(t, tGrow, tGrown - tGrow - 0.4))
  let p = Close * pow(Small / Close, away)                 # we go away at an even pace
  let bare = ramp(t, tGrown + 0.3, 0.8)                    # the water left in the air is not drawn any more
  let limit = 190 + 10 * away
  let (k, part) = waterAt(t)
  let (now, next) = (waters[k], waters[min(k + 1, Steps)])
  let words = clamp((p - 40) / 10, 0, 1)
  proc place(r, c: float): (float, float) = (SnowX + (c + lean * r / 2) * p, SnowY + r * p * (1 - 0.134 * lean))
  proc seen(r, c: int): float =
    let (x, y) = ((c.float + r.float / 2) * p, r.float * p * 0.866)
    let whole = clamp((limit - hypot(x, y)) / 12, 0, 1)
    if lean >= 1: whole else: (if abs(r) <= 2 and abs(c) <= 2: 1.0 else: 0.0) * (1 - lean) + whole * lean
  let reach = min(int(limit / p / 0.866) + 1, Tip + 3)
  let (slow0, flowing) = drops(t)
  let wet = if slow0 < 4 and flowing > 0 and flowing < 1: min(1.0, min(flowing, 1 - flowing) / 0.12) else: 0.0     # the numbers dim while the drops go over them
  # the cell whose sum we read, with a gold edge
  let mark = min(ramp(t, tFlow - 0.5, 0.3), 1 - ramp(t, tGrow - 0.2, 0.3))
  if mark > 0:
    let (x, y) = place(0, 1)
    hexagon("mark", 0, x, y, p + 3, mix(paper, gold, mark))
  for r in -reach .. reach:
    for c in -reach .. reach:
      let a = seen(r, c)
      if a <= 0: continue
      let i = cell(r, c)
      let come = ramp(t, tSnow + 0.8 + 0.06 * (r + c + 4).float, 0.25)
      var v = now[i] + (next[i] - now[i]) * part
      if now[i] < 1 and part < 0.999: v = min(v, 0.9998)
      if r == 0 and c == 0 and t < tSnow + 1.9: v = start
      let ice = v >= 0.9999
      let (x, y) = place(r.float, c.float)
      # the flash of a cell that freezes, when we are close
      let frost = if ice and t > tFlow and t < tGrow and far(r, c) == 1 and freezes <= 4: flash(t, tFlow + Slow[freezes - 1] + 0.85, 0.6) else: 0.0
      let fill = mix(waterColor(v), rgb(255, 255, 255), frost)
      let w = p * (1 - 4 / Close) + 5 * frost
      let show = a * come * (if ice: 1 - ramp(t, tFold, 0.05) else: 1 - bare * (if t < tFold: 0.72 else: 0.72))
      if t >= tFold: continue
      if p > 13.5: hexagon("cell", i, x, y, w, mix(paper, fill, show), lean)
      else: panel("cell", i, x - w / 2, y - w / 2, w, w, fill.alpha(show), radius = 0.32 * w)
      if words > 0 and p > 13.5:
        let l = amounts[min(int(v * 100 + 1e-6), amounts.high)]            # rounded down, so 0.995 does not read as ice
        text("water" & $i, l, x - l.width / 2, y - 9.5, (if v > 0.8: dark else: ink).alpha(words * show * (1 - 0.65 * wet)))
  # the water that leaves the air: a drop to each of the six neighbours
  let (step, u) = drops(t)
  if step < 4 and u > 0 and u < 1:
    for r in -3 .. 3:
      for c in -3 .. 3:
        if seen(r, c) < 1 or not airy(step, r, c): continue
        for n, (i, j) in Around:
          if seen(r + i, c + j) <= 0: continue
          let (x, y) = lerp(place(r.float, c.float), place((r + i).float, (c + j).float), easeInOut(clamp(u / 0.85, 0, 1)))
          let s = 8.5 * sqrt(waters[step][cell(r, c)] / start) * sin(PI * clamp(u, 0.0, 1.0)).pow(0.4)
          hexagon("drop", cell(r, c) * 6 + n, x, y, s, ink)

func inAir(r, c: int): (bool, int) =
  ## Whether a cell is drawn as air at the end, and in which quarter of the picture it is.
  let (x, y) = ((c.float + r.float / 2) * Small, r.float * Small * 0.866)
  (hypot(x, y) <= 200, (if y < 0: 0 else: 2) + (if x < 0: 0 else: 1))
var airCells: array[4, int]
for r in -Tip - 3 .. Tip + 3:
  for c in -Tip - 3 .. Tip + 3:
    let (yes, q) = inAir(r, c)
    if yes and waters[Steps][cell(r, c)] < 1: inc airCells[q]

proc airToLogo(t: Time) =
  ## The cells of the air, each to its place in one of the four tiles of the logo.
  if t < tFold or t > tFour + 0.05: return
  var count: array[4, int]
  for r in -Tip - 3 .. Tip + 3:
    for c in -Tip - 3 .. Tip + 3:
      let (x, y) = ((c.float + r.float / 2) * Small, r.float * Small * 0.866)
      let i = cell(r, c)
      let v = waters[Steps][i]
      let (yes, q) = inAir(r, c)
      if not yes or v >= 1: continue
      let n = count[q]
      inc count[q]
      let go = easeInOut(ramp(t, tFold + 0.35 * rnd(i, 9), 0.95))
      let (lx, ly, side) = logoCentre(q, t)
      let g = side / 21
      let tall = side / ceil(airCells[q] / 21)              # as many rows as it takes to fill the tile
      let p = lerp((SnowX + x, SnowY + y), (lx - side / 2 + ((n mod 21).float + 0.5) * g, ly - side / 2 + ((n div 21).float + 0.5) * tall), go)
      let w = Small * (1 - 4 / Close) * (1 - go) + (g + 0.4) * go
      let own = if q == 1: porphyry else: glass
      panel("air", i, p[0] - w / 2, p[1] - w / 2, w, w, mix(waterColor(v), own, go).alpha((0.28 + 0.72 * go) * (1 - ramp(t, tFour - 0.1, 0.1))), radius = 0.32 * w * (1 - go))

proc flakes(t: Time) =
  ## The crystal flies on through the last two screens, and a few younger ones fall with it.
  if t < tFold: return
  let since = t - tFold
  let u = easeInOut(ramp(t, tFold, 1.7))
  let v = easeInOut(ramp(t, tName - 0.1, 1.2))
  let float0 = (806.0 + 10 * sin(since * 0.7), 150.0 + 14 * since / 2 + 5 * sin(since * 1.3))
  let (x, y) = lerp((SnowX, SnowY), lerp(float0, (812.0 + 8 * sin(since * 0.7), 118.0 + 5 * since - 0.8 * lift(t)), v), u)
  flyingFlake("flake", crystal, x, y - 60 * sin(PI * u) * 0.5, Small + (2.7 - Small) * u, 0.32 * (since - 1.2 * (1 - exp(-since / 1.2))), ink)
  for i in 0 .. 4:
    let fall = t - tFour - 0.25 * i.float
    if fall < 0: continue
    let x = [74.0, 106.0, 884.0, 922.0, 40.0][i] + 12 * sin(fall * 0.8 + i.float)
    let y = [30.0, -30.0, 230.0, 360.0, 230.0][i] + (13 + 4 * rnd(i, 21)) * fall
    flyingFlake("young" & $i & "-", young[i mod 2], x, y, 2.0 + 0.6 * rnd(i, 22), 0.5 * i.float + 0.25 * fall, glass.alpha(0.42 * ramp(fall, 0, 0.8)))

const Turn = [0, 3, 1, 2]        ## when each tile gets its word: Nim 2, Nimony, Python, and Browser last
proc logo(t: Time) =
  if t < tFour - 0.2: return
  for q in 0 .. 3:
    let (x, y, side) = logoCentre(q, t)
    let beat = tFour + 0.1 + 0.4 * Turn[q].float
    let pop = 5 * flash(t, beat, 0.3)
    let s = side + pop
    let own = if q == 1: porphyry else: glass
    panel("logo", q, x - s / 2, y - s / 2, s, s, mix(own, ink, 0.5 * flash(t, beat, 0.4)).alpha(ramp(t, tFour - 0.2, 0.1)), radius = 0.13 * s * ramp(t, tFour - 0.2, 0.3))
    textCentered("word" & $q, words[q], x, y - 13, dark.alpha(ramp(t, beat, 0.15) * (1 - ramp(t, tName - 0.25, 0.25))))

proc name(t: Time) =
  let a = ramp(t, tName + 0.7, 0.4)
  if a <= 0: return
  let slide = 22 * (1 - easeOut(ramp(t, tName + 0.7, 0.6)))
  text("wordmark", wordmark, leftEdge() + 235 + slide, 138 - lift(t), ink.alpha(a))
  let b = ramp(t, tName + 1.1, 0.4)
  text("tagline", tagline, leftEdge() + 242, 268 - lift(t), porphyry.alpha(b))
  for i, l in installs:
    text("install" & $i, l, leftEdge() + 242 + i.float * (installs[0].width + 34), 322 - lift(t), (if i == 0: glass else: gold).alpha(ramp(t, tName + 1.6 + 0.3 * i.float, 0.4)))

proc callToAction(t: Time) =
  ## The last words: what to ask an agent, typed in a box.
  let a = ramp(t, tPrompt - 0.6, 0.4)
  if a <= 0: return
  text("orPrompt", orPrompt, leftEdge(), 362, ink.alpha(0.85 * a))
  let b = ramp(t, tPrompt - 0.3, 0.3)
  let step = advance(17)
  let wide = promptWide()
  let left = leftEdge()
  panel("boxEdge", 0, left - 1.5, 394.5, wide + 3, 49, mix(paper, porphyry, 0.75).alpha(b), radius = 11)
  panel("box", 0, left, 396, wide, 46, mix(paper, ink, 0.06).alpha(min(1.0, 4 * b)), radius = 10)
  let typedNow = int((t - tPrompt) * 26)
  for i, c in prompt:
    if i < typedNow and c != ' ': text("prompt" & $i, letters[(c, 17)], left + 20 + i.float * step, 408, ink.alpha(ramp(t, tPrompt + (i + 1).float / 26, 0.06)))
  let n = clamp(typedNow, 0, prompt.len)
  if n < prompt.len or (t - tPrompt) mod 1.0 < 0.55: panel("promptCursor", 0, left + 21 + n.float * step, 408, 2.5, 22, porphyry.alpha(b))

proc draw(t: Time) =
  panel("paper", 0, 0, 0, StageW, StageH, paper)
  mountains()
  snow(t)
  title(t)
  code(t)
  tableau(t)
  memory(t)
  sumStage(t)
  ellipseStage(t)
  pictureStage(t)
  drumStage(t)
  fourierStage(t)
  strideStage(t)
  caption(t, "line", sayLine, 354, muted, tDeal + 0.9, tMemory)
  shapeLine(t, sayA, tMemory + 1.3, tT + 0.4)
  shapeLine(t, sayT, tT + 1.2, tX + 0.1)
  caption(t, "down", "strides: one row down is 6 steps in the memory", 44, gold, tDown, tAcross - 0.2)
  caption(t, "across", "one column to the right is 1 step", 44, porphyry, tAcross, tT - 0.1)
  caption(t, "same", "the memory stays, the strides change places", 44, ink, tT + 0.4, tDownT - 0.2)
  caption(t, "downT", "now one row down is 1 step", 44, gold, tDownT, tAcrossT - 0.2)
  caption(t, "acrossT", "and one column to the right is 6", 44, porphyry, tAcrossT, tX - 0.1)
  caption(t, "views", sayB, 70, muted, tY + 1.2, tSum + 0.9)
  caption(t, "wide", "broadcasting: b stretches over the columns of c", 70, gold, tSum + 1.45, tOwn - 0.3)
  caption(t, "own", "d is a new array, with a memory of its own", 70, ink, tOwn, tWrite + 0.1)
  caption(t, "wrote", "b is a view: a has the 99 too, and d does not", 70, ink, tHit + 0.2, tClear - 0.2)
  caption(t, "eigen", "eigenvectors v: two directions that only stretch", 396, ink, tTri + 6.9, tTriEnd - 0.3)
  caption(t, "eigenw", "eigenvalues w: by how much, " & formatFloat(factor[0], ffDecimal, 2) & " and " & formatFloat(factor[1], ffDecimal, 2), 424, gold, tTri + 7.4, tTriEnd - 0.3)
  for n, k in Ks:
    caption(t, "parts" & $n & "-", (if k == 1: "1 part of 36" elif k == 36: "all 36 parts" else: $k & " parts of 36"), 438, muted, tParts + partTime * n.float - (if n == 0: 0.0 else: 0.05),
            (if n == Ks.high: tSvdEnd - 0.2 else: tParts + partTime * (n + 1).float - 0.2))
  caption(t, "vectors", "eigenvectors v: the shapes in which a drum moves", 78, ink, tModes + 0.1, tDrumEnd - 0.3)
  caption(t, "values", "eigenvalues w: its tones, the same for both", 432, gold, tBeat + 1.7, tDrumEnd - 0.3)
  shapeLine(t, "@[" & $Rows & ", " & $Cols & "]", tSet + 2.8, tSetEnd - 0.2)
  mandelbrot(t)
  caption(t, "water", "water: how much is in each cell", 436, muted, tSnow + 1.6, tLean + 0.1)
  caption(t, "lean", "the same array, leaned: six neighbours", 436, ink, tLean + 0.5, tFlow - 0.4)
  caption(t, "gives", "air gives " & short(given) & " to each neighbour", 436, ink, tFlow - 0.1, tFlow + 2.7)
  caption(t, "keeps", "next to ice it stays: " & Damp & " + 3*" & short(given) & " = " & short(start + 3 * given), 462, gold, tFlow + 0.9, tFlow + 2.7)
  caption(t, "freezes", "at 1.00 water is ice", 436, ink, tFlow + 3.0, tGrow + 0.4)
  snowScene(t)
  airToLogo(t)
  logo(t)
  name(t)
  callToAction(t)
  flakes(t)
  pile(t)

# ------------------------------------------------------------------ sound: every note is something that lands
func note(d: int): float = 261.63 * pow(2.0, ([0, 2, 4, 7, 9][d mod 5] + 12 * (d div 5)).float / 12)
proc keys(line: string; start: Time; speed: float) =
  for i in countup(0, line.len - 1, 3):
    if line[i] != ' ': tick(start + i.float / speed, 900 + 90 * rnd(i, line.len), db = -30)
for (line, start, stop) in titles:       # the tiles of a title land
  for k in 0 .. 4: chime(start + 0.47 + 0.075 * k.float, note(6 + [0, 2, 1, 3, 4][k]), durMs = 420, pan = 0.12 * k.float - 0.4, gain = 0.04)
for (line, start) in lines: keys(line, start, 28)
keys(Reshape, tRe, 28)
for (line, start) in circleLines: keys(line, start, Quicker)
for (line, start) in svdLines: keys(line, start, Quicker)
for (line, start) in drumLines: keys(line, start, Quicker)
for (line, start) in fourier: keys(line, start, Quick)
for (line, start) in snowLines: keys(line, start, setSpeed)
for i, line in setLines: keys(line, setStart(i), setSpeed)
for k in 0 ..< 24:
  if k mod 2 == 0: chime(tDeal + 0.03 * k.float + 0.25, note(k div 2), durMs = 450, pan = (k mod 6).float / 6 - 0.4, gain = 0.045)
for (at, d) in [(tT + 1.3, 5), (tX + 1.1, 4), (tY + 1.1, 6), (tSum + 1.65, 5), (tSum + 2.3, 7), (tOwn + 0.8, 8), (tHit, 9)]: chime(at, note(d), gain = 0.08)
chime(tMemory + 1.2, note(6), gain = 0.07)
for w, way in walks:             # each hop in the memory is a quiet note, higher towards its end
  for n, v in way: chime(walkAt[w] + hopTime(w) * n.float, note(v.int div 3 + 2), durMs = 300, pan = v / 24 - 0.5, gain = 0.04)
for i in 0 ..< 6: chime(tTri + 1.95 + 0.12 * i.float, note(3 + i), durMs = 350, pan = 0.2, gain = 0.045)      # the circle
for (at, d) in [(tTri + 4.9, 4), (tTri + 6.7, 7), (tTri + 7.4, 9)]: chime(at, note(d), gain = 0.08)            # the ellipse, and its two directions
for n in 0 ..< Ks.len: chime(tParts + partTime * n.float, note(n + 1), gain = 0.05 + 0.005 * n.float)
for n, mode in Modes:            # the tones of the drums themselves, two octaves up from a low one
  for which in 0 .. 1: chime(tModes + 1.5 * n.float, 196.0 * skins[which].tones[mode] / skins[which].tones[0], durMs = 1300, pan = which.float - 0.5, gain = 0.06)
for which in 0 .. 1:             # each drum is hit once: all its tones together, every one at the pitch its eigenvalue gives
  for n, tone in skins[which].tones:
    let ratio = tone / skins[which].tones[0]
    chime(tBeat + 1.4 * which.float, 196.0 * ratio, durMs = 1300 / sqrt(ratio), pan = which.float * 0.7 - 0.35, gain = 0.055 / ratio)
for i in 0 ..< 8: chime(tWave + 1.8 + 0.12 * i.float, note(3 + int(round(2 * slow[32 * i + 8]))), durMs = 300, pan = 0.1 * i.float - 0.35, gain = 0.04)
for (at, d) in [(tWave + 4.5, 6), (tPitches + 1.0, 2), (tPitches + 1.35, 8), (tClean + 2.3, 5)]: chime(at, note(d), gain = 0.08)
for n in 0 ..< Turns:
  if n mod 2 == 0: chime(tTurn + 3.2 * n.float / Turns.float, note(3 + n div 2), durMs = 350, pan = 0.3, gain = 0.035)
for i in 0 ..< 5: chime(tSnow + 0.9 + 0.12 * i.float, note(4 + i), durMs = 350, gain = 0.045)       # the cells
chime(tSnow + 1.9, note(9), gain = 0.08)
for (at, d) in [(tLean + 0.5, 3), (tLean + 1.3, 6)]: chime(at, note(d), gain = 0.07)
for k in 0 .. 3:                 # the drops land, and at the fourth step the water freezes
  for i in 0 .. 2: chime(tFlow + Slow[k] + (if k == 0: 1.2 else: 0.6) + 0.07 * i.float, note(5 + k + i), durMs = 400, pan = 0.3 * i.float - 0.3, gain = 0.05)
for d in [7, 9, 11]: chime(tFlow + Slow[min(freezes, 4) - 1] + 0.88, note(d), gain = 0.07)
for i in 0 ..< 12: chime(tGrow + (tGrown - tGrow) * pow(i / 12, 0.8), note(2 + i), durMs = 450, pan = 0.25 * sin(i.float), gain = 0.04)
for d in [7, 10, 12]: chime(tGrown + 0.3, note(d), durMs = 1800, gain = 0.06)
riser(tFour, lead = 1.2)
for q in 0 .. 3: chime(tFour + 0.1 + 0.4 * Turn[q].float, note([5, 10, 7, 9][q]), durMs = 1200, gain = 0.1)
keys(prompt, tPrompt, 26)
chime(tPrompt + prompt.len / 26 + 0.15, note(9), gain = 0.07)
for d in [5, 7, 9, 10]: chime(tName + 0.75, note(d), durMs = 2600, gain = 0.06)
film(seconds = tEnd, draw)
