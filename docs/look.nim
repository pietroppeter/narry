## The look, docs/look/index.html: the colours, the typefaces, every block a page is made of and every control and shared part of an
## interactive figure, each shown at work. It reads docs/theme.nim and docs/blocks.nim, so it shows what they are today. The build
## fails when docs/blocks.nim has a block that this page neither shows nor says where to see. Kept up to date: a new block or
## a new part that figures share gets its place here in the pull request that adds it.
import std/[algorithm, os, sequtils, sets, strformat, strutils, tables]
import nimib
import tabelline, tabelline/nimib
import blocks, site, theme, library, highlighter
import narry, narry/[draw, picture]

# The blocks this page does not show, and where to see each.
var elsewhere = {
  "nbHero": ("", "the top of a home page"), "nbPostDays": ("../devlog/", "the Devlog"), "nbKindFilter": ("../devlog/", "the Devlog"), "nbChanges": ("../changelog/", "the Changelog"), "nbChangeSearch": ("../changelog/", "the Changelog"),
  "nbAppScriptJs": ("", "a figure whose JavaScript is compiled already"), "nbAppScriptLater": ("", "a large figure that few readers reach"),
  "nbHumanDecisions": ("../decisions/", "the post that ends a phase"),
  "nbOldAnchor": ("../roadmap/", "a page with a heading that was reworded"),
  "nbVersion": ("", "a page that says its revision at its end"),
  "nbFilm": ("", "a post with a film or a screenshot"), "nbVisitors": ("", "a page with the count of the visitors"),
  "nbGallery": ("../side-quests/", "Side quests"),
  "nbLooks": ("", "a page that compares looks"), "nbLookSpecimen": ("", "a page that compares looks"), "nbFontSample": ("", "a page that compares looks"),
}.toTable
# >>> only narry
elsewhere["nbHero"] = ("../", "the home page")
elsewhere["nbVersion"] = ("../", "the home page, at its end")
elsewhere["nbVisitors"] = ("../visitors/", "Visitors")
elsewhere["nbFilm"] = ("../devlog/telling-the-forum/", "the post for the Nim forum")
elsewhere["nbAppScriptLater"] = ("../", "the home page, for the snowflake")
for name in ["nbLooks", "nbLookSpecimen", "nbFontSample"]: elsewhere[name] = ("../devlog/the-look-iterated/", "The look, iterated")
# <<< only narry

# ---- what the pages use, counted in their sources
type Block = object
  name, what: string
  pages: int

proc docBlocks(): seq[Block] =
  ## The templates of blocks.nim that a page calls, with the first sentence of their comment.
  let lines = readFile(docsDir / "blocks.nim").splitLines
  for i, line in lines:
    if not line.startsWith("template nb"): continue
    let name = line["template ".len .. ^1].split('*')[0]
    if result.anyIt(it.name == name): continue
    var j = i
    while not lines[j].strip.endsWith("="): inc j
    var words: seq[string]
    for k in j + 1 .. lines.high:
      if not lines[k].strip.startsWith("##"): break
      words.add lines[k].strip[2 .. ^1].strip
    result.add Block(name: name, what: words.join(" "))
  for b in result.mitems:
    let aside = b.what.find(" (Pietro")            # who asked for a block, and when, is for the source
    if aside > 0: b.what = b.what[0 ..< aside] & b.what[b.what.find(")", aside) + 1 .. ^1]
    var at = b.what.find(". ")
    let colon = b.what.find(": ")
    if colon > 24 and (at < 0 or colon < at): at = colon
    if at > 0: b.what = b.what[0 ..< at] & "."

proc notebooks(): seq[string] =
  for folder in [docsDir, docsDir / "devlog"]:
    for kind, path in walkDir(folder):
      if kind == pcFile and path.endsWith(".nim"):
        if "\nnbInit" in readFile(path): result.add path
  result.sort()

func calls(source, name: string): bool =
  ## Whether a notebook uses a block: its name in code, not in backticks nor in a comment.
  for line in source.splitLines:
    if line.strip.startsWith("#"): continue
    var at = line.find(name)
    while at >= 0:
      let after = at + name.len
      if (at == 0 or line[at - 1] == ' ') and (after == line.len or line[after] in {' ', '(', ':'}): return true
      at = line.find(name, after)

let pages = notebooks()
var used = docBlocks()
block:
  let sources = pages.filterIt(it.extractFilename != "look.nim").mapIt(readFile(it))
  let here = readFile(currentSourcePath())
  for b in used.mitems:
    b.pages = sources.countIt(it.calls(b.name))
    doAssert here.calls(b.name) or b.name in elsewhere, "look.nim: " & b.name & " of blocks.nim is not on the page The look: show it, or say in `elsewhere` where to see it"

proc importsOf(file: string): seq[string] =
  ## The files of docs/ that a Nim file imports by a path of its own.
  for line in lines(file):
    if not line.strip.startsWith("import "): continue
    for part in line.strip["import ".len .. ^1].split('#')[0].split(','):
      let name = part.strip.split(' ')[0]
      let path = normalizedPath(file.parentDir / name & ".nim")
      if name.len > 0 and not name.startsWith("std/") and fileExists(path): result.add path

var programs: Table[string, seq[string]]     # a page of the site, and its own programs
for page in pages:
  for line in lines(page):
    if line.strip.startsWith("nbAppScript") and line.count('"') >= 2:
      programs.mgetOrPut(page, @[]).add normalizedPath(page.parentDir / line.split('"')[1])

proc reached(file: string): HashSet[string] =
  var todo = @[file]
  while todo.len > 0:
    let f = todo.pop
    if f in result: continue
    result.incl f
    todo.add importsOf(f)

var reachedBy: Table[string, HashSet[string]]
for page, files in programs:
  for f in files:
    if fileExists(f): reachedBy.mgetOrPut(page, initHashSet[string]()).incl reached(f)

proc pagesWith(file: string): int =
  ## How many pages have a figure whose program uses a file, itself or through another.
  let path = normalizedPath(docsDir / file)
  doAssert fileExists(path), "look.nim: no file " & file
  for page, files in reachedBy:
    if page.extractFilename != "look.nim" and path in files: inc result

nbInit
nb.doc.filename = docsDir / "look" / "index.html"
nb.usePage(section = "The look", title = "The look · " & libraryName, homeHref = "../",
           description = "The colours, the typefaces and every piece the pages of this site are made of, each at work.")

nbTitle "", "The look", """
The colours, the typefaces and every piece that the pages of this site are made of, each at work. It is for whoever writes a page, and for
whoever wants to change how one looks.
"""

nbToc

nbText: """
The look is called Tessere, after the tiles of a mosaic. It has a light and a dark mode: the switch is in the header of every page, and
this page is the place to compare them. The rules are in [`docs/theme.nim`](""" & repoUrl & """/blob/main/docs/theme.nim) and the pieces in
[`docs/blocks.nim`](""" & repoUrl & """/blob/main/docs/blocks.nim). Everything below is read from these two files when the site is built, so what you see is what they say today.

## Colours

Six colours for each mode. Every other colour but three is mixed from them.
"""

func pair(name, what, light, dark: string): PaletteRow = PaletteRow(name: name, what: what, light: light, dark: dark)

nbPalette @[
  pair("paper", "The page itself: marble.", light.paper, dark.paper),
  pair("ink", "Text: basalt.", light.ink, dark.ink),
  pair("primary", "What we measure against, and what is being built now: porphyry, a purple stone.", light.primary, dark.primary),
  pair("secondary", "Our own work, links, and what a reader can press: blue glass.", light.secondary, dark.secondary),
  pair("warning", "What to be careful about: gold leaf. Text never has this colour, because it is hard to read on light paper.", light.warning, dark.warning),
  pair("success", "What is done, and what was checked: malachite, a green stone.", light.success, dark.success)]

nbText: """
### Mixed from the six

Greys are ink in paper. Pale colours, for the background of a note, and dark ones, for words, are mixed the same way. Three colours are not mixed: the pink of the posts about prose (`--pink`), the orange of the posts about the look (`--orange`) and the lime of the posts about tools, and of the cards on how narry is made (`--lime`). No mix of the six can be told from the other kinds in a small square, and green is kept for what is done or right.
"""

block:
  func grey(share: int): (string, string) =
    let mixed = proc (mode: string): string {.noSideEffect.} = &"color-mix(in oklab, var(--{mode}-ink) {share}%, var(--{mode}-paper))"
    (mixed("light"), mixed("dark"))
  func tinted(share: int; other: string): (string, string) =
    let mixed = proc (mode: string): string {.noSideEffect.} = &"color-mix(in oklab, var(--{mode}-secondary) {share}%, var(--{mode}-{other}))"
    (mixed("light"), mixed("dark"))
  let rows = [("shade", &"Under the head of a table: {neutralSteps[1]}% ink.", grey(neutralSteps[1])),
              ("line", &"Between two rows: {neutralSteps[3]}% ink.", grey(neutralSteps[3])),
              ("muted", &"Words that matter less: {neutralSteps[7]}% ink.", grey(neutralSteps[7])),
              ("secondary-soft", &"The paper of a note, here with blue: {softShare}% of the colour in paper.", tinted(softShare, "paper")),
              ("secondary-text", &"A link: {textShare}% of the colour in ink.", tinted(textShare, "ink"))]
  nbPalette rows.mapIt(pair(it[0], it[1], it[2][0], it[2][1]))

nbInteractive "look-mix", "", "A colour mixed into the paper. The small buttons go to three of the shares that the rules of the site use."

nbText: """
## Typefaces

The fonts are files of the site, so no page asks another server for them.
"""

nbTypefaces @[
  ("display", "Space Grotesk", "Titles, buttons and labels.", "One array, many places"),
  ("font", "Atkinson Hyperlegible Next", "Text. It is drawn so that letters which look alike, such as I, l and 1, cannot be mistaken.", "Il1 O0: a table of numbers has rows and columns"),
  ("mono", "Atkinson Hyperlegible Mono", "Code, and numbers that line up.", "let a = arange(12).reshape([3, 4])")]

# Corners: a rule of theme.nim that draws a small square says how round it is, or the page does not build.
for line in css.split('}'):
  var size: array[2, string]
  for part in line.split({'{', ';'}):
    for i, side in ["width:", "height:"]:
      if part.strip.startsWith(side): size[i] = part.strip[side.len .. ^1].strip
  let small = size[0].len > 0 and size[0] == size[1] and "background" in line and "mask" notin line and (
    (size[0].endsWith("rem") and parseFloat(size[0][0 .. ^4]) <= 1.2) or (size[0].endsWith("px") and parseFloat(size[0][0 .. ^3]) in 2.0 .. 20.0))
  doAssert not small or "border-radius" in line, "theme.nim: a small square needs `border-radius: var(--dot)`, the corners of the mark: " & line

nbText: &"""
## Corners

The corners of the site are a little round, never sharp and never very round. Only the samples of a colour above are cut square. There are two sizes of corner, and a new part takes one of them.

| what | its corners | in `docs/theme.nim` |
|---|---|---|
| a small tile: a step of the roadmap, the kind of a post, the tile of a slider or of a switch | {wholeNumber(tileCorner * 100)}% of its side, as the four tiles of the logo | `var(--dot)` |
| a sheet: a card, a note, code, a figure, a button | {sheetCorner} pixels | `var(--sheet)` |

A tile is rounded by a part of its side, so a large one and a small one have the same shape as the logo. A sheet has the same corners whatever its size. Sheets that
are joined, such as a picture and the code under it, are round only at the outside. The tiles before a heading and the line under the bar are too small for a corner to be seen.
A label that is as round as it can be, such as the state of a step, is neither. This page does not build when a small square in `docs/theme.nim` says nothing about its corners.

"""

nbText: """
## Text

A heading has three tiles before it, and its number: every section and every figure can be pointed at, as in *The look, section 3*. After it, the two
links of a chain copy the address of that section, ready to paste. In a paragraph there are **strong words**, *words with a stress*, [links](../) and `code`.
A colour written as code gets a small dot of it: `""" & light.primary & """`.

- An item of a list has a mark before it.
- A second item.

> A quotation stands a little to the right.

---

A line of tiles, as above, separates two parts when there is no heading.

### Code

Nim that runs when the page is built has what it printed under it. Other languages have their colours too.
"""

nbCode:
  let words = ["paper", "ink", "primary"]
  for i, word in words: echo i, " ", word

nbText: """
```python
import numpy as np
a = np.arange(6).reshape(2, 3)   # three columns
```
"""

nbShown "echo 6 * 7", "42"
nbText "The last block, `nbShown`, is for code that was run somewhere else than in the page."

nbText: """
### Tables

A few rows of words are a table in Markdown. Data goes in a table of [tabelline](https://github.com/pietroppeter/tabelline), with `nbTable`. Both scroll
sideways in their own box on a phone.

| who writes it | how | |
|---|---|---|
| a person, by hand | Markdown | """ & status(stDone) & """ |
| a program, from data | tabelline | """ & status(stStarted) & """ |
"""

block:
  type Row = object
    kind: string
    posts: int
  var rows: seq[Row]
  var count: CountTable[string]
  for p in devlogPosts(): count.inc p.kind
  for (kind, _) in kindMeanings:
    if count[kind] > 0: rows.add Row(kind: kind, posts: count[kind])
  let t = tabella(rows):
    tabHeader("Posts of each kind", "counted when this page was built")
    colsLabel {"kind": "kind", "posts": "posts"}
    optCssTheme()
  nbTable t

nbText: """
### Formulas
"""
nbMath r"\bar{x} = \frac{1}{n} \sum_{i=1}^{n} x_i", "`nbMath`: the mean of *n* numbers."

nbText: """
## Notes, cards and folds

A note is a sheet set apart from the text (`nbNote`). It has a kind, and the kind gives it its colour.
"""

nbNote "What the standard says, or what NumPy does.", nkReference, "The reference"
nbNote "How it is done here, in Nim.", nkNim, "In Nim"
nbNote "What was verified, and how.", nkDone, "Checked"
nbNote "How narry, or this site, is made.", nkMade, "How it is made"
nbNote "What a reader should be careful about.", nkWarning, "Careful"
nbNote "What is still open.", nkQuestion, "A question"
nbNote "Something worth knowing beside the text.", nkInfo, "By the way"
nbNote "A sheet without a colour.", nkPlain, "Plain"

nbText "Cards lie beside each other when there is room (`nbCards`, and `nbCard` for each)."

nbCards "Two cards":
  nbCard "Devlog", "../devlog/", "a link", nkReference:
    nbText "A card with a link has it on its title."
  nbCard "The same without a link", "":
    nbText "It may hold any block."

nbFold "A fold: press to open it":
  nbText "`nbFold` puts away what most readers can skip: long listings, raw data, the detail of a proof. The code that made a picture goes in a fold of its own, `nbHowMade`, under the picture."

nbText: """
Small words in a coloured box say where something stands: """ & [stDone, stStarted, stPlanned, stBlocked].mapIt(status(it)).join(" ") & """. The stages of a longer
work stand in a line (`nbPipeline`).
"""

nbPipeline [("read", stDone), ("write", stDone), ("check", stStarted), ("publish", stPlanned)]

nbText: """
### Posts

A post has a kind, and each kind has its tag (`nbKinds`). The card of a post (`nbPostCard`) has the colour of its kind.
"""

nbKinds()
block:
  let posts = devlogPosts()
  nbCards "The newest posts":
    for p in posts[0 ..< min(2, posts.len)]: nbPostCard p, "../devlog/"

nbText: """
The home page and the [Roadmap](../roadmap/) draw a phase of the work as a sheet with a small tile for each step (`nbPhases`): full when it is done, half full while somebody
works on it, an outline before. A press unfolds the sheet, and each tile flies to its row. This is the latest phase of the roadmap.
"""
nbPhases loadRoadmap().filterIt(it.steps.len > 0)[^1 .. ^1].atAGlance("../roadmap/", unfold = true), "../devlog/"
nbAppScript "phases_app.nim"

# >>> only narry
nbText "The page [Side quests](../side-quests/) shows posts with a picture each (`nbGallery`)."
block:
  var shown: seq[tuple[picture, slug, tag, title, lede: string]]
  for (picture, slug) in [("rainbow", "a-rainbow-from-one-drop"), ("crystal", "how-snow-crystals-grow"), ("town", "a-town-of-arrays")]:
    for p in devlogPosts():
      if p.slug == slug: shown.add (picture, slug, refTag(p.reference, p.kind), p.title, p.lede)
  nbGallery "Three posts", shown
# <<< only narry

nbText: """
## Pictures

Every picture stands in a frame with its number and a caption, and takes its colours from the page, so it follows the mode. There are six blocks for a picture, and which one to take depends on where the picture comes from:

| the picture is | block | what the reader sees under it |
|---|---|---|
| made by a few lines of Nim, such as `draw(a)` for an array | `nbFigure` | the lines that made it |
| a table of many numbers, a pixel for each | `nbPicture` | the lines that made it |
| SVG text that the page has made already, such as a chart | `nbSvg` | nothing, or how it was made (`nbHowMade`), folded |
| a diagram written as Mermaid text | `nbMermaid` | its text, folded |
| a timeline written as Mermaid text | `nbTimeline` | its text, folded |
| a program that answers when it is pressed | `nbInteractive` | how it was made, folded |

What belongs to a picture is joined to it, with no gap and one border around: the code that made it, or a fold with its text or how it was made. Code and what it prints are joined in the same way.

They share one count, from the top of the page to the bottom. Each block asks for the next number when the page is built, writes it before the caption, and
gives the figure an address, such as `#figure-3`. Nobody types a number, so with a new figure in the middle of a page the later ones move by one. Tables, formulas and
code that prints text have no number.

This one is SVG text that the page makes:
"""

func mosaic(): string =
  ## Six tiles for each colour, on the left the ones in the paper, on the right the full ones.
  result = "<svg viewBox=\"0 0 320 104\" role=\"img\" aria-label=\"Tiles in the colours of the look, pale on the left and full on the right\">"
  for i, colour in ["primary", "secondary", "warning", "success"]:
    for j in 0 ..< 12:
      let share = (j + 1) * 100 div 12
      result.add &"""<rect x="{4 + j * 26}" y="{4 + i * 25}" width="22" height="21" rx="2" fill="color-mix(in oklab, var(--{colour}) {share}%, var(--paper))"/>"""
  result.add "</svg>"

nbSvg mosaic(), "Four colours of the look, each mixed into the paper in twelve steps."
nbHowMade "The page writes one `rect` for each tile, and the browser mixes the colours:\n" & codeOf("", "mosaic")

nbText: """
And this is an array, drawn by [narry](https://github.com/pietroppeter/narry). `nbFigure` shows the drawing with its code under it, and with `code = false` the drawing alone.
"""
nbFigure "An array of 2 rows and 3 columns, with the memory it reads.":
  let a = arange(6).reshape([2, 3])
  draw(a, memory = true)
nbFigure("Four numbers, without the code.", code = false):
  draw(arange(4))

nbText: """
An array with more numbers than one can read is a picture, with a pixel for each (`nbPicture`, which also takes the width on the page). The last line of its code is a call of `picture`, from narry's module [`narry/picture`](https://pietroppeter.github.io/narry/api/#narry-picture), which can also save an array as a file.
"""
nbPicture("Waves, in 120 by 240 numbers.", 480):
  let x = linspace(0.0, 20.0, 240)
  let y = linspace(0.0, 10.0, 120)
  picture(sin(x) + cos(y[_, newaxis]))

nbText "A diagram is Mermaid text, drawn by [nimaki](https://github.com/pietroppeter/nimaki) when the page is built (`nbMermaid`)."
nbMermaid """flowchart LR
  T[theme.nim] --> S[one style sheet]
  B[blocks.nim] --> P[every page]
  S --> P
""", "Where the look of a page comes from."

nbText "A timeline is Mermaid text too, drawn as a plain line that fits a phone (`nbTimeline`). The mark is typed before the year: ■, ◆ or ○."
nbTimeline """timeline TD
  ■ 1960 : A square<br>one kind of event
  ◆ 1970 : A diamond<br>another kind
  ○ 1980 : A ring<br>everything else
""", "The three marks of a timeline."

nbText: &"""
## Figures you can press

{reachedBy.len} pages of the site have a figure that answers when it is pressed. Each is a program in Nim, compiled to JavaScript when the site is built:
`nbInteractive` makes its place on the page, and `nbAppScript` puts the program in. Their controls are in one file,
[`docs/figures/controls.nim`]({repoUrl}/blob/main/docs/figures/controls.nim), and {pagesWith("figures/controls.nim")} of the pages use it.
"""

# >>> only narry
nbText "The post [One slider for every figure](../devlog/one-slider-for-every-figure/) tells what there was before, and how a slider finds room for the names under it."
# <<< only narry

nbText: """
### Controls

| you want to | use | it looks like |
|---|---|---|
| move a number | `slider` | a square on a line, with its value above |
| go to a value that has a name | the `marks` of a slider | a small button that hangs from its value |
| change a number by one | a slider with `steps` | the same between − and + |
| move several numbers | `sliderLine` | one line for each |
| choose one of several | `choice` | a tray, with the chosen one lifted out |
| have a part there or not | `switchButton` | a button with a small tile, full or empty |
| start and stop | `playName` | ▶ play, then ■ stop |

[Figure 1](#figure-1) has five of them, and this one the other two.
"""

nbInteractive "look-floor", "", &"How round a tile is, and how far it stands from the next. The site rounds its small tiles by {wholeNumber(tileCorner * 100)}%, as in [Corners](#corners)."

nbText: """
A button that only starts something, such as *again* or *next*, is a plain button.

### Sound

An iPhone does not always play a sound that a page computes. This way was heard on one, so every figure that sounds uses it: `playSamples` of
[`docs/figures/loudspeaker.nim`](""" & repoUrl & """/blob/main/docs/figures/loudspeaker.nim).
"""

nbInteractive "look-note", "", "A note of one second, computed in the page. Nothing on the site makes a sound before it is pressed."

nbText: """
### A picture that moves under a finger

`fingers`, in [`docs/figures/fingers.nim`](""" & repoUrl & """/blob/main/docs/figures/fingers.nim), follows one finger, two that pinch, and the mouse. The picture sleeps until it is tapped, so that a
reader can scroll past it.
"""

nbInteractive "look-moving", "", "A floor of tiles larger than its window. Tap it, then drag, or pinch to come closer; a tap puts it to sleep again."

nbText: """
### A program typed in the page

A box for text in a browser has one colour for all its letters. [`docs/playground/pyeditor.nim`](""" & repoUrl & """/blob/main/docs/playground/pyeditor.nim) puts the same words in
colour under it.
"""

nbInteractive "look-python", "", "Python in the colours of a block of code, while you type. It is not run."

nbAppScript "figures/look_app.nim"

nbText: """
### Every shared part

A figure that needs one of these imports it. The number says how many pages do, counted when the site was built.
"""

block:
  type Row = object
    part: string
    pages: int
  var rows: seq[Row]
  for (file, what) in [
      ("figures/controls.nim", "Sliders, choices, switches, and the words of a play button."),
      ("figures/loudspeaker.nim", "Plays rows of samples."),
      ("figures/audio.nim", "The same for an array."),
      ("figures/fingers.nim", "One finger, two fingers, the wheel and a double tap."),
      ("figures/paint.nim", "A picture that the GPU paints, from a formula."),
      ("playground/pyeditor.nim", "A box where Python is typed, in colour."),
      ("playground/pyworker.nim", "Python that runs beside the page, so that the page still answers while it computes, and can be stopped."),
      ("highlighter.nim", "The colours of code in other languages than Nim.")]:
    rows.add Row(part: &"[`{file.extractFilename}`]({repoUrl}/blob/main/docs/{file}) {what}", pages: pagesWith(file))
  let t = tabella(rows):
    colsLabel {"part": "part, and what it does", "pages": "pages"}
    fmtMarkdown "part"
    optCssTheme()
  nbTable t

# >>> only narry
nbText: """
Three more are seen on pages of their own: the band of squares that moves at the top of the [home page](../) (`docs/band_app.nim`), a figure that fills the whole screen of a phone
([A map of Julia sets](../devlog/a-map-of-julia-sets/)), and Python that runs in the page (the [Playground](../playground/)).
"""
# <<< only narry

nbText: """
## Around every page

`usePage`, or `usePost` for a post of the devlog, gives a page these without being asked:

- the bar at the top, which stays in sight while the page scrolls;
- the contents (`nbToc`), under the title and the sentence that says what the page is (`nbTitle`);
- *Page revision*, with the day of the last change;
- the footer.

### The bar at the top

It is one line, on a phone too. First comes the name, which leads to the home page, then the part of the site: *Home*, *The look*, *Devlog*. On a post, *Devlog* is a link to the list of posts.
A screenshot of any page therefore shows where it was taken. Four icons follow:
"""

nbBarIcons

nbText: """
In [Bubble Star](https://github.com/pietroppeter/bubble-star) a reader selects words, comments on them, and copies all the comments at once.
In a sentence its symbol, `icon:bubble-star`, is written as inline code, `icon:` and `bubble-star` with nothing between them.

A link to a section stops just below the bar, so its title is not hidden.

### The contents and the footer

The contents list every section with its number, and a press on their title folds them. Their last line is a link to the footer, so it is two presses away from anywhere on the page: the icon of the contents, then *Footer*.

The footer has the source of the page and, in a post, every file it was built with.

## Every block

The pieces a page can call, with how many of the site's """ & $(pages.len - 1) & """ pages do.
"""

block:
  type Row = object
    name: string
    pages: int
  var rows: seq[Row]
  for b in used.sortedByIt((-it.pages, it.name)):
    var what = b.what
    if b.name in elsewhere:
      let (href, where) = elsewhere[b.name]
      what.add " *See:* " & (if href.len > 0: &"[{where}]({href})" else: where) & "."
    rows.add Row(name: "`" & b.name & "` " & what, pages: b.pages)
  let t = tabella(rows):
    colsLabel {"name": "block, and what it is", "pages": "pages"}
    fmtMarkdown "name"
    optCssTheme()
  nbTable t

nbText: """
## Changing the look

- No page has a colour or a style of its own. A rule goes in `docs/theme.nim`, from the colours above, and a piece used twice becomes a block in `docs/blocks.nim`.
- A control that a second figure needs goes in `docs/figures/`, not in the folder of the first post that had it.
- A new block, or a new shared part, gets its place on this page in the same pull request. The site does not build when a block is missing here.
- Look at a change in both modes, and on a screen 390 pixels wide.
"""

# >>> only narry
nbText "How the look was chosen, among four, is in [The look, iterated](../devlog/the-look-iterated/)."
# <<< only narry

nbSave
