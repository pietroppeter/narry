## devlog: 1 Jan 2027 12:15 look.4 | Round corners, and orange for the look | The small tiles of this site now have the corners of the tiles in narry's logo, and its cards have corners of 6 pixels. Work on how the pages look is now a kind of work of its own, in orange, and work on tools is lime.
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
This is the site of narry, an array library for Nim. Its pages are full of small square tiles: one for each step of the work on the [Roadmap](../../roadmap/), one before the word that says what kind of post a post is, one that a finger drags in a slider. Larger things are cards: notes, code, figures, buttons.

On 1 January 2027 Pietro, whose project narry is, said that the tile of the slider could have slightly rounded corners. From there he asked about the squares of the roadmap, then about the cards. This post is about the four changes that followed, made by an AI agent, the *we* of this post:

1. Small tiles have the corners of the tiles in narry's logo, and cards have corners of 6 pixels.
2. On the roadmap, a reader can open a phase of the work to see its steps, and each tile moves to the row of its step. Some tiles had no row to move to, and now they have one.
3. Work on the look is a kind of work of its own, with orange as its colour.
4. Work on tools is lime. It was green before, and teal for an afternoon.

The site is built with Nim, but nothing here uses narry's arrays: the library did not change. The colours and the distances were computed by a small Python program, shown at the end of the page.

## Small tiles have the corners of the logo

Small tiles were rounded in three different ways. The squares of the roadmap had sharp corners. The tile before the kind of a post was rounded by 18% of its side. The four tiles of the logo, at the top left of every page, are rounded by 13%: in the drawing of the logo a tile is 12 units wide, and its corners have a radius of 1.6.

Pietro asked that the squares of the roadmap be similar to the logo, so the squares and the other small tiles now have the logo's rounding:
"""

nbSvg(tilesPicture({"sharp": 0.0, "the logo": 1.6 / 12, "before": 0.18}),
  "**Three ways to round a tile.** Above, a large tile. Below, the size that a tile has on the roadmap. The number is the radius of a corner, as a part of the side. Left: the roadmap's squares before. Middle: the logo, and now the small tiles. Right: most of the other small tiles before.")

nbHowMade """
Each tile is a rectangle of SVG, whose `rx` is the radius of its corners: the side multiplied by the rounding, such as 0.13.

""" & codeOf("pictures.nim", "tilesPicture")

nbText: """
The rounding is a part of the side and not a number of pixels, so a large tile and a small one have the same shape. It is computed in one place, `docs/theme.nim`, from 12 and 1.6, copied from the logo's drawing, and the style sheet calls it `--dot`. If the drawing changes, we change these two numbers too, and the small tiles follow.

## Cards have corners of 6 pixels

Cards had corners of 2 pixels, which looked sharp. Some parts had other corners: 5 pixels for a name written as code inside a sentence, 5 and 7 for a row of buttons. We looked at two pages with 2, 4, 6 and 8 pixels: the home page, and [The look](../../look/), the page that shows every part of the site:
"""

nbSvg(cardsPicture([2, 4, 6, 8]), "**The same card with four radii.** With 2 pixels the corners look sharp. We chose 6 by eye and proposed it, and Pietro said yes.")

nbHowMade """
The same rectangle four times. Only `rx`, the radius of its corners, changes.

""" & codeOf("pictures.nim", "cardsPicture")

nbText: """
The style sheet calls this radius `--sheet`. A card keeps it whatever its size: a part of its side, as for a tile, would make a large figure much rounder than a button. Where a picture and its code are joined into one card, only the outside corners are round.

Pietro also asked that the rule be written down, so that what is made later follows it. The rule is in the section [Corners](../../look/#corners) of The look. The program that makes that page also reads the style sheet. When it finds a rule for a small square that does not say how round the corners are, it stops, and the site is not published.

## The tile that stayed behind

On the home page and on the roadmap, a phase of the work is a card with a tile for each step. When a reader opens the card, each tile moves down to the row of its step, and only a pale copy stays at the top. In two of the phases some tiles stayed at the top in full colour. Pietro saw a green one. Green was then the colour of a step about a tool.

The cause was that a finished step had a row only under its post. Five steps had made a page of this site and no post, such as the page [Effort](../../effort/), so their tiles had no row to move to. In `docs/data/roadmap.json` these steps now say which page they made, and each has a row that links its page. A sixth step shares its post with a step of another phase, and the post was listed in only one of the two. It is now listed in both.

This Nim code, in `docs/blocks.nim`, writes the row of such a step. `s` is the step and `p` its phase, and `p.unfolds` is true when a reader can open the phase. An earlier branch has dealt with the steps that are not finished. When a finished step has neither a post nor a page, `doAssert` stops the build:
"""

nbText: """
```nim
elif p.unfolds and s.post.len == 0:   # done, and what it made is a page, not a post
  doAssert s.page.len > 0, "roadmap.json: the step \"" & s.title & "\" is done and has no `post`: " &
    "give it one, or a `page`, the page of the site that it made (\"effort/\")"
```

To check this, a program in the browser Chromium, at the width of a phone, opened every phase on both pages and looked for a row for each tile. All 195 tiles had one.

## The look is a kind of work, in orange

Every post and every step has a kind, such as research or performance, and each kind has a colour. A square on the roadmap has the colour of its step's kind: it is full when the step is done, half full while it is under way, and only an outline before. Work on how the pages look was filed under *tooling*, beside the programs that test narry and build its site. Pietro said that it is not really tooling, and should be a type of activity of its own. Earlier that day he had made the same choice for [work on how things are told](../every-post-clear-to-read/), such as the titles and the sentences of the posts. That became the kind *prose*, in pink.

A reader has to be able to tell the new colour from the others in a square of 13 pixels. We tried four, on the light and on the dark version of the site:
"""

nbSvg(kindsPicture(colours), "**Four colours tried among the kinds.** In each row the new colour is in the third, sixth, ninth and twelfth square. The other squares are plan, research, build twice, tooling, performance, prose, side quest, research and tooling, which was still green.")

nbHowMade """
The colours of the kinds are those of the site on that day, in its light and in its dark version, read from `colours.json`. The grey of *plan* is a close guess there, and the kind *release* is left out. The new colour takes four places in a row of fourteen squares.

""" & codeOf("pictures.nim", "kindsPicture")

type Row = object
  colour, light, dark: string
var rows: seq[Row]
for name, _ in colours["light"]["tried"]:
  func said(c: JsonNode): string = c["nearest"].getStr & ", " & formatFloat(c["distance"].getFloat, ffDecimal, 2)
  rows.add Row(colour: name, light: said(colours["light"]["tried"][name]), dark: said(colours["dark"]["tried"][name]))

nbText: """
We also measured how far each of the four colours is from the colour of the kind most like it, which the table calls the nearest kind. The distance is taken in OKLab, a way to write colours as three numbers so that equal distances look about equally large. Zero is the same colour, and 1 is the distance from black to white, so a larger number is better:
"""

let t = tabella(rows, rownameCol = "colour"):
  colsLabel {"light": "nearest kind, light page", "dark": "nearest kind, dark page"}
  optCssTheme()
nbTable t

nbText: &"""
Teal is very close to the green of tooling on a dark page, so we left it out. Indigo and red are farther from their neighbours than orange is, on a light page. We chose against them by eye: indigo lies between the blue of research and the purple of build, so it looked like one of the two, and a red square looks like something that failed. We proposed orange, and Pietro said yes.

For a reader whose eyes cannot see green, orange is {formatFloat(colours["light"]["tried"]["orange"]["distance without green"].getFloat, ffDecimal, 2)} from its nearest kind on a light page and {formatFloat(colours["dark"]["tried"]["orange"]["distance without green"].getFloat, ffDecimal, 2)} on a dark one; the next section says how that is measured.

Three older posts about the look moved to the new kind. The number of a post starts with a short name of its kind, so their numbers changed too:

| post | was | is |
|---|---|---|
| [The look, iterated](../the-look-iterated/) | tool.3 | look.1 |
| [One slider for every figure](../one-slider-for-every-figure/) | tool.18 | look.2 |
| [A square for every side quest](../a-square-for-every-side-quest/) | tool.20 | look.3 |

Their web addresses did not change. A post's number is not supposed to change, because other texts may name it. So this exception is recorded in [decision 0144](../../decisions/#0144-the-look-is-a-kind-of-work-in-orange), one of the numbered records of what was decided and why, which also says that there should be no further kind with a colour of its own: there is hardly a colour left that can be told from the others at that size.

## Tools are lime, and green means done

The teal that we had not chosen for the look seemed to have a use. Pietro suggested it for *tooling*, which was green until then. Green and red are the usual colours of success and failure, and on this site green also marks what is done and what was verified. So a green square on the roadmap could be read as a success, when it only said that the step was about a tool.
"""

nbSvg(toolsPicture(colours), "**Tooling in green, as it was, in teal, as it was for an afternoon, and in lime, as it is.** Tooling is the third, fifth, seventh, tenth, thirteenth and last square. The orange square is the new kind, *look*.")

nbHowMade """
Fourteen squares, as in the picture before, but of other kinds and in another order, with the colours of `colours.json`. Six of them are tooling. Between the three rows of a page, light or dark, only the colour of tooling changes.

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
Before the change we measured the distance to the nearest kind once more, for green and for teal. The table also has lime, which came later. Then we measured it with the colours as somebody sees them whose eyes lack the cones for green, one of the three kinds of cell with which an eye sees colour. This is a form of colour blindness, and a published formula, named under *Sources*, gives those colours. Again, a larger number is better:
"""

let t2 = tabella(toolRows, rownameCol = "colour"):
  colsLabel {"everybody": "nearest kind", "without": "nearest kind, without the cones for green"}
  optCssTheme()
nbTable t2

nbText: """
On a dark page the green of tooling and the brown of performance were almost the same colour for such a reader, and teal is farther from its nearest kind. The cost was that, for everybody else, teal on a dark page is a little closer to the blue of research than green. The teal for dark pages was brighter than the one we had tried for the look, to keep it farther from that blue. We thought that this was enough, and teal went online.

It was not enough. In the evening Pietro wrote that teal is too easy to confuse with the blue of research. The distances had hardly warned us: on a light page they even said that teal is farther from its nearest kind than green. They compare two colours side by side, and a reader of the roadmap sees small squares of many colours, and has to remember which blue is which. That last sentence is our guess at the reason.

Pietro first asked for green again, then for a colour that would complete the ones we have. Around the circle of hues, the kinds leave two wide gaps. One is between the gold of side quests and green, where lime is. The other is between the blue of research and the purple of build, where indigo is. This time we coloured the whole roadmap, in light and in dark, with green, lime, indigo and a dark brown, and Pietro chose lime. Green is now only for what is done or right.

Lime has a weakness that the table shows. For a reader without the cones for green it is almost the orange of look on a light page, and almost the gold of side quests on a dark one. Green was no better. Such a reader has the words: the tag of a post and the row of a step say their kind. [Decision 0148](../../decisions/#0148-posts-and-steps-about-tools-are-lime) records the choice.

## What this changes for narry

- A new part of the site takes its corners from `--dot` when it is a small tile, and from `--sheet` when it is larger. The rule is in `AGENTS.md`, the instructions for the AI agents that work on narry.
- A step that ends with a page and no post says in `roadmap.json` which page it made.
- Green says only that something is done or right.
- A new colour for a kind is looked at on the whole roadmap, and not only measured.
- A small change to the look still needs no post. Several that belong together get one, of the kind *look*.
- We have not tried the new corners in Safari, nor on a real phone.

## Sources

- [The look](../../look/), and [`docs/theme.nim`](https://github.com/pietroppeter/narry/blob/main/docs/theme.nim), which holds every rule of the style.
- Björn Ottosson, [A perceptual color space for image processing](https://bottosson.github.io/posts/oklab/), for OKLab and its formulas.
- Gustavo Machado, Manuel Oliveira and Leandro Fernandes, *A Physiologically-based Model for Simulation of Color Vision Deficiency*, 2009, for the colours without the cones for green. We did not read the paper: its numbers are as in the Python library [colour](https://github.com/colour-science/colour/blob/develop/colour/blindness/datasets/machado2010.py).
"""

nbSave
