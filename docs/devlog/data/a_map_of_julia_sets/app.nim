## The explorer of the post *A map of Julia sets, and how deep it goes*, compiled with `nim js` when the page is built. Two views of the
## plane: the map, whose middle is c, and the Julia set of that c. Each shows at once the latest picture it has, moved to where it belongs,
## then a quick picture, and when nothing has moved for a moment a fine one.
import std/[asyncjs, dom, jsffi, math, strformat, strutils, sugar]
import digits, deep, colours, engine, fingers, panel, ends

type View = ref object
  julia: bool
  holder, canvas: Element
  x, y: Long
  width: float
  picture: Picture
  stamp: int              ## goes up with every change
  boost: float            ## how many more turns than usual this place needs
  coarse: float           ## how many pixels of the canvas a pixel of the quick picture is wide

proc clientWide(e: Element): float {.importjs: "#.clientWidth".}
proc clientHigh(e: Element): float {.importjs: "#.clientHeight".}
proc density(): float {.importjs: "(window.devicePixelRatio || 1)".}
proc size(canvas: Element; w, h: int) {.importjs: "((c, w, h) => { if (c.width !== w || c.height !== h) { c.width = w; c.height = h; } })(#, #, #)".}
proc closest(e: Element; what: cstring): Element {.importjs: "#.closest(#)".}
proc toggle(e: Element; name: cstring; on: bool) {.importjs: "#.classList.toggle(#, #)".}
proc onFrame(f: proc ()) {.importjs: "requestAnimationFrame(#)".}
proc onResize(e: Element; f: proc ()) {.importjs: "((e, f) => new ResizeObserver(f).observe(e))(#, #)".}
proc seenOnce(e: Element; f: proc ()) {.importjs: "((e, f) => new IntersectionObserver((a, o) => { if (a.some(x => x.isIntersecting)) { o.disconnect(); f(); } }, {rootMargin: '300px'}).observe(e))(#, #)".}
proc calm(): bool {.importjs: "matchMedia('(prefers-reduced-motion: reduce)').matches".}
proc copyText(s: cstring; done: proc ()) {.importjs: "navigator.clipboard.writeText(#).then(#)".}
proc address(): cstring {.importjs: "(location.origin + location.pathname)".}
proc hash(): cstring {.importjs: "decodeURIComponent(location.hash)".}
proc intoView(e: Element) {.importjs: "#.scrollIntoView({block: 'start'})".}
proc onKey(f: proc (key: cstring)) {.importjs: "document.addEventListener('keydown', e => (#)(e.key))".}
proc lockPage(on: bool) {.importjs: "(document.documentElement.style.overflow = # ? 'hidden' : '')".}
proc empty(root: Element; html: cstring): Element {.importjs: "((r, h) => { const n = r.cloneNode(false); n.innerHTML = h; r.replaceWith(n); return n; })(#, #)".}

proc explorer(root: Element; e: Engine) =
  let views = root.querySelector(".app-two-views")
  let atlas = root.querySelector(".app-atlas")
  let hint = root.querySelector(".app-drag")
  let map = View(holder: root.querySelector(".app-map"), boost: 1.0, coarse: 3.0)
  let set = View(julia: true, holder: root.querySelector(".app-julia"), boost: 1.0, coarse: 3.0)
  var awake, full, swapped, same, showPath = false
  var which = 1
  var fromZero = Path(x: @[0.0], y: @[0.0])
  var pathStamp = -1
  var pathLimit = 0
  var changedAt = 0.0
  var working, drawing = false
  var flight = 0                    # a new flight, or a finger, ends the one before

  proc find(what: string): Element = root.querySelector(cstring(what))

  for v in [map, set]:
    v.canvas = document.createElement("canvas")
    v.canvas.setAttribute("role", "img")
    v.canvas.setAttribute("aria-label", if v.julia: cstring"The Julia set of the point in the middle of the map" else: cstring"The Mandelbrot set, as a map")
    let still = v.holder.querySelector("[data-still]")
    still.innerHTML = ""
    still.appendChild(v.canvas)

  proc measure(v: View) =
    ## The canvas has the pixels of the screen, within reason.
    let (w, h) = (max(v.canvas.clientWide, 40.0), max(v.canvas.clientHigh, 40.0))
    let most = (if e.onGpu: 1.1e6 else: 9e4)
    let k = min(density(), sqrt(most / (w * h)))
    v.canvas.size(int(w * k), int(h * k))
  proc pixel(v: View): float = v.width / float(v.canvas.wideOf)
  proc limit(v: View): int =
    ## Turns for a picture: more when it is closer, and as many more as the last one asked for.
    int(min((260.0 + 90.0 * log2(max(4.0 / v.width, 1.0))) * v.boost, if e.onGpu: 60000.0 else: 5000.0))

  proc followC() =
    let need = max(map.limit, set.limit)
    if pathStamp != map.stamp or pathLimit < need:
      fromZero = follow(long(0.0), long(0.0), map.x, map.y, need)
      pathStamp = map.stamp
      pathLimit = need

  proc drawPath() =
    ## The first turns of the path from 0, over the Julia set.
    let place = find("[data-path]")
    if not showPath:
      place.innerHTML = ""
      return
    let k = 100.0 / set.width
    let high = 100.0 * set.canvas.clientHigh / max(set.canvas.clientWide, 1.0)
    let (mx, my) = (toFloat(set.x), toFloat(set.y))
    var line, dots = ""
    for i in 0 ..< min(fromZero.x.len, 90):
      let (px, py) = (50.0 + (fromZero.x[i] - mx) * k, high / 2.0 - (fromZero.y[i] - my) * k)
      if abs(px) > 2000.0 or abs(py) > 2000.0: break
      line.add &"{px:.2f},{py:.2f} "
      dots.add &"<circle cx=\"{px:.2f}\" cy=\"{py:.2f}\" r=\"" & (if i == 0: "1.9" else: "1.1") & "\"/>"
    place.innerHTML = cstring(&"<svg viewBox=\"0 0 100 {high:.2f}\"><polyline points=\"{line}\"/>{dots}</svg>")

  proc say() =
    find("[data-facts]").innerHTML = cstring(facts(map.x, map.y, map.width, map.pixel, fromZero, pathLimit))

  proc draw() =
    ## At the next frame, once however often it is asked.
    if drawing: return
    drawing = true
    onFrame(proc () =
      drawing = false
      if e.lost: return
      for v in [map, set]:
        if v.picture != nil: e.paint(v.canvas, v.picture, v.x, v.y, v.width, which))

  proc idle(): bool = now() - changedAt > 140.0

  proc make(v: View; fine: bool) {.async.} =
    ## One picture of a view as it is now.
    let stamp = v.stamp
    followC()
    let k = (if fine: 1.0 else: v.coarse)
    let wide = max(int(ceil(float(v.canvas.wideOf) / k)), 24)
    let high = max(int(ceil(float(wide) * v.canvas.clientHigh / max(v.canvas.clientWide, 1.0))), 24)
    let turns = v.limit
    var p: Paths
    if v.julia and (toFloat(v.x) != 0.0 or toFloat(v.y) != 0.0): p = paths(follow(v.x, v.y, map.x, map.y, turns), fromZero)
    else: p = paths(fromZero)
    let start = now()
    let made = await e.see(p, v.julia, v.x, v.y, wide, high, v.width / float(wide), turns, proc (): bool = not fine or v.stamp == stamp)
    if made == nil: return
    if not fine:
      # a quick picture should take about 25 thousandths of a second: larger or smaller pixels for the next one
      v.coarse = min(max(v.coarse * sqrt(min(max((now() - start) / 25.0, 0.5), 2.0)), 2.0), if e.onGpu: 6.0 else: 8.0)
    made.stamp = stamp
    made.fine = fine
    v.picture.forget
    v.picture = made
    if fine:
      if made.late > 0.0015 and turns < (if e.onGpu: 60000 else: 5000):
        v.boost = v.boost * 2.0           # points were still leaving when we stopped: look longer
        v.picture.fine = false
      elif made.later < 0.00002 and v.boost > 0.6: v.boost = v.boost * 0.5
    draw()

  proc work() {.async.} =
    if working: return
    working = true
    while not e.lost:
      var done = true
      for v in [map, set]:
        if v.picture == nil or v.picture.stamp != v.stamp:
          done = false
          await make(v, false)
      if done:
        for v in (if swapped: [set, map] else: [map, set]):
          if not v.picture.fine:
            done = false
            if idle(): await make(v, true)
            else: await sleep(30)
            break
      if done: break
    working = false

  proc changed(v: View) =
    inc v.stamp
    if not v.julia:
      inc set.stamp
      if same:
        set.x = map.x
        set.y = map.y
        set.width = map.width
    changedAt = now()
    followC()
    say()
    if showPath: drawPath()
    draw()
    discard work()

  proc move(v: View; m: Move) =
    let v = (if v.julia and same: map else: v)
    let width = min(max(v.width * m.zoom, deepest), 8.0)
    let zoom = width / v.width
    # what the limits took from the zoom is taken from the shift as well
    let part = (if abs(m.zoom - 1.0) < 1e-12: 1.0 else: (1.0 - zoom) / (1.0 - m.zoom))
    v.x = v.x + long(m.right * part * v.width)
    v.y = v.y + long(m.up * part * v.width)
    if abs(toFloat(v.x)) > 3.0: v.x = long(if v.x.neg: -3.0 else: 3.0)
    if abs(toFloat(v.y)) > 3.0: v.y = long(if v.y.neg: -3.0 else: 3.0)
    v.width = width
    changed(v)

  proc big(): View = (if swapped: set else: map)

  proc mark(name: string; on: bool) =
    let b = find("[data-do=" & name & "]")
    b.setAttribute("class", if on: cstring"app-on" else: cstring"")
    b.setAttribute("aria-pressed", if on: cstring"true" else: cstring"false")

  proc wake() =
    awake = true
    hint.setAttribute("hidden", "")
    views.toggle("awake", true)

  proc swap(to: bool) =
    swapped = to
    views.toggle("swapped", swapped)
  proc wholeJulia() =
    set.x = long(0.0)
    set.y = long(0.0)
    set.width = 3.3
    set.boost = 1.0
  proc together(on: bool) =
    same = on
    mark("same", same)
    if not on: wholeJulia()

  proc fly(to: Spot) {.async.} =
    ## Sets the middle and comes closer, ten times in about a second, so that the way there is seen.
    inc flight
    let mine = flight
    find("[data-note]").innerHTML = cstring(to.about)
    if to.same != same: together(to.same)
    if not to.same: wholeJulia()
    swap(to.julia)
    map.x = parseLong(to.x)
    map.y = parseLong(to.y)
    map.boost = 1.0
    if calm() or (not e.onGpu and to.width < 1e-6):
      map.width = to.width
      changed(map)
      return
    map.width = whole.width
    var before = now()
    while mine == flight and map.width > to.width:
      let t = min((now() - before) / 1000.0, 0.1)
      before = now()
      map.width = max(map.width * exp(-2.4 * t), to.width)
      changed(map)
      await sleep(12)

  proc hold(by: float) =
    ## Comes closer, or goes farther, as long as the button is held.
    inc flight
    let mine = flight
    var before = now()
    proc go() =
      if mine != flight: return
      let t = min((now() - before) / 1000.0, 0.1)
      before = now()
      move(big(), Move(zoom: exp(by * t)))
      onFrame(go)
    go()

  proc fullScreen(on: bool) =
    full = on
    atlas.toggle("full", full)
    lockPage(full)
    find("[data-do=full]").innerHTML = (if full: cstring"Close" else: cstring"Full screen")
    if full: wake()

  proc inCorner(right, up: float): bool =
    ## Whether a place on the big picture, in widths from its middle, is under the small one.
    let small = (if swapped: map else: set).holder
    let wide = views.clientWide
    right * wide > wide / 2.0 - small.clientWide - 12.0 and up * wide < -views.clientHigh / 2.0 + small.clientHigh + 12.0

  # in the page all fingers move the big picture, wherever they are; on the whole screen each picture has its own
  views.fingers(proc (m: Move) =
      inc flight
      big().move(m)
    , rested = proc () = discard work()
    , tapped = proc (right, up: float) =
      if not awake: wake()
      elif inCorner(right, up): swap(not swapped)
    , awake = proc (): bool = awake and not full)
  for v in [map, set]:
    capture v:
      v.canvas.fingers(proc (m: Move) =
          inc flight
          v.move(m)
        , rested = proc () = discard work()
        , awake = proc (): bool = full
        , wheel = proc (): bool = full)

  for (name, by) in [("closer", -1.7), ("farther", 1.7)]:
    let b = find("[data-do=" & name & "]")
    capture by, name:
      var held = 0.0
      b.addEventListener("pointerdown", proc (ev: Event) =
        held = now()
        hold(by))
      for ending in ["pointerup", "pointercancel", "pointerleave"]:
        b.addEventListener(cstring(ending), proc (ev: Event) = (if held > 0.0: inc flight))
      b.addEventListener("click", proc (ev: Event) =
        # a short press, or the keyboard: one step
        if now() - held < 250.0 or held == 0.0: move(big(), Move(zoom: exp(by * 0.45))))

  root.addEventListener("click", proc (ev: Event) =
    let b = Element(ev.target).closest("button")
    if b == nil: return
    let place = b.getAttribute("data-place")
    if place != nil:
      wake()
      discard fly(places[parseInt($place)])
      return
    case $b.getAttribute("data-do")
    of "swap": swap(not swapped)
    of "full": fullScreen(not full)
    of "home":
      inc flight
      find("[data-note]").innerHTML = ""
      together(false)
      swap(false)
      map.x = parseLong(whole.x)
      map.y = parseLong(whole.y)
      map.width = whole.width
      map.boost = 1.0
      changed(map)
    of "path":
      showPath = not showPath
      mark("path", showPath)
      drawPath()
    of "same":
      together(not same)
      changed(map)
    of "colours":
      which = (which + 1) mod paletteNames.len
      b.innerHTML = cstring("Colours: " & paletteNames[which])
      draw()
    of "copy":
      let digitsNeeded = min(max(int(ceil(-log10(map.width))) + 5, 6), 46)
      copyText(cstring(&"{address()}#at={map.x.text(digitsNeeded)},{map.y.text(digitsNeeded)},{map.width:.4e},{ord(same)}"), proc () =
        b.innerHTML = "Copied"
        discard window.setTimeout(proc () = b.innerHTML = "Copy a link", 1500))
    else: discard)

  onKey(proc (key: cstring) = (if full and key == "Escape": fullScreen(false)))

  # where to begin: the whole map, or what a link says
  wholeJulia()
  map.x = parseLong(whole.x)
  map.y = parseLong(whole.y)
  map.width = whole.width
  let asked = ($hash()).split('=')
  if asked.len == 2 and asked[0] == "#at":
    let parts = asked[1].split(',')
    if parts.len >= 3:
      try:
        map.width = min(max(parseFloat(parts[2]), deepest), 8.0)
        map.x = parseLong(parts[0])
        map.y = parseLong(parts[1])
        if parts.len > 3 and parts[3] == "1": together(true)
        root.intoView
      except ValueError: discard
  find("[data-gpu]").innerHTML = (if e.onGpu: cstring"" else: cstring"This browser gives a page no GPU, so the pictures are coarser and slower. Safari has WebGPU from version 26, and Chrome on most devices.")
  for v in [map, set]:
    v.measure
    capture v: v.canvas.onResize(proc () =
      let before = v.canvas.wideOf
      v.measure
      if v.canvas.wideOf != before or v.stamp == 0: changed(v))
  changed(map)

proc start(turn: int; html: cstring) {.async.} =
  ## If the browser takes the GPU back, the explorer starts again, at most three times.
  let root = document.querySelector(".app[data-app=\"atlas\"]")
  if root == nil: return
  let fresh = root.empty(html)
  let e = await openEngine(proc () = (if turn < 3: discard start(turn + 1, html)))
  explorer(fresh, e)

proc valueOf(e: Element): int {.importjs: "(+#.value)".}
proc show(canvas: Element; bytes: JsObject; side: int) {.importjs: "#.getContext('2d').putImageData(new ImageData(#, #), 0, 0)".}

proc endsFigure(root: Element) =
  ## Three small pictures of one place, worked out in the page at each step of the slider.
  let input = root.querySelector("input")
  var canvases: array[3, Element]
  for way in 0 .. 2:
    canvases[way] = document.createElement("canvas")
    canvases[way].size(side, side)
    let place = root.querySelector(cstring("[data-way=\"" & $way & "\"]"))
    place.innerHTML = ""
    place.appendChild(canvases[way])
  var waiting = false
  proc draw() =
    waiting = false
    let k = input.valueOf
    root.querySelector("[data-facts]").innerHTML = cstring(endsFacts(k))
    for way in 0 .. 2:
      let bytes = newBytes(4 * side * side)
      for j in 0 ..< side:
        for i in 0 ..< side:
          let c = pixelOf(way, i, j, widthAt(k))
          for p in 0 .. 2: bytes.put(4 * (j * side + i) + p, c[p] * 255.0)
          bytes.put(4 * (j * side + i) + 3, 255.0)
      canvases[way].show(bytes, side)
      root.querySelector(cstring("[data-label=\"" & $way & "\"]")).innerHTML = cstring(endsLabel(way, k))
  root.addEventListener("input", proc (ev: Event) =
    if not waiting:
      waiting = true
      onFrame(draw))
  draw()

for ends in document.querySelectorAll(".app[data-app=\"ends\"]"): endsFigure(ends)
let root = document.querySelector(".app[data-app=\"atlas\"]")
if root != nil: root.seenOnce(proc () = discard start(0, root.innerHTML))
