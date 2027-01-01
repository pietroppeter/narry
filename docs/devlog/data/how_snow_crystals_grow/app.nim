## The figures to press of the post How snow crystals grow, compiled with `nim js` when the page is built: packard.nim
## and gravner_griffeath.nim on real arrays, in the reader's browser. `rule` is Packard's snowflake with the six numbers
## to choose; `grow` is Gravner and Griffeath's model with the recipes of their paper and the vapour to change;
## `floor` is a small floor whose tiles show their neighbours; `small` is Reiter's model on a small floor, one step at a
## time or playing by itself, with noise; `weather` grows the crystal of a text over the weather that the text draws. It also gives every picture of a floor its button, which shows the floor as the array it is kept in.
import std/[dom, math, strutils]
import narry
import hexgrid, packard, gravner_griffeath, recipes, reiter, floors, weather
import ../../../figures/controls

type
  Context {.importjs: "CanvasRenderingContext2D".} = ref object
    fillStyle: cstring
    globalAlpha: float

proc getContext(canvas: Element): Context {.importjs: "#.getContext('2d')".}
proc fillRect(c: Context; x, y, w, h: float) {.importjs: "#.fillRect(#, #, #, #)".}
proc calm(): bool {.importjs: "matchMedia('(prefers-reduced-motion: reduce)').matches".}
proc now(): float {.importjs: "performance.now()".}
proc token(name: cstring): cstring {.importjs: "getComputedStyle(document.documentElement).getPropertyValue(#).trim()".}
proc ratio(): float {.importjs: "(window.devicePixelRatio || 1)".}

const view = 340.0      ## the side of a drawing, as the page counts it

proc canvasOf(root: Element): Context =
  ## The canvas of a figure, with as many pixels as the screen has.
  let canvas = root.querySelector("canvas")
  let scale = min(ratio(), 3.0)
  canvas.setAttribute("width", cstring($int(view * scale)))
  canvas.setAttribute("height", cstring($int(view * scale)))
  result = canvas.getContext()
  {.emit: "`result`.scale(`scale`, `scale`);".}

# ---- the floor as hexagons, or as the array it is kept in
#
# A figure remembers how its floor leans (1: hexagons, 0: the array) in `data-lean`. Its button moves that number, and
# everything in the figure follows: the tiles of a small floor one by one, a window with a crystal as a whole, and a
# canvas by being painted again.

const
  half = 0.8660254037844386     ## how tall a row of hexagons is, in tiles
  small = 0.75                  ## the array is drawn smaller, so that its corners stay in the round window

proc targetOf(ev: Event): Element {.importjs: "#.target".}

var painters: seq[tuple[figure: Element; paint: proc ()]]    ## the canvases, and how each is painted again

proc leanOf(e: Element): float =
  ## How the floor of the figure around `e` leans now.
  let figure = e.closest("figure")
  if figure.isNil or not figure.hasAttribute("data-lean"): 1.0 else: parseFloat($figure.getAttribute("data-lean"))

proc setLean(figure: Element; lean: float) =
  figure.setAttribute("data-lean", cstring(formatFloat(lean, ffDecimal, 3)))
  for svg in figure.querySelectorAll("svg.floor:not(.still)"):
    let pitch = parseFloat($svg.getAttribute("data-pitch"))
    let shape = cstring(corners(pitch, lean))
    for g in svg.querySelectorAll("g.tile"):
      g.setAttribute("transform", cstring(place(parseInt($g.getAttribute("data-r")), parseInt($g.getAttribute("data-c")), pitch, lean)))
      g.querySelector("polygon").setAttribute("points", shape)
      if g.classList.contains("tile-ghost"): g.setAttribute("opacity", cstring(formatFloat(1.0 - lean, ffDecimal, 2)))
  # a point of the leaning floor at (x, y) is at column x - y / 2h and row y / h of the array
  let zoom = small + (1.0 - small) * lean
  let matrix = "matrix(" & formatFloat(zoom, ffDecimal, 4) & " 0 " & formatFloat(-zoom * (1.0 - lean) / (2.0 * half), ffDecimal, 4) & " " &
    formatFloat(zoom * (1.0 - lean * (1.0 - half)) / half, ffDecimal, 4) & " 0 0)"
  for g in figure.querySelectorAll(".snow-floor"): g.setAttribute("transform", cstring(matrix))
  for p in painters:
    if p.figure == figure: p.paint()

proc leanButton(figure: Element) =
  ## The button of a figure: it turns the hexagons into the array and back, in two thirds of a second.
  let row = document.createElement("div")
  row.setAttribute("class", "app-buttons floor-switch")
  row.innerHTML = "<button type=\"button\" class=\"app-back\">show it as the array</button>"
  let caption = figure.querySelector("figcaption")
  if caption.isNil: figure.appendChild(row) else: figure.insertBefore(row, caption)
  let button = row.querySelector("button")
  var moving = false
  button.addEventListener("click", proc (ev: Event) =
    if moving: return
    moving = true
    let (start, goal) = (leanOf(figure), if leanOf(figure) > 0.5: 0.0 else: 1.0)
    let began = now()
    button.innerHTML = if goal > 0.5: "show it as the array" else: "show it as hexagons"
    proc frame(time: float) =
      let t = min(1.0, (now() - began) / 650.0)
      let eased = t * t * (3.0 - 2.0 * t)
      figure.setLean(start + (goal - start) * eased)
      if t < 1.0: discard window.requestAnimationFrame(frame) else: moving = false
    discard window.requestAnimationFrame(frame))

proc paint(c: Context; shade: seq[float]; side, shown: int; lean = 1.0) =
  ## Draws a floor of tiles: `shade` says how pale each tile is, from 0 (the night) to 1. Runs of the same shade are one rectangle.
  let pitch = view / (2.0 * float(shown) + 3.0) * (small + (1.0 - small) * lean)
  let up = pitch * (1.0 - lean * (1.0 - half))
  let edge = side div 2
  c.globalAlpha = 1.0
  c.fillStyle = token("--photo-dark")
  c.fillRect(0, 0, view, view)
  c.fillStyle = token("--photo-light")
  for row in 0 ..< side:
    let y = view / 2 + float(row - edge) * up - up / 2
    if y < -up or y > view: continue
    var start = 0
    for col in 1 .. side:
      if col == side or shade[row * side + col] != shade[row * side + start]:
        let s = shade[row * side + start]
        if s > 0:
          c.globalAlpha = s
          c.fillRect(view / 2 + (float(start - edge) + lean * float(row - edge) / 2 - 0.5) * pitch, y, float(col - start) * pitch + 0.3, up + 0.3)
        start = col

# ---- Packard's rule

const ruleEdge = 44

type RuleFigure = ref object
  root, facts: Element
  context: Context
  rule: Rule
  ice, far: Array
  steps: int
  growing: bool

proc show(g: RuleFigure) =
  g.context.paint(toFloats(astype(g.ice, dtFloat64).reshape([-1])), 2 * ruleEdge + 1, ruleEdge, leanOf(g.root))
  let name = if g.rule.name.len > 0: g.rule.name else: "nothing"
  var text = "<span>freezes with <b>" & name & "</b> icy neighbours</span> <span>step <b>" & $g.steps & "</b></span> <span><b>" &
    $toInt(countNonzero(g.ice)) & "</b> tiles of ice</span>"
  if not g.rule[1]: text.add " <span>Without 1 nothing can start: around one tile of ice, every tile has one icy neighbour.</span>"
  g.facts.innerHTML = cstring(text)

proc restart(g: RuleFigure) =
  g.ice = seed(ruleEdge)
  g.steps = 0
  g.growing = g.rule[1]
  g.show()

proc tick(g: RuleFigure) =
  if not g.growing: return
  g.ice = grow(g.ice, g.rule)
  inc g.steps
  if reach(g.ice, g.far) >= ruleEdge - 2: g.growing = false
  g.show()

proc wire(g: RuleFigure; b: Element; n: int) =
  ## What a button does: a number goes in or out of the rule, and the crystal starts again.
  if n > 0: b.turn(g.rule[n])
  b.addEventListener("click", proc (ev: Event) =
    if n > 0:
      g.rule[n] = not g.rule[n]
      b.turn(g.rule[n])
    g.restart())

proc ruleFigure(root: Element) =
  let g = RuleFigure(root: root, rule: rule([1]), far: tilesFromMiddle(ruleEdge))
  var html = "<canvas class=\"app-sky\" role=\"img\" aria-label=\"A crystal grown by the chosen rule\"></canvas>" &
    "<p class=\"app-note\">A tile of air freezes when the number of its neighbours that are ice is one of these. Press a number to put it in or take it out.</p>" &
    "<div class=\"app-buttons\">"
  for n in 1 .. 6: html.add switchButton("data-n=\"" & $n & "\"", $n, false)
  html.add "<button type=\"button\" class=\"app-back\" data-n=\"0\">grow it again</button></div><p class=\"app-facts\" aria-live=\"off\"></p>"
  root.innerHTML = cstring(html)
  g.context = canvasOf(root)
  g.facts = root.querySelector(".app-facts")
  for button in root.querySelectorAll("button"): g.wire(button, parseInt($button.getAttribute("data-n")))
  g.restart()
  painters.add (root.closest("figure"), proc () = g.show())
  discard window.setInterval(proc () = g.tick(), 90)

# ---- Gravner and Griffeath's model

const
  growEdge = 48
  tries = ["dendrite", "star", "dendrite_ends", "vapour_45", "melting_04", "primitive"]

type GrowFigure = ref object
  root, facts, what: Element
  context: Context
  s: Snowfake
  place: int
  vapour: float        ## the vapour at the start, which the reader may change
  running: bool

proc show(g: GrowFigure) =
  let side = 2 * growEdge + 1
  let ice = toFloats(where(g.s.attached, clip(0.45 + (g.s.ice - 0.9) * 0.9, 0.45, 1.0), g.s.vapour / g.vapour * 0.22).reshape([-1]))
  var shade = newSeq[float](ice.len)
  for i, x in ice: shade[i] = round(x * 16) / 16
  g.context.paint(shade, side, 2 * growEdge div 3 + 2, leanOf(g.root))
  g.facts.innerHTML = cstring("<span>step <b>" & $g.s.steps & "</b></span> <span><b>" & $toInt(countNonzero(g.s.attached)) &
    "</b> tiles of crystal</span> <span>all the mass: <b>" & formatFloat(g.s.mass, ffDecimal, 6) & "</b></span>" &
    (if g.s.done: " <span>It has reached the window.</span>" else: ""))

proc restart(g: GrowFigure) =
  var n = recipe(tries[g.place]).n
  n.rho = g.vapour
  g.s = snowfake(n, growEdge)
  g.running = true
  let r = recipe(tries[g.place])
  g.what.innerHTML = cstring("<b>" & r.title & "</b><small>vapour " & formatFloat(g.vapour, ffDecimal, 2) &
    (if abs(g.vapour - r.n.rho) < 0.001: ", as in the paper" else: ", the paper has " & formatFloat(r.n.rho, ffDecimal, 2)) & "</small>")
  g.show()

proc tick(g: GrowFigure) =
  if not g.running: return
  let start = now()
  while now() - start < 40 and not g.s.done:
    for i in 1 .. 4: g.s.grow()
  if g.s.done or g.s.steps >= 60000: g.running = false
  g.show()

proc wire(g: GrowFigure; b: Element; what: string) =
  ## What a button does: another recipe, or more or less vapour, and the crystal starts again.
  b.addEventListener("click", proc (ev: Event) =
    case what
    of "before", "next":
      g.place = (g.place + (if what == "next": 1 else: tries.len - 1)) mod tries.len
      g.vapour = recipe(tries[g.place]).n.rho
    of "less": g.vapour = max(0.2, g.vapour - 0.02)
    of "more": g.vapour = min(0.9, g.vapour + 0.02)
    else: discard
    g.restart())

proc growFigure(root: Element) =
  let g = GrowFigure(root: root, place: 0, vapour: recipe(tries[0]).n.rho)
  root.innerHTML = cstring("<canvas class=\"app-sky\" role=\"img\" aria-label=\"A crystal growing in vapour\"></canvas>" &
    "<p class=\"app-note\">Pale is crystal, paler where it is thicker. The grey around it is vapour: it gets dark where the crystal has taken it.</p>" &
    "<div class=\"app-axes\"><div class=\"app-axis app-buttons\"><span class=\"app-axis-name\" data-part=\"what\"></span>" &
    "<button type=\"button\" class=\"app-step\" data-do=\"before\" aria-label=\"The recipe before\">◀</button>" &
    "<button type=\"button\" class=\"app-step\" data-do=\"next\" aria-label=\"The next recipe\">▶</button></div>" &
    "<div class=\"app-axis app-buttons\"><span class=\"app-axis-name\">vapour<small>how damp the air is at the start</small></span>" &
    "<button type=\"button\" class=\"app-step\" data-do=\"less\" aria-label=\"Less vapour\">−</button>" &
    "<button type=\"button\" class=\"app-step\" data-do=\"more\" aria-label=\"More vapour\">+</button></div></div>" &
    "<p class=\"app-facts\" aria-live=\"off\"></p>")
  g.context = canvasOf(root)
  g.facts = root.querySelector(".app-facts")
  g.what = root.querySelector("[data-part=\"what\"]")
  for button in root.querySelectorAll("button"): g.wire(button, $button.getAttribute("data-do"))
  g.restart()
  painters.add (root.closest("figure"), proc () = g.show())
  discard window.setInterval(proc () = g.tick(), 60)

# ---- a small floor: a tile and its six neighbours

const floorEdge = 2

proc floorFigure(root: Element) =
  var (row, col) = (0, 0)
  root.innerHTML = "<div class=\"app-drawing\"></div><p class=\"app-note\">Press a tile. It turns dark, and the six tiles the code calls its " &
    "neighbours turn pale. Each tile says where it is in the array: its row, then its column.</p><p class=\"app-facts\" aria-live=\"off\"></p>"
  let (drawing, facts) = (root.querySelector(".app-drawing"), root.querySelector(".app-facts"))
  proc show() =
    drawing.innerHTML = cstring(floorSvg([("", neighbourTiles(floorEdge, row, col))], 44, floorEdge, "A floor of 25 tiles, one of them chosen", leanOf(root)))
    let onEdge = max(abs(row), abs(col)) == floorEdge
    facts.innerHTML = cstring("<span>the tile at <b>" & $(row + floorEdge) & "," & $(col + floorEdge) & "</b></span>" &
      (if onEdge: " <span>It is at the edge, so some of its neighbours are on the other side: the floor goes around, as <b>roll</b> does.</span>" else: ""))
  drawing.addEventListener("click", proc (ev: Event) =
    let tile = ev.targetOf.closest("g.tile")
    if tile.isNil: return
    (row, col) = (parseInt($tile.getAttribute("data-r")), parseInt($tile.getAttribute("data-c")))
    show())
  show()

# ---- a small floor of Reiter's model, one step at a time, with noise

const noises = [(0.0, "no noise"), (0.1, "a little noise"), (0.3, "a lot of noise")]

type SmallFigure = ref object
  root, drawing, facts, drops, playButton: Element
  r: Reiter
  noise, coins: int
  playing: bool
  began: float                                   ## when the water of this step began to move
  giving: seq[tuple[row, col: int; water: float]]  ## the tiles of free air, which give water away

const six = [(0, 1), (0, -1), (1, 0), (-1, 0), (1, -1), (-1, 1)]     ## the neighbours of a tile

proc show(g: SmallFigure) =
  let tiles = waterTiles(g.r)
  g.drawing.innerHTML = cstring(floorSvg([("", tiles)], 36, g.r.edge, "A small floor of Reiter's model, with the water of each tile", leanOf(g.root)))
  g.facts.innerHTML = cstring("<span>step <b>" & $g.r.steps & "</b></span> <span><b>" & $toInt(countNonzero(g.r.ice and g.r.far <= g.r.edge)) &
    "</b> tiles of ice</span> <span>" & noises[g.noise][1] & (if g.noise > 0: ", coins number <b>" & $g.coins & "</b>" else: "") & "</span>")
  let water = toFloats(g.r.water.reshape([-1]))
  let side = 2 * g.r.edge + 1
  g.giving.setLen 0
  for t in tiles:
    if t.class == "tile-air" and not t.ghost: g.giving.add (t.row, t.col, water[(t.row + g.r.edge) * side + t.col + g.r.edge])
  let floor = g.drawing.querySelector("svg.floor > g")
  floor.insertAdjacentHTML("beforeend", "<path class=\"tile-drops\" d=\"\"/>")
  g.drops = floor.querySelector(".tile-drops")

proc full(g: SmallFigure): bool = reach(g.r.ice, g.r.far) >= g.r.edge - 1 or g.r.steps >= 60
  ## Whether there is hardly any air left to watch.

proc dropsAt(g: SmallFigure; part: float): string =
  ## The water on its way: from each tile of free air a drop goes to each of its six neighbours. A drop is a small square on its tip.
  let (pitch, lean) = (36.0, leanOf(g.root))
  let way = part * part * (3.0 - 2.0 * part)
  let grown = pow(sin(PI * part), 0.4)
  for t in g.giving:
    let a = centre(t.row, t.col, pitch, lean)
    let r = 4.0 * sqrt(t.water / g.r.beta) * grown
    for (down, right) in six:
      let (row, col) = (t.row + down, t.col + right)
      if max([abs(row), abs(col), abs(row + col)]) > g.r.edge: continue
      let b = centre(row, col, pitch, lean)
      result.add "M" & formatFloat(a.x + (b.x - a.x) * way, ffDecimal, 1) & " " & formatFloat(a.y + (b.y - a.y) * way - r, ffDecimal, 1)
      let s = formatFloat(r, ffDecimal, 1)
      result.add "l" & s & " " & s & "l-" & s & " " & s & "l-" & s & " -" & s & "z"

proc stop(g: SmallFigure) =
  g.playing = false
  g.playButton.innerHTML = cstring(playName(false))
  g.drawing.classList.remove("app-flowing")
  g.drops.setAttribute("d", "")

proc play(g: SmallFigure) =
  ## Step after step by itself: the water goes over, then the tiles say what they hold now. Slowly until the first tiles freeze.
  if g.full: g.r = after(0, noises[g.noise][0], g.coins)
  g.show()
  g.playing = true
  g.playButton.innerHTML = cstring(playName(true))
  if not calm(): g.drawing.classList.add("app-flowing")
  g.began = now()
  var arrived = false                            # whether the water of this step has reached the neighbours
  proc frame(time: float) =
    if not g.playing: return
    let part = (now() - g.began) / (if g.r.steps < 5: 1500.0 else: 650.0)
    if part < 1.0:
      if not calm(): g.drops.setAttribute("d", cstring(g.dropsAt(part)))
    elif not arrived:
      arrived = true
      g.r.grow()
      g.show()
      g.drawing.classList.remove("app-flowing")
    elif part >= 1.3:                            # after a moment to read the new numbers
      if g.full:
        g.stop()
        return
      arrived = false
      g.began = now()
      if not calm(): g.drawing.classList.add("app-flowing")
    discard window.requestAnimationFrame(frame)
  discard window.requestAnimationFrame(frame)

proc restart(g: SmallFigure) =
  g.r = after(0, noises[g.noise][0], g.coins)
  g.show()

proc wire(g: SmallFigure; b: Element; what: string) =
  b.addEventListener("click", proc (ev: Event) =
    let wasPlaying = g.playing
    if wasPlaying: g.stop()
    case what
    of "play":
      if not wasPlaying:
        g.play()
        return
    of "step": g.r.grow()
    of "again": g.r = after(0, noises[g.noise][0], g.coins)
    of "coins":
      inc g.coins
      g.r = after(0, noises[g.noise][0], g.coins)
    else:
      g.noise = parseInt(what)
      g.root.choose("noise", what)
      g.r = after(0, noises[g.noise][0], g.coins)
    g.show())

proc smallFigure(root: Element) =
  let g = SmallFigure(root: root, noise: 0, coins: 1)
  var html = "<div class=\"app-drawing\"></div><p class=\"app-note\">Every tile shows its water. Dark is ice (1 or more), pale are the tiles that touch ice " &
    "and keep their water, the rest is free air. The drops are the half of its water that it gives to its neighbours.</p><div class=\"app-buttons\">" &
    "<button type=\"button\" data-do=\"play\">" & playName(false) & "</button><button type=\"button\" data-do=\"step\">one step</button>" &
    "<button type=\"button\" class=\"app-back\" data-do=\"again\">start again</button></div>"
  var names: seq[(string, string)]
  for i, (sigma, name) in noises: names.add ($i, name)
  html.add choice("noise", names, "0") & "<div class=\"app-buttons\"><button type=\"button\" class=\"app-back\" data-do=\"coins\">toss other coins</button></div><p class=\"app-facts\" aria-live=\"off\"></p>"
  root.innerHTML = cstring(html)
  g.drawing = root.querySelector(".app-drawing")
  g.facts = root.querySelector(".app-facts")
  g.playButton = root.querySelector("[data-do=\"play\"]")
  for button in root.querySelectorAll("button"): g.wire(button, $button.getAttribute(if button.hasAttribute("data-do"): cstring"data-do" else: cstring"data-noise"))
  g.restart()

# ---- the crystal of a text, over the weather that the text draws

type WeatherFigure = ref object
  root, drawing, facts: Element
  text: string
  f: Flake
  running: bool

proc cut(s: cstring; n: int): cstring {.importjs: "Array.from(#).slice(0, #).join('')".}
proc wordsOf(e: Element): cstring {.importjs: "#.value".}
proc write(e: Element; words: cstring) {.importjs: "#.value = #".}

func safe(text: string): string = text.multiReplace(("&", "&amp;"), ("<", "&lt;"), (">", "&gt;"), ("\"", "&quot;"), ("'", "&#39;"))

proc show(g: WeatherFigure) =
  g.drawing.innerHTML = cstring(weatherDrawing(g.f, "A snow crystal over the twelve rings of its weather, and the numbers of each"))
  g.facts.innerHTML = cstring("<span>the text <b>" & safe(g.text) & "</b></span> <span>its seed <b>" & $seedOf(g.text) & "</b></span> <span>step <b>" & $g.f.steps & "</b></span> <span>" &
    (if g.f.done: "the crystal is done" else: "weather <b>" & $(g.f.kindOf + 1) & "</b> of " & $kinds) & "</span>")

proc start(g: WeatherFigure; text: string) =
  if text.len == 0: return
  g.text = text
  g.f = seedIn(weatherOf(text))
  g.running = true
  g.show()

proc tick(g: WeatherFigure) =
  if not g.running: return
  let began = now()
  var steps = 0
  while not g.f.done and steps < 5 and now() - began < 35:
    g.f.grow()
    inc steps
  if g.f.done: g.running = false
  if g.f.done or not calm(): g.show()

func otherLetter(text: string): string =
  ## The text with its last letter changed to the next of the alphabet.
  result = text
  if text.len > 0 and text[^1] in {'a' .. 'y', 'A' .. 'Y', '0' .. '8'}: result[^1] = succ(text[^1])
  else: result.add 'a'

proc weatherFigure(root: Element) =
  let g = WeatherFigure(root: root)
  root.innerHTML = cstring("<form class=\"app-buttons\"><span class=\"app-field\"><input class=\"app-name\" type=\"text\" maxlength=\"24\" value=\"narry\" aria-label=\"Any text\" autocomplete=\"off\" enterkeyhint=\"go\"></span>" &
    "<button type=\"submit\">grow</button><button type=\"button\" class=\"app-back\" data-do=\"letter\">change one letter</button></form>" &
    "<div class=\"app-drawing\"></div><p class=\"app-facts\" aria-live=\"off\"></p>")
  g.drawing = root.querySelector(".app-drawing")
  g.facts = root.querySelector(".app-facts")
  let field = root.querySelector(".app-name")
  proc written(): string = ($cut(field.wordsOf, 24)).strip
  root.querySelector("form").addEventListener("submit", proc (ev: Event) =
    ev.preventDefault()
    g.start(written()))
  root.querySelector("[data-do=\"letter\"]").addEventListener("click", proc (ev: Event) =
    field.write(cstring(otherLetter(written())))
    g.start(written()))
  g.start("narry")
  while not g.f.done and g.f.steps < 200: g.f.grow()    # it opens with a crystal that is already on its way
  g.running = false
  g.show()
  discard window.setInterval(proc () = g.tick(), 60)

proc main() =
  for root in document.querySelectorAll(".app[data-app=\"floor\"]"): floorFigure(root)
  for root in document.querySelectorAll(".app[data-app=\"small\"]"): smallFigure(root)
  for root in document.querySelectorAll(".app[data-app=\"rule\"]"): ruleFigure(root)
  for root in document.querySelectorAll(".app[data-app=\"weather\"]"): weatherFigure(root)
  for root in document.querySelectorAll(".app[data-app=\"grow\"]"): growFigure(root)
  for figure in document.querySelectorAll("figure"):       # every figure with a floor in it gets the button
    if not figure.querySelector("svg.floor:not(.still), .snow-floor, .app-sky, .app[data-app=\"floor\"], .app[data-app=\"small\"]").isNil: leanButton(figure)

# the script comes after the figures in the page, so they are there already
when isMainModule: main()
