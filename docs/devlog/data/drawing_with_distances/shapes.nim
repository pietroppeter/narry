## Shapes as distances, in the plane: each takes a point and says how far it is from the shape, less than 0 inside. The same text
## works on one point, two floats, and on a whole picture of them, a row `x` and a column `y` of narry's. Written for the post
## *Drawing with distances*.
from std/math import sqrt
import narry

# what narry has for arrays, for one number
func maximum*(a, b: float): float = (if a > b: a else: b)
func minimum*(a, b: float): float = (if a < b: a else: b)

type FloatOrArray* = float | Array      ## one number, or a table of them

proc circle*[T: FloatOrArray](x, y: T; r: float): T =
  ## The circle of radius r around the point 0, 0.
  sqrt(x * x + y * y) - r

proc box*[T: FloatOrArray](x, y: T; wide, tall: float): T =
  ## The rectangle from -wide to wide and from -tall to tall.
  let right = abs(x) - wide
  let up = abs(y) - tall
  let (outRight, outUp) = (maximum(right, 0.0), maximum(up, 0.0))
  sqrt(outRight * outRight + outUp * outUp) + minimum(maximum(right, up), 0.0)

proc join*[T: FloatOrArray](a, b: T): T = minimum(a, b)

proc cut*[T: FloatOrArray](a, b: T): T = maximum(a, -b)      ## the first without the second

proc softJoin*[T: FloatOrArray](a, b: T; k: float): T =
  ## Where the two distances are less than k apart, a little is taken off the smaller one: most, k/4, where they are equal.
  let near = maximum(k - abs(a - b), 0.0) / k
  minimum(a, b) - near * near * k / 4.0
