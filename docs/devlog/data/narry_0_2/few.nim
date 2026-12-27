## A snow crystal written with few numbers, in the two ways that came with narry 0.2: as a sum of parts (`svd`) and as a sum
## of waves (`rfftn`). The crystal is the one of the post on 0.1, grown by its flake.nim. app.nim is the figure to press.
import narry
import ../narry_0_1/flake

const edge* = 30                    ## cells from the middle to the edge
const side* = 2 * edge + 1

type
  Crystal* = object
    ## A crystal taken apart, once in each way.
    picture*: Array                 ## how bright each cell is: 0 is the sky, 1 the brightest ice
    U*, S*, Vh*: Array              ## the parts: a column, a weight and a row for each
    waves*: Array                   ## how much of each wave there is, a complex number
    bySize*: Array                  ## the sizes of the waves, the largest first

proc crystal*(text: string): Crystal {.raises: ArrayError.} =
  var f = seedIn(weatherOf(text), edge = edge)
  while not f.done: f.grow()
  let picture = where(f.water >= 1.0, 0.6 + minimum((f.water - 1.0) * 0.6, 0.4), 0.0)
  let parts = svd(picture, fullMatrices = false)
  let waves = rfftn(picture)
  result = Crystal(picture: picture, U: parts.U, S: parts.S, Vh: parts.Vh, waves: waves,
                   bySize: sort(reshape(abs(waves), [-1]), descending = true))

proc numbers*(k: int): int = 2 * side * k
  ## What `k` parts take to write down: a column and a row for each.

proc wavesFor*(k: int): int = numbers(k) div 3
  ## As many waves as the same count of numbers pays for: two numbers for a wave, and one for which wave it is.

proc fromParts*(c: Crystal; k: int): Array {.raises: ArrayError.} =
  ## The sum of the `k` heaviest parts.
  let first = 0 .. k - 1
  result = (c.U[_, first] * c.S[first]) ∙ c.Vh[first, _]

proc fromWaves*(c: Crystal; k: int): Array {.raises: ArrayError.} =
  ## The sum of the largest waves, as many as `k` parts pay for.
  let least = c.bySize[wavesFor(k) - 1]
  result = irfftn(where(abs(c.waves) >= least, c.waves, 0.0), s = [side, side], axes = [0, 1])

proc off*(c: Crystal; other: Array): float {.raises: ArrayError.} =
  ## How far a picture is from the crystal, as a part of the crystal itself: 0 is the same picture.
  result = toFloat(sqrt(sum((other - c.picture) ^ 2) / sum(c.picture ^ 2)))
