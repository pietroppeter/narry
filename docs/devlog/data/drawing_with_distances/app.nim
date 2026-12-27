## The four figures to touch of the post *Drawing with distances*, compiled with `nim js` when the page is built. The landscape is
## land.wgsl, painted by the reader's GPU, and only when something changed. The flat figures are figures.nim, with narry in the page.
import std/[asyncjs, dom, jsffi, strutils, importutils, sugar]
import narry
import figures
import ../what_is_a_shader/gpu

const land = staticRead("land.wgsl")

proc closest(e: Element; what: cstring): Element {.importjs: "#.closest(#)".}
proc valueOf(e: Element): int {.importjs: "(+#.value)".}
proc setValue(e: Element; x: int) {.importjs: "#.value = #".}
proc now(): float {.importjs: "performance.now(@)".}
proc capture(e: Element; ev: Event) {.importjs: "#.setPointerCapture(#.pointerId)".}
proc xOfPointer(ev: Event): float {.importjs: "#.clientX".}
proc xIn(e: Element; ev: Event; wide: float): float {.importjs: "((e, v, w) => { const r = e.getBoundingClientRect(); return (v.clientX - r.left) / r.width * w; })(#, #, #)".}
proc yIn(e: Element; ev: Event; high: float): float {.importjs: "((e, v, h) => { const r = e.getBoundingClientRect(); return (v.clientY - r.top) / r.height * h; })(#, #, #)".}
proc screenWide(canvas: Element): int {.importjs: "((c) => Math.round(c.clientWidth * (window.devicePixelRatio || 1)))(#)".}
proc size(canvas: Element; w, h: int) {.importjs: "((c, w, h) => { if (c.width !== w || c.height !== h) { c.width = w; c.height = h; } })(#, #, #)".}
proc whenDone(d: JsObject): Future[void] {.importjs: "#.queue.onSubmittedWorkDone()".}

proc seenOnce(e: Element; f: proc ()) {.importjs: "((e, f) => new IntersectionObserver((a, o) => { if (a.some(x => x.isIntersecting)) { o.disconnect(); f(); } }, {rootMargin: '200px'}).observe(e))(#, #)".}

proc press(root: Element; on: int) =
  ## Marks the button that is on, or none for -1.
  for b in root.querySelectorAll("[data-choose]"):
    let mine = parseInt($b.getAttribute("data-choose")) == on
    b.setAttribute("class", if mine: cstring"app-on" else: cstring"")
    b.setAttribute("aria-pressed", if mine: cstring"true" else: cstring"false")

proc dragged(on, hint: Element; start, move: proc (ev: Event)) =
  ## Follows a finger or a mouse that went down on `on`. The words that say so go away at the first drag.
  var held = false
  on.addEventListener("pointerdown", proc (ev: Event) =
    held = true
    on.capture(ev)
    start(ev))
  on.addEventListener("pointermove", proc (ev: Event) =
    if held:
      hint.setAttribute("hidden", "")
      move(ev))
  for name in ["pointerup", "pointercancel"]:
    on.addEventListener(cstring(name), proc (ev: Event) = held = false)

# ------------------------------------------------------------------------------------------------ the flat figures

proc planeFigure(root: Element) =
  var shape = shCircle
  var (x, y) = (0.55, 0.45)
  let input = root.querySelector("input")
  let svg = root.querySelector(".app-photo svg")
  proc soft(): float = float(input.valueOf) / 100.0
  proc point() =
    root.querySelector("[data-point]").innerHTML = cstring(pointOf(shape, soft(), x, y))
    root.querySelector("[data-facts]").innerHTML = cstring(pointFacts(shape, soft(), x, y))
  proc map() =
    root.querySelector("[data-map]").innerHTML = cstring(mapOf(shape, soft()))
    root.querySelector("[data-note]").innerHTML = cstring(shapeNote(shape))
    root.querySelector("[data-now]").innerHTML = cstring(softly(input.valueOf))
    root.press(ord(shape))
    point()
  proc move(ev: Event) =
    x = min(max(svg.xIn(ev, wide) / unit - 1.5, -1.45), 1.45)
    y = min(max(1.0 - svg.yIn(ev, high) / unit, -0.95), 0.95)
    point()
  dragged(svg, root.querySelector(".app-drag"), move, move)
  root.addEventListener("input", proc (ev: Event) =
    shape = shSoft              # the slider is about the soft join, so moving it shows one
    map())
  root.addEventListener("click", proc (ev: Event) =
    let b = Element(ev.target).closest("[data-choose]")
    if b != nil:
      shape = Shape(parseInt($b.getAttribute("data-choose")))
      map())

proc walkFigure(root: Element) =
  var angle = 0.06
  let input = root.querySelector("input")
  let side = root.querySelector("[data-side]")
  proc show() =
    side.innerHTML = cstring(walkDrawing(angle, input.valueOf))
    root.querySelector("[data-facts]").innerHTML = cstring(walkFacts(angle, input.valueOf))
    root.querySelector("[data-now]").innerHTML = cstring($input.valueOf)
  proc move(ev: Event) =
    angle = aimAt(side.xIn(ev, wide), side.yIn(ev, sideHigh))
    show()
  dragged(side, root.querySelector(".app-drag"), move, move)
  root.addEventListener("input", proc (ev: Event) = show())

# ------------------------------------------------------------------------------------------------- the landscape

const noGpu = "This browser gives a page no GPU, so this is a still picture. Safari has WebGPU from version 26, and Chrome on most devices."

proc landFigure(root: Element; g: Gpu; p: Program; ofLayers: bool) =
  let said = root.querySelector("[data-gpu]")
  if g == nil or p.wrong != "":
    said.innerHTML = cstring(if g == nil: noGpu else: "The GPU's compiler said: " & p.wrong)
    root.querySelector(".app-drag").setAttribute("hidden", "")
    root.querySelector("[data-facts]").innerHTML = ""
    return
  privateAccess(Gpu)
  said.innerHTML = ""
  let holder = root.querySelector("[data-still]")
  let input = root.querySelector("input")
  let canvas = document.createElement("canvas")
  canvas.setAttribute("role", "img")
  canvas.setAttribute("aria-label", "A snowman in the snow, a cabin, trees, a lake and mountains")
  canvas.size(480, 320)
  var turn = 0.0
  var layer = (if ofLayers: 4 else: 7)
  var latest = 0
  var busy, again = false

  proc numbers(w, h, rays: int): Floats =
    ## What the page sends for a picture, in the order of `Frame` in land.wgsl.
    result = newFloats(16)
    let steps = (if ofLayers: input.valueOf else: 160)
    let sun = (if ofLayers: 18 else: input.valueOf)
    for i, v in [float(w), float(h), turn, 2.6, float(sun), float(layer), float(steps), 0.25, float(rays)]: result[i] = v

  var moving = ""                 # what the latest picture of a moving scene took

  proc say(rays: int; ms: float; still: bool) =
    ## Two pictures, two times: the quick one that follows a finger, and the fine one that is painted once when it stops.
    let took = "<b>" & (if ms < 9.95: formatFloat(ms, ffDecimal, 1) else: $int(ms + 0.5)) & "</b> ms for <b>" & insertSep($rays, ',') & "</b> rays"
    if not still: moving = took
    root.querySelector("[data-facts]").innerHTML = cstring(paintedIn(moving, if still: took else: "…"))

  proc paint(w, rays: int; still: bool): Future[float] {.async.} =
    let h = w * 2 div 3
    canvas.size(w, h)
    let start = now()
    g.paint(canvas, p, numbers(w, h, rays))
    await g.device.whenDone
    let ms = now() - start
    say(w * h * rays, ms, still)
    return ms

  proc show() {.async.} =
    ## A picture at once, of the size the GPU can follow a finger with, and a finer one when nothing has moved for a moment.
    if g.lost: return
    if busy:
      again = true
      return
    busy = true
    again = true
    var ms = 0.0
    while again:
      again = false
      ms = await paint(480, 1, false)
    busy = false
    inc latest
    let mine = latest
    discard window.setTimeout(proc () =
      if mine == latest and not busy and not g.lost:
        let w = min(canvas.screenWide, 1080)
        # four rays for a pixel, unless that would hold the page up for long
        let cost = ms * float(w * w) / (480.0 * 480.0)
        busy = true
        discard paint(w, (if cost < 150.0 and layer > 2: 4 else: 1), true).then(proc (ms: float) =
          busy = false
          if again: discard show()), 220)

  proc changed() =
    inc latest
    discard show()

  holder.innerHTML = ""
  holder.appendChild(canvas)
  var grabbedAt, turnThen = 0.0
  dragged(canvas, root.querySelector(".app-drag"), proc (ev: Event) =
      grabbedAt = ev.xOfPointer
      turnThen = turn
    , proc (ev: Event) =
      turn = turnThen + (ev.xOfPointer - grabbedAt) / 140.0
      changed())
  root.addEventListener("input", proc (ev: Event) =
    root.querySelector("[data-now]").innerHTML = cstring(if ofLayers: $input.valueOf else: sunWords(input.valueOf))
    if not ofLayers: root.press(-1)
    changed())
  root.addEventListener("click", proc (ev: Event) =
    let b = Element(ev.target).closest("[data-choose]")
    if b != nil:
      let i = parseInt($b.getAttribute("data-choose"))
      if ofLayers:
        layer = i + 1
        root.querySelector("[data-note]").innerHTML = cstring(layers[i][1])
      else:
        input.setValue(suns[i][1])
        root.querySelector("[data-now]").innerHTML = cstring(sunWords(suns[i][1]))
      root.press(i)
      changed())
  changed()

proc empty(root: Element; html: cstring): Element {.importjs: "((r, h) => { const n = r.cloneNode(false); n.innerHTML = h; r.replaceWith(n); return n; })(#, #)".}

proc start(turn: int; panels: seq[(cstring, cstring)]) {.async.} =
  ## Gives the two landscapes to the GPU. If the browser takes it back they start again, at most three times.
  let g = await openGpu()
  if g != nil and turn < 3: g.whenLost(proc () = discard start(turn + 1, panels))
  let p = (if g == nil: Program(nil) else: await g.compile(land))
  for (name, html) in panels:
    let root = document.querySelector(cstring(".app[data-app=\"" & $name & "\"]"))
    if root == nil: continue
    let fresh = root.empty(html)
    capture fresh, name:
      fresh.seenOnce(proc () = landFigure(fresh, g, p, name == cstring"layers"))

for root in document.querySelectorAll(".app[data-app=\"plane\"]"): planeFigure(root)
for root in document.querySelectorAll(".app[data-app=\"walk\"]"): walkFigure(root)
var panels: seq[(cstring, cstring)]
for name in [cstring"land", cstring"layers"]:
  let root = document.querySelector(cstring(".app[data-app=\"" & $name & "\"]"))
  if root != nil: panels.add (name, root.innerHTML)
discard start(0, panels)
