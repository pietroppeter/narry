## The two figures to press of the post: narry computes on the GPU of whoever reads the page. Compiled with `nim js` when the page
## is built, with the flags of `nim.cfg` beside this file.
import std/[algorithm, dom, strformat, strutils]
import narry, narry/pages
import waves

type
  Context {.importjs: "CanvasRenderingContext2D".} = ref object
  ImageData {.importjs: "ImageData".} = ref object
  Bytes {.importjs: "Uint8ClampedArray".} = ref object

proc getContext(canvas: Element): Context {.importjs: "#.getContext('2d', {willReadFrequently: true})".}
proc createImageData(c: Context; w, h: int): ImageData {.importjs: "#.createImageData(#, #)".}
proc putImageData(c: Context; d: ImageData; x, y: int) {.importjs: "#.putImageData(#, #, #)".}
proc getImageData(c: Context; x, y, w, h: int): ImageData {.importjs: "#.getImageData(#, #, #, #)".}
proc data(d: ImageData): Bytes {.importjs: "#.data".}
proc `[]=`(b: Bytes; i: int; x: float) {.importjs: "#[#] = #".}
proc `[]`(b: Bytes; i: int): float {.importjs: "#[#]".}
proc size(canvas: Element; w, h: int) {.importjs: "((c, w, h) => { c.width = w; c.height = h; })(#, #, #)".}
proc token(name: cstring): cstring {.importjs: "getComputedStyle(document.documentElement).getPropertyValue(#).trim()".}
proc fill(c: Context; colour: cstring) {.importjs: "#.fillStyle = #".}
proc fillRect(c: Context; x, y, w, h: int) {.importjs: "#.fillRect(#, #, #, #)".}
proc valueText(e: Element): cstring {.importjs: "#.value".}
proc now(): float {.importjs: "performance.now()".}
proc frame(): Future[void] {.importjs: "new Promise(f => requestAnimationFrame(f))".}
proc pause(): Future[void] {.importjs: "new Promise(f => setTimeout(f, 20))".}
proc inView(e: Element): bool {.importjs: "((r) => !document.hidden && r.bottom > 0 && r.top < innerHeight)(#.getBoundingClientRect())".}
proc still(): bool {.importjs: "matchMedia('(prefers-reduced-motion: reduce)').matches".}
proc copyText(s: cstring) {.importjs: "navigator.clipboard.writeText(#)".}
proc browserName(): cstring {.importjs: "(navigator.userAgent)".}
proc escaped(s: string): string = s.multiReplace(("&", "&amp;"), ("<", "&lt;"))

proc ms(x: float): string = (if x < 9.95: &"{x:.1f}" else: $int(x + 0.5)) & " ms"

# ---------------------------------------------------------------------------------------- waves from two stones

const
  rows = 240
  columns = 360

let asker = document.createElement("canvas").getContext()
proc colour(name: string): array[3, float] =
  ## A colour of the look, asked of a canvas, which knows every way to write one.
  asker.fill(token(name.cstring))
  asker.fillRect(0, 0, 1, 1)
  let d = asker.getImageData(0, 0, 1, 1).data
  for b in 0 .. 2: result[b] = d[b]

proc paint(context: Context; image: ImageData; heights: Values) =
  ## A pixel for each number: one colour below the level of the water, another above.
  let (low, middle, high) = (colour("--secondary"), colour("--photo-light"), colour("--primary"))
  let bytes = image.data
  for i in 0 ..< rows * columns:
    let v = heights.f[i] / 1.4
    let t = min(abs(v), 1.0)
    for b in 0 .. 2:
      let far = (if v > 0: high[b] else: low[b])
      bytes[4 * i + b] = middle[b] + t * (far - middle[b])
    bytes[4 * i + 3] = 255.0
  context.putImageData(image, 0, 0)

proc stones(root: Element) {.async.} =
  root.innerHTML = cstring("<canvas class=\"app-paint\" role=\"img\" aria-label=\"Waves from two stones in the water\"></canvas>" &
    "<label class=\"app-title\">How far apart the stones fall <input type=\"range\" min=\"0\" max=\"40\" value=\"20\"></label>" &
    "<p class=\"app-note\" data-note>Asking the browser for a GPU…</p>")
  let canvas = root.querySelector("canvas")
  let slide = root.querySelector("input")
  let note = root.querySelector("[data-note]")
  canvas.size(columns, rows)
  let context = canvas.getContext()
  let image = context.createImageData(columns, rows)
  var backend = bkGpu
  var who = ""
  try:
    await gpuReady()
    who = "narry computes on your GPU"
    if gpuName().len > 0: who.add " (" & escaped(gpuName()) & ")"
  except CatchableError as e:
    backend = bkCpu
    who = "narry computes on the processor, because " & escaped(e.msg.replace("no GPU: ", ""))
  let start = now()
  var (x, y) = grid(rows, columns, backend)
  var frames = 0
  var (counted, since) = (0, now())
  var took = 0.0
  var shown = ""
  while true:
    if canvas.inView:
      try:
        let t = now()
        let heights = water(x, y, parseFloat($slide.valueText) / 10.0, (if still(): 0.0 else: (now() - start) / 1000.0))
        await arrive(heights)
        took = took + now() - t
        paint(context, image, values(heights))
      except CatchableError as e:                 # the browser took the GPU back: ask again, and make the arrays again
        note.innerHTML = cstring("<b>The GPU is gone:</b> " & escaped(e.msg) & ". Asking for it again…")
        await pause()
        try: await gpuReady()
        except CatchableError: backend = bkCpu
        (x, y) = grid(rows, columns, backend)
      inc frames
      inc counted
      if frames == 1 or now() - since > 1000.0:
        shown = &"<b>{who}.</b> {rows * columns} numbers a picture, {ms(took / float(counted))} from the formula to the numbers"
        if frames > 1: shown.add &", {int(float(counted) * 1000.0 / (now() - since) + 0.5)} pictures a second"
        note.innerHTML = cstring(shown & ".")
        (counted, since, took) = (0, now(), 0.0)
    await frame()

# ---------------------------------------------------------------------------------------- what a read costs

proc middle(x: seq[float]): float =
  var s = x
  s.sort()
  s[s.len div 2]

proc formula(x: Array): Array = exp(-(x ^ 2)) * sin(3.0 * x)

proc ways(root: Element) {.async.} =
  var lines: seq[string] = @[]
  var body = ""
  proc show(head: string; over = false) =
    root.innerHTML = cstring("<p class=\"app-note\">" & head & "</p>" & (if body == "": "" else:
      "<table><thead><tr><th>Numbers</th><th>Processor</th><th>GPU, at once</th><th>GPU, later</th></tr></thead><tbody>" & body & "</tbody></table>") &
      (if over: "<div class=\"app-buttons\"><button type=\"button\" data-copy>Copy the results</button></div>" else: ""))
  show("Asking the browser for a GPU…")
  try:
    await gpuReady()
    lines.add gpuName() & " | " & $browserName()
    var same = true
    for n in [1_000, 100_000, 1_000_000]:
      show(&"Computing {insertSep($n, ',')} numbers three ways…")
      await pause()
      let there = linspace(-3.0, 3.0, n, dtype = dtFloat32, backend = bkGpu)
      let here = linspace(-3.0, 3.0, n, dtype = dtFloat32)
      var times: array[3, seq[float]]
      var first, second: Values
      for round in 0 .. 6:                        # the first is not counted: it compiles the kernel
        var t = now()
        discard values(formula(here))
        if round > 0: times[0].add now() - t
        t = now()
        first = values(formula(there))
        if round > 0: times[1].add now() - t
        await pause()
        t = now()
        let y = formula(there)
        await arrive(y)
        second = values(y)
        if round > 0: times[2].add now() - t
        await pause()
      for k in 0 ..< n:
        if first.f[k] != second.f[k]: same = false
      body.add &"<tr><td>{insertSep($n, ',')}</td><td>{ms(middle(times[0]))}</td><td>{ms(middle(times[1]))}</td><td>{ms(middle(times[2]))}</td></tr>"
      lines.add &"{n} | processor {middle(times[0]):.2f} | at once {middle(times[1]):.2f} | later {middle(times[2]):.2f}"
    lines.add "same bits: " & $same
    show(&"<b>{escaped(gpuName())}.</b> " & (if same: "The two ways to read give the same numbers, every bit." else:
      "<b>The two ways to read do not give the same numbers here</b>: please tell us, with the button."), over = true)
    let all = lines.join("\n")
    root.querySelector("[data-copy]").addEventListener("click", proc (ev: Event) =
      copyText(all.cstring)
      ev.target.innerHTML = "Copied")
  except CatchableError as e:
    show("It stopped: " & escaped(e.msg))

for root in document.querySelectorAll(".app[data-app=\"stones\"]"): discard stones(root)
for root in document.querySelectorAll(".app[data-app=\"ways\"]"):
  let r = root
  r.innerHTML = "<div class=\"app-buttons\"><button type=\"button\">Read numbers from my GPU, both ways</button></div>"
  r.querySelector("button").addEventListener("click", proc (ev: Event) = discard ways(r))
