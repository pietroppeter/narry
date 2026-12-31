## devlog: 27 Dec 2026 13:30 side.37 | A playground in Python | Seven things this project has made, each as a short program in Python that you can change and run in the page. How a page stays awake while Python works, and how a slider writes in your program.
## kind: side
import std/[json, os, strformat, strutils]
import nimib
import ../blocks
import data/how_snow_crystals_grow/[reiter, picture]

nbInit
nb.usePost()
nb.builtWith("docs/playground", "The playground: its programs, what Python knows of the page, the worker, and the page's side in Nim.")

const folder = "docs/devlog/data/narry_in_pyscript/fetch.sh"
doAssert execShellCmd("cd " & quoteShell(repoDir) & " && sh " & folder) == 0, "Pyodide could not be fetched"
let here = docsDir / "devlog" / "data" / "a_playground_in_python"
let measured = parseFile(here / "measured.json")
let title = {"snow": "Crystal", "lace": "Lace", "life": "Life", "mandelbrot": "Mandelbrot", "drum": "Drum", "magnet": "Magnet"}
var table = ""
for r in measured["rows"]:
  var name = ""
  for (id, words) in title:
    if id == r["program"].getStr: name = words
  let first = r["first"].getFloat
  let each = if r["pictures"].getInt == 1: "one picture" else: formatFloat(r["each"].getFloat, ffDecimal, 1) & " ms"
  table.add &"| {name} | {r[\"tiles\"].getInt} | {formatFloat(first, ffDecimal, 1)} ms | {each} |\n"
let snow = readFile(here / "snow.py").split('\n', 1)[1].strip
let snowLines = snow.countLines

nbText: &"""
Pietro, narry's author, liked "the idea of having the Python interpreter to play with stuff we have made". So here it is: seven programs in Python that use narry, our array library for Nim, through its Python package. They show a snow crystal, ice that grows like lace, the game of life, the Mandelbrot set, a drum, a sheet of small magnets, and an array as it lies in memory. Pick one, move a slider or change a line, and press *Run*.
"""

nbInteractive "playground", frame(waterDrawing(reiter.grown(0.5, 0.001).water, 0.5), "A snow crystal"), "Python in your browser, with narry in it. The first press downloads about 7 MB. *Share* gives a link that holds your program."
nbAppScript "../playground/app.nim"

nbText: &"""
This is Python itself: [Pyodide](https://pyodide.org/) is Python compiled to WebAssembly, a language that browsers run almost as fast as a program made for the computer. narry's code, which is Nim, is compiled to C and then to WebAssembly too. The first press brings both from this site, and your programs run on your own device. The post [narry in PyScript](../narry-in-pyscript/) tells how that was done, and how to use narry in a page of your own.

It also has [a page of its own](../../playground/), with what each program is and how to write another. That page is the one to bookmark, and the links that *Share* gives open it.

## In short

- **A snow crystal is {snowLines} lines of Python**, sliders included, and it grows as you watch. One step of the growth takes about a millisecond.
- **Python has a room of its own**, a second program that the browser runs beside the page. So the page still scrolls while Python computes, and a program that never ends can be stopped.
- **A slider is a comment.** `water = 0.50     # 0.30 to 0.90` gets one, and moving it changes the line, so you see which number you are turning.
- **A link holds the whole program.** No account, and nothing is stored.

## The snow crystal

This is the program behind the first button, whole:

```python
{snow}
```

The crystal grows on a floor of six-sided tiles, and `picture` colours a tile for each number of a table. Each tile holds some water (the array `air`), and a tile with 1 or more is ice. At every step the ice and the tiles that touch it keep their water and get a little more (`added`), and the water of the other tiles spreads to their neighbours. That is Clifford Reiter's model of 2005, told in [How snow crystals grow](../how-snow-crystals-grow/). The program there is in Nim, and its lines are nearly the same as these.

The word `yield` makes the picture move. A function with `yield` in it does not run to its end: it gives one picture, waits, and goes on when somebody asks for the next. The last line, `growing()`, is what the page asks, up to twenty times a second.

## A room for Python

A page does one thing at a time. While a program computes, the page cannot scroll, and no button answers, *Stop* least of all. In [narry in PyScript](../narry-in-pyscript/) Python ran in the page itself. That was fine for a line or two, but `while True: pass` would have frozen the page for good.

A browser can start a second program beside the page, called a *worker*. The two share nothing and send each other messages. The page sends the program's text, then asks for one picture after the other. The worker sends back each picture, what the program printed, or its mistake. On the page's side, in Nim, a message and its answer are one line, `await py.call("more")`, where `more` is the function in Python that gives the next picture:
"""

nbMermaid """sequenceDiagram
  participant P as The page
  participant W as The worker, with Python
  P->>W: start, with the program
  W-->>P: a picture, and there is more
  P->>W: more
  W-->>P: a picture, and there is more
  Note over P: you press Stop
  Note over P: the page asks for no more
""", "The page asks for the next picture only when it has shown the last one. So a slow phone gets fewer pictures, and none pile up waiting to be shown."

nbText: &"""
*Stop* first just stops asking. If Python gives no sign for a second, it is in the middle of something long, and the page ends the whole worker. The next *Run* starts a new Python.

The page's side and the worker's side are one program in Nim, compiled to JavaScript once. It looks where it is, and plays one part or the other. What starts the worker and talks to it is in a file of its own, `pyworker.nim`, so other pages can use it.

## Made for a thumb

- **Sliders.** Typing on a phone is slow, and most of the play is in two or three numbers. The page looks for lines with a number and its range, gives each a slider, and writes the new number back into the line.
- **Quotes.** A phone's keyboard may curl the quotes as you type, and Python refuses curled ones. The page straightens them.
- **Indents.** A new line starts where the one before it did, and further in after a colon.
- **Mistakes** say the line: *Line 4: IndexError: index 7 on an axis of length 3*.

## A program from a stranger

A link can hold any program, so it is treated as one from a stranger. It does not run until you press *Run*. It runs in the worker, which cannot touch the page. A program can also send back a drawing in SVG, a format that can carry scripts, and those could run in the page. So the page takes the drawing apart first: only shapes and words get in, no scripts. We tried it with a drawing that carried two.

## How fast

What each program takes, for its first picture and for each one after. *Tiles* is how many numbers the picture shows, and the seventh program, *Array*, was not timed:

| | Tiles | First picture | Each after it |
|---|---|---|---|
{table}
From one picture of the crystal to the next there are five steps of the model. The drum shows how a round skin moves for each of its tones. The tones and their shapes are the eigenvalues and eigenvectors of one matrix, and `ny.linalg.eigh` finds them all before the first picture. So the drum is slow once, and then quick. The Mandelbrot set has a single picture, and goes 300 steps on its 57,600 complex numbers to make it. We measured these times under Node, which runs JavaScript outside a browser. A phone is slower.
"""

nbHowMade """
narry's wheel (the file with a package) for Pyodide comes from [narry in PyScript](../narry-in-pyscript/). `picture` turns numbers into colours with narry itself: a table of 256 colours, and `take` with a position for each tile. The page puts them on a canvas. For hexagons it moves each row half a tile further right than the one above.

The file `playground.py`, in the list at the end of this page, has all that Python knows of the page.
"""

nbText: """
## What this taught narry

- **Nothing was missing to write the seven programs.** They use `roll`, `where`, masks, complex numbers, random numbers and `eigh`, and none of them needed a way around something that narry lacks.
- **One thing was missing to show them.** To put an array in a picture its numbers must leave narry as bytes. With NumPy that is easy, but NumPy is not in this page, and narry has no public way of its own, so the playground calls a private method. Python's own words for it are `bytes(x)` and `memoryview(x)`. Such a public way is now one of the things to look at in a planned piece of research, *The ways to offer a library to Python*, on the [roadmap](../../roadmap/), the list of the project's work.
- **A page that runs Python does it in a worker.** That is now a rule for the next pages, in [the rules](../../agents/) that the coding agents who build narry follow, and `pyworker.nim` is the module that does it.
- **What was checked, and where.** Every program ran in Chrome at the width of an iPhone, in Safari 27.2 on a Mac, and in Safari 18.5 on the iPhone simulator that comes with Apple's tools. In the last two, the check also photographed a picture of each program and counted its colours, to be sure that something was drawn. A program that never ends was stopped in all three. Not tried: a real phone, and Firefox.
- **Safari on a machine without a GPU leaves a canvas blank, and says nothing.** A canvas is the part of a page where a program paints a picture. We tried the page in Safari on a Mac that GitHub lends for tests, which has no GPU. Python ran, the page counted its pictures, and the screen stayed empty. Even one plain rectangle was not drawn there. A canvas made with the option `willReadFrequently` is kept in ordinary memory, and Safari draws it on that Mac too. The page only paints small pictures, so it asks for that. The page's own count of pictures had not shown that the screen was empty. That is why the check photographs the screen.
- **The colours of the program lie under the box you type in.** A box for typing has one colour for all its letters. So its own letters are invisible, and the same text lies under it in colours, less than half a point away on the simulated iPhone (a point is what a page there calls a pixel). It is a module of its own, `docs/playground/pyeditor.nim`, for the other pages where a reader types Python.

## Sources

- C. Reiter, *A local cellular model for snow crystal growth*, 2005, and the sources of the posts that each program comes from.
- What this post says of workers and of the canvas in general we knew before this work. MDN, Mozilla's documentation of the web, explains it: [web workers](https://developer.mozilla.org/en-US/docs/Web/API/Web_Workers_API) and [the canvas](https://developer.mozilla.org/en-US/docs/Web/API/Canvas_API). We did not read them again.
"""
nbSave
