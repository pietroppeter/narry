## The home page, docs/index.html: what narry can do, how to start, and where to go. Where the work stands is on the Roadmap.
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
nb.builtWith("docs/clips_app.nim")
nb.builtWith("tools/clips", "how the films were made")

const d = "devlog/"
nbHero "Arrays for Nim, from a web page to a GPU", """
The functions that Python's array libraries share, with the answers NumPy gives. Every picture here was made with it.
""", {"Get started": "guide/", "What is narry?": "#what-is-narry", "Play": "#things-to-play-with"},
  Tile(name: "mark", title: "A snow crystal that narry grew", href: d & "how-snow-crystals-grow/"), @[
  Tile(name: "rings", title: "Drawing with distances", href: d & "drawing-with-distances/"),
  Tile(name: "julia", title: "A map of Julia sets", href: d & "a-map-of-julia-sets/"),
  Tile(name: "life", title: "The game of life", href: d & "game-of-life-on-an-array/", moves: true),
  Tile(name: "town", title: "A town of arrays", href: d & "a-town-of-arrays/", moves: true),
  Tile(name: "formula", title: "Type a formula, see its landscape", href: d & "type-a-formula/"),
  Tile(name: "roots", title: "Roots that fly", href: d & "roots-that-fly/", moves: true),
  Tile(name: "mandelbrot", title: "A Mandelbrot set, broadcast", href: d & "a-mandelbrot-set-broadcast/"),
  Tile(name: "valley", title: "A valley drawn with distances", href: d & "drawing-with-distances/"),
  Tile(name: "ball", title: "Rays through a glass ball", href: d & "rays-through-a-glass-ball/"),
  Tile(name: "floor", title: "A crystal's first tiles", href: d & "how-snow-crystals-grow/"),
  Tile(name: "membrane", title: "How a drum bends", href: d & "two-drums-that-sound-the-same/"),
  Tile(name: "deep", title: "A Mandelbrot set inside another", href: d & "a-map-of-julia-sets/"),
  Tile(name: "stars", title: "Name that tune", href: d & "name-that-tune/"),
  Tile(name: "land", title: "A land made of waves", href: d & "a-town-of-arrays/"),
  Tile(name: "digit", title: "Guess the digit you draw", href: d & "guess-the-digit-you-draw/"),
  Tile(name: "heal", title: "Heal a picture", href: d & "heal-a-picture/"),
  Tile(name: "rainbow", title: "A rainbow from one drop", href: d & "a-rainbow-from-one-drop/"),
  Tile(name: "modes", title: "Two drums, one sound", href: d & "two-drums-that-sound-the-same/"),
  Tile(name: "crystal", title: "How snow crystals grow", href: d & "how-snow-crystals-grow/"),
  Tile(name: "drop", title: "Light in a drop of water", href: d & "a-rainbow-from-one-drop/"),
  Tile(name: "twins", title: "Where the digits run out", href: d & "a-map-of-julia-sets/"),
  Tile(name: "globe", title: "What happens in a snow globe", href: d & "what-happens-in-a-snow-globe/"),
  Tile(name: "sound", title: "A sound as a picture", href: d & "a-sound-as-a-picture/"),
  Tile(name: "packard", title: "Packard's crystal of 1984", href: d & "how-snow-crystals-grow/"),
]

nbText: """
## What is narry?

narry is an array library for [Nim](https://nim-lang.org): tables of numbers of any shape, and what you do with them. The same program
runs on a processor, on a GPU and in a web page, and from Python too.
"""

nbCode:
  import narry

  let x = asarray([[1.0, 2.0], [3.0, 5.0], [5.0, 5.0]])

  # the mean of each column, taken from every row
  let centred = x - mean(x, axis = 0)
  echo centred

  # a matrix product, and singular values
  echo centred.T ∙ centred
  echo svd(centred).S

  # the first column, from the second row on
  echo x[1 .. _, 0]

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
## Things to play with

Press a picture to play with it, and to read how it works.
"""

nbClips "Made with narry", @[
  Clip(name: "globe", title: "A snow globe", href: "devlog/what-happens-in-a-snow-globe/",
       what: "Shake it: every flake is a row of a table, pushed by the water and by its neighbours."),
  Clip(name: "valley", title: "A valley to walk in", href: "devlog/drawing-with-distances/",
       what: "No model of it anywhere: one function says how far things are."),
  Clip(name: "town", title: "A town of arrays", href: "devlog/a-town-of-arrays/",
       what: "Houses, firs and mountains, all of them tables of points."),
  Clip(name: "crystal", title: "A snow crystal", href: "devlog/how-snow-crystals-grow/",
       what: "It grows from one tile of ice, by a few rules."),
  Clip(name: "drums", title: "Two drums, one sound", href: "devlog/two-drums-that-sound-the-same/",
       what: "Different shapes, the same pitches. Hit them and listen."),
  Clip(name: "life", title: "The game of life", href: "devlog/game-of-life-on-an-array/",
       what: "The whole board moves at once, with no loop over the cells."),
  Clip(name: "roots", title: "Roots that fly", href: "devlog/roots-that-fly/",
       what: "Change a number in its seventh decimal, and ten answers leave the line."),
]
nbAppScript "clips_app.nim"

nbFold "How these pictures were made":
  nbText """
Six are films of the figures of the posts, playing by themselves in a browser. The valley in its post is drawn by your GPU; the film is a walk around the snowman that narry
drew on a processor, with a table of 110,592 rays for each picture. The tiles at the top are pictures of the posts' figures, and the blue crystal is one that narry grew, without its background. The scripts that made them are below, in *Everything else this page was built with*.
"""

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

## How it is being built

narry is written in the open by coding agents and the person who directs them, one explained step at a time. It is the first step
of an experiment: how much of SciPy and scikit-learn can be written in Nim. The [roadmap](roadmap/) says where the work stands,
and [the build-up, replayed](devlog/the-build-up-replayed/) shows it growing.
"""

cardsOf "Follow the work"
cardsOf "How it is made"

if posts.len > 0:
  nbText: "## Latest posts"
  nbCards "the latest posts":
    for i, p in posts:
      if i >= 3: break
      nbPostCard(p, "devlog/")
nbVersion()
nbSave
