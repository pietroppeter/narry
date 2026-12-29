## "Tiles": narry code is typed, and small square tiles do what it says. A film written with nimshot and drawn by Bloodshot.
##
## Nothing here is animated by hand from a drawing: narry runs inside the film. It says which number stands on every tile, where a
## tile goes when the array is transposed, how the memory is read, where a matrix sends a circle, what a picture is made of, how two drums move, which pitches are in a wave, and how long
## each point of the Mandelbrot set stays. The film only moves the tiles there.
## It ends on narry's logo, a 2 by 2 array with one tile of another colour.
import std/[math, strutils, tables]
import narry, nimshot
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
  # what is read first in the memory
  firstRows = [numbers(a[0 .. 0, _]), numbers(a.T[0 .. 0, _])]
  # two squares side by side in a, which are views, and their sum, which is a new array
  x = a[0 .. 1, 0 .. 1]
  y = a[0 .. 1, 2 .. 3]
  c = x + y
  squares = [numbers(x), numbers(y), numbers(c)]
proc said(m: Array): string = "shape " & ($m.shape)[1 .. ^1] & "  strides " & ($m.strides)[1 .. ^1]
let sayA = said(a)
let sayT = said(a.T)
let sayX = "x and y: " & said(x)
x[0, 0] = 99                                  # through the view, into the memory of a
let written = numbers(a)
doAssert written[0] == 99 and numbers(x)[0] == 99
doAssert numbers(c) == squares[2]                # the sum has memory of its own, and nothing changed there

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

# ------------------------------------------------------------------ the timeline (seconds)
const
  tCode = 0.4
  tA = 1.0            # let a = ...
  tDeal = 2.4         # the tiles come down
  tMemory = 3.7       # and a copy of each goes to its place in the memory
  tT = 5.7            # a.T: the memory stays still
  tX = 8.7            # let x, a square of a
  tY = 10.2           # let y, the one beside it
  tSum = 12.2         # let c, their sum
  tOwn = 15.0         # which has a memory of its own
  tWrite = 17.4       # x[0, 0] = 99, and a has it too, but not c
  tClear = 20.9
  tTri = 21.1         # a matrix stretches a circle
  tTriEnd = 31.3
  tSvd = 43.6         # a picture from its strongest parts
  tParts = tSvd + 4.4
  tSvdEnd = 52.8
  tDrum = 53.0        # two drums, and the shapes in which they move
  tBeat = tDrum + 4.4
  tDrumEnd = 62.0
  tWave = 31.5        # Fourier
  tPitches = 37.1
  tClean = 40.2
  tWaveEnd = 43.4
  tSet = 62.2         # the Mandelbrot lines
  tTurn = 66.6        # and its turns
  tFold = 70.6        # every tile flies to one of four
  tFour = 72.0
  tName = 74.7        # the logo moves aside for the name
  tEnd = 78.8
  Quick = 36.0        # letters a second in the Fourier lines
  Quicker = 45.0      # and in the linear algebra

# ------------------------------------------------------------------ text, a letter at a time
const Code = 19              # the size of the code, in points
var letters: Table[(char, int), Label]       # nimshot measures labels before the first frame, so all are declared here
for size in [15, Code]:
  for c in '!' .. '~': letters[(c, size)] = label($c, size.float, FaceMono)
proc advance(size: int): float = letters[('0', size)].width

proc square(k: int): int =
  ## Which of the two squares number k is in: 0 for x, 1 for y, or -1.
  for q in 0 .. 1:
    for v in squares[q]:
      if v.int == k: return q
  -1
proc inViews(k: int; fill: Color; t: Time): Color =
  ## The colour of number k once the views are there: gold for x, purple for y.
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

proc snow(t: Time) =
  ## Square flakes, far behind.
  for i in 0 ..< 46:
    let way = 600 * rnd(i, 1) + (9 + 15 * rnd(i, 2)) * t
    let lap = int(way / 600)
    let y = way - lap.float * 600 - 30
    let size = 1.5 + 3.0 * rnd(i, 3)
    let edge = clamp(min((y + 25) / 60, (565 - y) / 60), 0, 1)
    let x = 960 * rnd(i + 7 * lap, 0) + 9 * sin(t * 0.5 + 6 * rnd(i, 4))
    let quiet = if x < 500 and y in 120.0 .. 400.0: 0.7 * (1 - ramp(t, tFold, 0.5)) else: 0.0      # not between the letters of the code
    panel("snow", i + 46 * lap, x, y, size, size, ink.alpha((0.05 + 0.12 * rnd(i, 5)) * edge * (1 - quiet)), radius = 0.6)

const lines = [("import narry", tCode), ("let a = arange(24).reshape([4, 6])", tA), ("a.T", tT), ("let x = a[0 .. 1, 0 .. 1]", tX),
               ("let y = a[0 .. 1, 2 .. 3]", tY), ("let c = x + y", tSum), ("x[0, 0] = 99", tWrite)]
const
  circleLines = [("let t = 2*pi * arange(72) / 72", tTri), ("let circle = stack([cos(t), sin(t)],", tTri + 0.8),
                 ("                   axis = 1)", tTri + 1.65), ("let m = asarray([[1.5, 0.6],", tTri + 2.3), ("                 [0.6, 0.9]])", tTri + 2.95),
                 ("matmul(circle, m)", tTri + 3.7), ("let (w, v) = eigh(m)", tTri + 5.9)]
  svdLines = [("let (u, s, vt) =", tSvd), ("  svd(picture, fullMatrices = false)", tSvd + 0.45), ("for k in [1, 2, 3, 5, 8, 14, 36]:", tSvd + 1.6),
              ("  let p = u[_, 0 ..< k] * s[0 ..< k]", tSvd + 2.5), ("  matmul(p, vt[0 ..< k, _])", tSvd + 3.5)]
  drumLines = [("let (i, j) = (drum.i, drum.j)", tDrum), ("let far = abs(i[_, newaxis] - i) +", tDrum + 0.8),
               ("          abs(j[_, newaxis] - j)", tDrum + 1.65), ("let (w, v) = eigh(4.0*(far == 0) -", tDrum + 2.5),
               ("                  1.0*(far == 1))", tDrum + 3.35)]
  fourier = [("let t = arange(256) / 256", tWave), ("let s = sin(2*pi * 2*t) +", tWave + 0.9), ("        0.5*sin(2*pi * 12*t)", tWave + 3.0),
             ("let f = rfft(s)", tPitches), ("irfft(where(abs(f) > 100, f, 0))", tClean)]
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
  for (name, block0, first, stop, speed) in [("circle", @circleLines, tTri, tTriEnd, Quicker), ("svd", @svdLines, tSvd, tSvdEnd, Quicker), ("drum", @drumLines, tDrum, tDrumEnd, Quicker),
                                             ("fourier", @fourier, tWave, tWaveEnd, Quick)]:
    let a = 1 - ramp(t, stop - 0.3, 0.3)
    if t < first - 0.1 or a <= 0: continue
    for i, (line, start) in block0:
      # a line that goes on under itself stays bright until the whole is done
      var k = i + 1
      while k < block0.len and (block0[k][0].startsWith("  ")): inc k
      let next = if k < block0.len: block0[k][1] else: tEnd
      typed(name & $i & "-", line, CodeX, 170 + 34 * i.float, t, start, a, 1 - ramp(t, next, 0.3), speed)
  let b = 1 - ramp(t, tFold, 0.4)
  if t > tSet - 0.1 and b > 0:
    for i, line in setLines: typed("set" & $i & "-", line, CodeX, 138 + 31 * i.float, t, setStart(i), b, 1, setSpeed)

proc caption(t: Time; name, line: string; y: float; c: Color; start, stop: Time) =
  let a = min(ramp(t, start, 0.3), 1 - ramp(t, stop, 0.2))
  if a <= 0: return
  for i, d in line:
    if d != ' ': text(name & $i, letters[(d, 15)], MidX + (i.float - line.len / 2) * advance(15), y, c.alpha(a))

proc shapeLine(t: Time; s: string; start, stop: Time) =
  ## The shape of the array on the stage, under it.
  let a = min(ramp(t, start, 0.3), 1 - ramp(t, stop, 0.2))
  if a <= 0: return
  let line = if s.startsWith("shape") or s.startsWith("w "): s else: "shape " & s.strip(chars = {'@'})
  for i, c in line:
    if c != ' ': text("shape" & s & $i, letters[(c, 15)], MidX + (i.float - line.len / 2) * advance(15), 438, muted.alpha(a))

const readAt = [tMemory + 0.95, tT + 1.45]     ## when the first row of a and of a.T is read, in the memory too
proc reading(k: int; t: Time): float =
  ## How bright number k is while a first row is read, one number after the other.
  for i, first in firstRows:
    for n, v in first:
      if v.int == k: result = max(result, flash(t, readAt[i] + 0.14 * n.float, 0.7))
proc shade(k: int): Color = mix(paper, glass, 0.38 + 0.42 * k.float / 23)
const tHit = tWrite + 0.55     ## the write lands

proc memory(t: Time) =
  ## The 24 numbers as they are kept, one after the other: nothing here moves, whatever the array above does.
  let a = 1 - ramp(t, tClear - 0.1, 0.3)
  if t < tMemory or a <= 0: return
  for k in 0 ..< 24:
    let u = easeInOut(ramp(t, tMemory + 0.018 * k.float, 0.6))
    if t < tMemory + 0.018 * k.float: continue
    let p = lerp(at(home[k], 4, 6), (480 + (k.float - 11.5) * 34, 490.0), u)
    let size = Cell + (30 - Cell) * u
    var fill = mix(inViews(k, shade(k), t), ink, 0.75 * reading(k, t))
    if written[k] != plain[k]: fill = mix(fill, ink, 0.9 * flash(t, tHit, 0.5))
    panel("memory", k, p[0] - size / 2, p[1] - size / 2, size, size, fill.alpha(a), radius = 4)
    number("m", k, (if t >= tHit: written[k] else: plain[k]), p[0], p[1], 15, dark.alpha(0.92 * a))
  for i, c in "memory of a":
    if c == ' ': continue
    text("memoryWord" & $i, letters[(c, 15)], 480 - 11.5 * 34 - 15 + i.float * advance(15), 450, muted.alpha(a * ramp(t, tMemory + 0.6, 0.3)))

const Up = 62.0
proc sumStage(t: Time) =
  ## x + y = their sum, under the array: copies of the squares come down, and the sum gets a memory of its own.
  if t < tSum + 0.3 or t > tClear + 0.3: return
  let leave = 1 - ramp(t, tClear - 0.1, 0.3)
  let gone = 1 - ramp(t, tWrite - 0.1, 0.3)       # with 99 in x it is another sum
  proc spot(q, n: int): (float, float) = (MidX + (q.float - 1) * 136 + ((n mod 2).float - 0.5) * 44, 372 + ((n div 2).float - 0.5) * 44)
  proc inA(k: int): (float, float) =
    result = at(home[k], 4, 6)
    result[1] -= Up
  for q in 0 .. 1:
    for n, v in squares[q]:
      let u = easeInOut(ramp(t, tSum + 0.4 + 0.5 * q.float + 0.04 * n.float, 0.7))
      if u <= 0: continue
      let p = lerp(inA(v.int), spot(q, n), u)
      let now = if t >= tHit: written[v.int] else: v
      panel("part", q * 4 + n, p[0] - 19, p[1] - 19, 38, 38, mix([gold, porphyry][q], ink, (if now != v: 0.9 * flash(t, tHit, 0.5) else: 0.0)).alpha(leave * (if q == 1: gone else: 1.0)), radius = 5)
      number("partN", q * 4 + n, now, p[0], p[1], 15, dark.alpha(0.92 * leave * (if q == 1: gone else: 1.0)))
  for i, c in "+=": text("sign" & $i, letters[(c, Code)], MidX + (i.float - 0.5) * 136 - 6, 361, ink.alpha(ramp(t, tSum + 1.2 + 0.4 * i.float, 0.2) * leave * gone))
  for n, v in squares[2]:
    let a = ramp(t, tSum + 1.8 + 0.12 * n.float, 0.2) * leave
    let p = spot(2, n)
    panel("total", n, p[0] - 19, p[1] - 19, 38, 38, ink.alpha(a), radius = 5)
    number("totalN", n, v, p[0], p[1], 15, dark.alpha(0.92 * a))
    # and a copy of it goes to a memory that belongs to c
    let u = easeInOut(ramp(t, tOwn + 0.12 * n.float, 0.7))
    if u > 0:
      let q = lerp(p, (480 + (n.float - 11.5) * 34, 424.0), u)
      let size = 38 - 8 * u
      let b = leave * ramp(t, tOwn + 0.12 * n.float, 0.05)
      panel("own", n, q[0] - size / 2, q[1] - size / 2, size, size, ink.alpha(0.92 * b), radius = 4)
      number("ownN", n, v, q[0], q[1], 15, dark.alpha(0.92 * b))
  for i, d in "memory of c":
    if d != ' ': text("ownWord" & $i, letters[(d, 15)], 480 - 11.5 * 34 - 15 + i.float * advance(15), 384, muted.alpha(leave * ramp(t, tOwn + 0.5, 0.3)))
  for q, d in "xyc":
    text("squareName" & $q, letters[(d, 15)], MidX + (q.float - 1) * 136 - advance(15) / 2, 417, muted.alpha(leave * ramp(t, tSum + 0.9 + 0.5 * q.float, 0.3) * (if q == 1: gone else: 1.0)))

proc tableau(t: Time) =
  ## The array of 24, from the deal to the number that is written into it.
  if t < tDeal or t > tClear + 0.3: return
  let leave = 1 - ramp(t, tClear - 0.1, 0.3)
  for k in 0 ..< 24:
    let (r, c) = (k div 6, k mod 6)
    let wave = 0.028 * (r + c).float
    var p = at(home[k], 4, 6)
    p = lerp(p, at(turned[k], 6, 4), easeInOut(ramp(t, tT + 0.35 + wave, 0.85)))
    p = lerp(p, at(home[k], 4, 6), easeInOut(ramp(t, tX + 0.1 + wave, 0.7)))
    p[1] -= Up * easeInOut(ramp(t, tX + 0.1, 0.9))          # room for the sum
    let born = tDeal + 0.035 * k.float
    p[1] -= 46 * (1 - easeOutCubic(ramp(t, born, 0.4)))
    let a = ramp(t, born, 0.2) * leave
    if a <= 0: continue
    var fill = mix(inViews(k, shade(k), t), ink, 0.75 * reading(k, t))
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
  let turn = clamp(int((t - tBeat) / 1.5), 0, Modes.len - 1)
  let since = t - tBeat - 1.5 * turn.float
  for which in 0 .. 1:
    let skin = skins[which]
    let middle = MidX + (which.float * 2 - 1) * 110
    let high = if since < 0: 0.0 else: cos(TAU * 0.9 * skin.tones[Modes[turn]] / skin.tones[0] * since) * min(ramp(since, 0, 0.15), 1 - ramp(since, 1.35, 0.15))
    for i in 0 ..< skin.x.len:
      let come = ramp(t, tDrum + 0.7 + 0.04 * (skin.x[i] + 11), 0.2)
      let v = skin.shapes[turn][i] * high
      let fill = mix(mix(paper, muted, 0.28), (if v > 0: porphyry else: glass), min(1.0, 1.25 * abs(v)))
      panel("skin", which * 200 + i, middle + skin.x[i] * 9.4 - 4.1, 235 + skin.y[i] * 9.4 - 4.1, 8.2, 8.2, fill.alpha(come * leave), radius = 1.5)
    for n, tone in skin.tones:
      let x = MidX - 205 + 410 * (tone - skin.tones[0]) / (skin.tones[^1] - skin.tones[0])
      let on = if since >= 0 and n == Modes[turn]: 1 - ramp(since, 1.3, 0.2) else: 0.0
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
proc logoCentre(q: int; t: Time): (float, float, float) =
  ## The centre and the side of tile q of the logo (0 1 / 2 3), which moves aside and shrinks when the name comes in.
  let u = easeInOut(ramp(t, tName, 0.8))
  let side = Side - 22 * u
  let step = side + LogoGap - 3 * u
  let (cx, cy) = lerp((StageW / 2, 270.0), (264.0, 262.0), u)
  (cx + ((q mod 2).float - 0.5) * step, cy + ((q div 2).float - 0.5) * step, side)

proc mandelbrot(t: Time) =
  if t < tSet + 1.4 or t > tFour + 0.05: return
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
      let q = (if r < Rows div 2: 0 else: 2) + (if c < Cols div 2: 0 else: 1)
      let own = if q == 1: porphyry else: glass
      var fill =
        if turn <= 0: mix(paper, glass, 0.3)
        elif inside: mix(mix(paper, glass, 0.3), porphyry, min(turn / 4, 1.0))
        else: mix(mix(paper, glass, 0.1), glass, pow(v / 14, 0.7))
      # home to one of the four tiles, a cell of a 20 by 28 grid each
      let go = easeInOut(ramp(t, tFold + 0.35 * rnd(i, 9), 0.95))
      let (lx, ly, side) = logoCentre(q, t)
      let (hr, hc) = (r mod (Rows div 2), c mod (Cols div 2))
      let (w, h) = (side / (Cols div 2), side / (Rows div 2))
      let p = lerp((left + c.float * Dot, top + r.float * Dot), (lx - side / 2 + (hc.float + 0.5) * w, ly - side / 2 + (hr.float + 0.5) * h), go)
      fill = mix(fill, own, go)
      let size = Dot - 1.6
      let (ww, hh) = (size + (w + 0.4 - size) * go, size + (h + 0.4 - size) * go)
      panel("dot", i, p[0] - ww / 2, p[1] - hh / 2, ww, hh, fill.alpha(come * (1 - ramp(t, tFour - 0.1, 0.1))), radius = 1.2 * (1 - go))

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
  text("wordmark", wordmark, 398 + slide, 138, ink.alpha(a))
  let b = ramp(t, tName + 1.1, 0.4)
  text("tagline", tagline, 405, 268, porphyry.alpha(b))
  for i, l in installs:
    text("install" & $i, l, 405 + i.float * (installs[0].width + 34), 322, (if i == 0: glass else: gold).alpha(ramp(t, tName + 1.6 + 0.3 * i.float, 0.4)))

proc draw(t: Time) =
  panel("paper", 0, 0, 0, StageW, StageH, paper)
  snow(t)
  code(t)
  tableau(t)
  memory(t)
  sumStage(t)
  ellipseStage(t)
  pictureStage(t)
  drumStage(t)
  fourierStage(t)
  shapeLine(t, sayA, tDeal + 0.9, tT + 0.4)
  shapeLine(t, sayT, tT + 1.2, tX + 0.1)
  caption(t, "views", sayX, 70, muted, tY + 1.2, tSum + 1.6)
  caption(t, "own", "c is a new array, with a memory of its own", 70, ink, tSum + 2.0, tWrite + 0.1)
  caption(t, "wrote", "x is a view: a has the 99 too, and c does not", 70, ink, tHit + 0.2, tClear - 0.2)
  caption(t, "eigen", "eigenvectors v: two directions that only stretch", 396, ink, tTri + 6.9, tTriEnd - 0.3)
  caption(t, "eigenw", "eigenvalues w: by how much, " & formatFloat(factor[0], ffDecimal, 2) & " and " & formatFloat(factor[1], ffDecimal, 2), 424, gold, tTri + 7.4, tTriEnd - 0.3)
  for n, k in Ks:
    caption(t, "parts" & $n & "-", (if k == 1: "1 part of 36" elif k == 36: "all 36 parts" else: $k & " parts of 36"), 438, muted, tParts + partTime * n.float - (if n == 0: 0.0 else: 0.05),
            (if n == Ks.high: tSvdEnd - 0.2 else: tParts + partTime * (n + 1).float - 0.2))
  caption(t, "vectors", "eigenvectors v: the shapes in which a drum moves", 78, ink, tBeat + 0.2, tDrumEnd - 0.3)
  caption(t, "values", "eigenvalues w: its tones, the same for both", 432, gold, tBeat + 0.7, tDrumEnd - 0.3)
  shapeLine(t, "@[" & $Rows & ", " & $Cols & "]", tSet + 2.8, tFold)
  mandelbrot(t)
  logo(t)
  name(t)

# ------------------------------------------------------------------ sound: every note is something that lands
func note(d: int): float = 261.63 * pow(2.0, ([0, 2, 4, 7, 9][d mod 5] + 12 * (d div 5)).float / 12)
proc keys(line: string; start: Time; speed: float) =
  for i in countup(0, line.len - 1, 3):
    if line[i] != ' ': tick(start + i.float / speed, 900 + 90 * rnd(i, line.len), db = -30)
for (line, start) in lines: keys(line, start, 28)
for (line, start) in circleLines: keys(line, start, Quicker)
for (line, start) in svdLines: keys(line, start, Quicker)
for (line, start) in drumLines: keys(line, start, Quicker)
for (line, start) in fourier: keys(line, start, Quick)
for i, line in setLines: keys(line, setStart(i), setSpeed)
for k in 0 ..< 24:
  if k mod 2 == 0: chime(tDeal + 0.035 * k.float + 0.25, note(k div 2), durMs = 450, pan = (k mod 6).float / 6 - 0.4, gain = 0.045)
for (at, d) in [(tT + 1.3, 5), (tX + 1.1, 4), (tY + 1.1, 6), (tSum + 1.9, 7), (tOwn + 0.8, 8), (tHit, 9)]: chime(at, note(d), gain = 0.08)
for i, first in firstRows:       # the memory is read: one quiet note a number
  for n, v in first: chime(readAt[i] + 0.14 * n.float, note(v.int div 3 + 2), durMs = 300, pan = v / 24 - 0.5, gain = 0.035)
for i in 0 ..< 6: chime(tTri + 1.95 + 0.12 * i.float, note(3 + i), durMs = 350, pan = 0.2, gain = 0.045)      # the circle
for (at, d) in [(tTri + 4.9, 4), (tTri + 6.7, 7), (tTri + 7.4, 9)]: chime(at, note(d), gain = 0.08)            # the ellipse, and its two directions
for n in 0 ..< Ks.len: chime(tParts + partTime * n.float, note(n + 1), gain = 0.05 + 0.005 * n.float)
for n, mode in Modes:            # the tones of the drums themselves, two octaves up from a low one
  for which in 0 .. 1: chime(tBeat + 1.5 * n.float, 196.0 * skins[which].tones[mode] / skins[which].tones[0], durMs = 1300, pan = which.float - 0.5, gain = 0.06)
for i in 0 ..< 8: chime(tWave + 1.8 + 0.12 * i.float, note(3 + int(round(2 * slow[32 * i + 8]))), durMs = 300, pan = 0.1 * i.float - 0.35, gain = 0.04)
for (at, d) in [(tWave + 4.5, 6), (tPitches + 1.0, 2), (tPitches + 1.35, 8), (tClean + 2.3, 5)]: chime(at, note(d), gain = 0.08)
for n in 0 ..< Turns:
  if n mod 2 == 0: chime(tTurn + 3.2 * n.float / Turns.float, note(3 + n div 2), durMs = 350, pan = 0.3, gain = 0.035)
riser(tFour, lead = 1.2)
for q in 0 .. 3: chime(tFour + 0.1 + 0.4 * Turn[q].float, note([5, 10, 7, 9][q]), durMs = 1200, gain = 0.1)
for d in [5, 7, 9, 10]: chime(tName + 0.75, note(d), durMs = 2600, gain = 0.06)

film(seconds = tEnd, draw)
