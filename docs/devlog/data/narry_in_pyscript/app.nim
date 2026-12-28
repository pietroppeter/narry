## The figure of the post *narry in PyScript*, which the home page shows too: a line or a few of Python, run in the page by Pyodide with narry's wheel. Nothing is downloaded until the
## first press. Compiled with `nim js` when the page is built.
import std/[asyncjs, dom, jsffi, strutils]
import ../../../playground/pyeditor
import ../../../figures/controls

const
  shown = staticRead("shown.py")
  wheel = "narry-0.3.0-py3-none-pyemscripten_2026_0_wasm32.whl"
  programs = {
    "An array": """import narry as ny

x = ny.reshape(ny.arange(12), (3, 4))
print(ny.sum(x, axis=0))
x * x""",
    "Two unknowns": """import narry as ny

table = ny.asarray([[2.0, 1.0], [1.0, 3.0]])
right = ny.asarray([4.0, 7.0])
ny.linalg.solve(table, right)""",
    "A glider": """# Run it again and again: the names stay
import narry as ny

def step(b):
    near = sum(ny.roll(b, (i, j), axis=(0, 1))
               for i in (-1, 0, 1) for j in (-1, 0, 1)) - b
    born = (near == 3) | ((near == 2) & (b == 1))
    return ny.astype(born, ny.int64)

if "board" in globals():
    board = step(board)
else:
    board = ny.zeros((8, 8), dtype=ny.int64)
    for i, j in [(0, 1), (1, 2), (2, 0), (2, 1), (2, 2)]:
        board[i, j] = 1
ny.draw(board, header=False, numbers=False)""",
    "A mistake": """import narry as ny

ny.linalg.inv(ny.asarray([[1.0, 2.0], [2.0, 4.0]]))"""}

proc assets(): cstring {.importjs: "(document.querySelector('link[href*=\"site.css\"]')?.href ?? new URL('../../assets/site.css', document.baseURI).href).replace('site.css', '')@".}
  ## The folder of the site's files, from the page that asks: the home page and a post are not at the same depth.
proc load(address: cstring): Future[JsObject] {.importjs: "import(new URL(#, document.baseURI).href)".}
proc start(module: JsObject): Future[JsObject] {.importjs: "#.loadPyodide()".}
proc add(python: JsObject; address: cstring): Future[JsObject] {.importjs: "#.loadPackage(new URL(#, document.baseURI).href, {messageCallback() {}, checkIntegrity: false})".}
proc run(python: JsObject; program: cstring) {.importjs: "#.runPython(#)".}
proc ask(python: JsObject; program: cstring): seq[cstring] {.importjs: "((py, text) => { const f = py.globals.get('run'), got = f(text), said = got.toJs(); got.destroy(); f.destroy(); return said; })(#, #)".}
proc now(): float {.importjs: "performance.now()".}
proc valueText(e: Element): cstring {.importjs: "#.value".}
proc setValue(e: Element; x: cstring) {.importjs: "#.value = #".}
proc rows(e: Element; n: int) {.importjs: "#.rows = #".}
proc `hidden=`(e: Element; off: bool) {.importjs: "#.hidden = #".}
proc message(e: JsObject): cstring {.importjs: "String((#).message || '')".}
proc plain(svg: cstring): cstring {.importjs: "(#).replace(/[<]style>[^]*?<\\/style>/, '').replace('arr alone', 'arr')".}
  ## The picture without its own colours: inside the page it wears the page's.

let home = $assets() & "pyodide/"
var python: JsObject

proc fill(root: Element) =
  root.innerHTML = "<div class=\"app-choice app-programs\"></div><textarea class=\"app-line app-program\" aria-label=\"A program in Python\" spellcheck=\"false\" autocapitalize=\"off\" autocorrect=\"off\" autocomplete=\"off\"></textarea>" &
    "<div class=\"app-buttons\"><button type=\"button\" class=\"app-run\">Run</button></div><p class=\"app-where\" role=\"status\">The first press downloads Python, about 7 MB, from this site.</p>" &
    "<pre class=\"nb-output app-said\" hidden></pre><div class=\"app-drawing\"></div>"
  let choices = root.querySelector(".app-programs")
  let editor = root.querySelector("textarea")
  let button = root.querySelector(".app-run")
  let status = root.querySelector(".app-where")
  let said = root.querySelector(".app-said")
  let drawing = root.querySelector(".app-drawing")

  let paint = editor.coloured()

  proc choose(program: string) =
    editor.setValue(program.cstring)
    editor.rows(program.countLines + 1)
    paint()
  for (name, program) in programs:
    let b = document.createElement("button")
    b.setAttribute("type", "button")
    b.textContent = name.cstring
    closureScope:
      let (chosen, own) = (program, b)
      b.addEventListener("click", proc (e: Event) =
        choices.mark("button", own)
        choose(chosen))
    choices.appendChild(b)
  choices.mark("button", choices.querySelector("button"))
  choose(programs[0][1])

  proc press() {.async.} =
    button.disabled = true
    var ready = ""
    try:
      if python.isNil:
        let begun = now()
        status.textContent = "Python is on its way."
        let made = await start(await load(cstring(home & "pyodide.mjs")))
        status.textContent = "Python is here. Now narry."
        discard await made.add(cstring(home & wheel))
        made.run(shown)
        python = made
        ready = " Python and narry were ready in " & formatFloat((now() - begun) / 1000, ffDecimal, 1) & " s."
      let begun = now()
      let got = python.ask(editor.valueText)
      status.textContent = cstring("It took " & formatFloat(now() - begun, ffDecimal, 1) & " ms." & ready)
      let text = strip($got[0] & $got[1])
      said.textContent = text.cstring
      said.hidden = text.len == 0
      drawing.innerHTML = plain(got[2])
    except:
      status.textContent = cstring("Python did not start here: ") & message(cast[JsObject](getCurrentException()))
    button.disabled = false
  button.addEventListener("click", proc (e: Event) = discard press())

for root in document.querySelectorAll(".app[data-app=python]"): fill(root)
