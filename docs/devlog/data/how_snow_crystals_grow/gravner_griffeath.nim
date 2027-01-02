## Janko Gravner and David Griffeath's model in the plane (2008, "Modeling snow crystal growth II"). Every tile has a flag
## (is it part of the crystal?) and three kinds of mass: vapor, which spreads; boundary mass, a film that is neither
## vapor nor ice yet; and crystal mass, ice. Only the tiles next to the crystal, its boundary, exchange one for another.
## The steps are the paper's, in its order, and so are the names of the numbers.
import narry
import hexgrid

type Numbers* = object
  rho*: float      ## vapor in every tile at the start
  beta*: float     ## boundary mass a tile at a tip or a flat side needs to join the crystal
  alpha*: float    ## boundary mass a tile in a hollow needs when the vapor around it is below theta
  theta*: float
  kappa*: float    ## share of the vapor reaching the boundary that turns to ice at once
  mu*: float       ## share of the boundary mass that goes back to vapor at every step
  gamma*: float    ## share of the crystal mass of a boundary tile that goes back to vapor

type Snowfake* = object  ## the authors' word for a crystal of the model
  n*: Numbers
  attached*: Array ## bools: the crystal
  film*: Array     ## boundary mass
  ice*: Array      ## crystal mass
  vapor*: Array   ## diffusive mass
  far*: Array
  edge*, steps*: int

proc snowfake*(n: Numbers; edge = 60; backend = defaultBackend): Snowfake {.raises: ArrayError.} =
  ## One tile of crystal in the middle of vapor of density rho.
  let far = tilesFromMiddle(edge, backend)
  let middle = far == 0
  let nothing = zeros(shape(far), backend = backend)
  result = Snowfake(n: n, attached: middle, film: nothing, ice: where(middle, 1.0, 0.0),
                    vapor: where(middle, 0.0, n.rho), far: far, edge: edge, steps: 0)

proc mass*(s: Snowfake): float {.raises: ArrayError.} =
  ## All the mass there is. No step changes it.
  toFloat(sum(s.film) + sum(s.ice) + sum(s.vapor))

proc grow*(s: var Snowfake) {.raises: ArrayError.} =
  ## One step: diffusion, freezing, attachment, melting.
  let count = neighbors(s.attached)
  let boundary = not s.attached and count > 0
  # i. vapor spreads among the tiles outside the crystal; a neighbor that is crystal gives the tile's own vapor back
  var vapor = where(s.attached, 0.0, (s.vapor * (count + 1) + around(s.vapor)) / 7.0)
  # ii. at the boundary a little vapor freezes at once, and the rest becomes film
  var film = s.film + where(boundary, vapor * (1.0 - s.n.kappa), 0.0)
  var ice = s.ice + where(boundary, vapor * s.n.kappa, 0.0)
  vapor = where(boundary, 0.0, vapor)
  # iii. a boundary tile joins the crystal when it has film enough for the shape around it
  let near = vapor + around(vapor)
  let joins = boundary and (
    (count <= 2 and film >= s.n.beta) or
    (count >= 3 and (film >= 1.0 or (near < s.n.theta and film >= s.n.alpha))) or
    count >= 4)
  ice = ice + where(joins, film, 0.0)
  film = where(joins, 0.0, film)
  s.attached = s.attached or joins
  # iv. at the boundary a little film and a little ice go back to vapor
  let left = boundary and not joins
  vapor = vapor + where(left, film * s.n.mu + ice * s.n.gamma, 0.0)
  s.film = where(left, film * (1.0 - s.n.mu), film)
  s.ice = where(left, ice * (1.0 - s.n.gamma), ice)
  s.vapor = vapor
  inc s.steps

proc done*(s: Snowfake): bool {.raises: ArrayError.} =
  ## Whether the crystal has got two thirds of the way to the edge: further out, the floor that goes around starts to matter.
  reach(s.attached, s.far) >= 2 * s.edge div 3

proc grown*(n: Numbers; edge = 60; most = 100000; backend = defaultBackend): Snowfake {.raises: ArrayError.} =
  result = snowfake(n, edge, backend)
  while result.steps < most:
    for i in 1 .. 20: result.grow()
    if result.done: break

proc turned(x: Array; edge: int): tuple[here, there: Array] {.raises: ArrayError.} =
  ## The tiles of the middle of the floor, and the same tiles after a sixth of a turn: (row, col) goes to (-col, row + col).
  let reach = 2 * edge div 3
  let row = arange(-reach, reach + 1).reshape([-1, 1]) + zeros([1, 2 * reach + 1], dtInt64)
  let col = arange(-reach, reach + 1).reshape([1, -1]) + zeros([2 * reach + 1, 1], dtInt64)
  let inside = (abs(row) + abs(col) + abs(row + col)) // 2 <= reach
  let (r, c) = (row[inside], col[inside])
  result = (x.pointsAt(r + edge, c + edge), x.pointsAt(edge - c, r + c + edge))

proc isSixfold*(s: Snowfake): bool {.raises: ArrayError.} =
  ## Whether the crystal covers the same tiles after a sixth of a turn.
  let (here, there) = turned(s.attached, s.edge)
  result = toBool(all(here == there))

proc lopsided*(s: Snowfake): float {.raises: ArrayError.} =
  ## The most that the crystal mass of a tile differs from that of the tile a sixth of a turn away.
  let (here, there) = turned(s.ice, s.edge)
  result = toFloat(max(abs(here - there)))
