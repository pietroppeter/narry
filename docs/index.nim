## The home page, docs/index.html: what narry is, by what each phase of the work brought, how to start, and how it was built.
import std/[algorithm, json, os, sequtils, strformat, strutils]
import nimib
import tabelline, tabelline/nimib
import blocks, site, made, python, benchmarks
import devlog/data/narry_0_1/app as flake
import narry

let posts = devlogPosts()
var done, wanted = 0
for f in parseFile(docsDir / "data" / "coverage.json")["functions"]:
  inc wanted
  if f["status"].getStr == "done": inc done

# the speed of whole programs, from the run that the page Benchmark reads
const
  own: Way = ("nim", "float64", "numpy", "", "")
  numpy: Way = ("numpy", "float64", "numpy", "", "")
  numpyFour: Way = ("numpy threads", "float64", "numpy", "", "")
let speed = readBench(docsDir / "data" / "whole" / "cloud.json")
proc x(w: Way): string = short(speed.wholeTypical(w))
type Speed = object
  program, numpy, numpyFour, narry: string
proc row(title, program: string): Speed =
  proc ms(w: Way): string = short(speed.ms(w.name, w.dtype, program))
  Speed(program: title, numpy: ms(numpy), numpyFour: ms(numpyFour), narry: ms(own))

# Arraymancer, only in the programs where its own code does the work (Pietro, 28 December 2026: be fair to Arraymancer),
# from the runs of the post that asks if it is slower than NumPy: another session, so its numbers stand in a table of their own
let ways = parseFile(docsDir / "devlog" / "data" / "is_arraymancer_slower_than_numpy" / "ways.json")["times"]
type Tensors = object
  way, product, formula, productFour, formulaFour: string
proc middle(way, program: string): string =
  ## The median: the smallest time of the product is that of a lucky moment of the processor (the post says so).
  var runs: seq[float]
  for t in ways[way][program]: runs.add t.getFloat
  runs.sort()
  short((runs[(runs.len - 1) div 2] + runs[runs.len div 2]) / 2)

proc light(t: sink Tabella): Tabella =
  ## A table without the lines of its header and its edges (Pietro, 28 December 2026).
  t.optCssTheme().tabOptions(tableBorderTopStyle = "none", tableBorderBottomStyle = "none", columnLabelsBorderBottomStyle = "none",
    columnLabelsBorderBottomColor = "transparent")

proc against(t: sink Tabella; column: string; time: tuple[times, numpy: seq[string]]): Tabella =
  ## Colors a column by how many times faster or slower than NumPy each of its times is, on as many cores.
  result = t
  for i, ms in time.times:
    if ms.len > 0: result = result.tabStyle(style.fill(tint(parseFloat(ms) / parseFloat(time.numpy[i]))), loc.body(cols = [column], rows = [i]))

proc lineBefore(t: sink Tabella; column: string): Tabella =
  ## A vertical line between the times on one core and those on four.
  t.tabStyle(style.borders({sLeft}, color = "var(--neutral-6)", weight = "2px"), loc.body(cols = [column]), loc.columnLabels(cols = [column]))

nbInit
nb.doc.filename = docsDir / "index.html"
nb.usePage(section = "Home", title = "narry",
           description = "narry: arrays for Nim, with the functions of the Array API standard and NumPy's values, on a processor, on a GPU and in a web page.")
nb.builtWith("docs/band_app.nim")
nb.builtWith("docs/phases_app.nim")
nb.builtWith("tools/clips", "how the pictures of the band were made")

const d = "devlog/"
nbHero "❄️ Fun with arrays, everywhere 👑", """
A [Nim](https://nim-lang.org) array library that follows the [Python array API standard](https://data-apis.org/array-api/latest/) and lets you plug in any backend (for example [Arraymancer](https://github.com/mratsim/Arraymancer)).

Runs with Nim 2 (to C and to JavaScript), with [Nimony](https://github.com/nim-lang/nimony), and as a [Python library](in-python/), in [PyScript](devlog/narry-in-pyscript/) too.
""", &"Scientific, playful, historical [side quests](side-quests/) ({finishedQuests().len} of them) made with narry. Tap a square to see what it is, then its button to open the page. Tap anywhere else to make it small again.", @[
  Tile(name: "julia", title: "A map of Julia sets", href: d & "a-map-of-julia-sets/", moves: true,
       what: "Put a finger on the Mandelbrot set: every point of it has a picture of its own, and this is one of them."),
  Tile(name: "life", title: "The game of life", href: d & "game-of-life-on-an-array/", moves: true,
       what: "Cells that live and die by two rules. The whole board moves at once, with no loop over the cells. Play it on the page."),
  Tile(name: "town", title: "A 3D town made only with arrays", href: d & "a-town-of-arrays/", moves: true,
       what: "Hills, houses, paths and lamps, each made by one operation on arrays, with no 3D engine. Turn the town around."),
  Tile(name: "first", title: "The first arrays", href: d & "the-first-arrays/",
       what: "Fortran gave the array a place in memory in 1956, and Iverson gave it a meaning in 1962. Each word we use has a date."),
  Tile(name: "formula", title: "Type a formula, see its landscape", href: d & "type-a-formula/", moves: true,
       what: "Write a formula of x and y, and it becomes a land with hills and seas, which moves under your fingers."),
  Tile(name: "roots", title: "One tiny change, and ten roots fly away", href: d & "roots-that-fly/", moves: true,
       what: "Twenty numbers in a row, and one tiny change that makes ten of them leave the line. Move the slider and watch."),
  Tile(name: "modes", title: "You cannot hear the shape of a drum", href: d & "two-drums-that-sound-the-same/", moves: true,
       what: "Two drums of different shapes that make the same sound. Hit them on the page and listen."),
  Tile(name: "guns", title: "The Game of Life on a GPU", href: d & "the-game-of-life-on-a-gpu/", moves: true,
       what: "The same game on 600,000 cells, where all of them ask their neighbors at the same moment. Draw on it."),
  Tile(name: "ball", title: "Rays through a glass ball", href: d & "rays-through-a-glass-ball/", moves: true,
       what: "Why does a ball of glass turn the world upside down? Follow the light, and go around it with a finger."),
  Tile(name: "iverson", title: "Iverson's examples, run again", href: d & "iversons-examples-run-again/",
       what: "In 1979 Kenneth Iverson hoped that others would try his examples in other languages. Here are twenty-four of them."),
  Tile(name: "shader", title: "What is a shader?", href: d & "what-is-a-shader/", moves: true,
       what: "A function that is told where a pixel is and answers with its color. Type one, and your graphics card paints it."),
  Tile(name: "line", title: "Watch a line learn to separate points", href: d & "watch-a-line-learn/", moves: true,
       what: "Put points on the page, and a line learns to part them, one small step at a time."),
  Tile(name: "mandelbrot", title: "The Mandelbrot set without a loop", href: d & "a-mandelbrot-set-broadcast/", moves: true,
       what: "The most famous picture in mathematics, from a row, a column and two lines of narry. Tap to go into it."),
  Tile(name: "pictures", title: "Pictures of an array", href: d & "pictures-of-an-array/", moves: true,
       what: "How people have drawn an array and its memory, and the same pictures made in Nim. Three of them answer when pressed."),
  Tile(name: "valley", title: "A valley drawn with distances", href: d & "drawing-with-distances/", moves: true,
       what: "A snowy valley to walk around in. There is no model of it anywhere: one function says how far things are."),
  Tile(name: "stars", title: "Recognizing a song, the way Shazam does", href: d & "name-that-tune/", moves: true,
       what: "A few seconds of an old song under noise, and a program that says which one. It keeps the brightest points, like stars."),
  Tile(name: "crystal", title: "How snow crystals grow", href: d & "how-snow-crystals-grow/", moves: true,
       what: "It grows from one tile of ice, by a few rules. Grow one of your own on the page."),
  Tile(name: "cache", title: "A product that fits the cache", href: d & "a-product-that-fits-the-cache/", moves: true,
       what: "How to multiply two tables fast: cut them in blocks that fit the processor's own small memory. Step through it."),
  Tile(name: "rainbow", title: "A rainbow from one drop", href: d & "a-rainbow-from-one-drop/", moves: true,
       what: "Bend each ray in a drop of rain, count where they land, and there is the rainbow, with the second one above it."),
  Tile(name: "digit", title: "Guess the digit you draw", href: d & "guess-the-digit-you-draw/", moves: true,
       what: "Draw a digit with a finger. Python, in the page, says which one it is and which strokes convinced it."),
  Tile(name: "magnets", title: "Fortran 90, in plain sight", href: d & "fortran-90-in-plain-sight/",
       what: "The examples printed in its standard of 1991, next to narry. One of them, about magnets, does not do what it says."),
  Tile(name: "planet", title: "A planet lost, and found", href: d & "a-planet-lost-and-found/", moves: true,
       what: "In 1801 a new planet was lost behind the sun. Find its orbit from its nineteen sightings, and where to look for it."),
  Tile(name: "globe", title: "What happens in a snow globe", href: d & "what-happens-in-a-snow-globe/", moves: true,
       what: "Shake it: every flake is a row of a table, pushed by the water. On a phone it feels how you hold it."),
  Tile(name: "ladybird", title: "Why so many dimensions?", href: d & "why-many-dimensions/", moves: true,
       what: "A gray picture has two axes, color adds a third, a film a fourth. Press each one and see what it is for."),
  Tile(name: "few", title: "Decomposing a picture", href: d & "a-picture-in-few-numbers/", moves: true,
       what: "Every picture is a sum of simple ones, a column times a row each. Add them one at a time until you see the lighthouse."),
  Tile(name: "numpy", title: "How NumPy started", href: d & "how-numpy-started/",
       what: "Python had two kinds of array that could not work together, until one person spent a year and a half joining them."),
  Tile(name: "crank", title: "Growing a snowflake on a Playdate", href: d & "a-snowflake-with-a-crank/", moves: true,
       what: "Turn a crank and a snow crystal grows, in black and white pixels. The same program runs on a Playdate, a small game console."),
  Tile(name: "missing", title: "Three ways to say that a value is missing", href: d & "a-number-that-is-not-there/", moves: true,
       what: "A sentinel, NaN or a mask. Tap a day of the week to lose its temperature, and see what each mean says."),
  Tile(name: "why", title: "Why arrays?", href: d & "why-arrays/", moves: true,
       what: "What a list of numbers cannot do, and an array built from nothing on three days of temperatures."),
  Tile(name: "flakes", title: "What is the sound of snow?", href: d & "what-is-the-sound-of-snow/", moves: true,
       what: "It squeaks, it rings and it hushes. Three old studies done again with arrays, and you can listen to each."),
  Tile(name: "heal", title: "Healing a picture", href: d & "heal-a-picture/", moves: true,
       what: "Lose nine pixels in ten and get most of the picture back: each missing one becomes the mean of its neighbors."),
  Tile(name: "strides", title: "Are smaller strides faster?", href: d & "are-smaller-strides-faster/",
       what: "The same numbers added by rows and by columns. Which is faster depends on how many there are."),
  Tile(name: "playground", title: "A playground in Python", href: d & "a-playground-in-python/", moves: true,
       what: "Short programs in Python, to change and run in the page. One of them grows this crystal."),
  Tile(name: "webassembly", title: "numpy-ts as a backend for narry", href: d & "a-backend-in-webassembly/",
       what: "NumPy's functions for JavaScript, wrapped to work under narry. They pass every test that narry has."),
  Tile(name: "sound", title: "A sound as a picture", href: d & "a-sound-as-a-picture/", moves: true,
       what: "Two seconds of music as a table of time by pitch, to see and to hear. Then erase the bass."),
  Tile(name: "proofs", title: "Running Iverson's proofs on random arrays", href: d & "proofs-that-run/",
       what: "Proofs whose every line is a program. We ran them on random arrays, to see where a computer gives another answer."),
  Tile(name: "nan", title: "Not a number, a biography", href: d & "not-a-number-a-biography/", moves: true,
       what: "The only number that is not equal to itself: where it comes from, and what it does to a sort."),
  Tile(name: "walk", title: "Recreating the sound of a walk in the snow", href: d & "a-walk-made-from-numbers/", moves: true,
       what: "Steps in the snow, made from 130 numbers of a recording. Can you hear which walk is real?"),
  Tile(name: "oneloop", title: "A Nimony plugin that knows arrays", href: d & "a-plugin-that-knows-arrays/",
       what: "A small program that the compiler runs on our formulas: it turns twelve operations into one loop."),
  Tile(name: "temporary", title: "What does a + b * c cost?", href: d & "what-does-a-plus-b-times-c-cost/",
       what: "A library makes a whole new array at each step. We measured what that costs, and three ways around it."),
  Tile(name: "pyscript", title: "narry in PyScript", href: d & "narry-in-pyscript/", moves: true,
       what: "Python runs in a web page too, and narry with it. Type a program and press Run."),
  Tile(name: "small", title: "The price of a small array", href: d & "the-price-of-a-small-array/",
       what: "Adding ten numbers to ten numbers takes seventy times longer than the loop alone. Where does the time go?"),
]
nbAppScript "band_app.nim"

nbToc(tfolded = true)

nbText: """
## What are arrays?

An array is a grid of numbers, all of one type. With one dimension it is a vector, such as a sound. With two it is a matrix, or a gray picture. With more it is often called a tensor: a film, or the
temperature everywhere in a room.

Most of scientific computing stands on them. Equations, simulations, pictures and machine learning all come down to grids of numbers, and `a + b` adds two whole grids at once, which computers do fast.
Not everything fits: a network with few links, or a table of names and dates, is better kept in another way.

Three of our side quests explain more: [Why arrays?](devlog/why-arrays/), [Why so many dimensions?](devlog/why-many-dimensions/) and [How NumPy started](devlog/how-numpy-started/). The others are
under [What an array is, and who had the idea](side-quests/#what-an-array-is-and-who-had-the-idea).

## What is narry?

narry is a library of arrays for Nim. It has the functions to cut arrays, combine them and compute with them. This film shows some of them at work:
"""

nbFilm "telling_the_forum/videos/tiles-mountains.mp4", "Lines of narry are typed under a title and small tiles move as they say. A snow crystal grows, four tiles make the mark of narry, and a prompt is typed for an agent", "Two minutes, with sound: every tile is a number of an array. [Arrays as small tiles](devlog/arrays-as-small-tiles/) has the code of each scene.", 1280

nbText: """
We did not have to invent these functions, or guess what they should answer:

- **A standard to follow.** NumPy, PyTorch, JAX and other Python libraries agreed on one list of functions, with their names and what each must do: the [Python array API standard](https://data-apis.org/array-api/latest/). narry follows it.
- **A reference to check against.** NumPy has computed with arrays for twenty years. The tests compare narry with NumPy's answers to thousands of calls, and when the two differ, narry is wrong.

### Arrays, and pictures of them

An array is a row of numbers in memory and a way to read it. narry draws its own arrays:
"""

nbCode:
  import narry
  import narry/draw

  let table = reshape(arange(24), [4, 6])
  echo drawText(table)

nbText: """
`drawText` answers with plain text, for a terminal. `draw` answers with a picture, as SVG. On this site a block called `nbFigure` shows that picture, with a caption and the code that made it: [The look](look/#pictures) has more about it.
"""

nbFigure "Twenty-four numbers, read as four rows of six.":
  draw(table)

nbText: """
A part of an array is another way to read the same numbers, so nothing is copied:
"""

nbCode:
  # rows 1 and 2, every second column
  let part = table[1 .. 2, _ | 2]
  echo part
  echo mean(table, axis = 0)

nbText: """
How can that be? Memory is one long row, whatever the shape of the array. The **strides** say how far to jump along it for the next row and for the next column:
"""

nbCode:
  let small = reshape(arange(12), [3, 4])
  echo strides(small)

nbText: """
`draw` can show the memory too, with each stride as an arrow:
"""

nbFigure "Twelve numbers in memory, and the table they make. One row down is a jump of 4 numbers, one column to the right a jump of 1. Each arrow in the memory has the color of its arrow beside the table.":
  draw(small, memory = true)

nbText: """
To take every second column, only one jump changes: it is now 2 numbers long. The memory is the same.
"""

nbFigure "Every second column of the same table. The numbers in dashes are still in memory, and this array jumps over them.":
  draw(small[_, _ | 2], memory = true)

nbText: """
Arrays of different shapes meet, and the smaller one is repeated without taking memory:
"""

nbFigure "A column plus a row makes a table. The pale tiles are the repeats.":
  let column = reshape(asarray([0, 10, 20]), [3, 1])
  let line = asarray([1, 2, 3])
  drawBeside(@[strided(broadcastTo(column, [3, 3])),
               strided(broadcastTo(line, [3, 3])),
               strided(column + line)],
             @["+", "="], drawOptions())

nbText: """
### One interface, any backend

You write the program once, with the names of the standard. Where the numbers live, and who computes, is a backend: narry has its own, and [you can add yours](backends/).
"""

nbMermaid """
flowchart TD
  P["your program, in Nim or Python"] --> N["narry: one array, the names of the standard"]
  N --> C["processor"]
  N --> G["GPU"]
  N --> W["web page"]
  N --> A["Arraymancer"]
  N --> Y["yours"]
""", "One program, and who can do its sums."

nbText: """
Every array has the same type, `Array`. What it holds and where its numbers live are not part of the type: you ask the array, with `dtype` and `backend`. So a procedure that you write once takes them all:
"""

nbCode:
  proc centered(x: Array): Array =
    x - mean(x)

  let ages = asarray([1.0, 2.0, 6.0])
  echo centered(ages)
  echo dtype(ages), " ", backend(ages)

nbText: """
This was not the first plan. An array was going to be a *concept*, a list of what a type must be able to do, and each backend would have had a type of its own. But then the backend is fixed when the program is compiled, and we wanted to choose it while the program runs. So there is one type, a small reference to the array that the backend keeps, and the concepts check the backends.

[How we got to one type](backends/#why-one-type), and what each choice costs, is on the page *Backends*.

These are the backends there are today:

- **The processor**, `bkCpu`: narry's own, and the one you get if you ask for nothing. It works in a web page too.
- **The tape**, `bkTape`: a small one that writes down each operation, and computes when you read the numbers.
- **[Arraymancer](backends/#arraymancer-s-tensors-as-a-backend)**, `bkArraymancer`: its arrays are Arraymancer's tensors.
- **[The GPU](backends/#a-gpu-as-a-backend)**, `bkGpu`: in a program, and in a web page.

The first two are always there. A program asks for the others when it is built, and for [yours](backends/#adding-your-own) in the same way.
"""

nbText: """
### Linear algebra

Systems of equations, least squares, eigenvalues and the other ways to take a table apart. How much does each fruit cost, if you only have three receipts?
"""

nbCode:
  # apples, pears and plums, a receipt a row
  let bought = asarray([[1.0, 2.0, 0.0],
                        [3.0, 0.0, 1.0],
                        [0.0, 1.0, 4.0]])
  # what was paid
  let paid = asarray([[7.0], [10.0], [6.0]])
  let price = solve(bought, paid)
  echo round(price)

nbFigure "What was bought, times the prices, is what was paid.":
  drawBeside(@[strided(bought), strided(price),
               strided(paid)],
             @["∙", "="], drawOptions(arrows = false))

nbText: """
The dot, `∙`, is the matrix product, which Python writes `@`. It is a Unicode operator and hard to type by hand, so there is also `matmul(a, b)`, which does the same.
Arraymancer and Julia write the matrix product `*`, and mark the product item by item: `*.` and `.*`. In narry `*` goes item by item, as in NumPy. The guide explains [why we chose the dot](guide/#the-matrix-product-is-a-dot).

### Fourier transforms

A sound, a tide or a heartbeat can be written as a sum of waves, some slow and some fast. A Fourier transform takes the numbers of a signal and gives the strength of each wave in it. Here it is asked about three signals, each made of one wave:
"""

nbCode:
  # three waves, a row each: they go up and
  # down once, twice and three times
  let times = reshape(asarray([1, 2, 3]), [3, 1])
  let time = arange(8) / 8.0
  let waves = cos(2.0 * pi * times * time)
  let found = abs(rfft(waves)) / 4.0

nbFigure "On the left three waves, eight moments of each. On the right what the transform found: how much there is of a wave that goes 0, 1, 2, 3 or 4 times.":
  drawBeside(@[strided(round(waves * 10.0) / 10.0),
               strided(round(found * 10.0) / 10.0)],
             @["→"], drawOptions())

nbText: &"""
### A library without Nim

narry's loops can also be compiled once, into a static library with a C interface. A program in C can use it, and a Nim program that links it compiles much faster. Each
[release]({repoUrl}/releases/latest) has it ready for Linux, macOS and Windows, and [Backends](backends/#the-cpu-backend-as-a-library) says how to use it.

## A Python library too

`uv add narry` gives Python the same arrays, with no need of Nim.

The standard was written for Python, so the names are the same there. narry has {done} of its {wanted} functions and other names. Here are NumPy and narry on the same lines:
"""

narryInPython()
nbPython """
import numpy as np
import narry as ny

for xp in (np, ny):
    x = xp.reshape(xp.arange(12), (3, 4))
    print(xp.mean(x, axis=0), xp.std(x))
"""

nbText: &"""
A library that accepts any array of the standard accepts narry's. scikit-learn is one: the page [narry in Python](in-python/) shows it at work.

It also runs in a web page, with [PyScript](https://pyscript.net/), which puts Python between two tags of the page: name `narry` in the page's `packages`, and it comes from PyPI.

This is narry in Python, running in this page. Change the program, or pick another, and press *Run*:
"""

nbInteractive "python", "This figure needs JavaScript.", "Python and narry in your browser. The glider moves one step each time you press *Run*. How it works, and a page to copy: [narry in PyScript](devlog/narry-in-pyscript/)."
nbAppScript "devlog/data/narry_in_pyscript/app.nim"
doAssert execShellCmd("cd " & quoteShell(docsDir.parentDir) & " && sh docs/devlog/data/narry_in_pyscript/fetch.sh") == 0, "Pyodide could not be fetched"

nbText: """
## Play with it

The side quests are what we made with narry for fun, and each page also explains how the thing works. In this film one of narry's four tiles (Tesserina) goes to see three of them:
"""

nbFilm "telling_the_forum/videos/clay-mountains.mp4", "Three blue tiles of clay wait while a yellow one visits a snow crystal, the Game of Life and a snowman, comes home and turns purple", "Half a minute, with sound. [Side quests in clay](devlog/side-quests-in-clay/) tells how it was made.", 1280

nbText: """
In the playground you change a program and see what happens. And here is one to start with, from the post of the first release:
"""

nbInteractive "flake", flake.firstPanel(), "A snow crystal grown from your text. [narry 0.1, a Christmas release](devlog/narry-0-1/#a-snowflake-line-by-line) explains how it grows, line by line, and [How snow crystals grow](devlog/how-snow-crystals-grow/#from-a-text-to-a-crystal) shows the weather of your text around it."
nbAppScriptLater "devlog/data/narry_0_1/app.nim", "flake"

nbSvg(photoSvg("a_snowflake_with_a_crank/console.jpg", "A yellow Playdate in a hand, its crank out. On the screen a white crystal with six arms, and beside it: narry, 510 steps, 8.2 ms a step, 5 ms to paint", 1100, 952),
  "The crystal of *narry* on a [Playdate](https://play.date/), a small game console: it grows as you turn the crank. [Growing a snowflake on a Playdate](devlog/a-snowflake-with-a-crank/) tells how narry got there, and has a crank to turn in the page.")

# the living pages, from the list that also writes llms.txt (site.nim)
template cardsOf(groupName: string) =
  nbCards "the pages of the group " & groupName:
    for p in sitePages:
      if p.group == groupName:
        nbCard(p.title, p.href, "", p.kind):
          nbText p.what

cardsOf "Play with it"

nbText: &"""
## How fast is it?

Being the fastest is not a goal of narry: its own loops stay small, and need no other library. It can be the goal of a backend that you plug in.

After four days of work, on fourteen small programs that people write with arrays, a program with narry typically takes {x(own)} times NumPy's time. Here are four of them, in milliseconds. NumPy ran on one core and on four; narry's own code always uses one:
"""

let speeds = @[row("Matrix product", "product"), row("Long formula", "bell"), row("500 equations", "solve"), row("Sort and count", "orders")]
# what the text under the table says of four cores: a new run of the benchmark must still say it
for (program, _) in programs: doAssert (speed.wholeRatio(program, numpyFour) < 0.8) == (program == "product"), program & ": the text says that four cores help only the product"
let speedTable = tabella(speeds):
  colsMove(["narry"], after = "numpy")
  colsLabel {"program": "", "numpy": "NumPy", "numpyFour": "NumPy", "narry": "narry"}
  tabSpanner("1 core", columns = ["numpy", "narry"])
  tabSpanner("4 cores", columns = ["numpyFour"])
  colsAlign(alRight, ["numpy", "numpyFour", "narry"])
  light()
  against("narry", (speeds.mapIt(it.narry), speeds.mapIt(it.numpy)))
  lineBefore("numpyFour")
  tabSourceNote colorKey()
nbTable speedTable

nbText: """
Four cores help NumPy a lot with the matrix product, and little or not at all with the others; one of them, a fit, gets slower. *Sort and count* is where narry is slowest beside NumPy, whose sort moves several numbers with one instruction, while narry's moves one at a time.

The programs were timed on a machine in the cloud, with tables of side 500 and a million numbers. [How fast is narry?](devlog/how-fast-is-narry/) has the rest: a Mac, a GPU, a web page, and what is still slow.

### With Arraymancer

A narry program can hand its work to [Arraymancer](devlog/arraymancer-as-a-backend/), Nim's main library for arrays, without changing its formulas. Here is Arraymancer used via narry, and used alone, in the two of the fourteen programs where its own code does nearly all of the work. The times are in milliseconds, each the middle one of several runs, where the table above has the fastest one:
"""

let tensorRows = @[
  Tensors(way: "NumPy", product: middle("numpy", "product"), formula: middle("numpy", "bell"), productFour: middle("numpy four", "product"), formulaFour: middle("numpy four", "bell")),
  Tensors(way: "Via narry", product: middle("bridge mended", "product"), formula: middle("bridge mended", "bell"),
          productFour: middle("bridge mended four", "product"), formulaFour: middle("bridge mended four", "bell")),
  Tensors(way: "Alone", product: middle("plain fused", "product"), formula: middle("plain", "bell"),
          productFour: middle("plain four fused", "product"), formulaFour: middle("plain four", "bell")),
  Tensors(way: "Alone, one loop", formula: middle("plain fused", "bell"), formulaFour: middle("plain four fused", "bell"))]   # only Arraymancer by itself can be asked for that
proc besideNumpy(own: seq[string]): tuple[times, numpy: seq[string]] =
  ## The column of a program, whose first row is NumPy: that one gets no color.
  (@[""] & own[1 .. ^1], own.mapIt(own[0]))
let tensorTable = tabella(tensorRows):
  colsLabel {"way": "", "product": "Product", "formula": "Formula", "productFour": "Product", "formulaFour": "Formula"}
  tabSpanner("1 core", columns = ["product", "formula"])
  tabSpanner("4 cores", columns = ["productFour", "formulaFour"])
  colsAlign(alRight, ["product", "formula", "productFour", "formulaFour"])
  light()
  against("product", besideNumpy(tensorRows.mapIt(it.product)))
  against("formula", besideNumpy(tensorRows.mapIt(it.formula)))
  against("productFour", besideNumpy(tensorRows.mapIt(it.productFour)))
  against("formulaFour", besideNumpy(tensorRows.mapIt(it.formulaFour)))
  lineBefore("productFour")
  tabSourceNote colorKey()
nbTable tensorTable

nbText: """
Arraymancer can be faster alone, for two reasons. The first is a choice of ours, the second is how narry works:

- **The product.** Alone, Arraymancer calls OpenBLAS, a library tuned by hand for each processor, which NumPy uses too. For narry we chose another product that Arraymancer also has, written in Nim, so that there is no second library to install. That one is slower, and it makes nearly all of the difference: passing through narry costs almost nothing here. Using OpenBLAS could become [an option](ideas/#openblas-with-arraymancer).
- **The formula.** narry asks for one operation at a time, and each one writes a million numbers for the next to read. Alone, Arraymancer can also run the whole formula in one loop, if you write it that way.

[Is Arraymancer slower than NumPy?](devlog/is-arraymancer-slower-than-numpy/) has all the programs, and what we had to mend in narry on the way.

"""

nbText: """
## Why I made it

*In Pietro's words, shortened from [the post of the first release](devlog/narry-0-1/#why-i-made-it).*

Nim already has array libraries. The main one is [Arraymancer](https://github.com/mratsim/Arraymancer), by Mamy Ratsimbazafy. One more was not something I particularly cared about. Two things changed that.

**A standard.** At the end of November, at [Compute! Paris](https://compute.events/paris2026/schedule.html), Lucas Colley gave a talk on
[the road to SciPy 2.0](https://pretalx.com/compute-paris-2026/talk/RUCENH/), and I discovered the [Python array API standard](https://data-apis.org/array-api/latest/).
So an array *interface* library has a perfect reference to build on, and its first backend has one too: NumPy.

**The way I program now**: [automatic programming](https://antirez.com/news/159), as Salvatore Sanfilippo calls it.

So I can be very ambitious now, and a niche language like Nim can get an ecosystem. I said, okay, let's try to do scikit-learn. It depends on SciPy, and SciPy depends on NumPy. That's the gist.
"""

let phases = loadRoadmap().atAGlance("roadmap/", sideQuests = "ideas/#side-quests", unfold = true)
var stepsDone, questsDone = 0
for phase in phases:
  for step in phase.steps: stepsDone += ord(step.status == stDone)
  for quest in phase.quests: questsDone += ord(quest.status == stDone)

nbText: &"""
## How it was built

narry is written in the open by coding agents and the person who directs them, one explained step at a time. It is the first step of an experiment:
how much of SciPy and scikit-learn can be written in Nim. Each small square is a step, and has a post that explains it. Press a phase to see them.

So far, **{stepsDone} steps** and **{questsDone} side quests** are done.
"""

nbPhases phases
nbAppScript "phases_app.nim"

nbText: """
[The build-up, replayed](devlog/the-build-up-replayed/) shows narry growing day by day, and [What narry took](devlog/what-narry-took/) counts the work.
"""

nbText: "### Follow the work"
cardsOf "Follow the work"

nbText: "### How it is made"
cardsOf "How it is made"

nbText: &"""
## Install it

For Nim 2.4 or later:

```sh
nimble install narry
```

For Python, where narry's arrays work with scikit-learn, as the page [narry in Python](in-python/) shows:

```sh
uv add narry
```

"""

nbText: &"""
If a coding agent writes the program, give it [the guide for agents](for-agents/).

The last release is {narryVersion}. Names and syntax can still change before 1.0.
"""

nbText: """
## Use it

When you want to write a program of your own, the [user guide](guide/) goes from the first array to linear algebra, with examples that run on its page.
"""

cardsOf "Use it"

nbText: &"""
## I like it, what now?

Make something playful with narry, and share it. A drawing, a sound, a game, an old puzzle: the [side quests](side-quests/) may give you an idea.

- **What you made, and what works for you**: tell it on the Nim forum, in [the thread about narry](https://forum.nim-lang.org/t/14368).
- **What does not work, and what you think of a page**: press `icon:bubble-star` Bubble Star, the speech bubble at the top of every page, and comment while you read, in writing or by voice. Say what fails, with what you typed and what you expected, or what is missing or hard to understand.
  Say what you like too: *I found this article very clear*, or *I like this choice*. Your comments become [an issue on GitHub]({repoUrl}/issues), which you read before you submit it. [How to review a page](review-a-page/) shows each step.
"""

if posts.len > 0:
  nbText: "## Latest posts"
  nbCards "the latest posts":
    for i, p in posts:
      if i >= 6: break
      nbPostCard(p, "devlog/")
  nbText "**[More posts →](devlog/#the-posts-newest-first)**"
nbFold "How the pictures at the top were made":
  nbText """
Each is a figure of its post, photographed by a program that opens the page in a browser. Three are short films of figures that move. The scripts are below, in *Everything else this page was built with*.
"""
nbVersion()
nbSave
