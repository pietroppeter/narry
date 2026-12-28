## The home page, docs/index.html: what narry is, by what each phase of the work brought, how to start, and how it was built.
import std/[json, os, strformat]
import nimib
import blocks, site, python
from review import nbVersion, newNbVersion
import narry

let posts = devlogPosts()
var done, wanted = 0
for f in parseFile(docsDir / "data" / "coverage.json")["functions"]:
  inc wanted
  if f["status"].getStr == "done": inc done

nbInit
nb.doc.filename = docsDir / "index.html"
nb.usePage(title = "narry",
           description = "narry: arrays for Nim, with the functions of the Array API standard and NumPy's values, on a processor, on a GPU and in a web page.")
nb.builtWith("docs/band_app.nim")
nb.builtWith("docs/phases_app.nim")
nb.builtWith("tools/clips", "how the pictures of the band were made")

const d = "devlog/"
nbHero "❄️ Fun with arrays everywhere", """
A [Nim](https://nim-lang.org) array library that follows the [Python array API standard](https://data-apis.org/array-api/latest/) and lets you plug in any backend (for example [Arraymancer](https://github.com/mratsim/Arraymancer)).
""", "All of these were made with narry. Tap a square to see what it is, then its button to open the page. Tap anywhere else to make it small again.", @[
  Tile(name: "rings", title: "Drawing with distances", href: d & "drawing-with-distances/",
       what: "Shapes from one function: how far is the nearest edge? The rings are the answer, point by point."),
  Tile(name: "julia", title: "A map of Julia sets", href: d & "a-map-of-julia-sets/",
       what: "Put a finger on the Mandelbrot set: every point of it has a picture of its own, and this is one of them."),
  Tile(name: "life", title: "The game of life", href: d & "game-of-life-on-an-array/", moves: true,
       what: "Cells that live and die by two rules. The whole board moves at once, with no loop over the cells. Play it on the page."),
  Tile(name: "town", title: "A town of arrays", href: d & "a-town-of-arrays/", moves: true,
       what: "Houses, firs and mountains, all of them tables of points, built in your browser from one number. Turn the town around."),
  Tile(name: "formula", title: "Type a formula, see its landscape", href: d & "type-a-formula/",
       what: "Write a formula of x and y, and it becomes a land with hills and seas, which moves under your fingers."),
  Tile(name: "roots", title: "Roots that fly", href: d & "roots-that-fly/", moves: true,
       what: "Twenty numbers in a row, and one tiny change that makes ten of them leave the line. Move the slider and watch."),
  Tile(name: "mandelbrot", title: "A Mandelbrot set, broadcast", href: d & "a-mandelbrot-set-broadcast/",
       what: "The most famous picture in mathematics, from a row, a column and two lines of narry. Tap to go into it."),
  Tile(name: "valley", title: "A valley drawn with distances", href: d & "drawing-with-distances/",
       what: "A snowy valley to walk around in. There is no model of it anywhere: one function says how far things are."),
  Tile(name: "ball", title: "Rays through a glass ball", href: d & "rays-through-a-glass-ball/",
       what: "Why does a ball of glass turn the world upside down? Follow the light, and go around it with a finger."),
  Tile(name: "floor", title: "A crystal's first tiles", href: d & "how-snow-crystals-grow/",
       what: "How much water each tile of a growing snow crystal holds. At 1 it freezes."),
  Tile(name: "membrane", title: "How a drum bends", href: d & "two-drums-that-sound-the-same/",
       what: "A drum's skin, bent in one of the ways it likes to swing. You may know it: it is the logo of MATLAB."),
  Tile(name: "deep", title: "A Mandelbrot set inside another", href: d & "a-map-of-julia-sets/",
       what: "Go on zooming and there is a small one inside. The page goes on after the computer's numbers run out of digits."),
  Tile(name: "stars", title: "Name that tune", href: d & "name-that-tune/",
       what: "A few seconds of an old song under noise, and a program that says which one. It keeps the brightest points, like stars."),
  Tile(name: "land", title: "A land made of waves", href: d & "a-town-of-arrays/",
       what: "Many waves, long and short, added up: that makes mountains, a lake and the valley where the town stands."),
  Tile(name: "digit", title: "Guess the digit you draw", href: d & "guess-the-digit-you-draw/",
       what: "Draw a digit with a finger. Python, in the page, says which one it is and which strokes convinced it."),
  Tile(name: "heal", title: "Heal a picture", href: d & "heal-a-picture/",
       what: "Lose nine pixels in ten and get most of the picture back: each missing one becomes the mean of its neighbours."),
  Tile(name: "rainbow", title: "A rainbow from one drop", href: d & "a-rainbow-from-one-drop/",
       what: "Bend each ray in a drop of rain, count where they land, and there is the rainbow, with the second one above it."),
  Tile(name: "modes", title: "Two drums, one sound", href: d & "two-drums-that-sound-the-same/",
       what: "Two drums of different shapes that make the same sound. Hit them on the page and listen."),
  Tile(name: "crystal", title: "How snow crystals grow", href: d & "how-snow-crystals-grow/",
       what: "It grows from one tile of ice, by a few rules. Grow one of your own on the page."),
  Tile(name: "drop", title: "Light in a drop of water", href: d & "a-rainbow-from-one-drop/",
       what: "Light goes in, bounces once and comes back, mostly at the same angle. That angle is where you see the rainbow."),
  Tile(name: "twins", title: "Where the digits run out", href: d & "a-map-of-julia-sets/",
       what: "Zoom far enough, and a computer's numbers run out of digits: the picture falls into blocks. The post shows a way on."),
  Tile(name: "globe", title: "What happens in a snow globe", href: d & "what-happens-in-a-snow-globe/",
       what: "Shake it: every flake is a row of a table, pushed by the water. On a phone it feels how you hold it."),
  Tile(name: "sound", title: "A sound as a picture", href: d & "a-sound-as-a-picture/",
       what: "Two seconds of music as a table of time by pitch, to see and to hear. Then erase the bass."),
  Tile(name: "packard", title: "Packard's crystal of 1984", href: d & "how-snow-crystals-grow/",
       what: "One of the first snow crystals ever grown in a computer: a tile freezes when exactly one neighbour is ice."),
]
nbAppScript "band_app.nim"

nbText: """
## What is narry?

Tables of numbers of any shape, and what you do with them: cut them, combine them, solve them, listen to them. If you know NumPy, you know most of the names already.

### Arrays, and pictures of them

An array is a row of numbers in memory and a way to read it. A part of it is another way to read the same numbers, so nothing is copied:
"""

nbCode:
  import narry

  let table = reshape(arange(24), [4, 6])

  # rows 1 and 2, every second column
  let part = table[1 .. 2, _ | 2]
  echo part
  echo mean(table, axis = 0)

nbText: """
narry draws its own arrays: `draw` shows which numbers an array reads, and how it jumps from one to the next.
"""

import narry/draw

nbFigure "Two rows and every second column of the table, drawn by narry: the memory, with the numbers it reads in colour, and under it the array they make.":
  draw(part, memory = true)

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
### Fourier transforms

A sound, a tide or a heartbeat is a sum of waves. A Fourier transform says which ones:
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
### Whole programs

Three pieces of scikit-learn are [written with narry]({repoUrl}/tree/main/examples/scikit_learn) and checked against scikit-learn: a logistic regression, a linear regression and [the main directions of a cloud of points](devlog/a-pca-and-a-line/). From Python, scikit-learn's own tests of arrays pass on [narry's arrays](in-python/).
"""

nbText: &"""
## Install it

For Nim 2.4 or later:

```sh
nimble install narry
```

For Python, where narry's arrays work with scikit-learn, as the page [narry in Python](in-python/) shows:

```sh
pip install narry
```

"""

narryInPython()
nbPython """
import narry as ny

x = ny.linspace(0, 1, 5)
print(ny.sum(x ** 2))
"""

nbText: """
If a coding agent writes the program, give it [the guide for agents](for-agents/).

## Where to start

The [user guide](guide/) goes from the first array to linear algebra, with examples that run on its page.
"""

# the living pages, from the list that also writes llms.txt (site.nim)
template cardsOf(groupName: string) =
  nbText: "### " & groupName
  nbCards "the pages of the group " & groupName:
    for p in sitePages:
      if p.group == groupName:
        nbCard(p.title, p.href, "", p.kind):
          nbText p.what

cardsOf "Use it"

nbText: """
## How it was built

narry is written in the open by coding agents and the person who directs them, one explained step at a time. It is the first step of an experiment:
how much of SciPy and scikit-learn can be written in Nim. Each small square is a step, and has a post that explains it. Press a phase to see them.
"""

nbPhases loadRoadmap().atAGlance("roadmap/", sideQuests = "side-quests/", unfold = true)
nbAppScript "phases_app.nim"

nbText: """
[The build-up, replayed](devlog/the-build-up-replayed/) shows narry growing day by day, and [What narry took](devlog/what-narry-took/) counts the work.
"""

cardsOf "Follow the work"

nbText: "### How it is made"
for p in sitePages:
  if p.group == "How it is made": nbText: &"- [{p.title}]({p.href}): {p.what}"

nbText: &"""
## What to expect

- **The names you know.** narry has {done} of the {wanted} names of the [Array API standard](https://data-apis.org/array-api/latest/), the list
  of functions that NumPy, PyTorch and others agreed on. When narry and NumPy give different values, narry is wrong.
- **Checked against others.** The tests compare narry with what NumPy {pin.numpy} answered, and whole programs, such as a regression, with
  scikit-learn {pin.scikitLearn} and SciPy {pin.scipy}.
- **Two compilers.** One source for Nim 2 and for [Nimony](https://github.com/nim-lang/nimony), the new Nim compiler.
- **Young.** The last release is {narryVersion}. Names and syntax can still change before 1.0.

## Tell us

Something is wrong, missing or hard to understand? Write it in [an issue]({repoUrl}/issues): what you typed, and what you expected.
"""

if posts.len > 0:
  nbText: "## Latest posts"
  nbCards "the latest posts":
    for i, p in posts:
      if i >= 3: break
      nbPostCard(p, "devlog/")
nbFold "How the pictures at the top were made":
  nbText """
Each is a figure of its post, photographed by a program that opens the page in a browser. Three are short films of figures that move. The scripts are below, in *Everything else this page was built with*.
"""
nbVersion()
nbSave
