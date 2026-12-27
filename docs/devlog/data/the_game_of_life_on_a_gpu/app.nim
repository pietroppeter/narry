## The four figures to press of the post *The game of life, on a GPU*, compiled with `nim js` when the page is built, with the flags
## of nim.cfg beside this file.
import std/[asyncjs, dom, math, strformat, strutils]
import narry, narry/pages
import gpu, ways, inplace, gates
from loops import generation, randomBoard
from ../game_of_life_on_an_array/life import gliderGun, rPentomino

const
  oneCell = staticRead("life.wgsl")
  manyCells = staticRead("bits.wgsl")
  trail = staticRead("glow.wgsl")
  shown = staticRead("show.wgsl")

type
  Context {.importjs: "CanvasRenderingContext2D".} = ref object
  Pixel = array[4, float]

proc getContext(canvas: Element): Context {.importjs: "#.getContext('2d', {willReadFrequently: true})".}
proc fill(c: Context; colour: cstring) {.importjs: "#.fillStyle = #".}
proc fillRect(c: Context; x, y, w, h: int) {.importjs: "#.fillRect(#, #, #, #)".}
proc byteOf(c: Context; i: int): float {.importjs: "#.getImageData(0, 0, 1, 1).data[#]".}
proc token(name: cstring): cstring {.importjs: "getComputedStyle(document.documentElement).getPropertyValue(#).trim()".}
proc size(canvas: Element; w, h: int) {.importjs: "((c, w, h) => { if (c.width !== w || c.height !== h) { c.width = w; c.height = h; } })(#, #, #)".}
proc screenWide(canvas: Element): int {.importjs: "((c) => Math.min(1920, Math.round(c.clientWidth * (window.devicePixelRatio || 1))))(#)".}
proc closest(e: Element; what: cstring): Element {.importjs: "#.closest(#)".}
proc valueOf(e: Element): int {.importjs: "Number(#.value)".}
proc setValue(e: Element; x: int) {.importjs: "#.value = #".}
proc hide(e: Element; hidden: bool) {.importjs: "#.hidden = #".}
proc now(): float {.importjs: "performance.now()".}
proc nextFrame(f: proc ()) {.importjs: "requestAnimationFrame(#)".}
proc pause(): Future[void] {.importjs: "new Promise(f => setTimeout(f, 20))".}
proc inView(e: Element): bool {.importjs: "((r) => !document.hidden && r.bottom > 0 && r.top < innerHeight)(#.getBoundingClientRect())".}
proc still(): bool {.importjs: "matchMedia('(prefers-reduced-motion: reduce)').matches".}
proc capture(e: Element; ev: Event) {.importjs: "#.setPointerCapture(#.pointerId)".}
proc acrossOf(e: Element; ev: Event): float {.importjs: "((e, v) => { const r = e.getBoundingClientRect(); return (v.clientX - r.left) / r.width; })(#, #)".}
proc downOf(e: Element; ev: Event): float {.importjs: "((e, v) => { const r = e.getBoundingClientRect(); return (v.clientY - r.top) / r.height; })(#, #)".}
proc copyText(s: cstring) {.importjs: "navigator.clipboard.writeText(#)".}
proc browserName(): cstring {.importjs: "(navigator.userAgent)".}
proc largestAsked(): int {.importjs: "(globalThis.narryLargest || 16384)".}   # a smaller one in our test, which has no GPU
proc escaped(s: string): string = s.multiReplace(("&", "&amp;"), ("<", "&lt;"))
proc ms(x: float): string = (if x < 0.095: &"{x:.3f}" elif x < 9.95: &"{x:.2f}" else: insertSep($int(x + 0.5), ','))

let asker = document.createElement("canvas").getContext()
proc colour(name: string): Pixel =
  ## A colour of the look, asked of a canvas, which knows every way to write one.
  asker.fill(token(name.cstring))
  asker.fillRect(0, 0, 1, 1)
  for b in 0 .. 2: result[b] = asker.byteOf(b) / 255.0
  result[3] = 1.0

const noGpu = "This browser gives a page no GPU. Safari has WebGPU from version 26, and Chrome on most devices. The board of " &
  "<a href=\"../game-of-life-on-an-array/#play-it\">Game of Life on an array</a> plays without one."

# ------------------------------------------------------------------------------------------------ the board

const
  columns = 960
  rows = 640
  speeds = [2, 6, 15, 60, 240, 960]            ## generations a second
  closeness = [1, 2, 4, 8, 16, 32]
  starts = [("random", "random", 0, 3), ("gun", "glider gun", 3, 3), ("pentomino", "five cells", 3, 3), ("line", "a long line", 0, 3), ("clear", "empty board", 3, 2)]
    ## What a button puts on the board: its name, its text, and where the two sliders go.

proc sentence(what: string): string =
  case what
  of "random": "Three cells in ten, by chance. Most die at once. What is left blinks, stands still or walks."
  of "gun": "Bill Gosper's gun, of 1970. Every thirty generations it sends off a glider."
  of "pentomino": "Five cells, the R-pentomino. They settle after 1,103 generations. Make it faster, and look from further away."
  of "line": "A line of 800 cells, one cell thick. The rule does the rest."
  else: "Nobody is alive. Draw something."

proc slider(name, title, value: string; at, last: int; low, high: string): string =
  &"<div class=\"app-scale\"><p><b>{title}</b> <span data-says=\"{name}\">{value}</span></p><input type=\"range\" min=\"0\" max=\"{last}\" value=\"{at}\" data-slide=\"{name}\" aria-label=\"{title}\">" &
    &"<p class=\"app-ends\"><span>{low}</span><span>{high}</span></p></div>"

proc boardFigure(root: Element; g: Gpu) {.async.} =
  var html = "<p class=\"app-facts\" data-facts>&nbsp;</p><div class=\"app-photo app-draw\"><canvas role=\"img\" aria-label=\"The board\"></canvas><span class=\"app-drag\">draw here with a finger</span></div>" &
    "<div class=\"app-buttons\"><button type=\"button\" data-play></button><button type=\"button\" data-one>one generation</button></div>" &
    slider("speed", "Speed", "", 3, speeds.high, "slow", "fast") & slider("close", "How close you look", "", 0, closeness.high, "the whole board", "a few cells") &
    "<div class=\"app-buttons app-of\"><span>Start from</span>"
  for (name, text, _, _) in starts: html.add &"<button type=\"button\" data-start=\"{name}\">{text}</button>"
  root.innerHTML = cstring(html & "</div><p class=\"app-note\" data-note></p>")
  let canvas = root.querySelector("canvas")
  let life = await g.kernel(oneCell)
  let glowing = await g.kernel(trail)
  let painter = await g.painter(shown)
  var board = g.room(columns * rows)
  var next = g.room(columns * rows)
  let glow = g.room(columns * rows)
  var playing = not still()
  var generations = 0
  var chance = 2026
  var drawing = false
  var last: array[2, float]
  var fresh = true

  proc speed(): int = speeds[root.querySelector("[data-slide=\"speed\"]").valueOf]
  proc closer(): int = closeness[root.querySelector("[data-slide=\"close\"]").valueOf]

  proc labels() =
    root.querySelector("[data-play]").innerHTML = (if playing: "pause" else: "play")
    root.querySelector("[data-says=\"speed\"]").innerHTML = cstring(&"up to <b>{speed()}</b> generations a second")
    let c = closer()
    root.querySelector("[data-says=\"close\"]").innerHTML = cstring(&"<b>{columns div c}</b> by <b>{rows div c}</b> cells")
    fresh = true

  proc advance(times: int) =
    ## The two boards change places after each generation, so after an odd number the new one is in `next`.
    g.run(life, board, next, columns, rows, times)
    if times mod 2 == 1: swap(board, next)
    generations += times
    fresh = true

  proc put(what: string) =
    ## A new board, written from here to the GPU.
    let cells = newWords(columns * rows)
    proc pattern(p: openArray[string]) =
      for r, line in p:
        for c, x in line:
          if x == 'O': cells[(rows div 2 - p.len div 2 + r) * columns + columns div 2 - line.len div 2 + c] = 1'u32
    case what
    of "random":
      for i in 0 ..< cells.len:
        chance = (chance * 75) mod 65537
        if chance mod 10 < 3: cells[i] = 1'u32
    of "gun": pattern(gliderGun)
    of "pentomino": pattern(rPentomino)
    of "line":
      for c in 80 ..< 880: cells[rows div 2 * columns + c] = 1'u32
    else: discard
    g.write(board, 0, cells)
    g.write(glow, 0, newWords(columns * rows))
    generations = 0
    for (name, _, close, fast) in starts:
      if name == what:
        root.querySelector("[data-slide=\"close\"]").setValue(close)
        root.querySelector("[data-slide=\"speed\"]").setValue(fast)
    for b in root.querySelectorAll("[data-start]"): b.className = (if $b.getAttribute("data-start") == what: "app-on" else: "")
    root.querySelector("[data-note]").innerHTML = cstring(sentence(what))
    labels()

  proc draw(x, y: float) =
    ## Life under the finger: about half of the cells near it, by chance.
    let near = max(9 div closer(), 1)
    let c = int(((x - 0.5) / float(closer()) + 0.5) * float(columns))
    let r = int(((y - 0.5) / float(closer()) + 0.5) * float(rows))
    let one = newWords(1)
    one[0] = 1'u32
    for dr in -near .. near:
      for dc in -near .. near:
        chance = (chance * 75) mod 65537
        if (dr == 0 and dc == 0) or (closer() < 8 and dr * dr + dc * dc <= near * near and chance mod 2 == 0):
          if r + dr in 0 ..< rows and c + dc in 0 ..< columns: g.write(board, (r + dr) * columns + c + dc, one)
    fresh = true

  canvas.addEventListener("pointerdown", proc (ev: Event) =
    canvas.capture(ev)
    drawing = true
    last = [canvas.acrossOf(ev), canvas.downOf(ev)]
    draw(last[0], last[1])
    root.querySelector(".app-drag").hide(true))
  canvas.addEventListener("pointermove", proc (ev: Event) =
    if not drawing: return
    let (x, y) = (canvas.acrossOf(ev), canvas.downOf(ev))
    let steps = min(max(int(hypot(x - last[0], (y - last[1]) * 2.0 / 3.0) * float(columns div closer()) / (if closer() < 8: 6.0 else: 0.7)), 1), 200)
    for k in 1 .. steps:
      let t = float(k) / float(steps)
      draw(last[0] + t * (x - last[0]), last[1] + t * (y - last[1]))
    last = [x, y])
  for name in ["pointerup", "pointercancel"]:
    canvas.addEventListener(name, proc (ev: Event) = drawing = false)
  root.addEventListener("input", proc (ev: Event) = labels())
  root.addEventListener("click", proc (ev: Event) =
    let target = Element(ev.target)
    let start = target.closest("[data-start]")
    if start != nil: put($start.getAttribute("data-start"))
    elif target.closest("[data-play]") != nil:
      playing = not playing
      labels()
    elif target.closest("[data-one]") != nil:
      playing = false
      labels()
      advance(1))

  var before = now()
  var owed = 0.0
  var (counted, since, rate) = (0, now(), 0.0)
  var paints = 0
  var waiting = false
  var quiet = 0
  var paper, past, alive: Pixel
  proc picture() =
    if g.lost: return
    nextFrame(picture)
    let t = now()
    if not canvas.inView: (counted, since) = (0, t); return
    if waiting: return                            # the GPU is still at the last picture
    let passed = min(t - before, 500.0)
    before = t
    if playing and not drawing:                   # while a finger draws, time stands still
      owed = min(owed + passed / 1000.0 * float(speed()), 32.0)
      let times = int(owed)
      if times > 0:
        advance(times)
        owed -= float(times)
        counted += times
    if t - since > 500.0:
      rate = float(counted) * 1000.0 / (t - since)
      (counted, since) = (0, t)
      root.querySelector("[data-facts]").innerHTML = cstring(&"<span>generation <b>{insertSep($generations, ',')}</b></span> <span><b>{insertSep($(columns * rows), ',')}</b> cells</span> " &
        (if playing: &"<span><b>{int(rate + 0.5)}</b> generations a second</span>" else: "<span>standing still</span>"))
    if not (playing or fresh or paints < quiet + 60): return
    if paints mod 60 == 0: (paper, past, alive) = (colour("--paper"), colour("--secondary"), colour("--primary"))   # the reader may turn the light off
    inc paints
    if playing or fresh: quiet = paints           # a second more, for the trail to fade
    fresh = false
    let w = canvas.screenWide
    canvas.size(w, w * 2 div 3)
    g.run(glowing, board, glow, columns, rows)
    g.paint(canvas, painter, board, glow, floats(@[float(columns), float(rows), float(w), float(w * 2 div 3), float(closer()), 0.0, 0.0, 0.0] & @paper & @past & @alive))
    waiting = true
    g.whenDone(proc () = waiting = false)
  put("random")
  picture()

# ------------------------------------------------------------------------------------------ one board, or two

proc placesFigure(root: Element) =
  root.innerHTML = cstring("<p class=\"app-facts\" data-facts></p><div class=\"app-drawing\"></div>" &
    "<div class=\"app-scale\"><p><b>Cells worked out so far</b></p><input type=\"range\" min=\"0\" max=\"" & $work & "\" value=\"9\" aria-label=\"Cells worked out so far\"><p class=\"app-ends\"><span>none</span><span>all 25</span></p></div>" &
    "<div class=\"app-buttons\"><button type=\"button\" data-step=\"-1\">one back</button><button type=\"button\" data-step=\"1\">next cell</button></div>")
  let slide = root.querySelector("input")
  proc show() =
    root.querySelector(".app-drawing").innerHTML = cstring(boards(slide.valueOf))
    root.querySelector("[data-facts]").innerHTML = cstring(said(slide.valueOf))
  root.addEventListener("input", proc (ev: Event) = show())
  root.addEventListener("click", proc (ev: Event) =
    let b = Element(ev.target).closest("[data-step]")
    if b != nil:
      slide.setValue(slide.valueOf + parseInt($b.getAttribute("data-step")))
      show())
  show()

# --------------------------------------------------------------------------------------------- a gate of gliders

const
  stages = [(sClock, "the clock"), (sNot, "a bit, and not"), (sAnd, "and")]
  shownBits = 8                                   ## how many beats the table keeps

proc stageSays(stage: Stage): string =
  case stage
  of sClock: "The gun sends a glider every 30 generations. This is the beat, a row of ones. The hook at the end swallows them, so that they do no harm."
  of sNot: "A glider of A is a 1, and a gap is a 0. Where it meets a glider of the clock both are gone. So what arrives at the end is the opposite of A."
  of sAnd: "The clock meets A first and then B. A glider of B gets through only where A has made a hole. So B goes on when A <b>and</b> B are 1, and the clock when neither is."

proc gatesFigure(root: Element) =
  var html = "<div class=\"app-buttons\">"
  for (stage, text) in stages: html.add &"<button type=\"button\" data-stage=\"{ord(stage)}\">{text}</button>"
  root.innerHTML = cstring(html & "</div><p class=\"app-note\" data-note></p><div class=\"app-drawing\"></div>" &
    "<div class=\"app-buttons\"><button type=\"button\" data-bit=\"A\"></button><button type=\"button\" data-bit=\"B\"></button>" &
    "<button type=\"button\" data-all></button><button type=\"button\" data-play></button></div><div data-table></div>")
  var gate = newGate(sNot)
  var (a, b, all, playing) = (true, false, false, not still())

  proc labels() =
    for e in root.querySelectorAll("[data-stage]"): e.className = (if $e.getAttribute("data-stage") == $ord(gate.stage): "app-on" else: "")
    let (first, second) = (root.querySelector("[data-bit=\"A\"]"), root.querySelector("[data-bit=\"B\"]"))
    first.innerHTML = cstring(if all: "A sends" else: &"A sends {int(a)}")
    second.innerHTML = cstring(if all: "B sends" else: &"B sends {int(b)}")
    first.className = (if a and not all: "app-on" else: "")
    second.className = (if b and not all: "app-on" else: "")
    first.hide(gate.stage == sClock)
    second.hide(gate.stage != sAnd)
    let every = root.querySelector("[data-all]")
    every.hide(gate.stage != sAnd)
    every.innerHTML = "all four pairs"
    every.className = (if all: "app-on" else: "")
    root.querySelector("[data-play]").innerHTML = (if playing: "pause" else: "play")
    root.querySelector("[data-note]").innerHTML = cstring(stageSays(gate.stage))

  proc table() =
    ## The last bits that have an answer, one column for each beat.
    if gate.stage == sClock:
      root.querySelector("[data-table]").innerHTML = ""
      return
    let last = gate.answers
    proc line(name: string; bits: seq[bool]; later: int): string =
      result = &"<tr><td>{name}</td>"
      for k in last - shownBits ..< last: result.add(if k < 0: "<td>&nbsp;</td>" else: &"<td>{int(bits[k + later])}</td>")
      result.add "</tr>"
    var rows = line("A", gate.sentA, 0)
    if gate.stage == sAnd: rows.add line("B", gate.sentB, 0) & line("<b>A and B</b>", gate.aside, travel) & line("<b>neither</b>", gate.ahead, travel)
    else: rows.add line("<b>not A</b>", gate.ahead, travel)
    root.querySelector("[data-table]").innerHTML = cstring("<table><tbody>" & rows & "</tbody></table><p class=\"app-note\">One column for each beat, the newest on the right. A bit needs five beats to reach the end.</p>")

  proc advance() =
    let k = gate.generation div beat
    if all: gate.advance(k mod 4 >= 2, k mod 2 == 1)
    else: gate.advance(a, b)

  proc show() = root.querySelector(".app-drawing").innerHTML = cstring(gate.drawing)
  proc begin(stage: Stage) =
    gate = newGate(stage)
    all = stage == sAnd
    for k in 1 .. (travel + shownBits) * beat: advance()
    labels()
    table()
    show()

  root.addEventListener("click", proc (ev: Event) =
    let target = Element(ev.target)
    let stage = target.closest("[data-stage]")
    let bit = target.closest("[data-bit]")
    if stage != nil: begin(Stage(parseInt($stage.getAttribute("data-stage"))))
    elif bit != nil:
      all = false
      if $bit.getAttribute("data-bit") == "A": a = not a
      else: b = not b
    elif target.closest("[data-all]") != nil: all = true
    elif target.closest("[data-play]") != nil: playing = not playing
    labels())

  var (before, owed) = (now(), 0.0)
  proc picture() =
    nextFrame(picture)
    let t = now()
    let passed = min(t - before, 100.0)
    before = t
    if not playing or not root.inView: return
    owed += passed * 0.045                        # 45 generations a second, a beat and a half
    if owed < 1.0: return
    while owed >= 1.0:
      advance()
      owed -= 1.0
      if gate.generation mod beat == 0: table()
    show()
  begin(sNot)
  picture()

# --------------------------------------------------------------------------------------- how large can it be

type
  Way = object
    name, where: string
    first, last: int             ## the sides to try: a board that does not fit in memory is not asked for
    times: seq[(int, float)]     ## side, milliseconds a generation

const enough = 1000.0 / 60.0     ## a screen shows 60 pictures a second

proc cellsOf(side: int): seq[int] =
  for c in randomBoard(side, side, 2026): result.add int(c)

proc wordsOf(cells: seq[int]; perWord: int): Words =
  result = newWords(cells.len div perWord)
  for i, c in cells:
    if c == 1: result[i div perWord] = result[i div perWord] or (1'u32 shl uint32(i mod perWord))

proc byKernel(g: Gpu; p: Program; perWord, side, times: int): Future[(float, Words)] {.async.} =
  ## Milliseconds a generation, and the last board, of `times` generations from a random board. A larger board repeats a small one.
  let small = min(side, 256)
  let n = side div perWord * side
  let (a, b) = (g.room(n), g.room(n))
  let part = wordsOf(cellsOf(small), perWord)
  if small == side: g.write(a, 0, part)
  else:
    let row = newWords(n div side * small)
    let wide = side div perWord
    for r in 0 ..< small:
      for c in 0 ..< wide: row[r * wide + c] = part[r * (small div perWord) + c mod (small div perWord)]
    for k in 0 ..< side div small: g.write(a, k * row.len, row)
  discard await g.read(a, 1)
  let t = now()
  var left = times
  while left > 0:                                 # not all in one list: a phone takes the GPU back from a page that keeps it for seconds
    let some = min(left, 16)
    g.run(p, a, b, side div perWord, side, some)
    left -= some
  discard await g.read(a, 1)
  let took = (now() - t) / float(times)
  let last = (if small == side: await g.read(if times mod 2 == 0: a else: b, n) else: newWords(1))
  a.free
  b.free
  return (took, last)

proc byNarry(way: proc (a: Array): Array; bits: bool; backend: Backend; side, times, together: int): Future[(float, Array)] {.async.} =
  ## The same with arrays. After `together` generations it waits for a number, so that the browser can give memory back.
  let small = min(side, 256)
  var tile = reshape(asarray(cellsOf(small), (if bits: dtUint32 else: dtInt32), backend), [small, small])
  if bits: tile = packed(tile)
  var a = astype(tile(tile, [side div small, side div small]), dtype(tile), copy = true)
  await arrive(a[0 .. 0, 0 .. 0])
  let t = now()
  for k in 1 .. times:
    a = way(a)
    if k mod together == 0 or k == times:
      let one = a[0 .. 0, 0 .. 0]
      await arrive(one)
      discard values(one)
  return ((now() - t) / float(times), a)

proc sizesFigure(root: Element; g: Gpu) {.async.} =
  var list: seq[Way]
  let largest = largestAsked()
  var log: seq[string]
  proc show(head: string; over = false) =
    var body = ""
    for w in list:
      if w.times.len == 0: continue
      var fits = 0
      var at = ""
      for (side, t) in w.times:
        if t <= enough: fits = side
        if side == 1024: at = ms(t)
      let more = fits == w.times[^1][0]
      body.add &"<tr><td>{w.name}, {w.where}</td><td>{at}</td><td>{(if fits == 0: \"smaller than \" & $w.times[0][0] else: $fits & (if more: \" or more\" else: \"\"))}</td></tr>"
    root.innerHTML = cstring("<p class=\"app-note\">" & head & "</p>" & (if body == "": "" else:
      "<table><thead><tr><th>Who computes</th><th>1024 by 1024 cells, ms</th><th>Largest side at 60 a second</th></tr></thead><tbody>" & body & "</tbody></table>") &
      (if over: "<div class=\"app-buttons\"><button type=\"button\" data-copy>copy the results</button></div>" else: ""))

  proc measure(w: ptr Way; one: proc (side, times: int): Future[float]) {.async.} =
    ## Doubles the side until a generation takes longer than a picture may.
    var side = w[].first
    while side <= min(w[].last, largest):
      show(&"Playing on {side} by {side} cells: {w[].name}, {w[].where}…")
      await pause()
      discard await one(side, 1)                  # the first compiles the kernels
      var times = 1
      var t = await one(side, times)
      while t * float(times) < 60.0 and times < 1024:
        times = min(times * (if t * float(times) < 10.0: 8 else: 2), 1024)
        t = await one(side, times)
      t = min(t, await one(side, times))
      w[].times.add (side, t)
      log.add &"{w[].name}, {w[].where} | {side} | {t:.4f}"
      if t > enough and side >= 1024: break
      if t > 1000.0: break
      side *= 2

  try:
    let life = await g.kernel(oneCell)
    let bits = await g.kernel(manyCells)
    show("Asking the browser for the GPU…")
    await gpuReady()
    log.add g.name & " | " & $browserName()
    # the same boards first: 100 generations of 256 by 256 cells, every way
    show("Playing 100 generations of 256 by 256 cells every way, to compare the boards…")
    await pause()
    var cells = randomBoard(256, 256, 2026)
    var other = cells
    for k in 1 .. 100:
      generation(cells, other, 256, 256)
      swap(cells, other)
    let fromKernel = (await g.byKernel(life, 1, 256, 100))[1]
    let fromBits = (await g.byKernel(bits, 32, 256, 100))[1]
    var boards: seq[seq[int]]
    for b in [bkGpu, bkCpu]:
      let a = (await byNarry(bySums, false, b, 256, 100, 10))[1]
      await arrive(a)
      boards.add toInts(a)
    for b in [bkGpu, bkCpu]:
      let a = (await byNarry(byBits, true, b, 256, 100, 10))[1]
      let one = unpacked(a, zeros([256, 256], dtInt32, b))
      await arrive(one)
      boards.add toInts(one)
    var wrong, alive = 0
    for i in 0 ..< cells.len:
      let c = int(cells[i])
      alive += c
      if int(fromKernel[i]) != c: inc wrong
      if int((fromBits[i div 32] shr uint32(i mod 32)) and 1'u32) != c: inc wrong
      for b in 0 .. boards.high:
        if boards[b][i] != c: inc wrong
    log.add &"same boards | wrong cells {wrong} | alive {alive}"

    list = @[Way(name: "kernel, a cell in a number", where: "GPU", first: 256, last: 4096), Way(name: "kernel, 32 cells in a number", where: "GPU", first: 256, last: 16384),
      Way(name: "narry, a cell in a number", where: "GPU", first: 256, last: 2048), Way(name: "narry, 32 cells in a number", where: "GPU", first: 256, last: 8192),
      Way(name: "narry, a cell in a number", where: "processor", first: 256, last: 2048), Way(name: "narry, 32 cells in a number", where: "processor", first: 256, last: 4096),
      Way(name: "a loop by hand", where: "processor", first: 256, last: 4096)]
    await measure(addr list[0], proc (side, times: int): Future[float] {.async.} = return (await g.byKernel(life, 1, side, times))[0])
    await measure(addr list[1], proc (side, times: int): Future[float] {.async.} = return (await g.byKernel(bits, 32, side, times))[0])
    proc arrays(way: proc (a: Array): Array; packed: bool; backend: Backend): proc (side, times: int): Future[float] =
      result = proc (side, times: int): Future[float] {.async.} =
        let megabytes = float(side) * float(side) * 4.0 / (if packed: 32.0 else: 1.0) / 1e6 * (if packed: 26.0 else: 8.0)
        return (await byNarry(way, packed, backend, side, min(times, 200), max(int(100.0 / megabytes), 1)))[0]
    await measure(addr list[2], arrays(bySums, false, bkGpu))
    await measure(addr list[3], arrays(byBits, true, bkGpu))
    await measure(addr list[4], arrays(bySums, false, bkCpu))
    await measure(addr list[5], arrays(byBits, true, bkCpu))
    await measure(addr list[6], proc (side, times: int): Future[float] {.async.} =
      var cells = randomBoard(side, side, 2026)
      var next = cells
      let t = now()
      for k in 1 .. times:
        generation(cells, next, side, side)
        swap(cells, next)
      return (now() - t) / float(times))
    show(&"<b>{(if wrong == 0: \"All the boards are the same\" else: $wrong & \" cells are wrong\")}</b> after 100 generations of 256 by 256 cells" &
      (if wrong == 0: &", with {insertSep($alive, ',')} alive." else: ": please tell us, with the button.") & (if g.name == "": "" else: " Your GPU: " & escaped(g.name) & "."), over = true)
    let all = log.join("\n")
    root.querySelector("[data-copy]").addEventListener("click", proc (ev: Event) =
      copyText(all.cstring)
      ev.target.innerHTML = "copied")
  except CatchableError as e:
    show("It stopped: " & escaped(e.msg))

# ------------------------------------------------------------------------------------------------- the start

proc empty(root: Element): Element {.importjs: "((r) => { const n = r.cloneNode(false); r.replaceWith(n); return n; })(#)".}

proc start(turn: int) {.async.} =
  ## Fills the board. If the browser takes the GPU back it starts again, at most three times.
  let g = await openGpu(proc () = (if turn < 3: discard start(turn + 1)))
  for root in document.querySelectorAll(".app[data-app=\"board\"]"):
    if g == nil: root.insertAdjacentHTML("beforeend", cstring("<p class=\"app-note\">" & noGpu & "</p>"))
    else: discard boardFigure(root.empty, g)

proc measureOn(root: Element) {.async.} =
  let g = await openGpu()
  if g == nil: root.innerHTML = cstring("<p class=\"app-note\">" & noGpu & "</p>")
  else: await sizesFigure(root, g)

for root in document.querySelectorAll(".app[data-app=\"places\"]"): placesFigure(root)
for root in document.querySelectorAll(".app[data-app=\"gates\"]"): gatesFigure(root)
for each in document.querySelectorAll(".app[data-app=\"sizes\"]"):
  let root = each
  root.innerHTML = "<div class=\"app-buttons\"><button type=\"button\">measure my device</button></div><p class=\"app-note\">It takes about a minute, and the page may stutter.</p>"
  root.querySelector("button").addEventListener("click", proc (ev: Event) = discard measureOn(root))
discard start(0)
