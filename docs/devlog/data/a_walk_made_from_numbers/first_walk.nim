## The first version of walk.nim, whose cracks gave the made walk away: kept as it was, so that the page can play it beside the new one.
##
## A walk in the snow, taken apart into numbers and put together again. `measure` listens to a recording and gives a `Recipe` of about a
## hundred numbers; `walk` makes a new walk from a recipe and chance; `apart` says how far two sounds are from each other.
## It is narry used as any program would use it.
when defined(nimony): import std/syncio
import std/math
import narry

const
  rate* = 24000                 ## samples a second
  tick* = 48                    ## samples in a moment of 2 thousandths of a second
  bands* = 24                   ## three in an octave, from 50 hertz to 10,000
  stepFrom* = -0.35             ## where the curve of a step starts, in seconds before its loudest moment
  stepPoints* = 17              ## its points, one every twentieth of a second
  crackPoints* = 10             ## cracks are counted in tenths of a second after the loudest moment

type Recipe* = object
  ## All that is kept of a recording. Loudness is in decibels of the pitches from 2000 to 11,000 hertz.
  gap*, gapSpread*: float       ## seconds between two steps, and how much that changes
  loud*, loudSpread*: float     ## the loudest moment of a step
  shape*: seq[float]            ## how loud a step is around that moment, 0 to 1
  grain*: float                 ## clicks a second in the crush
  air*: float                   ## the loudness between the steps
  cracks*: seq[float]           ## cracks a second, for each tenth of a second after the loudest moment
  crack*, crackSpread*: float   ## how loud a crack is
  fade*: float                  ## seconds in which a crack falls to a third
  colours*: array[3, seq[float]] ## how loud each pitch is in the air, in the crush, in a crack

func numbers*(r: Recipe): int =
  ## How many numbers a recipe holds.
  8 + 1 + r.shape.len + r.cracks.len + r.colours[0].len + r.colours[1].len + r.colours[2].len

# ---- small tools

proc toMuLaw*(sound: Array): Array {.raises: ArrayError.} =
  ## The 8 bits a telephone line gives each sample: a sign, 3 bits of size, 4 bits of digits.
  let x = minimum(abs(sound) * 8159.0, 8031.0) + 33.0
  let size = clip(floor(log2(x)) - 5.0, 0.0, 7.0)
  let digits = clip(floor(x / 2.0 ^ (size + 1.0)) - 16.0, 0.0, 15.0)
  astype(255.0 - (size * 16.0 + digits + where(sound < 0.0, 128.0, 0.0)), dtUint8)

proc fromMuLaw*(bytes: Array): Array {.raises: ArrayError.} =
  ## Samples between -1 and 1 from those 8 bits.
  let b = 255 - astype(bytes, dtInt64)
  let size = astype((b and 15) * 2 + 33, dtFloat64) * 2.0 ^ astype((b shr 4) and 7, dtFloat64) - 33.0
  where(b >= 128, -size, size) / 8159.0

proc onLine*(table, at: Array): Array {.raises: ArrayError.} =
  ## The table read at places between its points, on a straight line from each point to the next.
  let x = clip(at, 0.0, float(table.shape[0]) - 1.001)
  let i = astype(floor(x), dtInt64)
  table[i] + (table[i + 1] - table[i]) * (x - floor(x))

proc hertz(n: int): Array {.raises: ArrayError.} = arange(n div 2 + 1) * (float(rate) / float(n))

proc only*(sound: Array; low, high: float): Array {.raises: ArrayError.} =
  ## The sound without the pitches outside `low` to `high`.
  let n = sound.shape[0]
  let f = hertz(n)
  irfft(rfft(sound) * astype(logicalAnd(f >= low, f < high), dtFloat64), n)

proc hiss*(sound: Array): Array {.raises: ArrayError.} = only(sound, 2000.0, 11000.0)
  ## The part where steps stand out from the wind.

proc moments*(sound: Array; long = tick): Array {.raises: ArrayError.} =
  ## The mean power of each moment.
  let count = sound.shape[0] div long
  mean(reshape(sound[0 ..< count * long], [count, long]) ^ 2, axis = 1)

proc db*(power: Array): Array {.raises: ArrayError.} = 10.0 * log10(power + 1e-12)
proc db*(power: float): float = 10.0 * log10(power + 1e-12)

proc typical*(x: Array; wide = 31): Array {.raises: ArrayError.} =
  ## The middle value of the `wide` around each one: a crack is too short to change it.
  let half = wide div 2
  let at = clip(arange(x.shape[0])[_, newaxis] + arange(-half, half + 1), 0, x.shape[0] - 1)
  sort(x[at], axis = 1)[_, half]

proc replaced*(spikes, shape: Array): Array {.raises: ArrayError.} =
  ## Every spike becomes a copy of the shape, as tall as the spike, and what goes past the end comes back at the start. A convolution.
  let n = spikes.shape[0]
  irfft(rfft(spikes) * rfft(shape, n), n)

# ---- colours

proc centres*(): Array {.raises: ArrayError.} = 50.0 * 2.0 ^ (arange(bands) / 3.0)
  ## The middle of each band, in hertz.

proc perHertz(sound, starts: Array; long: int): Array {.raises: ArrayError.} =
  ## The mean power of each band, for each hertz it is wide, over the pieces that start there.
  let window = 0.5 - 0.5 * cos(2.0 * PI * arange(long) / float(long))
  let power = mean(abs(rfft(sound[starts[_, newaxis] + arange(long)] * window)) ^ 2, axis = 0)
  let (f, c) = (hertz(long), centres())
  # a low band is narrower than a step of the transform: read the power on a line, at 9 places of each band
  let places = c[_, newaxis] * 2.0 ^ ((arange(9) - 4.0) / 27.0)
  mean(reshape(onLine(power, reshape(places, [-1]) / f[1].toFloat), [bands, 9]), axis = 1)

proc coloured*(x: Array; colour: seq[float]): Array {.raises: ArrayError.} =
  ## The sound with the strengths of a colour, as loud as 1 from 2000 to 11,000 hertz.
  let n = x.shape[0]
  let f = hertz(n)
  let level = onLine(asarray(colour), 3.0 * log2(maximum(f, 1.0) / 50.0))
  let pitches = rfft(x) * 10.0 ^ (level / 20.0) * astype(f > 30.0, dtFloat64)
  # the mean square of a sound is the sum of the squares of its pitches (Parseval): no need to go back and measure
  let heard = abs(pitches[int(2000.0 * float(n) / float(rate)) ..< int(11000.0 * float(n) / float(rate))])
  irfft(pitches, n) * (float(n) / sqrt(2.0 * toFloat(sum(heard ^ 2))))

# ---- taking apart

proc highest(x: seq[float]; apart: int; rise: float): seq[int] =
  ## The places higher than all within `apart` of them, and `rise` above the lowest on both sides.
  result = @[]
  for i in apart ..< x.len - apart:
    var (top, left, right) = (true, x[i], x[i])
    for j in 1 .. apart:
      if x[i - j] > x[i] or x[i + j] >= x[i]: top = false
      left = min(left, x[i - j])
      right = min(right, x[i + j])
    if top and x[i] - max(left, right) > rise: result.add i

type Found* = object
  ## What `find` heard: in moments of 2 thousandths of a second.
  power*, calm*: Array          ## the power of each moment, and the same without the cracks
  steps*, cracks*: seq[int]     ## the loudest moment of each step, and each crack

proc find*(sound: Array): Found {.raises: ArrayError.} =
  ## Where the steps and the cracks are.
  let power = moments(hiss(sound))
  let calm = typical(power)
  let bell = exp(-(((arange(301) - 150) / 60.0) ^ 2) / 2.0)
  let smooth = replaced(log10(calm + 1e-12), bell / sum(bell))
  result = Found(power: power, calm: calm)
  for i in highest(toFloats(smooth), 275, 0.08): result.steps.add i - 150      # the bell is late by half its length
  let over = toFloats(power / (calm + 1e-12))
  for i in highest(toFloats(power), 3, 0.0):
    if over[i] > 8.0: result.cracks.add i

proc graininess*(f: Found): float {.raises: ArrayError.} =
  ## How much the power jumps from moment to moment in the crush, in decibels. Steady noise has 1.4.
  let at = asarray(f.steps)[_, newaxis] + arange(-20, 20)
  toFloat(std(db(f.power[at] / f.calm[at])))

proc spread(x: Array): float {.raises: ArrayError.} = toFloat(std(x))

proc measure*(sound: Array; f: Found): Recipe {.raises: ArrayError.} =
  ## The recipe of a walk. Its `grain` is left at 0: it is found by trying (`study.nim`).
  result = Recipe()
  let second = float(rate) / float(tick)
  let steps = asarray(f.steps)
  let gaps = diff(steps) / second
  let tops = f.calm[steps]
  result.gap = toFloat(sort(gaps)[gaps.shape[0] div 2])
  result.gapSpread = spread(gaps)
  result.loud = toFloat(mean(db(tops)))
  result.loudSpread = spread(db(tops))
  let quiet = toFloat(sort(f.calm)[f.calm.shape[0] div 10])
  result.air = db(quiet)
  # the shape: the mean of all the steps, each beside its own loudest moment, without the air
  let points = astype(round((stepFrom + 0.05 * arange(stepPoints)) * second), dtInt64)
  let inside = steps[logicalAnd(steps > 400, steps < f.calm.shape[0] - 400)]
  let mean5 = replaced(f.calm, ones(11) / 11.0)                               # late by 5 moments
  let beside = mean((mean5[inside[_, newaxis] + points + 5] - quiet) / f.calm[inside][_, newaxis], axis = 0)
  result.shape = toFloats(clip(beside / max(beside), 0.0, 1.0))
  # the cracks: when, how loud, how fast they fade
  result.cracks = newSeq[float](crackPoints)
  var k = 0
  for c in f.cracks:
    while k + 1 < f.steps.len and f.steps[k + 1] <= c: inc k
    let slot = int(float(c - f.steps[k]) / second * 10.0)
    if c >= f.steps[0] and slot < crackPoints: result.cracks[slot] += 10.0 / float(f.steps.len)
  let at = asarray(f.cracks)
  let levels = db(f.power[at])
  result.crack = toFloat(mean(levels))
  result.crackSpread = spread(levels)
  let strong = at[logicalAnd(levels > result.crack, at < f.power.shape[0] - 10)]
  let after = mean(db(f.power[strong[_, newaxis] + arange(4)]), axis = 0)
  result.fade = 3.0 / second * 20.0 / ln(10.0) / (after[0] - after[3]).toFloat
  # the colours: of the quietest pieces, of the loudest without a crack, of those with a strong crack
  let pieces = arange(sound.shape[0] div 1024 - 1) * 1024
  let ticks = pieces[_, newaxis] // tick + arange(22)
  let (level, jump) = (mean(f.calm[ticks], axis = 1), max(f.power[ticks] / (f.calm[ticks] + 1e-12), axis = 1))
  let order = sort(level)
  let clean = jump < 5.0
  let air = perHertz(sound, pieces[logicalAnd(clean, level < order[order.shape[0] * 15 div 100])], 1024)
  let crush = perHertz(sound, pieces[logicalAnd(clean, level > order[order.shape[0] * 85 div 100])], 1024)
  let crack = perHertz(sound, strong * tick - 100, 512)
  # the air is under the crush too: take it away
  for i, c in [air, maximum(crush - air, crush / 30.0), crack]:
    let d = db(c)
    result.colours[i] = toFloats(d - max(d))

# ---- putting together

type
  Layers* = object
    ## Which parts of a walk are heard.
    air*, crush*, cracks*, chance*: bool

const everything* = Layers(air: true, crush: true, cracks: true, chance: true)

proc loudness(decibels: Array): Array {.raises: ArrayError.} = 10.0 ^ (decibels / 20.0)
proc loudness(decibels: float): float = pow(10.0, decibels / 20.0)

proc walk*(r: Recipe; seconds: float; rng: RandomState; parts = everything; gap = 0.0; more = 1.0): Array {.raises: ArrayError.} =
  ## A new walk. `gap`: seconds between the steps, when not the recipe's. `more`: how many times as many cracks.
  let gap = if gap > 0.0: gap else: r.gap
  if not parts.chance:
    # one step, again and again
    var still = r
    (still.gapSpread, still.loudSpread) = (0.0, 0.0)
    var each = parts
    each.chance = true
    let one = walk(still, gap, rng, each, gap, more)
    return tile(one, [int(ceil(seconds / gap))])[0 ..< int(seconds * float(rate))]
  let n = int(seconds * float(rate))
  let t = arange(n) / float(rate)
  result = zeros(n)
  if parts.air: result += coloured(rng.randn(n), r.colours[0]) * loudness(r.air)
  # a spike for each step, as tall as the step is loud
  let count = max(int(round(seconds / gap)), 1)
  let when0 = (arange(count) + 0.4 + rng.randn(count) * (r.gapSpread / gap / sqrt(2.0))) * (seconds / float(count))
  let at = astype(clip(when0 * float(rate), 0.0, float(n - 1)), dtInt64)
  let steps = zeros(n)
  steps[at] = loudness(r.loud + rng.randn(count) * r.loudSpread)
  if parts.crush:
    let clicks = where(rng.randomSample(n) < r.grain / float(rate), rng.randn(n), 0.0)
    # the shape starts before its loudest moment: so does the spike's copy
    let shape = sqrt(onLine(asarray(r.shape), t[0 ..< min(n, int(0.8 * float(rate)))] / 0.05))
    result += coloured(clicks, r.colours[1]) * roll(maximum(replaced(steps, shape), 0.0), int(stepFrom * float(rate)))
  if parts.cracks:
    let often = onLine(asarray(r.cracks & @[0.0, 0.0]), t[0 ..< min(n, int(1.05 * float(rate)))] / 0.1 - 0.5) * more
    let here = replaced(astype(steps > 0.0, dtFloat64), often) / float(rate)
    let spikes = where(rng.randomSample(n) < here, loudness(r.crack + rng.randn(n) * r.crackSpread), 0.0)
    let fading = exp(-t[0 ..< min(n, 1200)] / r.fade)
    result += coloured(rng.randn(n), r.colours[2]) * maximum(replaced(spikes, fading), 0.0)
  result = clip(result, -1.0, 1.0)

# ---- how far

const octaves* = 7              ## from 100 to 11,000 hertz

proc looks*(sound: Array): Array {.raises: ArrayError.} =
  ## 28 numbers that say how a sound is: in each octave, how loud its quiet moments are, the middle ones, the loud ones and the loudest
  ## (10, 50, 90 and 99 in a hundred moments of a hundredth of a second are under them), in decibels.
  var rows: seq[Array] = @[]
  for k in 0 ..< octaves:
    let low = 100.0 * pow(2.0, float(k))
    let level = sort(db(moments(only(sound, low, min(2.0 * low, 11000.0)), rate div 100)))
    let last = float(level.shape[0] - 1)
    rows.add level[astype(round(asarray([0.1, 0.5, 0.9, 0.99]) * last), dtInt64)]
  stack(rows)

proc apart*(a, b: Array): float {.raises: ArrayError.} = toFloat(mean(abs(a - b)))
  ## The mean difference between two `looks`, in decibels.

proc corrected*(r: Recipe; real, made: Array): Recipe {.raises: ArrayError.} =
  ## The recipe after listening to what it made: each layer is moved towards the `looks` of the real sound, a part of the way.
  ## The quiet moments correct the air, the loud ones the crush, the loudest the cracks.
  result = r
  let off = 0.6 * (real - made)
  let places = arange(bands) / 3.0 - 1.5                                      # the octave of each band, from the middle of the first
  for i, k in [0, 2, 3]:
    let hissing = toFloat(mean(off[5 .. 6, k]))
    let colour = asarray(r.colours[i]) + onLine(off[_, k] - hissing, places)
    result.colours[i] = toFloats(colour - max(colour))
    if i == 0: result.air += hissing
    elif i == 1: result.loud += hissing
    else: result.crack += hissing
