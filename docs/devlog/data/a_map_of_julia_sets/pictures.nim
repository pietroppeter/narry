## Computes the still pictures of the post, with the loops of deep.nim, and writes them as PPM files: pictures.nim FOLDER
import std/os
import narry
import digits, deep, colours, panel, ends, arrays

proc write*(file: string; wide, high: int; at: proc (x, y: int): Rgb) =
  var bytes = "P6 " & $wide & " " & $high & " 255\n"
  for y in 0 ..< high:
    for x in 0 ..< wide:
      for v in at(x, y): bytes.add char(int(v * 255.0 + 0.5))
  writeFile(file, bytes)

proc view(file, x, y: string; width: float; limit: int; julia = false; cx = "0", cy = "0"; which = 1; wide = 780, high = 780) =
  ## A view, with four points for each pixel.
  let pixel = width / float(wide)
  let p = (if julia: paths(follow(parseLong(x), parseLong(y), parseLong(cx), parseLong(cy), limit), follow(long(0.0), long(0.0), parseLong(cx), parseLong(cy), limit))
           else: paths(follow(long(0.0), long(0.0), parseLong(x), parseLong(y), limit)))
  write(file, wide, high, proc (i, j: int): Rgb =
    for (a, b) in [(0.25, 0.25), (0.75, 0.25), (0.25, 0.75), (0.75, 0.75)]:
      let c = colour(look(p, julia, (float(i) + a - float(wide) / 2.0) * pixel, (float(high) / 2.0 - float(j) - b) * pixel, pixel, limit), which)
      for k in 0 .. 2: result[k] += c[k] / 4.0)

when isMainModule:
  let to = paramStr(1)
  view(to / "map.ppm", whole.x, whole.y, whole.width, 600)
  view(to / "set.ppm", "0", "0", 3.3, 600, julia = true, cx = whole.x, cy = whole.y, wide = 300, high = 300)
  view(to / "deepest.ppm", places[4].x, places[4].y, places[4].width, 9000, wide = 600, high = 600)
  view(to / "twin-map.ppm", places[2].x, places[2].y, places[2].width, 900, wide = 390, high = 390)
  view(to / "twin-julia.ppm", places[2].x, places[2].y, places[2].width, 900, julia = true, cx = places[2].x, cy = places[2].y, wide = 390, high = 390)
  for way in 0 .. 2:
    write(to / "ends" & $way & ".ppm", side, side, proc (i, j: int): Rgb = pixelOf(way, i, j, widthAt(13)))
  # the wall of Julia sets is narry's: one array with four axes, laid out as a picture by moving its axes and reading it again
  const (rows, columns, size) = (14, 19, 42)
  let sets = wall(rows, columns, size, 90)
  let sheet = reshape(permuteDims(sets, [0, 2, 1, 3]), [rows * size, columns * size])
  write(to / "wall.ppm", columns * size, rows * size, proc (i, j: int): Rgb =
    let stayed = toInt(sheet[j, i])
    result = colour(Seen(turns: (if stayed == 90: -1.0 else: float(stayed) + 1.0), distance: 1.0), 1)
    # a thin line between the pictures
    if i mod size == 0 or j mod size == 0: result = [0.03, 0.02, 0.07])
