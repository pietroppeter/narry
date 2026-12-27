## From heights to a picture, with narry: the sea and the land, the light and the contour lines of the post
## *Type a formula, see its landscape*. Two ways that give the same colours: one operation after the other over whole arrays, and one
## function of a few numbers.
import std/math
import narry

type
  Window* = object
    x*, y*, width*: float           ## the middle of the picture and how wide it is; up is up
  Scale* = object
    base*, top*: float              ## the heights where the land starts and where it is highest; the sea goes as deep
    step*: float                    ## from a contour line to the next
    low*: float                     ## the lowest height that counts
  Palette* = Array                  ## a row of three numbers, 0 to 255, for each of `shades` heights, and the last for no height at all

const
  half* = 128
  shades* = 2 * half + 1            ## the sea, the land, and `nothing`
  nothing* = 2 * half

proc across*(w: Window; columns: int): Array {.raises: ArrayError.} =
  ## The x of each column, and one more: the light needs the slope at the last one too.
  let side = w.width / float(columns)
  ((arange(columns + 1) + 0.5) * side + (w.x - w.width / 2))[newaxis, _]

proc down*(w: Window; rows, columns: int): Array {.raises: ArrayError.} =
  ## The y of each row, from the top down, and one more.
  let side = w.width / float(columns)
  ((arange(rows + 1) + 0.5) * -side + (w.y + side * float(rows) / 2))[_, newaxis]

proc niceStep*(x: float): float =
  ## The number of 1, 2, 5, 10, 20, ... that is nearest above `x`.
  let ten = pow(10.0, floor(log10(x)))
  for k in [1.0, 2.0, 5.0]:
    if k * ten >= x * 0.999: return k * ten
  10.0 * ten

proc scaleOf*(h: Array): Scale {.raises: ArrayError.} =
  ## Which heights the colours have to cover. A pole, such as the one of 1/x, must not flatten the rest: what is far outside the
  ## middle nine tenths of the heights does not count.
  let few = reshape(h[_ .. _|5, _ .. _|5], [-1])
  let known = sort(few[isfinite(few)])
  let n = known.shape[0]
  if n == 0: return Scale(base: 0.0, top: 1.0, step: 1.0, low: 0.0)
  let q05 = toFloat(known[n div 20])
  let q95 = toFloat(known[n - 1 - n div 20])
  let low = max(toFloat(known[0]), q05 - 1.5 * (q95 - q05))
  let high = min(toFloat(known[^1]), q95 + 1.5 * (q95 - q05))
  let size = max(abs(low), abs(high))
  if high - low <= size * 1e-13:                    # the same everywhere
    return Scale(base: 0.0, top: (if size > 0.0: 2.0 * size else: 1.0), step: (if size > 0.0: 4.0 * size else: 2.0), low: min(low, 0.0))
  if low < 0.0 and high > 0.0:                      # some sea and some land, on one scale
    result = Scale(base: 0.0, top: size)
  elif low >= 0.0:                                  # all land: from 0, unless all of it is high up
    result = Scale(base: (if low < high / 2.0: 0.0 else: low), top: high)
  else:                                             # all sea
    result = Scale(base: (if high > low / 2.0: 0.0 else: high))
    result.top = 2.0 * result.base - low
  result.step = niceStep((high - low) / 12.0)
  result.low = min(low, result.base)

const
  relief = 0.16                     ## how high the highest land stands, in widths of the picture
  sunny = 0.62                      ## how bright flat ground is
  dark = 0.42                       ## how dark a contour line is

# ---- one: an operation after the other, over whole arrays

proc overArrays*(h: Array; s: Scale; palette: Palette): Array {.raises: ArrayError.} =
  ## The picture: a table of `rows, columns, 3`, from heights with one row and one column more.
  let here = h[_ .. ^2, _ .. ^2]
  let right = h[_ .. ^2, 1 .. _]
  let below = h[1 .. _, _ .. ^2]
  let known = isfinite(here) and isfinite(right) and isfinite(below)
  let span = s.top - s.base
  let shade = where(isnan(here), float(nothing), floor(clip((here - s.base) / span, -1.0, 0.999) * float(half)) + float(half))
  let tall = relief * float(here.shape[1]) / span
  let slopeRight = where(known, clip((right - here) * tall, -4.0, 4.0), 0.0)
  let slopeUp = where(known, clip((here - below) * tall, -4.0, 4.0), 0.0)
  let light = (slopeRight * 0.5 - slopeUp * 0.5 + 0.7) / sqrt(square(slopeRight) + square(slopeUp) + 1.0) / 0.7
  let level = floor(here / s.step)
  let crossed = known and (level != floor(right / s.step) or level != floor(below / s.step))
  let steep = (abs(right - here) + abs(here - below)) / s.step          # contour lines so close that they would paint all black fade
  let line = where(crossed, clip(1.5 - 3.0 * steep, 0.0, 1.0) * dark, 0.0)
  let bright = where(known, clip(light * sunny + (1.0 - sunny), 0.25, 1.35) * (1.0 - line), 1.0)
  let colours = reshape(take(palette, astype(reshape(shade, [-1]), dtInt64), axis = 0), [here.shape[0], here.shape[1], 3])
  floor(minimum(colours * bright[_, _, newaxis], 255.0))

# ---- two: a function of the height here, to the right and below, for `vectorize`

proc finite(v: float): bool {.inline.} = v - v == 0.0

proc within(v, low, high: float): float {.inline.} = (if v < low: low elif v > high: high else: v)

type Paint* = proc (here, right, below: float): float {.closure, raises: [].}

proc paint*(scale: Scale; table: seq[float]; columns: int): Paint =
  ## A function that gives the colour of one point from its height and the heights to the right and below, its three parts packed in
  ## one number: red * 65536 + green * 256 + blue.
  let tall = relief * float(columns) / (scale.top - scale.base)
  let blank = floor(table[3 * nothing]) * 65536.0 + floor(table[3 * nothing + 1]) * 256.0 + floor(table[3 * nothing + 2])
  result = proc (here, right, below: float): float {.closure, raises: [].} =
    if here != here:
      return blank
    var bright = 1.0
    if finite(here) and finite(right) and finite(below):
      let slopeRight = within((right - here) * tall, -4.0, 4.0)
      let slopeUp = within((here - below) * tall, -4.0, 4.0)
      let light = (slopeRight * 0.5 - slopeUp * 0.5 + 0.7) / sqrt(slopeRight * slopeRight + slopeUp * slopeUp + 1.0) / 0.7
      bright = within(light * sunny + (1.0 - sunny), 0.25, 1.35)
      let level = floor(here / scale.step)
      if level != floor(right / scale.step) or level != floor(below / scale.step):
        let steep = (abs(right - here) + abs(here - below)) / scale.step
        bright = bright * (1.0 - within(1.5 - 3.0 * steep, 0.0, 1.0) * dark)
    let shade = 3 * (int(floor(within((here - scale.base) / (scale.top - scale.base), -1.0, 0.999) * float(half))) + half)
    floor(min(table[shade] * bright, 255.0)) * 65536.0 + floor(min(table[shade + 1] * bright, 255.0)) * 256.0 +
      floor(min(table[shade + 2] * bright, 255.0))
