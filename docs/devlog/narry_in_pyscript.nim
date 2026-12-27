## devlog: 27 Dec 2026 13:00 side.36 | narry in PyScript | Python runs in a web page too. The same Nim, compiled for that Python, fits in a file of 0.4 MB, and you can type a program for it here.
## kind: side
import std/[json, os, strformat, strutils]
import nimib
import ../blocks

nbInit
nb.usePost()
nb.builtWith("python/hatch_build.py", "Compiles the library for the system the wheel is for: a web page is one more.")
nb.builtWith("python/library/door.nim", "The door: what a call from Python does in narry.")

let here = docsDir / "devlog" / "data" / "narry_in_pyscript"
let page = parseFile(here / "speed_in_a_page.json")
let native = parseFile(here / "speed_native.json")
let learnt = parseFile(here / "learnt.json")
let checks = parseFile(here / "checks.json")
for a in learnt["answers"]: doAssert a["apart"].getFloat < 1e-15
doAssert execShellCmd("cd " & quoteShell(docsDir.parentDir) & " && sh docs/devlog/data/narry_in_pyscript/fetch.sh") == 0, "Pyodide could not be fetched"

proc short(us: float): string =
  if us < 100: formatFloat(us, ffDecimal, 1) & " µs"
  elif us < 1000: wholeNumber(us) & " µs"
  else: formatFloat(us / 1000, ffDecimal, 1) & " ms"
proc row(where: JsonNode; what: string): JsonNode =
  for r in where["rows"]:
    if r["what"].getStr == what: return r
  doAssert false, what
var table = ""
for r in page["rows"]:
  let o = native.row(r["what"].getStr)
  table.add (if table.len > 0: "\n" else: "") & "| " & r["what"].getStr & " | " & short(r["narry"].getFloat) & " | " & short(r["numpy"].getFloat) & " | " &
    short(o["narry"].getFloat) & " | " & short(o["numpy"].getFloat) & " |"
let product = page.row("matrix product, 300 by 300")
let faster = product["numpy"].getFloat / product["narry"].getFloat
doAssert faster > 2
let megabytes = formatFloat(checks["wheel"].getFloat / 1e6, ffDecimal, 1)

nbText: &"""
Pietro asked: "can we release the library also for PyScript? This could be a fun side quest."

## In short

- **Yes, and it took little.** The Python package compiles for a web page from the same source, in about {wholeNumber(checks["compiled"].getFloat)} seconds, into a file of {megabytes} MB.
- **Of its {checks["tests"].getInt} tests, {checks["passed"].getInt} pass there.** Of the others, {checks["gpu"].getInt} need a GPU, and two start several threads where a page has one.
- **scikit-learn learns from narry's arrays in the page too.**
- **On large arrays narry is close to NumPy there**, and multiplies two tables {formatFloat(faster, ffDecimal, 1)} times faster. On an ordinary computer NumPy is ahead.
- **PyPI takes such files**, since April 2026. Ours is built and tested, and waits for Pietro's yes to go out with a release.

## Try it

This is Python, running in this page. Change the program, or pick another, and press *Run*. When the last line gives an array, you see its picture.
"""

nbInteractive "python", "This figure needs JavaScript.", "narry in Python in your browser. The glider moves one step each time you press *Run*."
nbAppScript "data/narry_in_pyscript/app.nim"

nbHowMade &"""
[Pyodide](https://pyodide.org/) is loaded from this site at the first press, then narry's wheel. A small program in Python runs what you typed, and asks the last value for its picture, as a notebook does:

```python
{readFile(here / "shown.py").strip}
```

The buttons and the rest are Nim, compiled to JavaScript: `app.nim`, at the end of the page.
"""

nbText: """
## Who does what

There are four names here, one inside the other.

- **WebAssembly** is a language that browsers run almost as fast as a program made for the computer. Nobody writes it: compilers do.
- **[Emscripten](https://emscripten.org/)** is such a compiler, for C. It also plays the part of an operating system, with files, memory and a clock, so that C programs find what they expect.
- **[Pyodide](https://pyodide.org/)** is Python itself, which is written in C, compiled that way, with NumPy, SciPy, scikit-learn and others.
- **[PyScript](https://pyscript.net/)** makes Pyodide easy to use: you write Python in a page between two tags, and it runs.

So a library for PyScript is a library for Pyodide. Nim writes C, and Emscripten compiles C: the road was already there.
"""

nbMermaid """flowchart TD
  A[narry, in Nim] -->|Nim| B[C]
  B -->|Emscripten| C[WebAssembly, in a wheel]
  C --> D[Pyodide, Python in a page]
  D --> E[PyScript, Python between two tags]
""", "From Nim to a page."

nbText: &"""
## In your own page

This is a whole page for PyScript. It takes narry's file from this site, because PyPI does not have it yet:

```html
{readFile(here / "page.txt").split("-->\n", 1)[1].strip}
```

`display` shows an array as its picture, because PyScript asks an object to draw itself, as notebooks do. There is one catch: for `xp.draw(x)`, write `display(HTML(xp.draw(x)))`, with `HTML` from `pyscript` too. What `draw` gives is also a text, and PyScript shows a text as text.

## What had to change

**The build.** An ordinary wheel holds a library for one kind of computer. For a page the compiler is another, `emcc`, and the library has no threads. These are its settings:

```python
if PAGE:  # Emscripten compiles, and a page has one thread
    tag = f"pyemscripten_{{os.environ['PYODIDE_ABI_VERSION']}}_wasm32"
    more = ["--os:linux", "--cpu:wasm32", "--cc:clang", "--clang.exe:emcc", "--clang.linkerexe:emcc", "--threads:off",
            "--passC:-fPIC -msimd128", "--passL:-sSIDE_MODULE=2"]
```

The [GPU backend](../arrays-on-a-gpu-from-python/) of the other wheels is left out: it opens a library of the system, and a page has none. `device="gpu"` is an error there that says so.

narry is reached from Python with *ctypes*, which calls functions of a C library by their names. We did not expect that to work in a page, where there are no C libraries in the usual sense. It does, with no change.

**Whole numbers of 32 bits.** The first run of the tests found one mistake. In a page an address has 32 bits, so Nim's `int` has 32 too, and holds numbers up to 2,147,483,647. A seed for random numbers goes up to twice that. `xp.random.RandomState()` picks a seed by itself, so it failed about every second time. Seeds, and the ends of `randint`, now have their full size everywhere. This also mended narry in JavaScript, where an `int` is as small: the cases of `randint` that we had set aside there now pass.

## How fast

The same calls on the same computer: in Pyodide, and in an ordinary Python.

| | narry, in a page | NumPy, in a page | narry | NumPy |
|---|---|---|---|---|
{table}

- **Large arrays.** On an ordinary computer NumPy has code written for each kind of processor, and a library for products of tables that people have tuned for decades. Little of that comes along into WebAssembly. What is left is plain loops against plain loops, and there ours are good.
- **Small arrays.** For ten numbers narry takes from three to fourteen times as long as NumPy, in a page as elsewhere, because every call goes through ctypes.
- **Four numbers at once.** WebAssembly has instructions that work on two or four numbers together. We let the compiler use them: the product became almost twice as fast, and the answers are the same.

These were measured under Node, which runs WebAssembly with the same engine as Chrome. NumPy is {page["numpy"].getStr} in the page, and {native["numpy"].getStr} outside it.

## scikit-learn, in a page

Pyodide has scikit-learn {learnt["scikit-learn"].getStr}. We gave it 178 wines, once as NumPy's arrays and once as narry's. A PCA and a ridge regression learned the same from both, to 15 decimals. The arrays that came back were narry's, so the work was done in Nim, called by scikit-learn, in Python, in WebAssembly.

## Can it be released?

Until this year the files of Pyodide's packages had to be built by Pyodide's own people, or hosted by yourself. [PEP 783](https://peps.python.org/pep-0783/), accepted on 6 April 2026, gave them a name, such as `pyemscripten_2026_0_wasm32`, and PyPI now takes them. NumPy's next version is there already. The tool that builds our other wheels, cibuildwheel, builds these too.

One wheel serves one yearly version of Pyodide. `2026_0` is for Python 3.14, which is what PyScript uses today. Python 3.15 will need another.

With narry on PyPI, the long address in the page above becomes one word: `"packages": ["narry"]`.
"""

nbNote("Should the next release put this file on PyPI beside the others? It is built and tested with them from now on, and kept apart until you say so. The other way is to leave it on this site only.\n\n**Pietro's answer** (27 December 2026): yes, with the next release. The [workflow that builds the wheels](https://github.com/pietroppeter/narry/blob/main/.github/workflows/wheels.yml) sends it with the others.", nkQuestion, "For Pietro")

nbText: &"""
## What this taught narry

- **One more place to run found a mistake in another.** The seeds were wrong in a page with Python, and the ends of `randint` had been set aside in JavaScript for the same reason. Both are mended.
- **The door by hand paid off.** A door that is only C functions and ctypes went to a new system with a few flags. An extension module would have needed a build for each version of Python.
- **What was checked, and where.** The tests ran in Pyodide 314.0.8 under Node, the page for PyScript and the figure in Chromium. PyScript came from its package on npm, at the version of its release 2026.7.3, and not from pyscript.net. Safari, Firefox and a phone were not tried.
- **Left for later.** Arrays on a GPU from Python in a page. And two ideas of Pietro's, now on the [roadmap](../../roadmap/): bindings written by [genny](https://github.com/treeform/genny), for JavaScript and Node too, and one day a plotting library that draws with [Pixie](https://github.com/treeform/pixie).

## Sources

- [PEP 783, Emscripten Packaging](https://peps.python.org/pep-0783/), by Hood Chatham, and [the note that it was accepted](https://discuss.python.org/t/pep-783-emscripten-packaging-is-accepted/107393).
- PyPI's [rules for the names of files](https://github.com/pypi/warehouse/blob/main/warehouse/utils/wheel.py), where `pyemscripten` is one of those it takes.
- Pyodide on [the platform `2026_0`](https://github.com/pyodide/pyodide/blob/main/docs/development/abi/314.md), and its [releases](https://github.com/pyodide/pyodide/releases).
- PyScript on [configuration](https://github.com/pyscript/docs/blob/main/docs/user-guide/configuration.md): `packages` takes a name or an address.
- cibuildwheel's [list of platforms](https://github.com/pypa/cibuildwheel/blob/v4.4.0/cibuildwheel/resources/build-platforms.toml), with Pyodide's.
"""
nbSave
