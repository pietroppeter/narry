## The formula of the figure: waves from two stones thrown in the water. Only narry: it runs on every backend.
import std/math
import narry

proc grid*(rows, columns: int; backend: Backend): tuple[x, y: Array] =
  ## Where each number of the picture is: a row of places across, and a column of places up.
  (linspace(-3.0, 3.0, columns, dtype = dtFloat32, backend = backend).reshape([1, columns]),
   linspace(-2.0, 2.0, rows, dtype = dtFloat32, backend = backend).reshape([rows, 1]))

proc ring(x, y: Array; stone, time: float): Array =
  ## The waves of one stone: they go outwards, and get lower.
  let far = sqrt((x - stone) ^ 2 + y ^ 2)
  sin(9.0 * far - 5.0 * time) / sqrt(1.0 + 3.0 * far)

proc water*(x, y: Array; apart, time: float): Array =
  ## How high the water is.
  ring(x, y, -apart / 2.0, time) + ring(x, y, apart / 2.0, time)
