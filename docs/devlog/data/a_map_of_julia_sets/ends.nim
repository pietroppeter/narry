## Where float32 and float64 end: the same place of the map, computed three ways, at any depth.
import std/[math, strformat, strutils]
import digits, deep, colours, panel

const
  side* = 96                 ## pixels of a picture, each way
  turns = 420
  names* = ["float32", "float64", "a path, and small steps"]

proc fround(x: float): float {.inline.} =
  ## The nearest float32, as a float.
  when defined(js):
    proc round32(x: float): float {.importjs: "Math.fround(#)".}
    round32(x)
  else: float(float32(x))

proc direct(cx, cy, pixel: float; single: bool): Seen =
  ## `look` of deep.nim without a path: the place itself is a float, and all the sums are done with it.
  template f(x: float): float = (if single: fround(x) else: x)
  var x, y, sx, sy = 0.0
  for n in 1 .. turns:
    let slope = 2.0 * (x * sx - y * sy) + pixel
    sy = 2.0 * (x * sy + y * sx)
    sx = slope
    let next = f(f(f(x * x) - f(y * y)) + cx)
    y = f(f(2.0 * f(x * y)) + cy)
    x = next
    let size = x * x + y * y
    if size > far:
      let r = sqrt(size)
      return Seen(turns: float(n) + 1.0 - log2(ln(size) / ln(far)), distance: 2.0 * r * ln(r) / max(sqrt(sx * sx + sy * sy), 1e-300))
  Seen(turns: -1.0)

let spot = places[2]
let known = paths(follow(long(0.0), long(0.0), parseLong(spot.x), parseLong(spot.y), turns))
let (atX, atY) = (parseFloat(spot.x), parseFloat(spot.y))

proc widthAt*(k: int): float = 3.0 * pow(10.0, -float(k) / 2.0)
  ## The slider goes half a power of ten at a time.

proc pixelOf*(way, i, j: int; width: float): Rgb =
  let pixel = width / float(side)
  let (right, up) = ((float(i) + 0.5 - float(side) / 2.0) * pixel, (float(side) / 2.0 - 0.5 - float(j)) * pixel)
  let s = (case way
    of 0: direct(fround(atX + right), fround(atY + up), pixel, true)
    of 1: direct(atX + right, atY + up, pixel, false)
    else: look(known, false, right, up, pixel, turns))
  colour(s, 1)

proc columns*(way: int; width: float): int =
  ## How many of the picture's columns are different numbers.
  if way == 2: return side
  var before = NaN
  for i in 0 ..< side:
    var x = atX + (float(i) + 0.5 - float(side) / 2.0) * (width / float(side))
    if way == 0: x = fround(x)
    if x != before: inc result
    before = x

proc endsFacts*(k: int): string =
  &"closer <b>{power(3.0 / widthAt(k))}</b> times"

proc endsLabel*(way, k: int): string =
  &"<b>{names[way]}</b><br>{columns(way, widthAt(k))} of {side} columns differ"

proc endsPanel*(k: int; stills: array[3, string]): string =
  result = "<p class=\"app-facts\" data-facts>" & endsFacts(k) & "</p><div class=\"app-three\">"
  for way in 0 .. 2:
    result.add &"<div><div data-way=\"{way}\">{stills[way]}</div><p data-label=\"{way}\">{endsLabel(way, k)}</p></div>"
  result.add "</div><div class=\"app-scale\"><p><b>How deep</b></p><input type=\"range\" min=\"0\" max=\"52\" value=\"" & $k &
    "\" aria-label=\"How much closer, in half powers of ten\"><p class=\"app-ends\"><span>1</span><span>10²⁶ times closer</span></p></div>"
