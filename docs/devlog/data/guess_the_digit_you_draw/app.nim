## The figure of the post *Guess the digit you draw*: a board for a finger, and scikit-learn on narry's arrays, in Python in a worker, that looks at it.
## Nothing is downloaded until *Wake it up* is pressed; the board can be drawn on before, and while Python is on its way. Compiled with `nim js`.
import std/[asyncjs, dom, json, jsffi, strformat, strutils]
import ../../../playground/pyworker
import board

const
  recipe = staticRead("guess.py")
  home = "../../assets/pyodide/"
  wheels = ["scikit-learn", "narry-0.3.0-py3-none-pyemscripten_2026_0_wasm32.whl"]   # scikit-learn brings NumPy, SciPy, joblib and threadpoolctl
  welcome = "<text x=\"160\" y=\"165\">Draw a digit here, as large as you like</text>"
  asleep = "It is still asleep."

proc fetchText(address: cstring): Future[cstring] {.importjs: "fetch(new URL(#, document.baseURI)).then(r => { if (!r.ok) throw new Error('digits.txt: ' + r.status); return r.text(); })".}
proc now(): float {.importjs: "performance.now()".}
proc `hidden=`(e: Element; off: bool) {.importjs: "#.hidden = #".}
proc hold(e: Element; ev: Event) {.importjs: "#.setPointerCapture(#.pointerId)".}
proc pointer(ev: Event): int {.importjs: "#.pointerId".}
proc place(e: Element; ev: Event): seq[float] {.importjs: "((e, ev) => { const r = e.getBoundingClientRect(); return [(ev.clientX - r.left) / r.width * 320, (ev.clientY - r.top) / r.height * 320]; })(#, #)".}
proc still(e: Element; name: cstring) {.importjs: "#.addEventListener(#, ev => ev.preventDefault(), {passive: false})".}
proc closestDigit(ev: Event): cstring {.importjs: "((b) => b ? b.dataset.d : '')(#.target.closest('button[data-d]'))".}
proc plain(svg: cstring): cstring {.importjs: "(#).replace(/[<]style>[^]*?<\\/style>/, '').replace('arr alone', 'arr')".}
  ## narry's picture without its own colours: inside the page it wears the page's.

proc fill(root: Element) =
  root.innerHTML = cstring("<div class=\"app-touch\">" & board(welcome) & "</div>" &
    "<p class=\"app-guess\" aria-live=\"polite\">" & asleep & "</p><div class=\"app-chances\">" & ten(Answer(), -1) & "</div><p class=\"app-note\"></p>" &
    "<div class=\"app-buttons\"><button type=\"button\" class=\"app-on app-wake\">Wake it up</button><button type=\"button\" class=\"app-undo\">Undo</button>" &
    "<button type=\"button\" class=\"app-wipe\">New sheet</button></div>" &
    "<p class=\"app-where\" role=\"status\">Waking it up downloads about 30 MB from this site: Python and scikit-learn. You can draw meanwhile.</p>" &
    "<div class=\"app-sees\" hidden><div></div><p>This is all it sees: your drawing, set upright, stretched to one size, in 64 squares.</p></div>")
  let sheet = root.querySelector(".app-board")
  let wake = root.querySelector(".app-wake")
  let status = root.querySelector(".app-where")
  let seen = root.querySelector(".app-sees")
  let guessed = root.querySelector(".app-guess")
  let chances = root.querySelector(".app-chances")
  let note = root.querySelector(".app-note")
  let sees = root.querySelector(".app-sees div")

  var
    strokes: seq[Stroke]
    drawing = false          # a finger is down
    finger = -1
    version = 0              # of the drawing: an answer about an older one keeps its colours to itself
    asked = -1               # the version last sent
    busy = false
    awake = false
    python: Python
    last: Answer
    lastOf = -1              # the version `last` is about
    chosen = -1              # the digit the reader asks about, or -1 for the guess

  proc paint() =
    if strokes.len == 0: sheet.innerHTML = welcome
    elif drawing or lastOf != version: sheet.innerHTML = cstring(drawn(strokes))
    else: sheet.innerHTML = cstring(judged(last, if chosen < 0: last.best else: chosen))

  proc tell() =
    let known = lastOf >= 0 and strokes.len > 0
    seen.hidden = not known
    if not known:
      guessed.textContent = cstring(if not awake: asleep else: "Show me a digit.")
      chances.innerHTML = cstring(ten(Answer(), -1))
      note.textContent = ""
      return
    let about = if chosen < 0: last.best else: chosen
    guessed.textContent = cstring(last.guess)
    chances.innerHTML = cstring(ten(last, about))
    note.textContent = cstring(if drawing: "" else: last.reason(about))
    sees.innerHTML = plain(cstring(last.seen))

  proc look() {.async.} =
    ## Asks about the drawing as it is now, and again while it has changed meanwhile.
    if busy or not awake: return
    busy = true
    while strokes.len > 0 and asked != version:
      asked = version
      try:
        let got = await python.call("answer", cstring($(%strokes)))
        if strokes.len > 0:
          last = readAnswer(parseJson($got.to(cstring)))
          lastOf = asked
          tell()
          if not drawing: paint()
      except:
        status.textContent = cstring("Something went wrong: " & problem())
        break
    busy = false

  proc changed() =
    inc version
    paint()
    discard look()

  proc press() {.async.} =
    wake.disabled = true
    let begun = now()
    proc seconds(): string = formatFloat((now() - begun) / 1000, ffDecimal, 0).strip(chars = {'.'}, leading = false)
    try:
      let digits = fetchText(home & "digits.txt")
      python = newPython(wheels, recipe, proc (what: cstring) =
        status.textContent = cstring(case $what
          of "python": "1 of 3: Python is on its way."
          of "packages": "2 of 3: now scikit-learn, the largest part."
          else: "3 of 3: it is learning, from thousands of digits."), home)
      let n = (await python.call("begin", await digits)).to(int)
      awake = true
      wake.hidden = true
      status.textContent = cstring(&"Awake after {seconds()} seconds. It has just learnt from {n} digits, here in your browser.")
      tell()
      await look()
    except:
      status.textContent = cstring("It did not wake up here: " & problem())
      wake.disabled = false

  sheet.still("touchstart")
  sheet.addEventListener("pointerdown", proc (e: Event) =
    if drawing: return       # one finger at a time
    e.preventDefault()
    sheet.hold(e)
    finger = e.pointer
    drawing = true
    chosen = -1
    let p = sheet.place(e)
    strokes.add Stroke(@[[p[0], p[1]]])
    changed())
  sheet.addEventListener("pointermove", proc (e: Event) =
    if not drawing or e.pointer != finger: return
    let p = sheet.place(e)
    let before = strokes[^1][^1]
    let (dx, dy) = (p[0] - before[0], p[1] - before[1])
    if dx * dx + dy * dy < 16: return
    strokes[^1].add [p[0], p[1]]
    changed())
  proc lift(e: Event) =
    if not drawing or e.pointer != finger: return
    drawing = false
    paint()
    tell()
    discard look()
  sheet.addEventListener("pointerup", lift)
  sheet.addEventListener("pointercancel", lift)
  chances.addEventListener("click", proc (e: Event) =
    let d = $e.closestDigit
    if d.len == 0 or lastOf < 0 or strokes.len == 0: return
    chosen = if parseInt(d) == last.best: -1 else: parseInt(d)
    tell()
    paint())
  root.querySelector(".app-undo").addEventListener("click", proc (e: Event) =
    if strokes.len == 0 or drawing: return
    strokes.setLen(strokes.len - 1)
    chosen = -1
    changed()
    tell())
  root.querySelector(".app-wipe").addEventListener("click", proc (e: Event) =
    if drawing: return
    strokes.setLen(0)
    chosen = -1
    changed()
    tell())
  wake.addEventListener("click", proc (e: Event) = discard press())

if inWorker(): serve()
else:
  for root in document.querySelectorAll(".app[data-app=digit]"): fill(root)
