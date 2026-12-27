## The pictures of the post with narry: a wall of Julia sets as one array with four axes, and a zoom past float64 with whole pictures at once.
import narry

proc plane*(x, y, width: float; rows, columns: int): Array {.raises: ArrayError.} =
  ## The points of a window on the plane, as complex numbers, with the rows going down.
  let step = width / float(columns)
  let across = (arange(columns) - 0.5 * float(columns - 1)) * step + x
  let up = (0.5 * float(rows - 1) - arange(rows)) * step + y
  result = across + expandDims(up, 1) * 1'j

proc stay*(z, c: Array; turns: int): Array {.raises: ArrayError.} =
  ## How many turns each point stays near: `z` and `c` are any two arrays that broadcast.
  var z = z
  result = zeros(broadcastShapes([shape(z), shape(c)]), dtInt64)
  for n in 1 .. turns:
    z = z * z + c
    result += abs(z) <= 2.0

proc wall*(rows, columns, size, turns: int): Array {.raises: ArrayError.} =
  ## A Julia set for each of `rows` by `columns` points of the map, each a picture of `size` by `size`: an array with four axes.
  let c = plane(-0.65, 0.0, 3.1, rows, columns)
  let z = plane(0.0, 0.0, 3.4, size, size)
  result = stay(z, reshape(c, [rows, columns, 1, 1]), turns)

proc stayBeside*(path, c: Array; turns: int): Array {.raises: ArrayError.} =
  ## The Mandelbrot set around a point whose path is known: `c` says how far each point is from that one, and so does `d`, turn by turn.
  let last = shape(path)[0] - 1
  var d = zeros(shape(c), dtComplex128)
  var at = zeros(shape(c), dtInt64)                 # where on the path each point is
  result = zeros(shape(c), dtInt64)
  for n in 1 .. turns:
    d = (2.0 * path[at] + d) * d + c
    at += 1
    let z = path[at] + d
    let back = (abs(z) < abs(d)) or (at == last)    # nearer to 0 than to the path: go on from its beginning
    d = where(back, z, d)
    at = where(back, 0, at)
    result += abs(z) <= 2.0
