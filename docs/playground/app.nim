## The playground: programs in Python that the reader changes and runs in the page, with narry in it. `pyworker.nim` runs Python, `playground.py` is
## what Python knows of the page, `programs/` has the programs. A line such as `water = 0.40     # 0.30 to 0.90` gets a slider, which writes in it.
import std/[asyncjs, dom, jsffi, strutils]
import pyworker, pyeditor

const
  setup = staticRead("playground.py")
  wheel = "narry-0.3.0-py3-none-pyemscripten_2026_0_wasm32.whl"
  programs = [
    ("snow", "Crystal", staticRead("programs/snow.py")),
    ("lace", "Lace", staticRead("programs/lace.py")),
    ("life", "Life", staticRead("programs/life.py")),
    ("mandelbrot", "Mandelbrot", staticRead("programs/mandelbrot.py")),
    ("drum", "Drum", staticRead("programs/drum.py")),
    ("magnet", "Magnet", staticRead("programs/magnet.py")),
    ("array", "Array", staticRead("programs/array.py"))]
  between = 50.0           ## milliseconds from one picture to the next, at least

# ---- what std/dom lacks

proc now(): float {.importjs: "performance.now()".}
proc text(e: Element): cstring {.importjs: "#.value".}
proc setText(e: Element; x: cstring) {.importjs: "#.value = #".}
proc rows(e: Element; n: int) {.importjs: "#.rows = #".}
proc hide(e: Element; off: bool) {.importjs: "#.hidden = #".}
proc frame(): Future[void] {.importjs: "new Promise(f => requestAnimationFrame(() => f()))@".}
proc wait(ms: float): Future[void] {.importjs: "new Promise(f => setTimeout(f, #))".}
proc page(address: cstring): cstring {.importjs: "new URL(#, document.baseURI).href".}
proc root(): cstring {.importjs: "(location.pathname.includes('/devlog/') ? '../../' : '../')@".}   ## the way to the top of the site
proc hash(): cstring {.importjs: "location.hash@".}
proc onHash(f: proc ()) {.importjs: "addEventListener('hashchange', #)".}

proc packed(program: cstring): cstring {.importjs: "btoa(String.fromCharCode(...new TextEncoder().encode(#))).replace(/[+]/g, '-').replace(/[/]/g, '_').replace(/=/g, '')".}
proc unpacked(link: cstring): cstring {.importjs: "(t => { try { return new TextDecoder('utf-8', {fatal: true}).decode(Uint8Array.from(atob(t.replace(/-/g, '+').replace(/_/g, '/')), c => c.charCodeAt(0))); } catch { return ''; } })(#)".}
proc send(address: cstring): Future[cstring] {.importjs: """(async address => {
  if (navigator.share && matchMedia('(pointer: coarse)').matches) {
    try { await navigator.share({title: 'Made with narry', url: address}); return 'sent'; } catch (e) { if (e.name === 'AbortError') return ''; }
  }
  try { await navigator.clipboard.writeText(address); return 'copied'; } catch { return 'no'; }
})(#)""".}

proc paint(canvas: Element; numbers: JsObject; high, wide: int; leaning: bool) {.importjs: """((canvas, numbers, high, wide, leaning) => {
  const plain = { willReadFrequently: true }; // in ordinary memory: Safari on a machine without a GPU draws nothing otherwise
  const small = canvas.small ||= document.createElement('canvas'); // one for all the pictures: Safari allows a page only so much canvas
  if (small.width !== wide || small.height !== high) { small.width = wide; small.height = high; }
  small.getContext('2d', plain).putImageData(new ImageData(new Uint8ClampedArray(numbers.buffer, numbers.byteOffset, numbers.length), wide, high), 0, 0);
  const across = wide, down = leaning ? high * Math.sqrt(3) / 2 : high;
  const side = Math.round(Math.min(720, canvas.parentNode.clientWidth) * Math.min(3, devicePixelRatio || 1));
  const scale = Math.min(side / across, side / down), w = Math.round(across * scale), h = Math.round(down * scale);
  if (canvas.width !== w || canvas.height !== h) { canvas.width = w; canvas.height = h; }
  const pen = canvas.getContext('2d', plain);
  pen.fillStyle = 'rgb(' + numbers.slice(0, 3).join(' ') + ')';
  pen.fillRect(0, 0, w, h);
  pen.imageSmoothingEnabled = false;
  if (leaning) for (let row = 0; row < high; row++) {
    const top = Math.round(row * h / high), next = Math.round((row + 1) * h / high);
    pen.drawImage(small, 0, row, wide, 1, scale * (row / 2 - (high - 1) / 4), top, w, next - top);
  } else pen.drawImage(small, 0, 0, w, h);
})(#, #, #, #, #)""".}
  ## A tile for each number. A floor of hexagons is the same picture with each row half a tile further right than the one above.

proc drawing(place: Element; svg: cstring) {.importjs: """((place, text) => {
  const made = new DOMParser().parseFromString(text, 'text/html').querySelector('svg');
  place.replaceChildren();
  if (!made) return;
  const fine = new Set(['svg', 'g', 'rect', 'path', 'line', 'circle', 'polyline', 'polygon', 'text', 'tspan', 'title', 'desc']);
  for (const e of [made, ...made.querySelectorAll('*')]) {
    if (!fine.has(e.localName)) { e.remove(); continue; }
    for (const a of [...e.attributes]) if (/^on|href|^style$$/i.test(a.name)) e.removeAttribute(a.name);
  }
  made.classList.remove('alone');
  place.append(made);
})(#, #)""".}
  ## A drawing in SVG, in the page's own colours. The program may have come with a link from anybody, so nothing but shapes and words gets in.

proc onLine(e: Element; fixed, broken: proc ()) {.importjs: """((e, fixed, broken) => {
  e.addEventListener('input', () => {                 // a phone's keyboard curls the quotes, and Python wants them straight
    const straight = e.value.replace(/[“”„]/g, '"').replace(/[‘’‚]/g, "'").replace(/\u00a0/g, ' ');
    if (straight !== e.value) { const at = e.selectionStart; e.value = straight; e.setSelectionRange(at, at); }
    fixed();
  });
  let mine = false;
  e.addEventListener('beforeinput', ev => {           // a new line starts where the one before it does
    if (mine || (ev.inputType !== 'insertLineBreak' && ev.inputType !== 'insertParagraph')) return;
    const line = e.value.slice(0, e.selectionStart).split('\n').pop();
    const indent = line.match(/^ */)[0] + (/:\s*(\x23.*)?$$/.test(line) ? '    ' : '');
    if (!indent) return;
    ev.preventDefault(); mine = true; document.execCommand('insertText', false, '\n' + indent); mine = false;
  });
  e.addEventListener('keydown', ev => { if (ev.key === 'Enter' && (ev.ctrlKey || ev.metaKey)) { ev.preventDefault(); broken(); } });
})(#, #, #)""".}

# ---- the sliders: lines of the program with a number and its range

type Knob = object
  line: int
  name, now, low, high: string
  decimals: int

func isNumber(s: string): bool =
  s.len > 0 and s.allCharsInSet({'0' .. '9', '.', '-'}) and s[^1] in Digits

func decimals(s: string): int =
  let dot = s.find('.')
  if dot < 0: 0 else: s.len - dot - 1

func knobOf(line: string; number: int): Knob =
  ## The slider of a line, or one without a name. `water = 0.40     # 0.30 to 0.90`
  let half = line.split('#', 1)
  if half.len < 2 or line[0] notin IdentStartChars: return
  let (left, right) = (half[0].split('='), half[1].splitWhitespace)
  if left.len != 2 or right.len != 3 or right[1] != "to": return
  let now = left[1].strip
  if not (isNumber(now) and isNumber(right[0]) and isNumber(right[2]) and validIdentifier(left[0].strip)): return
  Knob(line: number, name: left[0].strip, now: now, low: right[0], high: right[2],
       decimals: max(decimals(right[0]), decimals(right[2])))

func turned(line, name, number: string): string =
  ## The line with another number; its comment stays where it was, if there is room.
  let at = line.find('#')
  alignLeft(name & " = " & number, max(0, at - 2)) & "  " & line[at .. ^1]

# ---- the figure

proc button(name: string; class = ""): Element =
  result = document.createElement("button")
  result.setAttribute("type", "button")
  if class.len > 0: result.setAttribute("class", class.cstring)
  result.textContent = name.cstring

proc fill(root: Element) =
  let still = root.innerHTML
  root.innerHTML = cstring("<div class=\"app-buttons app-programs\" role=\"group\" aria-label=\"Programs\"></div>" &
    "<div class=\"app-stage\"><div class=\"app-drawing\">" & $still & "</div><canvas role=\"img\" aria-label=\"The program's picture\" hidden></canvas></div>" &
    "<p class=\"app-where\" role=\"status\"></p><pre class=\"nb-output app-said\" hidden></pre>" &
    "<div class=\"app-buttons app-does\"><button type=\"button\" class=\"app-run\">Run</button><button type=\"button\" class=\"app-send\">Share</button><button type=\"button\" class=\"app-again\" hidden>Undo my changes</button></div>" &
    "<div class=\"app-knobs\"></div>" &
    "<textarea class=\"app-line app-program\" aria-label=\"A program in Python\" spellcheck=\"false\" autocapitalize=\"off\" autocorrect=\"off\" autocomplete=\"off\"></textarea>")
  let
    choices = root.querySelector(".app-programs")
    canvas = root.querySelector("canvas")
    place = root.querySelector(".app-drawing")
    status = root.querySelector(".app-where")
    said = root.querySelector(".app-said")
    run = root.querySelector(".app-run")
    share = root.querySelector(".app-send")
    again = root.querySelector(".app-again")
    knobs = root.querySelector(".app-knobs")
    editor = root.querySelector("textarea")
    colour = editor.coloured()
  var
    python: Python
    first = ""           # the program as it was picked, or as it came with the link
    turn = 0             # which run is the last one: an older one stops at its next picture
    running = false
    buttons: seq[Element]

  proc say(what: string) = status.textContent = what.cstring

  proc program(): string = $editor.text

  proc changed() =
    ## After any change of the program: the button that undoes it, the program's size, and its colours.
    again.hide(program() == first)
    editor.rows(min(60, program().countLines + 1))
    colour()

  proc press() {.async.}

  proc drawKnobs() =
    knobs.innerHTML = ""
    let lines = program().splitLines
    for i, line in lines:
      if line.len == 0: continue
      let k = knobOf(line, i)
      if k.name.len == 0: continue
      let row = document.createElement("label")
      row.setAttribute("class", "app-slide app-knob")
      let name = document.createElement("span")
      name.textContent = k.name.cstring
      let input = document.createElement("input")
      let number = document.createElement("output")
      number.textContent = k.now.cstring
      for (key, value) in {"type": "range", "min": k.low, "max": k.high, "step": formatFloat(1 / [1, 10, 100, 1000, 10000][min(4, k.decimals)], ffDecimal, k.decimals).strip(leading = false, chars = {'.'}), "value": k.now}:
        input.setAttribute(key.cstring, value.cstring)
      closureScope:
        let (knob, slider, shown) = (k, input, number)
        slider.addEventListener("input", proc (e: Event) =
          let value = formatFloat(parseFloat($slider.text), ffDecimal, knob.decimals).strip(leading = false, chars = {'.'})
          shown.textContent = value.cstring
          var lines = program().splitLines
          lines[knob.line] = turned(lines[knob.line], knob.name, value)
          editor.setText(lines.join("\n").cstring)
          changed())
        slider.addEventListener("change", proc (e: Event) =
          if python != nil and python.ready and not python.gone: discard press())
      row.appendChild(name)
      row.appendChild(input)
      row.appendChild(number)
      knobs.appendChild(row)

  proc open(text, name: string) =
    ## Puts a program in the editor.
    first = text.strip(leading = false)
    editor.setText(first.cstring)
    for b in buttons: b.setAttribute("aria-pressed", (if $b.textContent == name: cstring"true" else: "false"))
    drawKnobs()
    changed()

  proc show(answer: JsObject) =
    ## What `start` and `more` of playground.py say.
    let told = strip($answer[0].to(cstring) & $answer[1].to(cstring))
    if told.len > 0 or turn != 0 and not answer[7].to(bool): said.textContent = told.cstring
    if told.len > 0: said.hide(false)
    if not answer[3].isNull and not answer[3].isUndefined:
      canvas.hide(false)
      place.hide(true)
      canvas.paint(answer[3], answer[4].to(int), answer[5].to(int), answer[6].to(bool))
    elif answer[2].to(cstring).len > 0:
      canvas.hide(true)
      place.hide(false)
      place.drawing(answer[2].to(cstring))

  proc started(what: cstring) =
    if what == "python": say "Python is on its way: about 7 MB, once."
    elif what == "packages": say "Python is here. Now narry."
    elif running: say "Running."

  proc press() {.async.} =
    inc turn
    let mine = turn
    running = true
    run.textContent = "Stop"
    said.hide(true)
    said.textContent = ""
    if python == nil or python.gone: python = newPython([wheel], setup, started, $root() & "assets/pyodide/")
    elif python.ready: say "Running."
    let py = python
    try:
      var begun = now()
      var pictures = 1
      let come = py.call("start", cstring(program()))
      var answer = await come
      var spent = now() - begun
      if mine == turn: show(answer)
      if mine == turn and answer[7].to(bool): say "Playing."
      while mine == turn and answer[7].to(bool):
        let last = begun
        begun = now()
        answer = await py.call("more")
        spent = spent * 0.9 + (now() - begun) * 0.1
        let rest = between - (now() - last)
        if rest > 0: await wait(rest)
        await frame()
        if mine == turn and (answer[7].to(bool) or answer[8].to(bool) or answer[3] != nil): show(answer)
        inc pictures
      if mine == turn:
        if answer[8].to(bool): say "Python found a mistake."
        elif pictures > 1: say($(pictures - 1) & " pictures, about " & formatFloat(spent, ffDecimal, 0).strip(chars = {'.'}) & " ms of work for each.")
        else: say("It took " & formatFloat(spent, ffDecimal, (if spent < 100: 1 else: 0)).strip(chars = {'.'}) & " ms.")
    except:
      let why = problem()
      if mine == turn or why != "stopped": say(if why == "stopped": "Stopped." else: "Python did not start here: " & why)
    if mine == turn:
      running = false
      run.textContent = "Run"

  proc halt() {.async.} =
    ## Stops at the next picture; a program that gives none for a second is ended with its Python, which starts again at the next press.
    inc turn
    let mine = turn
    running = false
    run.textContent = "Run"
    say "Stopped."
    let py = python
    if py == nil: return
    if not py.ready:
      py.stop()
      return
    let idle = py.call("alive")
    var answered = false
    proc listen() {.async.} =
      try:
        discard await idle
        answered = true
      except: discard
    discard listen()
    await wait(1000)
    if not answered and not py.gone:
      py.stop()
      if mine == turn: say "Stopped. It was in the middle of something long, so Python starts again at the next press."

  proc pick(name: string): bool =
    ## The program of that name: `#life` at the end of the page's address opens it.
    for (id, title, text) in programs:
      if id == name or title == name:
        open(text, title)
        return true

  proc follow(): bool =
    ## The program in the page's address.
    let h = $hash()
    if h.startsWith("#p="):
      let text = $unpacked(cstring(h[3 .. ^1]))
      if text.len > 0:
        open(text, "")
        say "This program came with the link. Read it, then press Run."
        return true
    elif h.len > 1: return pick(h[1 .. ^1])

  for (id, title, text) in programs:
    let b = button(title)
    closureScope:
      let chosen = title
      b.addEventListener("click", proc (e: Event) =
        discard pick(chosen)
        if python != nil and python.ready and not python.gone: discard press())
    buttons.add b
    choices.appendChild(b)
  discard pick("snow")
  say "The first press brings Python into the page, about 7 MB."
  discard follow()
  onHash(proc () = discard follow())

  run.addEventListener("click", proc (e: Event) = (if running: discard halt() else: discard press()))
  again.addEventListener("click", proc (e: Event) =
    editor.setText(first.cstring)
    drawKnobs()
    changed()
    if python != nil and python.ready and not python.gone: discard press())
  editor.onLine(proc () = (drawKnobs(); changed()), proc () = discard press())
  proc give() {.async.} =
    var link = ""
    for (id, title, text) in programs:
      if text.strip(leading = false) == program().strip(leading = false): link = "#" & id
    if link.len == 0: link = "#p=" & $packed(cstring(program()))
    let how = $await send(page(cstring($root() & "playground/" & link)))
    if how == "copied": say "The link is copied: whoever opens it finds this program."
    elif how == "no": say "This browser did not let the page copy the link."
  share.addEventListener("click", proc (e: Event) = discard give())

if inWorker(): serve()
else:
  for root in document.querySelectorAll(".app[data-app=playground]"): fill(root)
