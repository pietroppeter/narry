## The colours of the explorer, once for the page's canvas and the pictures made when it is built, and as text for paint.wgsl.
import std/[math, strutils]
import deep

type Rgb* = array[3, float]

const
  paletteNames* = ["snow", "dusk", "ink"]
  rings: array[3, array[5, Rgb]] = [      # four colours in a ring, and the points that stay
    [[0.98, 0.99, 1.00], [0.74, 0.86, 0.96], [0.93, 0.95, 0.99], [0.82, 0.82, 0.95], [0.05, 0.08, 0.17]],
    [[0.07, 0.10, 0.27], [0.42, 0.72, 0.90], [1.00, 0.93, 0.76], [0.72, 0.28, 0.55], [0.03, 0.02, 0.07]],
    [[0.98, 0.97, 0.94], [0.98, 0.97, 0.94], [0.93, 0.92, 0.88], [0.98, 0.97, 0.94], [0.10, 0.09, 0.12]]]

func band*(turns: float): float = 0.32 * sqrt(turns)
  ## Which colour of the ring, in rounds: slower and slower, because the bands get narrower and narrower.
const bandWgsl = "0.32 * sqrt(p.x)"

func smooth(t: float): float = t * t * (3.0 - 2.0 * t)

func colour*(s: Seen; which: int): Rgb =
  ## The same as `colour` in paint.wgsl.
  if s.turns < 0.0: return rings[which][4]
  let b = band(s.turns)
  let place = (b - floor(b)) * 4.0
  let i = min(int(place), 3)
  let t = smooth(place - float(i))
  let light = (if which == 0: 0.42 + 0.58 * min(max(((s.uy - s.ux) * 0.7071 + 1.2) / 2.2, 0.0), 1.0) else: 1.0)
  let near = min(max(0.25 + 0.75 * sqrt(s.distance), 0.0), 1.0)
  for k in 0 .. 2:
    let c = (rings[which][i][k] * (1.0 - t) + rings[which][(i + 1) mod 4][k] * t) * light
    result[k] = rings[which][4][k] * (1.0 - near) + c * near

func withColours*(wgsl: string): string =
  ## paint.wgsl with the numbers of this file in it.
  var all: seq[string]
  for ring in rings:
    for c in ring: all.add "vec3f(" & c.join(", ") & ")"
  wgsl.replace("RINGS", all.join(", ")).replace("BANDS", bandWgsl)

func ground*(which: int): string =
  ## The colour around a picture that does not fill the view.
  let c = rings[which][4]
  "rgb(" & $int(c[0] * 255.0) & "," & $int(c[1] * 255.0) & "," & $int(c[2] * 255.0) & ")"
