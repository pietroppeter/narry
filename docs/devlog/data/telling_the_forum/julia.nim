## The film of the Julia sets for the forum: a point goes around the edge of the Mandelbrot set, on the left, and on the right is the
## Julia set of that point. With the loops of the post *A map of Julia sets*. Writes a PPM file for each frame: julia.nim FOLDER
import std/[os, math, strutils]
import ../a_map_of_julia_sets/[digits, deep, colours]

const (side, frames, limit) = (300, 90, 400)
type Picture = seq[Rgb]

proc view(p: Paths; julia: bool; width: float): Picture =
  ## A square view, with four points for each pixel.
  let pixel = width / float(side)
  for j in 0 ..< side:
    for i in 0 ..< side:
      var sum: Rgb
      for (a, b) in [(0.25, 0.25), (0.75, 0.25), (0.25, 0.75), (0.75, 0.75)]:
        let c = colour(look(p, julia, (float(i) + a - float(side) / 2.0) * pixel, (float(side) / 2.0 - float(j) - b) * pixel, pixel, limit), 1)
        for k in 0 .. 2: sum[k] += c[k] / 4.0
      result.add sum

const (centre, wide) = (-0.65, 3.1)
let zero = long(0.0)
let map = view(paths(follow(zero, zero, long(centre), zero, limit)), false, wide)
for f in 0 ..< frames:
  let t = 2.0 * PI * (float(f) + 0.5) / float(frames)
  # the edge of the heart is e^it / 2 - e^2it / 4; a little outside of it the Julia sets have the most to show
  let (x, y) = (1.035 * (cos(t) / 2.0 - cos(2.0 * t) / 4.0) - 0.005, 1.035 * (sin(t) / 2.0 - sin(2.0 * t) / 4.0))
  let c = (long(x), long(y))
  let set = view(paths(follow(zero, zero, c[0], c[1], limit), follow(zero, zero, c[0], c[1], limit)), true, 3.3)
  let (px, py) = (((x - centre) / wide + 0.5) * float(side), (0.5 - y / wide) * float(side))
  var bytes = "P6 " & $(2 * side + 6) & " " & $side & " 255\n"
  for j in 0 ..< side:
    for i in 0 ..< 2 * side + 6:
      var here: Rgb = (if i < side: map[j * side + i] elif i < side + 6: [0.96, 0.95, 0.93] else: set[j * side + i - side - 6])
      let away = hypot(float(i) + 0.5 - px, float(j) + 0.5 - py)
      if i < side and away < 8.0: here = (if away < 5.0: [0.05, 0.43, 0.62] else: [1.0, 1.0, 1.0])   # the point
      for v in here: bytes.add char(int(v * 255.0 + 0.5))
  writeFile(paramStr(1) / align($f, 4, '0') & ".ppm", bytes)
