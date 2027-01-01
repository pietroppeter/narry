## devlog: 28 Dec 2026 08:15 tool.18 | One slider for every figure | The sliders and buttons of this site's figures had been drawn anew on almost every page. Now they come from one file, a slider's buttons hang from the values they stand for, and a new page shows every piece the site is made of.
## kind: tooling
import std/[json, os, strformat, strutils]
import nimib
import tabelline, tabelline/nimib
import ../blocks
import data/one_slider_for_every_figure/controls_that_day

let here = docsDir / "devlog" / "data" / "one_slider_for_every_figure"
let counted = parseFile(here / "counted.json")
let declared = parseFile(here / "declared.json")
let pressed = parseFile(here / "pressed.json")

nbInit
nb.usePost()

nbText: &"""
This is the site of narry, an array library for Nim, and many of its pages have a figure that a reader can press: a small program, written in Nim and compiled to JavaScript, with buttons and sometimes a slider.
Pietro, whose project narry is, asked whether the site had a page about its look that is kept up to date. It did not: there was a dated post about how the look was chosen, and a file of rules
for the AI agents that build narry with him, the *we* of this post. He asked for the page, with every piece in it, also the ones made for apps and side quests. Then he asked for some research first: what do the pages
share, and what could be better? His example was a slider with buttons under it, where each button stands for a value of the slider.

The page is there now: [The look](../../look/). This post is about what we found on the way to it, and about the sliders and buttons that the figures now share. We wrote them ourselves, on top of the plain sliders and buttons that every browser has. They are part of the site, and narry's arrays are not used in them.

## What we found

{counted["before"]["pages"].getInt} pages have a figure that answers when it is pressed. They hold {counted["before"]["figures"].getInt} figures, with
{counted["before"]["sliders"].getInt} sliders and {counted["before"]["buttons"].getInt} buttons. A program opened every page in Chromium, a browser, at the width of a phone and photographed the figures, and we laid the pictures side by side. The pictures of single controls below were made in the same way.
Each figure was fine by itself. Together they did the same thing in different ways:

- **Sliders** were laid out in five ways: with a title above and words at the ends, between − and +, with words at the sides, with the name on the left and the value on the right,
  and one as the browser draws it, in another blue.
- **Buttons under a slider** were as large as any other button and stood in a row of their own, so nothing said that they belonged to the slider.
- **Choosing one of several** looked the same as doing something. In a row such as *mixed*, *street*, *good*, *too big*, a reader could not see which buttons
  start something and which say how things are.
- **A part that is there or not** was a button that changed its colour, or one that changed its words.
- **Play** became *stop* on one page, *pause* on another, and stayed *play* on a third.

The code had the same story. A program in a web page needs a few calls to the browser that Nim's library does not have, and each figure had written them again. The table counts, for six of these calls, the files that declare each call, before this step and after it. After the step, the file that the figures share is one of them in the first four rows. *Find the element around* means, for example, to find the figure that a pressed button belongs to, and *the clock* is the call that reads the time:
"""

block:
  type Row = object
    what: string
    before, after: int
  var rows: seq[Row]
  for what, n in declared["before"]: rows.add Row(what: what, before: n.getInt, after: declared["after"][what].getInt)
  let t = tabella(rows):
    tabHeader("Files that declare the same call")
    colsLabel {"what": "a call to", "before": "before", "after": "after"}
    optCssTheme()
  nbTable t

nbText: """
The last two rows did not change: they are short, and they have nothing to do with controls. They are the next ones to share, if somebody touches these files again.

Some good parts were shared already, but they lived in the folder of the first post that needed them: the loudspeaker in the folder of
[A sound as a picture](../a-sound-as-a-picture/), and the code that follows a finger in the one of [A map of Julia sets](../a-map-of-julia-sets/). A new figure had to know which post to look in.

## A slider whose buttons hang from it

This is the slider of [Rays through a glass ball](../rays-through-a-glass-ball/), before and after. It sets how much the ball bends light, and each button is a material with its own value.
"""

nbSvg photoSvg("one_slider_for_every_figure/ball_before.jpg", "A slider, and under it a row of four large buttons: air, water, glass, diamond", 354, 162), "Before: four buttons in a row, as large as any other."
nbSvg photoSvg("one_slider_for_every_figure/ball_after.jpg", "The same slider, with four small rounded buttons that hang from it by a line, each under its value", 354, 132), "After: each button hangs from its value, and its place says that water bends light less than glass, and diamond much more."

nbText: """
The line does two things. It ties the button to the slider, and it shows the value: before, a reader learned where diamond is only by pressing it. The words *not at all*
and *a lot* at the ends could go, because the buttons say more. The thumb, the part that a finger drags, is a square now, like every other mark of the look. What is seen of a button is small, 28 points high, but it answers in a
frame of 40 points around it, so that a finger finds it.

### Finding room for the names

A name should stand in the middle under its line. On a phone that often fails: the slider of
[The build-up, replayed](../the-build-up-replayed/) goes through the first days of narry, and its first three releases were made four or five hours apart, so their lines are closer than their names are wide. So a name may move to one side while its line still
touches it, and when that is not enough it goes one row down, and its line passes between the names above.
"""

nbSvg photoSvg("one_slider_for_every_figure/replay_before.jpg", "A slider, and under it seven buttons in two rows: play, and the six releases", 354, 156), "Before: the six releases, in two rows, beside the button that plays."
nbSvg photoSvg("one_slider_for_every_figure/replay_after.jpg", "The same slider with the six releases hanging from it in two rows, and play alone under them", 354, 172), "After: the releases hang from the days on which they were made."

nbText: """
`laidOut`, a function in the Nim file that the figures share, finds these places. It is given the names with their values, the ends of the slider and its width, and answers with the row of each name and how far to the left of its
line it begins. The call below leaves the width out, and then it is 286 points, a slider's width on a small phone. A wider screen only adds room between the names. The width of a name is not measured in the browser: the program estimates it from its letters, with an *m* wider than an *i*, and gives the button that width.
"""

nbCode:
  let marks = [("air", 1.0), ("water", 1.33), ("glass", 1.5), ("diamond", 2.42)]
  for i, place in laidOut(marks, least = 1.0, most = 2.5):
    echo marks[i][0].alignLeft(8), "row ", place.row, ", begins ", wholeNumber(-place.off), " points left of its line"

nbText: """
For one row the question is whether names of known widths fit, in order, each touching its own line. Going from left to right gives the leftmost place each name can have: after the name before it, and not so far left that it loses its line. Going back from right to
left gives the rightmost place in the same way. If one of them has its leftmost place to the right of its rightmost, they do not fit. Otherwise each name goes as near to the middle of its line as the two allow.
"""

nbFold "The code that says whether a row fits":
  nbText codeOf("controls_that_day.nim", "fits")

nbText: """
The rows are found by trying. With one row there is one way to place the names, and with two rows and six names there are 64, so all of them can be tried. The program tries one row, then two, up to four, and stops at the first number of rows with a way in which every row fits. If several ways fit, it takes
the one with most names in the upper rows.

The first version did not try them all. It took the names from left to right and moved a name down when it did not fit. That failed when the name that had to move was an earlier one: no row was left for the later
one, its button was drawn over its neighbour, and the program gave no error. We saw it on the page The look, with three buttons whose values are close. Now a slider with no room for its names stops the program with a message, and the
check at the end of this post looks for names that cover each other.

## Choosing, turning on, and starting

These are the buttons of [Watch a line learn to separate points](../watch-a-line-learn/).
"""

nbSvg photoSvg("one_slider_for_every_figure/line_before.jpg", "Four rows of buttons that all look alike; two of them are blue", 354, 221), "Before: thirteen buttons that look alike. Two are blue because they are chosen."
nbSvg photoSvg("one_slider_for_every_figure/line_after.jpg", "The same buttons: actions as single buttons, a tile in the button for bend, and two trays with a chosen button", 354, 221), "After: a button starts something, a tile says whether a part is there, and a tray holds choices."

nbText: """
There are three kinds of button now, and each has its own form:

- **a tray** holds the names to choose from, and the chosen one lies on top of it. A word before the names can say what is chosen, so *small steps*, *good*, *too big* became *Steps: small, good, too big*;
- **a tile** inside a button says whether a part is there: full when it is, empty when it is not. The words of the button do not change;
- **a plain button** starts something. One that keeps something going says `▶` and what it does, and `■ stop` while it does it.

To see which kind a button is, ask what stays after pressing it. If the button's name still describes what is shown, it is a choice. *Glider*, in
[The game of life](../game-of-life-on-an-array/), puts a glider on the board, which then moves away and hits something: that is an action, and it stayed a plain button.

## All of it in one figure

The site names six colours, and mixes every other one from them. This figure does such a mix: it adds as much as you like of one colour to the colour of the page's background, which we call the paper. It has a tray, a slider with its buttons, a tile and a play button.
"""

nbInteractive "look-mix", "", "Choose a colour, and move the slider or press one of its small buttons."
nbAppScript "../figures/look_app.nim"

nbText: """
A figure's program asks for its controls with a line each. This is the slider above: its title, its two ends, the value it starts from, the buttons with their values, and the words at its ends.

```nim
slider("In the paper", 0, 100, 20, marks = [("shade", 4.0), ("soft", 20.0), ("muted", 65.0), ("full", 100.0)],
       left = "nothing", right = "nothing else")
```

`slider` gives HTML, so a page can also make it while it is built, and show it before the program runs. In the browser one listener for the whole page hears the small buttons and the − and +. It moves the slider and sends
`input`, the event that the browser sends when a finger moves a slider. So a figure listens to its slider and to nothing else, and the code that each figure had for its buttons is gone.

## The page The look

[The look](../../look/) shows the colours of both modes side by side, the typefaces, every block a page is made of and every control. It also has a sound to play, a picture to move with a finger and a box to type Python in,
which are the shared parts of the side quests, the posts that use narry for something playful or tell a piece of the history of arrays. These now live in one folder, `docs/figures/`.

We did not want a page that falls behind. So it reads the colours from the file that makes them, it counts how many pages use each piece when the site is built, and the build stops when a block, a piece that pages are made of, exists and the page
neither shows it nor says where to see it.

## What was checked
"""

nbNote &"""
A program opened the {pressed["pages"].getInt} pages with such a figure, which now include The look and this post, in Chromium, at the width of a phone, and pressed {pressed["marks"].getInt} small buttons under sliders, {pressed["steps"].getInt} − and +,
{pressed["choices"].getInt} choices and {pressed["switches"].getInt} tiles. After each press it asked whether the control says what was pressed. It also asked whether each line meets its name, whether a name covers another, and
whether something leaves the screen. {(if pressed["wrong"].getInt == 0: "It found nothing wrong." else: $pressed["wrong"].getInt & " answers were wrong.")}
""", nkDone, "Pressed by a program"

nbNote """
Safari draws a slider in its own way, and these rules were not tried there, nor with a real finger. What a sound or a picture does after a press was looked at by eye, on a part of the pages.
""", nkWarning, "Not checked"

nbText: """
## What this changes for narry

- [`AGENTS.md`](""" & repoUrl & """/blob/main/AGENTS.md) has a rule for controls: a figure takes them from `docs/figures/controls.nim`, and a part that a second figure needs moves to `docs/figures/`.
- A new block, or a new shared part, gets its place on [The look](../../look/) in the same pull request.
- The posts whose figures changed were not rewritten: the figures are compiled again each time the site is built, so an old post shows its figure with the controls of today. What the text around it says did not change.
- Nothing in the library changed.

## Sources

- [A sound as a picture](../a-sound-as-a-picture/), for the loudspeaker, and [A map of Julia sets](../a-map-of-julia-sets/), for the fingers.
- [The look, iterated](../the-look-iterated/), for how the look was chosen.
"""

nbSave
