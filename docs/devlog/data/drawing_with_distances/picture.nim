## Draws figure 8 of the post *Drawing with distances*, the valley in grey, with narry alone, and says how long the walk and the light
## took. Writes a picture in the PGM format, one byte for each pixel:
##   nim r -d:release --path:../../../../src picture.nim OUT.pgm
import std/[os, times, monotimes]
import narry
import march

const (rows, columns) = (320, 480)
let start = getMonoTime()
let rays = raysOf(rows, columns)
let light = clay(rays, walkThose(rays).gone)
echo rows * columns, " rays | ", inMilliseconds(getMonoTime() - start), " ms"
var bytes = "P5\n" & $columns & " " & $rows & "\n255\n"
for v in toFloats(light): bytes.add char(int(v * 255.0 + 0.5))
writeFile(paramStr(1), bytes)
