## The two figures to touch of the post *A rainbow from one drop*, compiled with `nim js` when the page is built: one drop with a ray
## to move, and a field with a sun to move. The rays are bent by rainbow.nim, on narry in the browser. The page calls `dropPanel`,
## `skyPanel` and `bowStrip` too, for what is shown before the script runs and for a still figure.
import std/strutils
from std/math import sin, cos, tan, sqrt, PI
import narry
import ../rays_through_a_glass_ball/tracer
import rainbow

proc one(x: float): string = formatFloat(x, ffDecimal, 1)
proc whole(x: float): string = $int(x + 0.5)

# ---- One drop

const redIndex = 1.33141          ## of water at 20 degrees for light of 660 nanometres
const blueIndex = 1.34029         ## and of 440
const red = "rgb(214, 48, 38)"
const blue = "rgb(62, 98, 226)"
const radius = 58.0
const middleX = 214.0

type Traced = object
  ## The corners of a ray's way through the drop, and where it goes on.
  x, y: seq[float]
  toX, toY: float

proc through(height, index: float; bounces: int): Traced {.raises: ArrayError.} =
  let rays = sunlight(asarray([[height]]))
  let drop = Ball(radius: 1.0)
  let m = meet(rays, distance(rays, drop), drop, index, inside = bounces)
  result = Traced(x: @[-5.0], y: @[height])
  let first = toFloats(m.mirrored.start)
  result.x.add first[2]
  result.y.add first[1]
  for leg in m.through:
    let corner = toFloats(leg.start)
    result.x.add corner[2]
    result.y.add corner[1]
  let way = toFloats(m.through[bounces].way)
  result.toX = way[2]
  result.toY = way[1]

proc middleY(bounces: int): float = (if bounces == 1: 72.0 else: 80.0)

proc line(points: seq[(float, float)]; bounces: int; more: string): string =
  var d = ""
  for k, (x, y) in points:
    d.add (if k == 0: "M" else: "L") & one(middleX + radius * x) & " " & one(middleY(bounces) - radius * y)
  "<path d=\"" & d & "\" fill=\"none\" " & more & "/>"

proc entry(percent, bounces: int): float =
  ## Where a ray enters: above the middle for one bounce, below it for two, so that both come down to an eye on the ground.
  let height = float(min(percent, 999)) / 1000.0
  if bounces == 1: height else: -height

proc dropDrawing*(percent, bounces: int): string {.raises: ArrayError.} =
  ## The drop cut in half. `percent` is where the chosen ray enters, in thousandths of the radius from the middle.
  result = "<svg class=\"arr\" xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 340 250\" width=\"340\" role=\"img\" aria-label=\"" &
    "A drop cut in half, light from the sun that enters it from the left, and where it comes out\">" &
    "<circle cx=\"" & one(middleX) & "\" cy=\"" & one(middleY(bounces)) & "\" r=\"" & one(radius) &
    "\" fill=\"var(--secondary-soft)\" stroke=\"var(--neutral-6)\" stroke-width=\"1.5\"/>"
  for k in 0 ..< 25:                       # where the light of the whole drop goes: 25 rays, side by side
    let t = through(entry(20 + 40 * k, bounces), redIndex, bounces)
    let (x, y) = (t.x[^1], t.y[^1])
    result.add line(@[(x, y), (x + 5.0 * t.toX, y + 5.0 * t.toY)], bounces, "stroke=\"var(--neutral-6)\" stroke-width=\"1\" stroke-opacity=\".55\"")
  for (index, colour) in [(blueIndex, blue), (redIndex, red)]:
    let t = through(entry(percent, bounces), index, bounces)
    var points: seq[(float, float)] = @[]
    for k in 0 ..< t.x.len: points.add (t.x[k], t.y[k])
    points.add (t.x[^1] + 5.0 * t.toX, t.y[^1] + 5.0 * t.toY)
    result.add line(points, bounces, "stroke=\"" & colour & "\" stroke-width=\"2.2\" stroke-linejoin=\"round\"")
  let sunY = middleY(bounces) - radius * entry(percent, bounces)
  result.add "<text class=\"lab\" x=\"3\" y=\"" & one(sunY - 5.0) & "\">from the sun →</text>" &
    "<text class=\"lab\" x=\"3\" y=\"245\" stroke=\"var(--surface)\" stroke-width=\"5\" paint-order=\"stroke\">↙ down to an eye on the ground</text></svg>"

proc seen(percent, bounces: int; index: float): float {.raises: ArrayError.} =
  toFloats(seenAt(asarray([[float(min(percent, 999)) / 1000.0]]), index, bounces))[0]

proc turnGraph*(percent, bounces: int): string {.raises: ArrayError.} =
  ## Where in the sky the light of each ray is seen, for all the heights at which it can enter, with a dot on the chosen one.
  let (low, high) = if bounces == 1: (0.0, 50.0) else: (40.0, 180.0)
  proc xOf(p: float): string = one(34.0 + p * 296.0)
  proc yOf(a, low, high: float): string = one(118.0 - (a - low) / (high - low) * 104.0)
  result = "<svg class=\"arr\" xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 340 146\" width=\"340\" role=\"img\" aria-label=\"" &
    "The angle at which the light of each ray is seen: the curve is flat at the rainbow\">"
  for tick in (if bounces == 1: @[0, 10, 20, 30, 40, 50] else: @[40, 80, 120, 160]):
    let y = yOf(float(tick), low, high)
    result.add "<path d=\"M34 " & y & "H330\" stroke=\"var(--line)\" stroke-width=\"1\"/><text class=\"lab\" x=\"29\" y=\"" & y &
      "\" dy=\"3.5\" text-anchor=\"end\">" & $tick & "°</text>"
  let heights = linspace(0.0, 0.9999, 149)
  for (index, colour) in [(blueIndex, blue), (redIndex, red)]:
    var d = ""
    for k, a in toFloats(seenAt(expandDims(heights, 0), index, bounces)):
      d.add (if k == 0: "M" else: "L") & xOf(float(k) * 0.9999 / 148.0) & " " & yOf(a, low, high)
    result.add "<path d=\"" & d & "\" fill=\"none\" stroke=\"" & colour & "\" stroke-width=\"2\"/>" &
      "<circle cx=\"" & xOf(float(percent) / 1000.0) & "\" cy=\"" & yOf(seen(percent, bounces, index), low, high) & "\" r=\"4.5\" fill=\"" & colour & "\"/>"
  result.add "<text class=\"lab\" x=\"34\" y=\"138\">enters at the middle</text><text class=\"lab\" x=\"330\" y=\"138\" text-anchor=\"end\">at the rim</text></svg>"

proc dropFacts*(percent, bounces: int): string {.raises: ArrayError.} =
  "<span>red is seen at <b>" & one(seen(percent, bounces, redIndex)) & "°</b></span><span>blue at <b>" &
    one(seen(percent, bounces, blueIndex)) & "°</b></span><span>from the shadow of your head</span>"

proc dropNote*(percent, bounces: int): string {.raises: ArrayError.} =
  let edge = bow(redIndex, bounces)
  let here = seen(percent, bounces, redIndex)
  if abs(here - edge) < 0.35:
    "Here is the rainbow. Move a little to either side: the angle hardly changes, so the light of many rays goes the same way."
  elif bounces == 1:
    (if percent < 860: "Closer to the rim, the light comes back at a larger angle." else: "Past the turning point: closer to the rim the angle gets smaller again.")
  else:
    (if percent < 950: "Closer to the rim, the light comes back at a smaller angle." else: "Past the turning point: closer to the rim the angle grows again.")

proc whereItEnters(percent: int): string =
  if percent < 15: "through the middle" elif percent > 985: "at the very rim" else: "<b>" & $(percent div 10) & "%</b> of the way to the rim"

proc dropPanel*(percent, bounces: int): string {.raises: ArrayError.} =
  result = "<div class=\"app-buttons app-of\"><span>The light bounces</span>"
  for (k, name) in [(1, "once"), (2, "twice")]:
    result.add "<button type=\"button\" data-bounces=\"" & $k & "\"" & (if k == bounces: " class=\"app-on\" aria-pressed=\"true\"" else: " aria-pressed=\"false\"") &
      ">" & name & "</button>"
  result.add "</div><div class=\"app-drawing\" data-drop>" & dropDrawing(percent, bounces) & "</div>" &
    "<div class=\"app-scale\"><p><b>Where the ray enters the drop</b> <span data-now>" & whereItEnters(percent) & "</span></p>" &
    "<input type=\"range\" min=\"0\" max=\"1000\" step=\"5\" value=\"" & $percent & "\" aria-label=\"Where the ray enters the drop\">" &
    "<p class=\"app-ends\"><span>middle</span><span>rim</span></p></div>" &
    "<p class=\"app-facts\" data-facts>" & dropFacts(percent, bounces) & "</p>" &
    "<p class=\"app-title\">Where each ray is seen <span>degrees from the shadow of your head</span></p>" &
    "<div class=\"app-drawing\" data-graph>" & turnGraph(percent, bounces) & "</div>" &
    "<p class=\"app-note\" data-note>" & dropNote(percent, bounces) & "</p>"

# ---- The sky

const drawn = 144.0                ## units of the drawing over the picture in one of `view`

proc overSky*(sun: int): string =
  ## What is drawn over the picture: the shadow of your head, and the rest of the circle, which the ground hides.
  let h = float(sun)
  proc yOf(altitude: float): float = drawn * (viewTop - 2.0 * tan(altitude * degree / 2.0))
  let (top, bottom) = (yOf(42.0 - h), yOf(-42.0 - h))
  let horizon = yOf(0.0)
  let shadow = yOf(-h)
  result = "<svg class=\"arr\" xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 360 240\" aria-hidden=\"true\">" &
    "<defs><clipPath id=\"ground\"><rect x=\"0\" y=\"" & one(horizon) & "\" width=\"360\" height=\"" & one(240.0 - horizon) & "\"/></clipPath></defs>" &
    "<circle clip-path=\"url(#ground)\" cx=\"180\" cy=\"" & one((top + bottom) / 2.0) & "\" r=\"" & one((bottom - top) / 2.0) &
    "\" fill=\"none\" stroke=\"var(--photo-light)\" stroke-width=\"1.5\" stroke-dasharray=\"5 5\" stroke-opacity=\".75\"/>"
  if shadow < 232.0:
    result.add "<ellipse cx=\"180\" cy=\"" & one(shadow) & "\" rx=\"6\" ry=\"4\" fill=\"var(--photo-dark)\"/>" &
      "<text x=\"180\" text-anchor=\"middle\" y=\"" & one(if shadow > 214.0: shadow - 9.0 else: shadow + 18.0) & "\">the shadow of your head</text>"
  result.add "</svg>"

proc sunWords*(sun: int): string =
  let words = if sun == 0: "on the horizon" elif sun < 25: "low" elif sun < 42: "getting high" elif sun < 54: "too high for the first bow" else: "too high for both"
  words & ", <b>" & $sun & "°</b>"

proc skyFacts*(sun: int): string {.raises: ArrayError.} =
  let h = float(sun)
  if h < 42.0:
    "<span>top of the bow <b>" & whole(42.0 - h) & "°</b> above the ground</span><span><b>" & whole(aboveGround(42.0, h) * 100.0) &
      "%</b> of its circle is in the sky</span>"
  elif h < 51.0: "<span>the first bow is below the ground, the second stands <b>" & whole(51.0 - h) & "°</b> high</span>"
  else: "<span>both bows are below the ground</span>"

proc skyPanel*(sun: int; still: string): string {.raises: ArrayError.} =
  ## `still` is the picture for that sun, made when the page is built.
  result = "<p class=\"app-facts\" data-facts>" & skyFacts(sun) & "</p><div class=\"app-photo\"><div data-sky>" & still & "</div><div class=\"app-lines\" data-over>" & overSky(sun) &
    "</div></div><div class=\"app-scale\"><p><b>The sun behind you: how high it stands</b> <span data-now>" & sunWords(sun) & "</span></p>" &
    "<input type=\"range\" min=\"0\" max=\"60\" value=\"" & $sun & "\" aria-label=\"How high the sun stands, in degrees\">" &
    "<p class=\"app-ends\"><span>sunset</span><span>high</span></p></div>" &
    "<div class=\"app-buttons app-of\"><span>Show</span>"
  for (name, words) in [("both", "both"), ("once", "one bounce"), ("twice", "two bounces")]:
    result.add "<button type=\"button\" data-light=\"" & name & "\"" & (if name == "both": " class=\"app-on\" aria-pressed=\"true\"" else: " aria-pressed=\"false\"") &
      ">" & words & "</button>"
  result.add "</div>"

# ---- The two bows, straightened

proc bowStrip*(table: Array): string {.raises: ArrayError.} =
  ## The sky from 36 to 58 degrees away from the shadow of your head, as a strip of its colours, and how bright each of three colours is.
  const (first, last) = (360, 580)
  let rows = table[first ..< last, _]
  let light = clip(0.75 * rows + 0.02, 0.0, 1.0)
  let screen = toFloats(clip(1.055 * light ^ 0.4166666666666667 - 0.055, 0.0, 1.0) * 255.0)
  proc xOf(angle: float): string = one(10.0 + (angle - 36.0) * 320.0 / 22.0)
  result = "<svg class=\"arr\" xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 340 190\" width=\"340\" role=\"img\" aria-label=\"" &
    "A strip of sky with both bows: blue to red, a dark band, then red to blue, and the brightness under it\">"
  for k in 0 ..< last - first:
    result.add "<rect x=\"" & xOf(36.0 + float(k) / 10.0) & "\" y=\"24\" width=\"1.7\" height=\"46\" fill=\"rgb(" & whole(screen[3 * k]) & "," &
      whole(screen[3 * k + 1]) & "," & whole(screen[3 * k + 2]) & ")\"/>"
  let seenAs = toFloats(bright(rows))
  var d = ""
  for k, x in seenAs: d.add (if k == 0: "M" else: "L") & xOf(36.05 + float(k) / 10.0) & " " & one(160.0 - x * 60.0)
  result.add "<path d=\"" & d & "\" fill=\"none\" stroke=\"var(--ink)\" stroke-width=\"1.6\"/><path d=\"M10 160H330\" stroke=\"var(--line)\"/>" &
    "<text class=\"lab\" x=\"" & xOf(41.3) & "\" y=\"16\" text-anchor=\"middle\">one bounce</text>" &
    "<text class=\"lab\" x=\"" & xOf(46.6) & "\" y=\"16\" text-anchor=\"middle\">dark band</text>" &
    "<text class=\"lab\" x=\"" & xOf(52.2) & "\" y=\"16\" text-anchor=\"middle\">two bounces</text>" &
    "<text class=\"lab\" x=\"" & xOf(46.6) & "\" y=\"96\" text-anchor=\"middle\">how bright</text>"
  for tick in [36, 40, 42, 45, 50, 53, 58]:
    result.add "<text class=\"lab\" x=\"" & xOf(float(tick)) & "\" y=\"176\" text-anchor=\"middle\">" & $tick & "°</text>"
  result.add "</svg>"

when defined(js) and isMainModule:
  import std/dom
  type
    Context {.importjs: "CanvasRenderingContext2D".} = ref object
    ImageData {.importjs: "ImageData".} = ref object
    Bytes {.importjs: "Uint8ClampedArray".} = ref object
  proc getContext(canvas: Element): Context {.importjs: "#.getContext('2d')".}
  proc createImageData(c: Context; w, h: int): ImageData {.importjs: "#.createImageData(#, #)".}
  proc putImageData(c: Context; d: ImageData; x, y: int) {.importjs: "#.putImageData(#, #, #)".}
  proc data(d: ImageData): Bytes {.importjs: "#.data".}
  proc put(b: Bytes; i: int; x: float) {.importjs: "#[#] = #".}
  proc size(canvas: Element; w, h: int) {.importjs: "(function(c, w, h) { c.width = w; c.height = h; })(#, #, #)".}
  proc drawScaled(c: Context; other: Element; w, h: int) {.importjs: "#.drawImage(#, 0, 0, #, #)".}
  proc valueOf(e: Element): int {.importjs: "(+#.value)".}
  proc closest(e: Element; what: cstring): Element {.importjs: "#.closest(#)".}

  proc part(root: Element; name: string): Element = root.querySelector(cstring("[data-" & name & "]"))
  proc press(root, button: Element; kind: string) =
    ## Marks one button of a row, and no other.
    for other in root.querySelectorAll(cstring("[data-" & kind & "]")):
      let on = other == button
      other.setAttribute("class", if on: cstring"app-on" else: cstring"")
      other.setAttribute("aria-pressed", if on: cstring"true" else: cstring"false")
  proc soon(waiting: ref bool; show: proc ()) =
    ## Draws once before the next picture of the screen, however often it was asked.
    if not waiting[]:
      waiting[] = true
      discard window.requestAnimationFrame(proc (time: float) =
        waiting[] = false
        show())

  proc drops(root: Element) =
    var bounces = 1
    let waiting = new bool
    proc show() =
      let percent = root.querySelector("input").valueOf
      root.part("now").innerHTML = cstring(whereItEnters(percent))
      root.part("drop").innerHTML = cstring(dropDrawing(percent, bounces))
      root.part("graph").innerHTML = cstring(turnGraph(percent, bounces))
      root.part("facts").innerHTML = cstring(dropFacts(percent, bounces))
      root.part("note").innerHTML = cstring(dropNote(percent, bounces))
    root.addEventListener("input", proc (ev: Event) = soon(waiting, show))
    root.addEventListener("click", proc (ev: Event) =
      let button = Element(ev.target).closest("[data-bounces]")
      if button != nil:
        bounces = parseInt($button.getAttribute("data-bounces"))
        root.press(button, "bounces")
        show())

  proc skies(root: Element) =
    const rows = 320
    const columns = 480
    let like = zeros([1])
    let canvas = document.createElement("canvas")
    let waiting = new bool
    let small = document.createElement("canvas")
    var before, quick: View
    var latest = 0                       # the number of the last picture asked for: an older one is not made fine
    var table: Array
    var ready = false
    proc paint(on: Element; v: View; sun: float) =
      let (high, wide) = (shape(v.up)[0], shape(v.up)[1])
      let c = on.getContext()
      let image = c.createImageData(wide, high)
      let bytes = image.data
      let p = toFloats(paint(v, table, sun))
      for i in 0 ..< high * wide:
        for k in 0 .. 2: bytes.put(4 * i + k, p[3 * i + k] * 255.0)
        bytes.put(4 * i + 3, 255.0)
      c.putImageData(image, 0, 0)
    proc show() =
      if not ready:                      # the rays are bent when the figure is first touched
        before = view(rows, columns, like)
        quick = view(rows div 2, columns div 2, like)
        small.size(columns div 2, rows div 2)
        table = skyTable({offTheDrop, oneBounce, twoBounces}, like, rays = 1500)
        canvas.size(columns, rows)
        canvas.setAttribute("role", "img")
        canvas.setAttribute("aria-label", "A field under a rain cloud with a rainbow over it")
        let place = root.part("sky")
        place.innerHTML = ""
        place.appendChild(canvas)
        ready = true
      let sun = root.querySelector("input").valueOf
      paint(small, quick, float(sun))
      canvas.getContext().drawScaled(small, columns, rows)
      inc latest
      let mine = latest
      discard window.setTimeout(proc () =
        if mine == latest: paint(canvas, before, float(sun)), 120)
      root.part("over").innerHTML = cstring(overSky(sun))
      root.part("now").innerHTML = cstring(sunWords(sun))
      root.part("facts").innerHTML = cstring(skyFacts(sun))
    root.addEventListener("input", proc (ev: Event) = soon(waiting, show))
    root.addEventListener("click", proc (ev: Event) =
      let button = Element(ev.target).closest("[data-light]")
      if button != nil:
        if not ready: show()
        table = skyTable((case $button.getAttribute("data-light")
          of "once": {oneBounce}
          of "twice": {twoBounces}
          else: {offTheDrop, oneBounce, twoBounces}), like, rays = 1500)
        root.press(button, "light")
        show())

  for root in document.querySelectorAll(".app[data-app=\"drop\"]"): drops(root)
  for root in document.querySelectorAll(".app[data-app=\"sky\"]"): skies(root)
