## The rainbow of the post *A rainbow from one drop*, written with narry: where sunlight goes after one or two bounces inside a drop,
## how much of it goes to each part of the sky, and in which colours. A drop is a ball of water, and `meet`, from the post *Rays
## through a glass ball*, bends the light. The same file runs on Nim, with `nim js` and on Nimony, on every backend, and in the figures.
from std/math import cos, sin, sqrt, PI
import narry
import ../rays_through_a_glass_ball/tracer
import colours

const degree* = PI / 180.0

proc waterIndex*(nanometres: Array): Array {.raises: ArrayError.} =
  ## The refractive index of water at 20 degrees for each wavelength of light: the formula of the International Association for the
  ## Properties of Water and Steam (1997), with its temperature and its density filled in.
  let density = 0.9982071
  let warmth = 293.15 / 273.15
  let l = (nanometres / 589.0) ^ 2
  let a = density * (0.244257733 + 0.00974634476 * density - 0.00373234996 * warmth + 0.000268678472 * warmth * l + 0.00158920570 / l +
    0.00245934259 / (l - 0.229202 * 0.229202) + 0.900704920 / (l - 5.432937 * 5.432937) - 0.0166626219 * density * density)
  sqrt((2.0 * a + 1.0) / (1.0 - a))

# ---- One drop

proc sunlight*(heights: Array): Rays {.raises: ArrayError.} =
  ## Level rays that go along z towards a drop of radius 1, each at its height above the middle: a table of one row.
  let nothing = zerosLike(heights)
  Rays(start: concat([nothing, heights, nothing - 3.0], axis = 0), way: concat([nothing, nothing, nothing + 1.0], axis = 0))

proc evenly*(rays: int; like: Array): Array {.raises: ArrayError.} =
  ## Heights for so many rays that stand for equal shares of the light: the drop is a disc for the sun, and a ring far from its middle is larger.
  expandDims(sqrt((arange(rays, like = like) + 0.5) / float(rays)), 0)

proc fromShadow*(way: Array): Array {.raises: ArrayError.} =
  ## Where in the sky the light of each ray is seen, in degrees from the point opposite the sun, where the shadow of your head is.
  acos(clip(-part(way, 2), -1.0, 1.0)) / degree

proc seenAt*(heights: Array; index: float; bounces: int): Array {.raises: ArrayError.} =
  ## The same for the light that enters at these heights and bounces so many times inside the drop. With 0 bounces, the light that never goes in.
  let rays = sunlight(heights)
  let drop = Ball(radius: 1.0)
  let m = meet(rays, distance(rays, drop), drop, index, inside = bounces)
  fromShadow(if bounces == 0: m.mirrored.way else: m.through[bounces].way)

proc share*(heights: Array; index: float; bounces: int): Array {.raises: ArrayError.} =
  ## The part of each ray that takes that way. Light swings across or upright, a mirror treats the two differently, and each keeps its
  ## own share from one bounce to the next: so the mean of the two is taken at the end.
  let cosOut = sqrt(1.0 - heights * heights)
  let cosIn = sqrt(1.0 - heights * heights / (index * index))
  result = zerosLike(heights)
  for swing in [(cosOut - index * cosIn) / (cosOut + index * cosIn), (index * cosOut - cosIn) / (index * cosOut + cosIn)]:
    let back = swing * swing
    result = result + (if bounces == 0: back else: (1.0 - back) ^ 2 * back ^ bounces) / 2.0

# ---- The sky

const sunRadius = 0.265         ## of the sun's disc in the sky, in degrees

proc brightness*(places, light, edges: Array): Array {.raises: ArrayError.} =
  ## How bright the sky is between each edge and the next: the light that lands there, for each piece of sky. `places` are degrees, and
  ## `light` what each ray brings. The sun is a disc, not a point, so every ray is spread over half a degree.
  let order = argsort(places)
  let total = cumulativeSum(take(light, order), includeInitial = true)      # all the light that lands before the first ray, the second, ...
  let sorted = take(places, order)
  var before = zerosLike(edges)
  var whole = 0.0
  for k in -4 .. 4:                                                          # nine slices of the sun, the middle ones longer
    let x = float(k) / 4.5
    let slice = sqrt(1.0 - x * x)
    before = before + slice * take(total, searchsorted(sorted, edges + x * sunRadius))
    whole += slice
  diff(before / whole) / -diff(cos(edges * degree))

type Light* = enum
  offTheDrop = "off the outside", oneBounce = "one bounce", twoBounces = "two bounces"

const cells* = 1000                ## the table of the sky has a row for each tenth of a degree from the shadow of your head, up to 100 degrees

proc skyTable*(ways: set[Light]; like: Array; rays = 3000; sameForAll = 0.0): Array {.raises: ArrayError.} =
  ## The light that rain sends back: a row for each tenth of a degree, with its red, green and blue. For each colour of light, all the
  ## rays are bent and counted. With `sameForAll`, water that bends every colour by that index.
  let heights = evenly(rays, like)
  let edges = arange(cells + 1, like = like) / 10.0
  let bends = toFloats(waterIndex(asarray(waves)))
  result = zeros([cells, 3], dtype(like), backend(like))
  for k in 0 ..< waves.len:
    let index = if sameForAll > 0.0: sameForAll else: bends[k]
    var seen = zeros([cells], dtype(like), backend(like))
    for way in ways:
      let light = share(heights, index, ord(way)) / float(rays)
      seen = seen + brightness(reshape(seenAt(heights, index, ord(way)), [-1]), reshape(light, [-1]), edges)
    result += expandDims(seen, 1) * asarray([reds[k], greens[k], blues[k]], like = like)

proc bright*(table: Array): Array {.raises: ArrayError.} =
  ## How bright each row of a table of red, green and blue looks: to an eye, green counts most and blue least (the weights of sRGB).
  table ∙ asarray([0.2126, 0.7152, 0.0722], like = table)

proc bow*(index: float; bounces: int): float {.raises: ArrayError.} =
  ## Where the rays turn back, in degrees: the largest angle after one bounce, the smallest after two.
  let places = seenAt(expandDims(linspace(0.0, 1.0, 20001), 0), index, bounces)
  toFloat(if bounces == 1: max(places) else: min(places))

# ---- What stands before you

type View* = object
  ## A flat picture of what is before you, with your back to the sun: for each pixel which way it looks, up and ahead, the light of
  ## the place without the rainbow, and how much of the rainbow's light is added there. The middle of the horizon is the side away
  ## from the sun. The picture is stereographic, which draws every circle of the sky as a circle.
  up*, ahead*: Array
  place*: Array                    ## rows, columns, and red, green and blue
  rain*: Array                     ## rows, columns, 1

const
  viewWide* = 2.5                  ## the picture's width, in units of the drawing
  viewTop* = 1.17                  ## what is above the horizon, and
  viewBottom* = 0.4967             ## below it

proc view*(rows, columns: int; like: Array): View {.raises: ArrayError.} =
  let x = (arange(columns, like = like) + 0.5) * (viewWide / float(columns)) - viewWide / 2.0
  let y = viewTop - (arange(rows, like = like) + 0.5) * ((viewTop + viewBottom) / float(rows))
  let grid = meshgrid([x, y])
  let far = grid[0] * grid[0] + grid[1] * grid[1]
  let right = expandDims(4.0 * grid[0] / (4.0 + far), 2)
  let up = expandDims(4.0 * grid[1] / (4.0 + far), 2)
  # the cloud, lighter near the ground, then the hills, then the field
  let cloud = asarray([0.085, 0.105, 0.135], like = like) + 0.13 * exp(-7.0 * maximum(up, 0.0)) * asarray([1.0, 0.98, 0.9], like = like)
  let hills = 0.028 + 0.018 * sin(5.0 * right + 0.6) + 0.007 * sin(17.0 * right)
  let near = clip(-3.0 * up, 0.0, 1.0)
  let field = (1.0 - near) * asarray([0.20, 0.25, 0.085], like = like) + near * asarray([0.12, 0.19, 0.05], like = like)
  View(up: up[_, _, 0], ahead: (4.0 - far) / (4.0 + far),
    place: where(up > hills, cloud, where(up > 0.0, asarray([0.055, 0.085, 0.06], like = like), field)),
    rain: where(up > hills, 0.8, where(up > 0.0, asarray(0.1, like = like), 0.0)))

proc paint*(v: View; table: Array; sunHeight: float): Array {.raises: ArrayError.} =
  ## The picture: rows, columns, and red, green and blue from 0 to 1. The sun is behind you, so many degrees above the ground.
  # how far each pixel is from the shadow of your head, and the light that comes from there
  let away = acos(clip(cos(sunHeight * degree) * v.ahead - sin(sunHeight * degree) * v.up, -1.0, 1.0)) / degree
  let bow = take(table, astype(minimum(floor(away * 10.0), float(cells - 1)), dtInt32), axis = 0)
  let light = clip(v.place + v.rain * bow, 0.0, 1.0)
  clip(1.055 * light ^ 0.4166666666666667 - 0.055, 0.0, 1.0)      # what a screen wants (sRGB)

proc aboveGround*(radius, sunHeight: float): float {.raises: ArrayError.} =
  ## Which part of a circle of the sky is above the horizon, from 0 to a half: the circle is around the shadow of your head.
  let x = asarray([sin(sunHeight * degree) * cos(radius * degree) / (cos(sunHeight * degree) * sin(radius * degree))])
  toFloat(acos(clip(x, -1.0, 1.0))) / PI
