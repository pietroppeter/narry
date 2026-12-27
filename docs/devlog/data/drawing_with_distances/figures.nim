## The two flat figures of the post *Drawing with distances*, as SVG: a map of how far every place is from a shape, and a ray that
## walks. The page draws them when it is built, and app.nim draws them again when a finger moves something.
import std/[strformat, strutils]
from std/math import sqrt, sin, cos, arctan2
import narry
import shapes

# ------------------------------------------------------------------------------------------------ a map of distances

const
  rows = 80
  columns = 120
  cell = 344.0 / columns
  unit* = 344.0 / 3.0          ## a length of 1, on the drawing
  wide* = 344.0
  high* = rows * cell

type Shape* = enum shCircle = "a circle", shBox = "a box", shBoth = "both", shCut = "one cut out", shSoft = "softly joined"

proc distance*[T](shape: Shape; x, y: T; k: float): T =
  ## The formula of each button. Lengths are in half heights of the picture, and the middle is 0, 0.
  let one = circle(x + 0.42, y - 0.08, 0.46)
  let two = box(x - 0.45, y + 0.12, 0.42, 0.3)
  case shape
  of shCircle: one
  of shBox: two
  of shBoth: join(one, two)
  of shCut: cut(two, one)
  of shSoft: softJoin(one, two, k)

func ink(band: int): string =
  ## Blue outside, in steps of 0.1 that alternate a little, and purple inside.
  let share = (if band < 0: 62 else: max(46 - 4 * band, 8)) - (if band mod 2 == 0: 0 else: 7)
  &"color-mix(in srgb, var(--{(if band < 0: \"primary\" else: \"secondary\")}) {share}%, var(--photo-light))"

proc mapOf*(shape: Shape; k: float): string =
  ## The picture without the point: every tile has the colour of its distance.
  let x = (arange(columns) + 0.5) * (3.0 / columns) - 1.5
  let y = expandDims(1.0 - (arange(rows) + 0.5) * (2.0 / rows), 1)
  let bands = toFloats(floor(shape.distance(x, y, k) * 10.0))
  var paths: array[-9 .. 30, string]
  for r in 0 ..< rows:
    var c = 0
    while c < columns:
      let start = c
      let band = bands[r * columns + c]
      while c < columns and bands[r * columns + c] == band: inc c
      paths[int(band)].add &"M{start} {r}h{c - start}v1H{start}z"
  result = &"<g transform=\"scale({cell:.4f})\" shape-rendering=\"crispEdges\">"
  for band, d in paths:
    if d.len > 0: result.add &"<path fill=\"{ink(band)}\" d=\"{d}\"/>"
  result.add "</g>"

proc pointOf*(shape: Shape; k, x, y: float): string =
  ## The point, and the circle around it that nothing of the shape is in.
  let d = shape.distance(x, y, k)
  let (px, py) = (wide / 2.0 + x * unit, high / 2.0 - y * unit)
  let r = abs(d) * unit
  &"<circle cx=\"{px:.1f}\" cy=\"{py:.1f}\" r=\"{r:.1f}\" fill=\"var(--paper)\" fill-opacity=\".35\" stroke=\"var(--ink)\" stroke-width=\"1.6\"/>" &
    &"<circle cx=\"{px:.1f}\" cy=\"{py:.1f}\" r=\"6\" fill=\"var(--ink)\" stroke=\"var(--paper)\" stroke-width=\"2\"/>"

proc pointFacts*(shape: Shape; k, x, y: float): string =
  let d = shape.distance(x, y, k)
  if d < -0.004: &"<span>distance <b>{d:.2f}</b>: the point is inside, {-d:.2f} from the edge</span>"
  elif d < 0.004: "<span>distance <b>0.00</b>: the point is on the edge</span>"
  else: &"<span>distance <b>{d:.2f}</b>: nothing of the shape is nearer than that</span>"

func shapeNote*(shape: Shape): string =
  case shape
  of shCircle: "The distance to the middle, less the radius. Each ring of colour is 0.1 wide."
  of shBox: "Along a side the rings are straight, and around a corner they are round, as the nearest thing there is a point."
  of shBoth: "The smaller of the two distances. Follow the fold in the rings, where the circle and the box are equally near."
  of shCut: "The box where the circle is not: the larger of one distance and minus the other. In the notch the number can be too small, and never too large."
  of shSoft: "Near the fold a little is taken off the smaller distance, so the two flow into each other. The slider says how much."

proc frame(inner: string; label: string; tall = high): string =
  &"<svg class=\"arr\" xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 {wide:.1f} {tall:.1f}\" width=\"{wide:.1f}\" role=\"img\" aria-label=\"{label}\">{inner}</svg>"

proc sheetOfShapes*(shapes: openArray[(Shape, float, string)]): string =
  ## Several maps, two in a line, each with its name.
  const each = (wide - 8.0) / 2.0
  const tall = each * high / wide + 24.0
  for i, (shape, k, name) in shapes:
    let (left, top) = (float(i mod 2) * (each + 8.0), float(i div 2) * tall)
    result.add &"<g transform=\"translate({left:.1f} {top:.1f}) scale({each / wide:.4f})\">{mapOf(shape, k)}</g>" &
      &"<text class=\"lab\" x=\"{left:.1f}\" y=\"{top + tall - 9.0:.1f}\">{name}</text>"
  result = frame(result, "Maps of distances", tall * float((shapes.len + 1) div 2))

const dragPoint* = "<span class=\"app-drag\">drag the point</span>"
const dragRay* = "<span class=\"app-drag\">↑ drag to aim the ray ↓</span>"
const dragLand* = "<span class=\"app-drag\">← drag to walk around →</span>"

proc scale*(name, now: string; least, most, value: int; left, right, spoken: string): string =
  ## A slider that says what it changes, where it stands and what its two ends are.
  &"<div class=\"app-scale\"><p><b>{name}</b> <span data-now>{now}</span></p><input type=\"range\" min=\"{least}\" max=\"{most}\" value=\"{value}\" " &
    &"aria-label=\"{spoken}\"><p class=\"app-ends\"><span>{left}</span><span>{right}</span></p></div>"

proc buttons*(before: string; names: openArray[string]; on: int): string =
  result = "<div class=\"app-buttons app-of\">" & (if before == "": "" else: &"<span>{before}</span>")
  for i, name in names:
    result.add &"<button type=\"button\" data-choose=\"{i}\"" & (if i == on: " class=\"app-on\" aria-pressed=\"true\"" else: " aria-pressed=\"false\"") & &">{name}</button>"
  result.add "</div>"

func softly*(k: int): string = &"{float(k) / 100.0:.2f}"

proc planePanel*(shape: Shape; k: int; x, y: float): string =
  var names: seq[string]
  for s in Shape: names.add $s
  let soft = float(k) / 100.0
  "<p class=\"app-facts\" data-facts>" & pointFacts(shape, soft, x, y) & "</p><div class=\"app-photo app-free\">" &
    frame("<g data-map>" & mapOf(shape, soft) & "</g><g data-point>" & pointOf(shape, soft, x, y) & "</g>", "A map of distances, and a point with the largest free circle around it") &
    dragPoint & "</div>" & buttons("", names, ord(shape)) &
    scale("Softness of the join", softly(k), 2, 120, k, "a sharp fold", "one lump", "How softly the two shapes are joined") &
    "<p class=\"app-note\" data-note>" & shapeNote(shape) & "</p>"

# ------------------------------------------------------------------------------------------------------- a ray walks

const
  metre = 34.4                 ## on the drawing: the picture is 10 metres wide
  sideHigh* = 210.0
  floorAt = 178.0              ## where the height 0 is
  eyeX = 0.55
  eyeY = 1.75
  mostSteps* = 40

proc snowLine(x: float): float = 0.16 * sin(1.1 * x) + 0.10 * sin(2.3 * x + 1.0)

proc side(x, y: float): float =
  ## The landscape cut in half: snow, a snowman and a cabin.
  let snow = 0.85 * (y - snowLine(x))
  let man = join(circle(x - 4.3, y - 0.62, 0.75), join(circle(x - 4.3, y - 1.62, 0.5), circle(x - 4.3, y - 2.32, 0.34)))
  join(snow, join(man, box(x - 8.2, y - 0.9, 0.95, 1.1)))

type Ray2 = object
  places: seq[(float, float, float)]     ## x, y and the free distance, at each step
  met: bool
  gone: float

proc walk(angle: float; most: int): Ray2 =
  let (dx, dy) = (cos(angle), sin(angle))
  while result.places.len < most:
    let (x, y) = (eyeX + result.gone * dx, eyeY + result.gone * dy)
    let free = side(x, y)
    if free < 0.004:
      result.met = true
      return
    if x > 10.2 or y > 6.0: return
    result.places.add (x, y, free)
    result.gone += free

func px(x: float): string = formatFloat(x * metre, ffDecimal, 1)
func py(y: float): string = formatFloat(floorAt - y * metre, ffDecimal, 1)

proc aimAt*(x, y: float): float =
  ## The angle from the eye to a place of the drawing, never backwards.
  let (dx, dy) = (max(x / metre - eyeX, 0.05), (floorAt - y) / metre - eyeY)
  min(max(arctan2(dy, dx), -1.35), 1.35)

proc walkDrawing*(angle: float; steps: int): string =
  var line = &"M0 {sideHigh}V{py(snowLine(0.0))}"
  for i in 1 .. 100: line.add &"L{px(float(i) / 10.0)} {py(snowLine(float(i) / 10.0))}"
  const thing = "fill=\"var(--neutral-3)\""
  var s = &"<rect x=\"{px(7.25)}\" y=\"{py(2.0)}\" width=\"{px(1.9)}\" height=\"{px(2.2)}\" {thing}/>"
  for (y, r) in [(0.62, 0.75), (1.62, 0.5), (2.32, 0.34)]: s.add &"<circle cx=\"{px(4.3)}\" cy=\"{py(y)}\" r=\"{px(r)}\" {thing}/>"
  s.add &"<path d=\"{line}V{sideHigh}Z\" {thing}/>"
  let r = walk(angle, steps)
  let (dx, dy) = (cos(angle), sin(angle))
  s.add &"<path d=\"M{px(eyeX)} {py(eyeY)}L{px(eyeX + 14.0 * dx)} {py(eyeY + 14.0 * dy)}\" stroke=\"var(--neutral-5)\" stroke-width=\"1\" stroke-dasharray=\"3 4\"/>"
  for i, (x, y, free) in r.places:
    s.add &"<circle cx=\"{px(x)}\" cy=\"{py(y)}\" r=\"{px(free)}\" fill=\"var(--secondary)\" fill-opacity=\".10\" stroke=\"var(--secondary)\" stroke-width=\"1.1\"/>"
  s.add &"<path d=\"M{px(eyeX)} {py(eyeY)}L{px(eyeX + r.gone * dx)} {py(eyeY + r.gone * dy)}\" stroke=\"var(--primary)\" stroke-width=\"2\"/>"
  for (x, y, free) in r.places: s.add &"<circle cx=\"{px(x)}\" cy=\"{py(y)}\" r=\"2.4\" fill=\"var(--primary)\"/>"
  s.add &"<circle cx=\"{px(eyeX + r.gone * dx)}\" cy=\"{py(eyeY + r.gone * dy)}\" r=\"5\" fill=\"" & (if r.met: "var(--ink)" else: "var(--paper)") & "\" stroke=\"var(--primary)\" stroke-width=\"2\"/>"
  s.add &"<circle cx=\"{px(eyeX)}\" cy=\"{py(eyeY)}\" r=\"6\" fill=\"var(--ink)\"/><text class=\"lab\" x=\"4\" y=\"{py(eyeY + 0.35)}\">eye</text>"
  frame(s, "A ray that walks over the snow, with the free circle of every step", sideHigh)

proc walkFacts*(angle: float; steps: int): string =
  let r = walk(angle, steps)
  let n = r.places.len
  let word = (if n == 1: "step" else: "steps")
  if r.met: &"<span>it met something after <b>{n}</b> {word}, <b>{r.gone:.2f}</b> m away</span>"
  elif n == steps: &"<span><b>{n}</b> {word}, <b>{r.gone:.2f}</b> m so far</span>"
  else: &"<span>it left the picture after <b>{n}</b> {word}</span>"

proc walkPanel*(angle: float; steps: int): string =
  "<p class=\"app-facts\" data-facts>" & walkFacts(angle, steps) & "</p><div class=\"app-photo app-free\"><div data-side>" & walkDrawing(angle, steps) & "</div>" &
    dragRay & "</div>" & scale("Steps it may take", $steps, 1, mostSteps, steps, "one", $mostSteps, "How many steps the ray may take")

# ------------------------------------------------------------------------------------------------------ the landscape

const
  suns* = [("night", -14), ("dusk", 1), ("morning", 14), ("noon", 42)]
  layers* = [("steps", "How many steps each ray took: dark is few, light is many. The rays that pass close by an edge need the most."),
    ("how far", "How far each ray walked. Near is light."),
    ("facing", "Which way each surface looks. It is found by asking the distance six more times, a little to each side: it grows fastest straight away from the surface."),
    ("light", "One lamp, one grey stuff. A surface that looks at the lamp is light."),
    ("shadow", "A second ray walks from each place towards the lamp. If it meets something, there is shadow. If it only just passes, there is half shadow."),
    ("colours", "Each thing gets its colour, the sky lights the snow blue, and the lake sends a ray up again."),
    ("air", "Far things fade into the sky. This is the whole picture.")]

func sunWords*(sun: int): string =
  let what = if sun < -8: "night" elif sun < 0: "just under the horizon" elif sun < 8: "low" elif sun < 25: "morning" else: "high"
  if sun < 0: &"{what}, <b>{-sun}°</b> below" else: &"{what}, <b>{sun}°</b>"

func namesOf(a: openArray[(string, int)]): seq[string] =
  for (name, _) in a: result.add name
func paintedIn*(moving, still: string): string =
  ## The two times above the landscape. Each has a line of its own, also while it is only "…", so that the picture does not jump under a finger.
  "<span class=\"app-row\">while it moves: " & moving & "</span><span class=\"app-row\">once it stops: " & still & "</span>"

func layerNames(): seq[string] =
  for i, (name, _) in layers: result.add $(i + 1) & " " & name

proc landPanel*(still: string; sun: int): string =
  "<p class=\"app-facts\" data-facts>" & paintedIn("…", "…") & "</p><div class=\"app-photo\"><div data-still>" & still & "</div>" & dragLand & "</div>" &
    scale("Height of the sun", sunWords(sun), -20, 50, sun, "night", "noon", "How high the sun stands, in degrees") & buttons("Go to", namesOf(suns), 2) &
    "<p class=\"app-note\" data-gpu></p>"

proc layerPanel*(still: string; layer, steps: int): string =
  "<p class=\"app-facts\" data-facts>" & paintedIn("…", "…") & "</p><div class=\"app-photo\"><div data-still>" & still & "</div>" & dragLand & "</div>" & buttons("", layerNames(), layer - 1) &
    "<p class=\"app-note\" data-note>" & layers[layer - 1][1] & "</p>" &
    scale("Steps a ray may take", $steps, 5, 160, steps, "5", "160", "How many steps a ray may take") & "<p class=\"app-note\" data-gpu></p>"
