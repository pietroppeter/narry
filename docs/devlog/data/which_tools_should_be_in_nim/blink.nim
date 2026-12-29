## How much a film of the home page's band blinks: nim r -d:release blink.nim FILM.mp4 ...
##
## A trial for the post: tools/clips/blink.py with narry in place of NumPy, to see what the move costs. It is not one of narry's tools.
## After WCAG 2.3.1 (https://www.w3.org/WAI/WCAG22/Understanding/three-flashes-or-below-threshold.html): a flash is a change of
## relative luminance of 0.1 or more and one back, where the darker of the two is below 0.8. It is dangerous above three in a second.
## For each film: `share`, the largest part of the picture that flashes more than three times in one second; `flicker`, how much
## an average pixel changes in a second, back and forth included. `limit` is for the first; the second finds what is only restless.
import std/[math, os, osproc, streams, strformat, strutils]
import narry

const
  side = 105            # a film has 420 pixels; four become one
  limit = 0.10          # the part of a film that may; the rule allows a quarter of the middle of the view, and more films play at once

proc output(program: string, args: openArray[string]): string =
  let p = startProcess(program, args = args, options = {poUsePath})
  result = p.outputStream.readAll
  if p.waitForExit != 0: quit "ERROR " & program & ": " & p.errorStream.readAll
  p.close

proc frames(film: string): (Array, float) =
  let rate = output("ffprobe", ["-v", "error", "-select_streams", "v", "-show_entries", "stream=r_frame_rate", "-of", "csv=p=0", film]).strip(chars = {',', '\n'}).split('/')
  let raw = output("ffmpeg", ["-v", "error", "-i", film, "-vf", &"scale={side}:{side}:flags=area", "-f", "rawvideo", "-pix_fmt", "rgb24", "-"])
  var bytes = newSeq[int](raw.len)
  for i, c in raw: bytes[i] = c.ord
  let rgb = astype(reshape(asarray(bytes), [-1, side, side, 3]), dtFloat64) / 255.0
  let line = where(rgb <= 0.04045, rgb / 12.92, ((rgb + 0.055) / 1.055) ^ 2.4)
  (line ∙ asarray([0.2126, 0.7152, 0.0722]), rate[0].parseFloat / rate[1].parseFloat)

proc turns(light: Array): Array =
  ## For each picture and pixel, whether a change of 0.1 from the last turning point ends there, the other way from the change before.
  result = zeros(light.shape, dtBool)
  var (low, high, way) = (copy(light[0]), copy(light[0]), zeros(light.shape[1 .. 2], dtInt64))
  for i in 1 ..< light.shape[0]:
    let now = light[i]
    low = minimum(low, now)
    high = maximum(high, now)
    let up = (way <= 0) and (now - low >= 0.1) and (low < 0.8)
    let down = (way >= 0) and (high - now >= 0.1) and (now < 0.8) and not up
    result[i] = up or down
    high = where(up, now, high)
    low = where(down, now, low)       # the next change is counted from the far end of this one
    way = where(up, 1, where(down, -1, way))

proc measure(film: string): (float, float, float, float) =
  let (light, rate) = frames(film)
  let changes = turns(light)
  let (n, second) = (changes.shape[0], max(1, round(rate).int))
  var share = 0.0
  for i in 0 ..< max(1, n - second + 1):
    let often = sum(changes[i ..< min(n, i + second)], axis = 0) >= 7       # more than three pairs
    share = max(share, toFloat(mean(astype(often, dtFloat64))))
  let flicker = toFloat(mean(abs(light[1 .. _] - light[_ .. ^2]))) * rate
  (share, flicker, rate, n.float / rate)

# the rule against itself: a picture that goes from dark to light and back four times a second blinks, one that does it twice does not
proc beats(times: float): Array = reshape(0.4 + 0.3 * sin(2 * PI * times * arange(60) / 30.0), [-1, 1, 1])
proc most(times: float): int = toInt(max(sum(turns(beats(times))[0 ..< 30], axis = 0)))
doAssert most(4) >= 7 and most(2) < 7
var bad: seq[string]
for film in commandLineParams():
  let (share, flicker, rate, long) = measure(film)
  if share > limit: bad.add film
  echo &"{film.extractFilename:<16} blinks {100 * share:5.1f}%  flicker {flicker:5.2f}  {rate:g} a second, {long:.1f} s", (if share > limit: "  TOO MUCH" else: "")
if bad.len > 0: quit "ERROR these blink: " & bad.join(" ")
