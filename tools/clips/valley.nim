## The film of the valley on the home page, drawn by narry on the processor: a walk around the snowman, with the landscape and the rays
## of the post *Drawing with distances*. Writes one PPM file for each frame, 0000.ppm and on; `films.sh` runs four of these at once.
##   valley FOLDER FRAMES FIRST STEP
from std/math import sin, cos, PI
import std/[os, strutils]
import narry
import ../../docs/devlog/data/drawing_with_distances/[land, march]

const (rows, columns) = (288, 384)

proc turned(r: Rays; turn: float): Rays =
  ## The same rays, for an eye that has walked by `turn` around the snowman.
  let (s, c) = (sin(turn), cos(turn))
  Rays(start: (x: r.start.x * c + r.start.z * s, y: r.start.y, z: r.start.z * c - r.start.x * s),
       way: (x: r.way.x * c + r.way.z * s, y: r.way.y, z: r.way.z * c - r.way.x * s))

proc colours(r: Rays): Array =
  ## Three numbers from 0 to 255 for each ray: snow under one lamp, and a sky that takes over what is far.
  let gone = walkThose(r).gone
  let light = expandDims(clay(r, gone), 1)
  let height = expandDims(clip(r.way.y * 2.6, 0.0, 1.0), 1)
  let (shade, snow) = (asarray([[70.0, 98.0, 152.0]]), asarray([[248.0, 246.0, 244.0]]))
  let (low, high) = (asarray([[238.0, 232.0, 226.0]]), asarray([[118.0, 168.0, 220.0]]))
  let sky = low + (high - low) * sqrt(height)
  let haze = expandDims(1.0 - exp(-((gone / 170.0) ^ 2)), 1)
  let ground = shade + (snow - shade) * light
  where(expandDims(gone < far, 1), ground + (sky - ground) * haze, sky)

let folder = paramStr(1)
let (frames, first, step) = (parseInt(paramStr(2)), parseInt(paramStr(3)), parseInt(paramStr(4)))
let still = raysOf(rows, columns)
for n in countup(first, frames - 1, step):
  var text = "P6\n" & $columns & " " & $rows & "\n255\n"
  for v in toFloats(reshape(colours(still.turned(2.0 * PI * float(n) / float(frames))), [-1])): text.add char(int(min(255.0, max(0.0, v))))
  writeFile(folder / align($n, 4, '0') & ".ppm", text)
