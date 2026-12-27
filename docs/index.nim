## The home page, docs/index.html: what narry can do, how to start, and where to go. Where the work stands is on the Roadmap.
import std/[json, os, strformat]
import nimib
import blocks, site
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

nbTitle "An array for scientific Nim", "❄️ narry: arrays for Nim, from a web page to a GPU", """
narry is an array library for [Nim](https://nim-lang.org): tables of numbers of any shape, and the functions
that Python's array libraries share, with the values NumPy gives. The same program runs on a processor, on a GPU and in a web page.
Everything below was made with it. Press a picture to play with it, and to read how it works.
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

nbFold "How these films were made":
  nbText """
Six are films of the figures of the posts, playing by themselves in a browser. The valley in its post is drawn by your GPU; the film is a walk around the snowman that narry
drew on a processor, with a table of 110,592 rays for each picture. The script that made them is below, in *Everything else this page was built with*.
"""

nbText: "## A few lines"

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

```python
import narry as ny

x = ny.linspace(0, 1, 5)
print(ny.sum(x ** 2))
```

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
nbSave
