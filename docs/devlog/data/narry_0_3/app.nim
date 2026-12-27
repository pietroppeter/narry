## The snow globe of the post on 0.3, compiled with `nim js` when the page is built: the town of one side quest in the globe of another, with the
## steps of a third. All three are narry in the browser. The town is painted twice when it is built, bare and under snow, and the picture goes
## from one to the other as the snow comes down.
import std/[dom, math, strutils]
import narry except round
import ../a_town_of_arrays/[town, view]
import ../what_happens_in_a_snow_globe/[water, heap, globe, feel]
import ../what_is_the_sound_of_snow/snow as steps
import ../a_sound_as_a_picture/loudspeaker
import plate, shakes
import "steps.nim" as measured

type
  Canvas {.importc.} = ref object of Element
    width, height: int
  Pen {.importc.} = ref object
    fillStyle, strokeStyle, lineCap: cstring
    globalAlpha, lineWidth: float
  Box = ref object
    left, top, width, height: float

proc newCanvas(): Canvas {.importjs: "document.createElement('canvas')".}
proc pen(c: Canvas): Pen {.importjs: "#.getContext('2d')".}
proc clearRect(p: Pen; x, y, w, h: float) {.importjs: "#.clearRect(@)".}
proc fillRect(p: Pen; x, y, w, h: float) {.importjs: "#.fillRect(@)".}
proc drawImage(p: Pen; c: Canvas; x, y, w, h: float) {.importjs: "#.drawImage(@)".}
proc save(p: Pen) {.importjs: "#.save()".}
proc restore(p: Pen) {.importjs: "#.restore()".}
proc translate(p: Pen; x, y: float) {.importjs: "#.translate(@)".}
proc rotate(p: Pen; a: float) {.importjs: "#.rotate(#)".}
proc scale(p: Pen; x, y: float) {.importjs: "#.scale(@)".}
proc clip(p: Pen) {.importjs: "#.clip()".}
proc beginPath(p: Pen) {.importjs: "#.beginPath()".}
proc arc(p: Pen; x, y, r, a, b: float) {.importjs: "#.arc(@)".}
proc ellipse(p: Pen; x, y, a, b, turned, start, stop: float) {.importjs: "#.ellipse(@)".}
proc moveTo(p: Pen; x, y: float) {.importjs: "#.moveTo(@)".}
proc lineTo(p: Pen; x, y: float) {.importjs: "#.lineTo(@)".}
proc closePath(p: Pen) {.importjs: "#.closePath()".}
proc fill(p: Pen) {.importjs: "#.fill()".}
proc stroke(p: Pen) {.importjs: "#.stroke()".}
proc sky(p: Pen; high, low: cstring) {.importjs: "(function(p, a, b) { const g = p.createLinearGradient(0, -292, 0, 60); g.addColorStop(0, a); g.addColorStop(1, b); p.fillStyle = g; })(@)".}
proc paintFaces(p: Pen; order: seq[int]; xy: seq[float]; colours: seq[cstring]) {.importjs: """(function(p, order, xy, colours) {
  p.lineWidth = 0.0025; p.lineJoin = 'round';
  for (const f of order) {
    const k = 8 * f;
    p.fillStyle = p.strokeStyle = colours[f];
    p.beginPath(); p.moveTo(xy[k], xy[k + 1]); p.lineTo(xy[k + 2], xy[k + 3]); p.lineTo(xy[k + 4], xy[k + 5]); p.lineTo(xy[k + 6], xy[k + 7]); p.closePath();
    p.fill(); p.stroke();
  } })(@)""".}
proc boxOf(e: Element): Box {.importjs: "#.getBoundingClientRect()".}
proc hold(e: Element; ev: Event) {.importjs: "#.setPointerCapture(#.pointerId)".}
proc at(ev: Event; axis: cstring): float {.importjs: "#['client' + #]".}
proc valueOf(e: Element): float {.importjs: "(+#.value)".}
proc token(name: cstring): cstring {.importjs: "getComputedStyle(document.documentElement).getPropertyValue(#).trim()".}
proc calm(): bool {.importjs: "(matchMedia('(prefers-reduced-motion: reduce)').matches && (() => true)(@))".}
proc now(): int {.importjs: "(Date.now() % 1000000007)".}
proc seenBy(e: Element; f: proc (seen: bool)) = {.emit: ["new IntersectionObserver(all => all.forEach(o => ", f, "(o.isIntersecting))).observe(", e, ");"].}

const
  side = 760.0               ## points of the drawing along an edge
  radius = 292.0             ## of the globe in it
  middle = 380.0
  levels = 6                 ## how many whites the snow has

type Show = ref object
  root: Element
  canvas, bare, white: Canvas              ## what is seen, and the town painted without snow and with it
  pen: Pen
  town: Town
  scene: Scene
  paper: Paper
  g: Globe
  plate: Plate
  high, low: cstring                       ## the colours of the sky
  hour, angle, before, cover: float        ## how far the glass is turned now and a step ago; how much snow the town has
  was, x: seq[float]                       ## where the flakes were a step ago, and where they are
  next: float                              ## how far the glass is turned after the step under way
  half, done: bool                         ## whether half of the next step is computed, or all of it
  sound: seq[float]                        ## four steps, at the cold of this hour
  what: Shake
  since: float                             ## seconds since the gesture began
  byPhone: bool
  feel: Feel
  drag: tuple[on: bool; angle, turned: float]
  late, last: float                        ## seconds not yet computed; when the last frame was
  still: int                               ## steps in which nothing moved
  running, seen, ready: bool
  seed, asked: int

proc part(s: Show; name: string): Element = s.root.querySelector(cstring("[data-part=\"" & name & "\"]"))
proc say(s: Show; text: string) = s.part("hint").textContent = cstring(text)

# ---- the town

let palette = paletteOf($token("--town-paints"), $token("--town-glow"), $token("--town-mark"), $token("--town-high"), $token("--town-low"),
                        $token("--town-dim"), $token("--town-bright"))

proc css(a: Array): seq[cstring] {.raises: ArrayError.} =
  let v = toInts(astype(a * 255.0 + 0.5, dtInt32))
  for i in 0 ..< v.len div 3: result.add cstring("rgb(" & $v[3 * i] & "," & $v[3 * i + 1] & "," & $v[3 * i + 2] & ")")

proc colour(s: Show) {.raises: ArrayError.} =
  ## Paints the town at its hour, twice.
  for (canvas, snowing) in [(s.bare, 0.12), (s.white, 1.0)]:
    let p = canvas.pen
    p.clearRect(0, 0, side, side)
    p.save()
    p.translate(middle, middle)
    p.scale(radius, radius)
    p.paintFaces(s.paper.order, s.paper.xy, css(lit(s.town, s.scene, palette, s.hour, snowing)))
    p.restore()
  let two = css(stack([palette.between(palette.high, s.hour), palette.between(palette.low, s.hour)]))
  (s.high, s.low) = (two[0], two[1])

proc settle(s: Show) {.raises: ArrayError.} =
  s.town = buildTown(s.seed)
  s.scene = sceneOf(s.town)
  s.paper = paper(s.scene)
  s.colour()

# ---- what is seen

proc foot(s: Show) =
  let p = s.pen
  p.fillStyle = token("--neutral-7")
  p.beginPath()
  p.moveTo(-0.45 * radius, 0.9 * radius)
  p.lineTo(-0.6 * radius, 1.13 * radius)
  p.lineTo(0.6 * radius, 1.13 * radius)
  p.lineTo(0.45 * radius, 0.9 * radius)
  p.closePath()
  p.fill()

proc draw(s: Show; part: float) {.raises: ArrayError.} =
  ## `part` is how far the screen is between the last two steps.
  let p = s.pen
  let x = s.x
  let f = toFloats(s.g.faces)
  p.clearRect(0, 0, side, side)
  p.globalAlpha = 1.0
  p.save()
  p.translate(middle, middle)
  p.rotate(-(s.before + (s.angle - s.before) * part))
  s.foot()
  p.save()
  p.beginPath()
  p.arc(0, 0, radius, 0.0, 2.0 * PI)
  p.clip()
  p.sky(s.high, s.low)
  p.fill()
  p.fillStyle = token("--neutral-7")       # what the town stands on
  p.fillRect(-radius, 0.74 * radius, 2.0 * radius, radius)
  p.drawImage(s.bare, -middle, -middle, side, side)
  p.globalAlpha = s.cover
  p.drawImage(s.white, -middle, -middle, side, side)
  let n = x.len div 3
  let wide = s.g.heap.wide * radius * 0.85
  var level = newSeq[int](n)
  for i in 0 ..< n:
    let bright = abs(f[i] * -0.42 + f[n + i] * 0.70 + f[2 * n + i] * 0.58)
    # no two flakes are quite as white, and one that lies on the ground is lost in the white of the town
    let own = 0.75 + 0.25 * float((i * 5) mod 8) / 7.0
    level[i] = if s.plate.hidden[i]: -1
               else: int((0.35 + 0.65 * bright) * own * (0.6 + 0.2 * (x[2 * n + i] + 1.0)) * (1.0 - 0.9 * s.plate.rest[i]) * float(levels)) - 1
  p.fillStyle = "#fff"
  for l in 0 ..< levels:
    p.globalAlpha = 0.25 + 0.75 * float(l) / float(levels - 1)
    p.beginPath()
    for i in 0 ..< n:
      if level[i] != l: continue
      let (px, py, pz) = (s.was[i] + (x[i] - s.was[i]) * part, s.was[n + i] + (x[n + i] - s.was[n + i]) * part, x[2 * n + i])
      let closer = 1.0 + 0.10 * pz
      let (fx, fy, fz) = (f[i], -f[n + i], f[2 * n + i])
      let a = arctan2(fy, fx) + PI / 2.0
      let thin = max(0.28, min(1.0, abs(fz)))
      p.moveTo(radius * px * closer + wide * closer * cos(a), -radius * py * closer + wide * closer * sin(a))
      p.ellipse(radius * px * closer, -radius * py * closer, wide * closer, wide * closer * thin, a, 0.0, 2.0 * PI)
    p.fill()
  p.restore()
  p.restore()
  # the glass, and the light on it, which does not turn
  p.globalAlpha = 0.5
  p.strokeStyle = token("--neutral-5")
  p.lineWidth = 7.0
  p.beginPath()
  p.arc(middle, middle, radius + 3.0, 0.0, 2.0 * PI)
  p.stroke()
  p.globalAlpha = 0.35
  p.strokeStyle = "#fff"
  p.lineCap = "round"
  p.lineWidth = 12.0
  p.beginPath()
  p.arc(middle, middle, radius * 0.9, 1.08 * PI, 1.36 * PI)
  p.stroke()
  p.globalAlpha = 1.0

# ---- what moves

proc start(s: Show) {.raises: ArrayError.} =
  ## The first half of a step. A page does the two halves in two frames, so that no frame waits long.
  var felt: Felt
  if s.byPhone:
    var (pull, turning) = s.feel.take()
    # no harder than a hand can: a phone that is dropped says anything
    let hard = sqrt(pull[0] * pull[0] + pull[1] * pull[1] + pull[2] * pull[2])
    if hard > 5.0:
      for k in 0 .. 2: pull[k] = pull[k] * 5.0 / hard
    felt = Felt(pull: asarray(pull), turning: narry.clip(asarray(turning), -20.0, 20.0))
  else:
    let by = max(-12.0, min(12.0, s.drag.turned / step))
    s.drag.turned = 0.0
    felt = feels(s.what, s.since, s.next, by, held = s.drag.on)
    s.since += step
    if s.since > lasts[s.what]: s.what = rest
  s.g.turn(felt.turning)
  s.g.start(felt.pull)
  s.half = true

proc finish(s: Show) {.raises: ArrayError.} =
  if not s.half: return
  s.g.finish()
  s.g.land(s.plate)
  s.half = false
  s.done = true

proc show(s: Show) {.raises: ArrayError.} =
  ## The step that is ready becomes the one on the screen.
  s.before = s.angle
  s.angle = s.next
  s.was = s.x
  s.x = s.g.heap.x
  let lies = s.plate.lying
  s.cover += (lies * lies - s.cover) * 0.06
  if s.byPhone or s.what != rest or s.drag.on or abs(s.angle - s.before) > 1e-4 or s.g.speed > 0.02 or lies * lies - s.cover > 0.01: s.still = 0
  else: inc s.still

proc frame(s: Show; now: float) =
  if not (s.running and s.seen):
    s.running = false
    return
  # a page that was hidden does not catch up
  s.late = min(s.late + (now - s.last) / 1000.0, 2.0 * step)
  s.last = now
  try:
    if s.late >= step:
      if not s.half and not s.done: s.start()
      s.finish()
      s.show()
      s.late -= step
      s.done = false
    elif s.half: s.finish()
    if not s.done and not s.half: s.start()
    s.draw(min(1.0, s.late / step))
  except ArrayError as e:
    s.say(e.msg)
    return
  if s.still > 60:
    s.running = false
    return
  discard window.requestAnimationFrame(proc (t: float) = s.frame(t))

proc go(s: Show) =
  if s.running or not s.ready: return
  s.running = true
  s.still = 0
  discard window.requestAnimationFrame(proc (t: float) =
    s.last = t
    s.frame(t))

proc begin(s: Show; what: Shake) =
  if s.what != rest or not s.ready: return
  s.byPhone = false
  (s.what, s.since) = (what, 0.0)
  s.go()

proc phone(s: Show) =
  proc no() = s.say("This page may not feel the phone. The buttons do the same.")
  if not s.ready: return
  if not s.feel.isNil:
    s.byPhone = not s.byPhone
    s.go()
    return
  let f = Feel()
  f.listen(no)
  discard window.setTimeout(proc () =
    if not f.ever: no(), 4000)
  proc wait() =
    if f.ever:
      s.feel = f
      s.byPhone = true
      (s.angle, s.before, s.next) = (0.0, 0.0, 0.0)
      s.say("Now the phone is the glass: shake it, tilt it, turn it over.")
      s.go()
    else: discard window.setTimeout(wait, 100)
  wait()

# ---- the evening, and the steps

func cold(hour: float): float = max(0.0, min(20.0, (hour - 13.0) * 2.5))     ## degrees under zero: a clear evening

func clock(hour: float): string =
  let m = int(hour * 60.0 + 0.5)
  result = $(m div 60) & ":" & align($(m mod 60), 2, '0') & " · "
  let c = int(cold(hour) + 0.5)
  result.add (if c == 0: "0" else: "−" & $c) & " °C"

proc tread(s: Show) {.raises: ArrayError.} =
  ## Makes the sound of the steps before anybody asks, because it takes a moment.
  let db = asarray(warmSteps) + (asarray(coldSteps) - asarray(warmSteps)) * (cold(s.hour) / 20.0)
  s.sound = toFloats(steps.walk(db, 2000.0, randomState(now())))

proc walk(s: Show) =
  if s.sound.len == 0: return
  let button = s.part("walk")
  button.setAttribute("class", "app-on")
  playSamples(@[s.sound], steps.rate, proc (part: float) = discard, proc () = button.setAttribute("class", ""))

proc mount(root: Element) =
  let s = Show(root: root, seen: true, hour: 17.0, seed: 7)
  proc button(attrs, label: string): string = "<button type=\"button\" " & attrs & ">" & label & "</button>"
  root.innerHTML = cstring("<canvas class=\"app-globe\" role=\"img\" aria-label=\"A snow globe with a small town in it\"></canvas><div class=\"app-buttons\">" &
    (if canFeel(): button("data-part=\"phone\"", "Feel my phone") else: "") & button("data-do=\"1\"", $shake) & button("data-do=\"2\"", $over) &
    button("data-part=\"walk\"", "▶ Walk in the snow") & button("data-part=\"another\"", "Another town") & "</div>" &
    "<div class=\"app-buttons app-slide app-named\"><label data-part=\"clock\">" & clock(s.hour) & "</label>" &
    "<input type=\"range\" aria-label=\"the hour\" min=\"13\" max=\"21\" step=\"0.1\" value=\"17\"></div>" &
    "<p class=\"app-note\" data-part=\"hint\" aria-live=\"polite\">Building the town, then finding how the water can swirl…</p>")
  s.canvas = Canvas(root.querySelector("canvas"))
  (s.bare, s.white) = (newCanvas(), newCanvas())
  for c in [s.canvas, s.bare, s.white]:
    c.width = int(side)
    c.height = int(side)
  s.pen = s.canvas.pen
  # the still picture first, then the long part, a swirl at a time, so that the page stays awake
  discard window.setTimeout(proc () =
    try:
      s.settle()
      s.g = newGlobe(usual())
      s.plate = newPlate(s.town, s.g.glass.many)
      s.g.land(s.plate)
      s.x = s.g.heap.x
      s.was = s.x
      s.draw(1.0)
      let by = s.g.water.startCarry
      let all = size(s.g.water.fades)
      proc next(j: int) =
        try:
          if j < all:
            s.g.water.carryOf(by, j)
            discard window.setTimeout(proc () = next(j + 1), 0)
          else:
            s.tread()
            s.ready = true
            s.say("Shake it, or turn it with a finger." & (if canFeel(): " With the first button, your phone is the glass." else: "") &
              " The later in the evening, the colder, and the more the snow squeaks.")
            if not calm(): s.go()
        except ArrayError as e: s.say(e.msg)
      next(0)
    except ArrayError as e: s.say(e.msg), 30)
  root.addEventListener("click", proc (ev: Event) =
    let b = Element(ev.target)
    if b.hasAttribute("data-do"): s.begin(Shake(parseInt($b.getAttribute("data-do"))))
    elif not b.hasAttribute("data-part"): return
    else:
      case $b.getAttribute("data-part")
      of "phone": s.phone()
      of "walk": s.walk()
      of "another":
        if not s.ready: return
        inc s.seed
        try:
          s.finish()
          s.settle()
          s.plate = newPlate(s.town, s.g.glass.many)
          s.g.land(s.plate)
          s.draw(1.0)
        except ArrayError as e: s.say(e.msg)
        s.begin(shake)
      else: discard)
  root.addEventListener("input", proc (ev: Event) =
    s.hour = Element(ev.target).valueOf
    s.part("clock").textContent = cstring(clock(s.hour))
    # the town is painted when the finger rests
    inc s.asked
    let mine = s.asked
    discard window.setTimeout(proc () =
      if mine != s.asked or not s.ready: return
      try:
        s.colour()
        s.tread()
        s.draw(1.0)
      except ArrayError as e: s.say(e.msg), 60))
  proc angle(ev: Event): float =
    let box = s.canvas.boxOf
    arctan2(box.top + box.height / 2.0 - ev.at("Y"), ev.at("X") - box.left - box.width / 2.0)
  s.canvas.addEventListener("pointerdown", proc (ev: Event) =
    if s.byPhone or not s.ready: return
    s.drag = (true, ev.angle, 0.0)
    s.canvas.hold(ev)
    s.go())
  s.canvas.addEventListener("pointermove", proc (ev: Event) =
    if not s.drag.on: return
    let a = ev.angle
    var d = a - s.drag.angle
    if d > PI: d -= 2.0 * PI
    if d < -PI: d += 2.0 * PI
    s.drag.turned += d
    s.drag.angle = a)
  proc let_go(ev: Event) = s.drag.on = false
  s.canvas.addEventListener("pointerup", let_go)
  s.canvas.addEventListener("pointercancel", let_go)
  root.seenBy(proc (seen: bool) =
    s.seen = seen
    if seen and not calm(): s.go())

for root in document.querySelectorAll(".app[data-app=\"snowtown\"]"): mount(root)
