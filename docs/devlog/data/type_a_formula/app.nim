## The figure of the post *Type a formula, see its landscape*, compiled with `nim js` when the page is built: the reader's formula,
## read by formula.nim, run by ways.nim on narry's arrays and painted by picture.nim.
import std/dom except Window   # the window here is a piece of the plane
import std/[math, strutils]
import narry
import formula, ways, picture
import ../a_map_of_julia_sets/fingers

type
  Context {.importjs: "CanvasRenderingContext2D".} = ref object
  Example = tuple[name, text: string; x, y, width: float; note: string]

proc getContext(canvas: Element): Context {.importjs: "#.getContext('2d', {willReadFrequently: true})".}
proc fill(c: Context; colour: cstring) {.importjs: "#.fillStyle = #".}
proc fillRect(c: Context; x, y, w, h: int) {.importjs: "#.fillRect(#, #, #, #)".}
proc byteOf(c: Context; i: int): float {.importjs: "#.getImageData(0, 0, 1, 1).data[#]".}
proc token(name: cstring): cstring {.importjs: "getComputedStyle(document.documentElement).getPropertyValue(#).trim()".}
proc paint(canvas: Element; w, h: int; packed: seq[float]) {.importjs: """((c, w, h, p) => {
  if (c.width !== w || c.height !== h) { c.width = w; c.height = h; }
  const g = c.getContext('2d', {willReadFrequently: true}), image = g.createImageData(w, h), out = new Uint32Array(image.data.buffer);
  for (let i = 0; i < w * h; i++) { const v = p[i]; out[i] = 0xff000000 | (v & 255) << 16 | (v & 65280) | v >> 16; }
  g.putImageData(image, 0, 0); })(#, #, #, #)""".}
proc screenWide(canvas: Element): int {.importjs: "((c) => Math.round(c.clientWidth * (window.devicePixelRatio || 1)))(#)".}
proc valueText(e: Element): cstring {.importjs: "#.value".}
proc setValue(e: Element; x: cstring) {.importjs: "#.value = #".}
proc hide(e: Element; hidden: bool) {.importjs: "#.hidden = #".}
proc closest(e: Element; what: cstring): Element {.importjs: "#.closest(#)".}
proc type_in(e: Element; what: cstring) {.importjs: "((e, s) => { const a = e.selectionStart ?? e.value.length, b = e.selectionEnd ?? a; e.setRangeText(s, a, b, 'end'); })(#, #)".}
proc letGo(e: Element) {.importjs: "#.blur()".}
proc key(ev: Event): cstring {.importjs: "(#.key || '')".}
proc now(): float {.importjs: "performance.now(@)".}
proc nextFrame(f: proc ()) {.importjs: "requestAnimationFrame(#)".}
proc still(): bool {.importjs: "matchMedia('(prefers-reduced-motion: reduce)').matches@".}
proc hasMouse(): bool {.importjs: "matchMedia('(hover: hover) and (pointer: fine)').matches@".}
proc inView(e: Element): bool {.importjs: "((r) => !document.hidden && r.bottom > 0 && r.top < innerHeight)(#.getBoundingClientRect())".}
proc touchAction(e: Element; what: cstring) {.importjs: "#.style.touchAction = #".}
proc whenLookChanges(f: proc ()) {.importjs: "new MutationObserver(#).observe(document.documentElement, {attributes: true})".}
proc asked(name: cstring): cstring {.importjs: "(new URLSearchParams(location.search).get(#) || '')".}
proc linkTo(f, at: cstring): cstring {.importjs: "((f, at) => { const u = new URL(location.href); u.search = ''; u.searchParams.set('f', f); u.searchParams.set('at', at); u.hash = 'play'; return u.href; })(#, #)".}
proc copyText(s: cstring; done: proc (); failed: proc ()) {.importjs: "((s, d, f) => navigator.clipboard ? navigator.clipboard.writeText(s).then(d, f) : f())(#, #, #)".}
proc escaped(s: string): string = s.multiReplace(("&", "&amp;"), ("<", "&lt;"), (">", "&gt;"), ("\"", "&quot;"))

const examples: seq[Example] = @[
  ("hills", "sin(x) * cos(y)", 0.0, 0.0, 12.0, "Hills and holes, one beside the other for ever."),
  ("a pass", "x^2 - y^2", 0.0, 0.0, 6.0, "Up to the left and to the right, down the other two ways, and level in the middle."),
  ("a stone in water", "cos(3r - 4t) / (1 + r)", 0.0, 0.0, 16.0, "r is how far a point is from the middle, and t is the time in seconds."),
  ("four valleys", "log(1 + (x^2 + y - 11)^2 + (x + y^2 - 7)^2)", 0.0, 0.0, 12.0, "Himmelblau's function, on which programs that look for the lowest point are tried. It has four."),
  ("an archipelago", "sin(x) + sin(1.7y) + sin(x + y) - 0.4", 3.0, 2.0, 18.0, "Three waves that cross. What stays above 0 is land."),
  ("a flower", "sin(5a) * r * e^(-r)", 0.0, 0.0, 9.0, "a is the angle, seen from the middle."),
  ("rings that lie", "sin(x^2 + y^2)", 0.0, 0.0, 100.0, "Most of these rings are not there. Zoom in on one and see."),
  ("nothing there", "sqrt(1 - x^2) + log(y)", 0.0, 1.0, 5.0, "No number is the root of -1, so the map is blank there.")]

let asker = document.createElement("canvas").getContext()
proc colour(name: string): array[3, float] =
  ## A colour of the look, asked of a canvas, which knows every way to write one.
  asker.fill(token(name.cstring))
  asker.fillRect(0, 0, 1, 1)
  for b in 0 .. 2: result[b] = asker.byteOf(b)

proc mixed(a, b: array[3, float]; t: float): array[3, float] =
  for i in 0 .. 2: result[i] = a[i] + (b[i] - a[i]) * t

proc paletteNow(): seq[float] =
  ## The colours of a map, mixed from the look's: the sea is blue glass, and the land goes from malachite over gold to marble.
  let (night, snow) = (colour("--photo-dark"), colour("--photo-light"))
  let (sea, green, gold, purple) = (colour("--secondary"), colour("--success"), colour("--warning"), colour("--primary"))
  let ramp = @[(-1.0, mixed(sea, night, 0.62)), (-0.45, mixed(sea, night, 0.12)), (-0.0001, mixed(sea, snow, 0.55)),
               (0.0, mixed(green, snow, 0.12)), (0.3, mixed(green, gold, 0.55)), (0.55, mixed(gold, snow, 0.25)),
               (0.78, mixed(purple, gold, 0.35)), (1.0, snow)]
  for i in 0 ..< 2 * half:
    let v = (float(i) + 0.5) / float(half) - 1.0
    var k = 0
    while k < ramp.len - 2 and v > ramp[k + 1][0]: inc k
    let c = mixed(ramp[k][1], ramp[k + 1][1], clamp((v - ramp[k][0]) / (ramp[k + 1][0] - ramp[k][0]), 0.0, 1.0))
    for b in 0 .. 2: result.add c[b]
  let blank = mixed(colour("--paper"), colour("--ink"), 0.12)
  for b in 0 .. 2: result.add blank[b]

proc short(v: float; digits = 3): string =
  ## A number with a few digits.
  if v == 0.0: return "0"
  if v != v: return "no number"
  if abs(v) == Inf: return (if v > 0: "∞" else: "−∞")
  if abs(v) >= 1e6 or abs(v) < 1e-4:
    result = formatFloat(v, ffScientific, digits - 1)
    let e = result.find('e')
    let power = parseInt(result[e + 1 .. ^1])
    result = result[0 ..< e]
    if '.' in result: result = result.strip(leading = false, chars = {'0'}).strip(leading = false, chars = {'.'})
    result = result & " × 10<sup>" & $power & "</sup>"
  else:
    result = formatFloat(v, ffDecimal, max(0, digits - 1 - int(floor(log10(abs(v))))))
    if '.' in result: result = result.strip(leading = false, chars = {'0'}).strip(leading = false, chars = {'.'})
  result = result.replace("-", "−")

const
  shape = 1.0                 ## how high the picture is, in widths
  keys = ["x", "y", "r", "(", ")", "sin(", "+", "-", "*", "/", "^", "t"]

proc figure(root: Element) =
  var html = "<input class=\"app-line app-formula\" type=\"text\" aria-label=\"A formula with x and y\" spellcheck=\"false\" autocapitalize=\"off\" " &
    "autocorrect=\"off\" autocomplete=\"off\" enterkeyhint=\"done\"><div class=\"app-buttons app-signs\">"
  for k in keys: html.add "<button type=\"button\" data-key=\"" & k & "\" tabindex=\"-1\">" & k & "</button>"
  html.add "</div><p class=\"app-note app-read\" role=\"status\"></p>" &
    "<div class=\"app-photo app-land\"><canvas role=\"img\" aria-label=\"The landscape of the formula\"></canvas><span class=\"app-drag\">tap to move it with your fingers</span></div>" &
    "<div class=\"app-heights\"><canvas></canvas><p><span data-low></span><span data-mid></span><span data-high></span></p></div>" &
    "<p class=\"app-facts\" data-facts></p><p class=\"app-note\" data-note></p>" &
    "<div class=\"app-buttons\"><button type=\"button\" data-zoom=\"0.5\">closer</button><button type=\"button\" data-zoom=\"2\">further</button>" &
    "<button type=\"button\" data-back>back to the start</button><button type=\"button\" data-play hidden></button><button type=\"button\" data-link>copy a link</button></div>" &
    "<div class=\"app-buttons app-of\"><span>Try</span>"
  for i, e in examples: html.add "<button type=\"button\" data-example=\"" & $i & "\">" & e.name & "</button>"
  root.innerHTML = cstring(html & "</div>")

  let line = root.querySelector("input")
  let canvas = root.querySelector(".app-land canvas")
  let strip = root.querySelector(".app-heights canvas")
  let hint = root.querySelector(".app-drag")
  let note = root.querySelector("[data-note]")
  let read = root.querySelector(".app-read")
  let play = root.querySelector("[data-play]")
  var f: Formula
  var here, home = Window(width: 12.0)
  var s: Scale
  var palette = paletteNow()
  var awake = hasMouse()
  var playing = false
  var clock, before = 0.0
  var waiting = false
  var cost = 0.0004               # milliseconds for a point, as measured in the last picture
  var latest = 0

  proc draw(columns: int; keep = false): float =
    ## One picture, and the time it took.
    let start = now()
    let rows = int(float(columns) * shape)
    let h = ways.overArrays(f, here.across(columns), here.down(rows, columns), clock)
    if not keep: s = scaleOf(h)
    let picture = vectorize(paint(s, palette, columns), h[_ .. ^2, _ .. ^2], h[_ .. ^2, 1 .. _], h[1 .. _, _ .. ^2])
    canvas.paint(columns, rows, toFloats(picture))
    result = now() - start
    cost = 0.7 * cost + 0.3 * result / float(rows * columns)

  proc placed(v: float): string =
    ## A coordinate, with the digits that tell two sides of the window apart.
    let digits = (if v == 0.0: 3 else: clamp(int(ceil(log10(abs(v) / here.width))) + 3, 1, 16))
    if abs(v) < here.width * 1e-4: "0" else: short(v, digits)

  proc facts(points: int; ms: float) =
    ## What stands under the picture: its colours with their heights, where it is, and what it took.
    let span = s.top - s.base
    let first = clamp(int(floor((s.low - s.base) / span * float(half))) + half, 0, half)
    var row: seq[float]
    for i in first ..< 2 * half: row.add floor(palette[3 * i]) * 65536.0 + floor(palette[3 * i + 1]) * 256.0 + floor(palette[3 * i + 2])
    strip.paint(row.len, 1, row)
    root.querySelector("[data-low]").innerHTML = cstring(if first < half: short(s.low) else: "")
    root.querySelector("[data-mid]").innerHTML = cstring(short(s.base))
    root.querySelector("[data-mid]").setAttribute("style", cstring("left:" & $int(100.0 * float(half - first) / float(row.len)) & "%"))
    root.querySelector("[data-high]").innerHTML = cstring(short(s.top))
    root.querySelector("[data-facts]").innerHTML = cstring("<span class=\"app-row\">middle: x <b>" & placed(here.x) & "</b></span><span class=\"app-row\">and y <b>" & placed(here.y) &
      "</b></span><span class=\"app-row\">width <b>" & short(here.width) & "</b>, a line every <b>" & short(s.step) & "</b></span><span class=\"app-row\"><b>" &
      insertSep($points, ',') & "</b> points in <b>" & $int(ms + 0.5) & "</b> ms</span>")

  proc fine() =
    ## The picture with a point for every point of the screen, when nothing moves.
    let columns = min(max(canvas.screenWide, 120), 900)
    let ms = draw(columns)
    facts(columns * int(float(columns) * shape), ms)

  proc coarse(): int = clamp(int(sqrt(22.0 / cost / shape)), 90, min(max(canvas.screenWide, 120), 900))

  proc quick(keep = false) =
    let columns = coarse()
    let ms = draw(columns, keep)
    facts(columns * int(float(columns) * shape), ms)

  proc soon() =
    ## A quick picture at the next frame, and the fine one when the fingers have been still for a moment.
    inc latest
    let mine = latest
    if not waiting:
      waiting = true
      nextFrame(proc () =
        waiting = false
        if f.error.len == 0: quick())
    discard dom.window.setTimeout(proc () =
      if mine == latest and not playing and f.error.len == 0: fine(), 180)

  proc tick() =
    if not playing: return
    let t = now()
    if canvas.inView:
      clock += min(t - before, 100.0) / 1000.0
      quick(keep = true)
    before = t
    nextFrame(tick)

  proc move(on: bool) =
    playing = on
    play.innerHTML = (if on: "stop the time" else: "let the time run")
    if on:
      before = now()
      quick()
      nextFrame(tick)
    else: soon()

  proc understand() =
    ## Reads the line. A mistake leaves the last picture, dimmed, and says where it is.
    let text = $line.valueText
    let next = parse(text)
    let wrong = next.error.len > 0
    line.setAttribute("aria-invalid", if wrong: cstring"true" else: cstring"false")
    canvas.setAttribute("class", if wrong: cstring"app-dim" else: cstring"")
    if wrong:
      playing = false
      f.error = next.error
      var before, bad, after = ""
      var at = 0
      for letter in text.items:                    # in characters: a byte that goes on belongs to the one before
        if (ord(letter) and 0xC0) == 0x80: dec at
        if at < next.at: before.add letter
        elif at < next.until: bad.add letter
        else: after.add letter
        inc at
      read.innerHTML = cstring(escaped(next.error) & (if bad.len > 0: ": <code>" & escaped(before) & "<u>" & escaped(bad) & "</u>" & escaped(after) & "</code>" else: "."))
      return
    f = next
    read.innerHTML = cstring("Read as <code>" & escaped(written(f)) & "</code>")
    let moving = f.uses(opT)
    play.hide(not moving)
    if moving:
      if not playing: move(not still())
      else: quick()
    else:
      playing = false
      soon()

  proc show(e: Example) =
    line.setValue(cstring(e.text))
    here = Window(x: e.x, y: e.y, width: e.width)
    home = here
    clock = 0.0
    playing = false
    note.innerHTML = cstring(e.note)
    for b in root.querySelectorAll("[data-example]"):
      b.className = (if examples[parseInt($b.getAttribute("data-example"))].name == e.name: "app-on" else: "")
    understand()

  proc wake() =
    awake = true
    hint.hide(true)
    canvas.touchAction("none")

  proc go(right, up, zoom: float) =
    ## Moves the window. Past these widths two points beside each other are the same float64, or their squares are too large.
    let least = 1e-12 * max(1.0, max(abs(here.x), abs(here.y)))
    here.x += right * here.width
    here.y += up * here.width
    let width = here.width * zoom
    if width < least: note.innerHTML = "Closer than this, two points beside each other are the same number."
    here.width = clamp(width, least, 1e12)
    if playing: return
    soon()

  if awake: hint.innerHTML = "drag it, and double-click to come closer"
  fingers(canvas, proc (m: Move) =
      hint.hide(true)
      go(m.right, m.up, m.zoom),
    tapped = proc (right, up: float) =
      if not awake: wake(); return
      if f.error.len > 0: return
      let (x, y) = (here.x + right * here.width, here.y + up * here.width)
      note.innerHTML = cstring("At x = " & short(x) & ", y = " & short(y) & " the height is <b>" & short(heightOf(f, clock)(x, y), 5) & "</b>."),
    awake = proc (): bool = awake)

  line.addEventListener("input", proc (ev: Event) =
    note.innerHTML = ""
    for b in root.querySelectorAll("[data-example]"): b.className = ""
    understand())
  line.addEventListener("keydown", proc (ev: Event) =
    if ev.key == "Enter": line.letGo())
  root.querySelector(".app-signs").addEventListener("pointerdown", proc (ev: Event) = ev.preventDefault())   # the keyboard stays where it is
  root.addEventListener("click", proc (ev: Event) =
    let target = Element(ev.target)
    let button = target.closest("button")
    if button == nil: return
    if button.hasAttribute("data-key"):
      line.type_in(button.getAttribute("data-key"))
      note.innerHTML = ""
      understand()
    elif button.hasAttribute("data-example"): show(examples[parseInt($button.getAttribute("data-example"))])
    elif button.hasAttribute("data-zoom"): go(0.0, 0.0, parseFloat($button.getAttribute("data-zoom")))
    elif button.hasAttribute("data-back"):
      here = home
      clock = 0.0
      if not playing: soon()
    elif button.hasAttribute("data-play"): move(not playing)
    elif button.hasAttribute("data-link"):
      let link = linkTo(line.valueText, cstring($here.x & "," & $here.y & "," & $here.width))
      copyText(link, proc () = note.innerHTML = "The link is copied: it opens this formula, at this place.",
               proc () = note.innerHTML = cstring("<a href=\"" & escaped($link) & "\">A link to this formula, at this place</a>")))
  whenLookChanges(proc () =
    palette = paletteNow()
    soon())
  dom.window.addEventListener("resize", proc (ev: Event) = soon())

  # a link brings its own formula, and otherwise the hills
  show(examples[0])
  if asked("f") != "":
    let at = ($asked("at")).split(',')
    if at.len == 3:
      try:
        here = Window(x: parseFloat(at[0]), y: parseFloat(at[1]), width: clamp(parseFloat(at[2]), 1e-12, 1e12))
        home = here
      except ValueError: discard
    line.setValue(asked("f"))
    note.innerHTML = ""
    for b in root.querySelectorAll("[data-example]"): b.className = ""
    understand()

# the script comes after the figure in the page, so it is there already
for root in document.querySelectorAll(".app[data-app=\"landscape\"]"): figure(root)
