## devlog: 27 Dec 2026 13:00 side.36 | narry in PyScript | Python runs in a web page too. The same Nim code of narry, an array library, compiled for that Python, fits in a file of 0.4 MB, and you can type a Python program for it here.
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
let learned = parseFile(here / "learned.json")
let checks = parseFile(here / "checks.json")
for a in learned["answers"]: doAssert a["apart"].getFloat < 1e-15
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
# the four operations on 100,000 numbers in a page: narry's time, when NumPy's is 1
var least = Inf
var most = 0.0
for r in page["rows"]:
  if r["what"].getStr.endsWith("100,000 numbers"):
    let times = r["narry"].getFloat / r["numpy"].getFloat
    (least, most) = (min(least, times), max(most, times))
for r in native["rows"]: doAssert (r["narry"].getFloat < r["numpy"].getFloat) == (r["what"].getStr == "sum, 100,000 numbers")
let megabytes = formatFloat(checks["wheel"].getFloat / 1e6, ffDecimal, 1)

nbText: &"""
Pietro asked: "can we release the library also for PyScript? This could be a fun side quest." PyScript runs Python in a web page, and narry is an array library written in Nim, with a package for Python. Pietro is its author.

## In short

- **Yes, and it took little.** The Python package compiles for a web page from the same source, in about {wholeNumber(checks["compiled"].getFloat)} seconds, into a *wheel* (the file that `pip` installs) of {megabytes} MB.
- **Of its {checks["tests"].getInt} tests, {checks["passed"].getInt} pass there.** Of the others, {checks["gpu"].getInt} need a GPU, and two start several threads where a page has one.
- **scikit-learn learns from narry's arrays in the page too.**
- **On large arrays narry is close to NumPy there**: four operations on 100,000 numbers take from {formatFloat(least, ffDecimal, 1)} to {formatFloat(most, ffDecimal, 1)} times NumPy's time, and its matrix product is {formatFloat(faster, ffDecimal, 1)} times as fast as NumPy's. In an ordinary Python, outside a page, NumPy is ahead in everything we timed but the sum of 100,000 numbers, where the two are almost equal.
- **PyPI, where `pip` finds packages, takes wheels for a web page**, since April 2026. Ours went there with version 0.3.0.

## Try it

This is Python, running in this page. Change the program, or pick another, and press *Run*. When the last line gives an array, you see its picture.
"""

nbInteractive "python", "This figure needs JavaScript.", "narry in Python in your browser. In the program *A glider*, a small shape from the game of life moves one step each time you press *Run*."
nbAppScript "data/narry_in_pyscript/app.nim"

nbHowMade &"""
[Pyodide](https://pyodide.org/), the Python that runs in a page, is loaded from this site at the first press, then narry's wheel. A small program in Python runs what you typed, and asks the last value for its picture, as a notebook does:

```python
{readFile(here / "shown.py").strip}
```

The buttons and the rest are Nim, compiled to JavaScript: `app.nim`, at the end of the page.
"""

nbText: """
## Who does what

There are four names here, each resting on the one before.

- **WebAssembly** is a language that browsers run almost as fast as a program made for the computer. Nobody writes it: compilers do.
- **[Emscripten](https://emscripten.org/)** is such a compiler, for C. It also plays the part of an operating system, with files, memory and a clock, so that C programs find what they expect.
- **[Pyodide](https://pyodide.org/)** is Python itself, which is written in C, compiled that way, with NumPy, SciPy, scikit-learn and others.
- **[PyScript](https://pyscript.net/)** makes Pyodide easy to use: you write Python in a page between two tags, and it runs.

So a library for PyScript is a library for Pyodide. Nim's compiler turns Nim into C, and Emscripten compiles C: the road was already there.
"""

nbMermaid """flowchart TD
  A[narry, in Nim] -->|Nim| B[C]
  B -->|Emscripten| C[WebAssembly, in a wheel]
  C --> D[Pyodide, Python in a page]
  D --> E[PyScript, Python between two tags]
""", "From Nim to a page."

nbText: &"""
## In your own page

This is a whole page for PyScript. narry comes from PyPI, which has it for PyScript since version 0.3.0:

```html
{readFile(here / "page.txt").split("-->\n", 1)[1].strip}
```

`display` shows an array as its picture, a grid of tiles shaded by its numbers, because PyScript asks an object to draw itself, as notebooks do. There is one catch: `ny.draw(x)`, which makes the same picture and takes options, gives an object that a notebook draws too. But it is also a Python string, and PyScript shows a string as text. So write `display(HTML(ny.draw(x)))`, with `HTML` from `pyscript` too.

## What had to change

**The build.** An ordinary wheel holds a library for one kind of computer. For a page the compiler is another, Emscripten's `emcc`, and the library has no threads. These are its settings, in the Python script that builds the wheel, where `PAGE` is true when the wheel is for a page:

```python
if PAGE:  # Emscripten compiles, and a page has one thread
    tag = f"pyemscripten_{{os.environ['PYODIDE_ABI_VERSION']}}_wasm32"
    more = ["--os:linux", "--cpu:wasm32", "--cc:clang", "--clang.exe:emcc", "--clang.linkerexe:emcc", "--threads:off",
            "--passC:-fPIC -msimd128", "--passL:-sSIDE_MODULE=2"]
```

`SIDE_MODULE` asks for a library that Pyodide can load, and not for a whole program. `-msimd128` lets the compiler use the instructions that work on several numbers at once; [*How fast*](#how-fast) says what that gave.

The [GPU backend](../arrays-on-a-gpu-from-python/) of the other wheels, the part of narry that computes on a graphics card, is left out: it opens a second library while it runs, WebGPU's, compiled for ordinary computers, which a page cannot open. `device="gpu"` is an error there that says so.

Python calls narry through a few C functions, written by hand, with its module *ctypes*, which finds them by name. We did not expect that to work in a page, where there are no C libraries in the usual sense. It does, with no change. Most calls go through one of those functions, `na_call`: `ny.sqrt(x)` hands it the name `sqrt` and the array, and it calls the `sqrt` of narry in Nim.

**Whole numbers of 32 bits.** The first run of the tests found one mistake. In a page an address has 32 bits, so Nim's `int` has 32 too, and holds numbers up to 2,147,483,647. A seed for random numbers goes up to twice that. `ny.random.RandomState()` picks a seed by itself, so it failed about every second time. Seeds, and the ends of `randint`, now have their full size in Python, wherever it runs. The change also mended narry compiled to JavaScript, as a Nim program uses it in a page. An `int` is as small there, and our tests had set aside the calls of `randint` with larger ends. With a dtype, they now pass.

## How fast

The same calls on the same computer: in Pyodide, and in an ordinary Python. Each number is the time of one call, so lower is better. The program is `speed.py`, at the end of the page: the best of five rounds, with no limit on the threads that NumPy may use. narry has one thread. We did not write down which computer it was, so compare the columns and not the times with those of another page.

| | narry, in a page | NumPy, in a page | narry | NumPy |
|---|---|---|---|---|
{table}

- **Large arrays.** On an ordinary computer NumPy has code written for each kind of processor, and a library for matrix products that people have tuned for decades. Little of that comes along into WebAssembly. What is left is plain loops against plain loops, and there ours are good: close to NumPy's on 100,000 numbers, and ahead in the matrix product. We did not measure why NumPy's product is slow there.
- **Small arrays.** For ten numbers narry takes from three to fourteen times as long as NumPy, in a page as elsewhere, because every call goes through ctypes.
- **Four numbers at once.** WebAssembly has instructions that work on two or four numbers together. We let the compiler use them: the product became almost twice as fast, and the answers are the same. The table has narry with them.

These were measured under Node, which runs WebAssembly with the same engine as Chrome. NumPy is {page["numpy"].getStr} in the page, and {native["numpy"].getStr} outside it.

## scikit-learn, in a page

Pyodide has scikit-learn {learned["scikit-learn"].getStr}. We gave it 178 wines (a dataset that comes with it), once as NumPy's arrays and once as narry's. A PCA and a ridge regression learned the same from both, to 15 decimals. scikit-learn asks an array which library it belongs to, and calls the functions of that library. The arrays that came back were narry's, so the work was done in Nim, called by scikit-learn, in Python, in WebAssembly.

## Can it be released?

Until this year PyPI did not take wheels for Pyodide: they had to be built by Pyodide's own people, or be hosted somewhere else than on PyPI. The name of a wheel says which system it is for, and PyPI takes only the systems it knows. [PEP 783](https://peps.python.org/pep-0783/), a proposal for Python that was accepted on 6 April 2026, gave Pyodide's systems their names, such as `pyemscripten_2026_0_wasm32`, and PyPI now takes them. The release candidate of NumPy's next version, 2.6, is there already with a wheel for Pyodide. The tool that builds our other wheels, cibuildwheel, builds these too.

One wheel serves one yearly version of Pyodide. `2026_0` is for Python 3.14, which is what PyScript uses today. Python 3.15 will need another.

With narry on PyPI, one word in the page above is enough: `"packages": ["narry"]`.
"""

nbNote("Asked before version 0.3.0: should the next release put this file, the wheel for a web page, on PyPI beside the others? It is built and tested with them from now on, and kept apart until you say so. The other way is to leave it on this site only.\n\n**Pietro's answer** (27 December 2026): yes, with the next release. The [workflow that builds the wheels](https://github.com/pietroppeter/narry/blob/main/.github/workflows/wheels.yml) sends it with the others.", nkQuestion, "For Pietro")

nbText: &"""
## What this taught narry

- **One more place to run found a mistake in another.** The tests in Pyodide led to a fix that narry in JavaScript needed too. Large seeds failed in a page with Python, and large ends of `randint` had been set aside in JavaScript for the same reason, an `int` of 32 bits. Both are mended.
- **The C interface that we wrote by hand saved work.** Python reaches narry only through C functions and ctypes, and that went to a new system with a few flags. An *extension module*, a library written for Python's own C interface, would usually have needed a build for each version of Python. On ordinary computers one build of narry serves them all.
- **What was checked, and where.** The tests ran in Pyodide 314.0.8 under Node, the page for PyScript and the figure in Chromium. In that test PyScript came from its package on npm, at the version of its release 2026.7.3, and not from pyscript.net, where the page above takes it. Safari, Firefox and a phone were not tried.
- **Left for later.** Arrays on a GPU from Python in a page. And two ideas of Pietro's, now on the [roadmap](../../roadmap/): bindings written by [genny](https://github.com/treeform/genny), a tool that writes the code with which other languages call a Nim library, for JavaScript and Node too, and one day a plotting library that draws with [Pixie](https://github.com/treeform/pixie), a graphics library for Nim.

## Sources

- [PEP 783, Emscripten Packaging](https://peps.python.org/pep-0783/), by Hood Chatham, and [the note that it was accepted](https://discuss.python.org/t/pep-783-emscripten-packaging-is-accepted/107393).
- PyPI's [rules for the names of files](https://github.com/pypi/warehouse/blob/main/warehouse/utils/wheel.py), where `pyemscripten` is one of those it takes.
- Pyodide on [the platform `2026_0`](https://github.com/pyodide/pyodide/blob/main/docs/development/abi/314.md), and its [releases](https://github.com/pyodide/pyodide/releases).
- PyScript on [configuration](https://github.com/pyscript/docs/blob/main/docs/user-guide/configuration.md): `packages` takes a name or an address.
- cibuildwheel's [list of platforms](https://github.com/pypa/cibuildwheel/blob/v4.4.0/cibuildwheel/resources/build-platforms.toml), with Pyodide's.
"""
nbSave
