## devlog: 1 Jan 2027 12:15 look.4 | Round corners, and orange for the look | The small tiles of this site now have the corners of the tiles in narry's logo, and its cards have corners of 6 pixels. Work on how the pages look is now a kind of work of its own, in orange, and work on tools is teal.
## kind: look
import std/[json, os, strformat, strutils]
import nimib
import tabelline, tabelline/nimib
import ../blocks
import data/round_corners_and_an_orange_kind/pictures

let here = docsDir / "devlog" / "data" / "round_corners_and_an_orange_kind"
let colours = parseFile(here / "colours.json")

nbInit
nb.usePost()

nbText: """
This is the site of narry, an array library for Nim. Its pages are full of small square tiles: one for each step on the [Roadmap](../../roadmap/), one before the kind of each post, one that a finger drags in a slider. Larger things are cards: notes, code, figures, buttons.

On 1 January 2027 Pietro, whose project narry is, said that the tile of the slider could have slightly rounded corners. From there he asked about the squares of the roadmap, then about the cards. This post is about the four changes that followed, made by an AI agent, the *we* of this post:

1. Every small tile has the corners of the tiles in narry's logo, and every card has corners of 6 pixels.
2. In an open phase of the roadmap, no tile is left behind when the others move to their rows.
3. Work on the look is a kind of work of its own, with orange as its colour.
4. Work on tools is teal, no longer green.

The library did not change.

## Small tiles have the corners of the logo

Three roundings were in use. The squares of the roadmap had sharp corners. The tile before the kind of a post was rounded by 18% of its side. The four tiles of the logo, at the top left of every page, are rounded by 13%: in its drawing a tile is 12 wide, and its corners have a radius of 1.6.

Pietro asked that the squares of the roadmap be similar to the logo, so the logo's rounding is now used for all of them:
"""

nbSvg(tilesPicture({"sharp": 0.0, "the logo": 1.6 / 12, "before": 0.18}),
  "**Three ways to round a tile.** Above, a large tile. Below, the size that a tile has on the roadmap. The number is the radius of a corner, as a part of the side. Left: the roadmap's squares before. Middle: the logo, and now every small tile. Right: the other small tiles before.")

nbHowMade """
Each tile is a rectangle of SVG, whose `rx` is the radius of its corners: the side multiplied by the share.

""" & codeOf("pictures.nim", "tilesPicture")

nbText: """
The rounding is a part of the side and not a number of pixels, so a large tile and a small one have the same shape. It is computed from the drawing of the logo in one place, `docs/theme.nim`, and the style sheet calls it `--dot`. If the logo changes, the two numbers change there and every small tile follows.

## Cards have corners of 6 pixels

Cards had corners of 2 pixels, which most eyes read as sharp. Some parts had others: 5 pixels for a name written as code inside a sentence, 5 and 7 for a row of buttons. We looked at The look and at the home page with 2, 4, 6 and 8 pixels:
"""

nbSvg(cardsPicture([2, 4, 6, 8]), "**The same card with four radii.** With 2 pixels the corners look sharp. We proposed 6, and Pietro said yes.")

nbHowMade """
The same rectangle four times. Only `rx`, the radius of its corners, changes.

""" & codeOf("pictures.nim", "cardsPicture")

nbText: """
A card keeps the same radius whatever its size: a part of its side, as for a tile, would make a large figure much rounder than a button. Where a picture and its code are joined into one card, only the outside corners are round.

Pietro also asked that the rule be written down, so that what is made later is in line. It is in the section [Corners](../../look/#corners) of The look, the page that shows every part of the site. That page does not build when a small square in the style sheet says nothing about its corners.

## The tile that stayed behind

On the home page and on the roadmap, a phase of the work is a card with a tile for each step. When a reader opens the card, each tile moves down to the row of its step, and only its outline stays at the top. In the last phases some tiles stayed at the top, full of colour. Pietro saw a green one.

A finished step had a row only when it had a post. Five steps had made a page of this site and no post, such as the page [Effort](../../effort/), so their tiles had no row to move to. In `docs/data/roadmap.json` these steps now say which page they made, and their rows link it. A finished step with neither a post nor a page stops the build:
"""

nbText: """
```nim
elif p.unfolds and s.post.len == 0:   # done, and what it made is a page, not a post
  doAssert s.page.len > 0, "roadmap.json: the step \"" & s.title & "\" is done and has no `post`: " &
    "give it one, or a `page`, the page of the site that it made (\"effort/\")"
```

In Chromium, at the width of a phone, a program opened every phase on both pages and looked for a row for each tile. All 195 tiles had one.

## The look is a kind of work, in orange

Every post and every step has a kind, such as research or performance, and each kind has a colour. Work on how the pages look was filed under *tooling*, beside the programs that test narry and build its site. Pietro said that it is not really tooling, and should be a type of activity of its own. A few hours earlier he had made the same choice for [work on how things are told](../every-post-clear-to-read/), which became the kind *prose*, in pink.

The colour of the new kind has to be told from the others in a square of 13 pixels. We tried four:
"""

nbSvg(kindsPicture(colours), "**Four colours tried among the kinds.** In each row the new colour is in the third, sixth, ninth and twelfth square. The other squares are plan, research, build twice, tooling, performance, prose, side quest, research and tooling, which was still green.")

nbHowMade """
The colours of the kinds are those of the site on that day, in its light and in its dark version, read from `colours.json`. The new colour takes four places in a row of fourteen squares.

""" & codeOf("pictures.nim", "kindsPicture")

type Row = object
  colour, light, dark: string
var rows: seq[Row]
for name, _ in colours["light"]["tried"]:
  func said(c: JsonNode): string = c["nearest"].getStr & ", " & formatFloat(c["distance"].getFloat, ffDecimal, 2)
  rows.add Row(colour: name, light: said(colours["light"]["tried"][name]), dark: said(colours["dark"]["tried"][name]))

nbText: """
We also measured how far each colour is from the nearest kind. The distance is taken in OKLab, a way to write colours as three numbers so that equal distances look about equally large. Zero is the same colour, and 1 is the distance from black to white, so a larger number is better:
"""

let t = tabella(rows, rownameCol = "colour"):
  colsLabel {"light": "nearest kind, light page", "dark": "nearest kind, dark page"}
  optCssTheme()
nbTable t

nbText: """
The distances rule out only teal, which on a dark page is very close to the green of tooling. Indigo and red are farther from their neighbours than orange is, on a light page. We chose against them by eye: indigo lies between the blue of research and the purple of build, so it looked like one of the two, and a red square looks like something that failed. We proposed orange, and Pietro said yes.

Three posts moved to the new kind, and their numbers changed with it:

| post | was | is |
|---|---|---|
| [The look, iterated](../the-look-iterated/) | tool.3 | look.1 |
| [One slider for every figure](../one-slider-for-every-figure/) | tool.18 | look.2 |
| [A square for every side quest](../a-square-for-every-side-quest/) | tool.20 | look.3 |

Their addresses are the same. A post's number is not supposed to change, so this exception is written in [decision 0144](../../decisions/#0144), which also says that there should be no further kind with a colour of its own: there is hardly a colour left that can be told from the others at that size.

## Tools are teal, and green means done

The teal that we had not chosen for the look had a use. Pietro suggested it for *tooling*, which was green until then. Green and red are the usual colours of success and failure, and on this site green also marks what is done and what was verified. So a green square on the roadmap could be read as a success, when it only said that the step was about a tool.
"""

nbSvg(toolsPicture(colours), "**Tooling in green, as it was, and in teal, as it is.** Tooling is the third, fifth, seventh, tenth, thirteenth and last square. The orange square is the new kind, *look*.")

nbHowMade """
The same squares as in the picture above it, with the colours of `colours.json`. Only the colour of tooling changes from one row to the next.

""" & codeOf("pictures.nim", "toolsPicture")

type ToolRow = object
  colour, everybody, without: string
var toolRows: seq[ToolRow]
for mode in ["light", "dark"]:
  for name, c in colours[mode]["tools"]:
    toolRows.add ToolRow(colour: name & ", " & mode & " page",
      everybody: c["nearest"].getStr & ", " & formatFloat(c["distance"].getFloat, ffDecimal, 2),
      without: c["nearest without green"].getStr & ", " & formatFloat(c["distance without green"].getFloat, ffDecimal, 2))

nbText: """
We measured the distance to the nearest kind once more, and a second time with the colours as they are for somebody whose eyes lack the cones for green, a common form of colour blindness. A published formula gives those colours. Again, a larger number is better:
"""

let t2 = tabella(toolRows, rownameCol = "colour"):
  colsLabel {"everybody": "nearest kind", "without": "nearest kind, without the cones for green"}
  optCssTheme()
nbTable t2

nbText: """
On a dark page the green of tooling and the brown of performance were almost the same colour for such a reader, and teal is farther from its nearest kind. The cost is that on a dark page teal is a little closer to the blue of research than green was. The teal for dark pages is brighter than the one we had tried for the look, to keep it farther from that blue.

## What this changes for narry

- A new part of the site takes its corners from `--dot` when it is a small tile, and from `--sheet` when it is larger. The rule is in `AGENTS.md`, the instructions for the AI agents that work on narry.
- A step that ends with a page and no post says which page.
- Green says only that something is done or right.
- A small change to the look still needs no post. Several that belong together get one, of the kind *look*.
- We have not tried the new corners in Safari, nor on a real phone.

## Sources

- [The look](../../look/), and [`docs/theme.nim`](https://github.com/pietroppeter/narry/blob/main/docs/theme.nim), which holds every rule of the style.
- Björn Ottosson, [A perceptual color space for image processing](https://bottosson.github.io/posts/oklab/), for OKLab and its formulas.
- Gustavo Machado, Manuel Oliveira and Leandro Fernandes, *A Physiologically-based Model for Simulation of Color Vision Deficiency*, 2009, for the colours without the cones for green. We did not read the paper: its numbers are as in the Python library [colour](https://github.com/colour-science/colour/blob/develop/colour/blindness/datasets/machado2010.py).
"""

nbSave
