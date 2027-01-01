## devlog: 29 Dec 2026 20:15 tool.20 | A square for every side quest | The top of the home page showed 16 of the 42 side quests, and four squares moved. Now all 42 are there and 32 can move, a few at a time. How the band was made, how we film a page, and what the films found.
## kind: tooling
import std/[algorithm, base64, json, os, strformat, strutils]
import nimib
import tabelline, tabelline/nimib
import ../blocks

let here = docsDir / "devlog" / "data" / "a_square_for_every_side_quest"
let weights = parseFile(here / "weights.json")
type Film = object
  title: string
  seconds, kB: float
var films: seq[Film]
var total = 0.0
for f in weights["films"]:
  films.add Film(title: f["title"].getStr, seconds: f["seconds"].getFloat, kB: f["kB"].getFloat)
  total += f["kB"].getFloat
films.sort(proc (a, b: Film): int = cmp(b.kB, a.kB))
let squares = weights["squares"].getInt

nbInit
nb.usePost()
nb.builtWith("docs/band_app.nim", "moves the band and gives each film its turn")
nb.builtWith("tools/clips/films.js", "what each film does with its figure")
nb.builtWith("tools/clips/film.js", "films a figure of a page")
nb.builtWith("tools/clips/films.sh", "joins the pictures of a film")

nbText: &"""
The home page of narry, an array library for Nim that follows the Python array standard and gives NumPy's values, opens with a band of squares, each a picture of something made with the library. Each comes from a *side quest*, one of our posts
that use narry for something playful or tell a piece of the history of arrays. A visitor sees first what the library can do, and a square leads to the post that tells how. Pietro, narry's author, asked three things about it: is it written down
anywhere how it is made, does it hold all the side quests, and what would it cost to make all of it move?

It was written down only in comments of scripts and in a few lines for the agents, 26 side quests were missing, and making the films took an evening of work. This post is about what we did then. How the band works today, and how to change it, is on a page that is kept up to date:
[How the home page is made](../../home-page/).

In most of the figures that the squares show, narry computes in the page itself, and what it computes is painted: the paths of the rays in a glass ball, the water in a snow globe, the orbit of a planet. narry has no part in the band, nor in making the films. Those are programs of ours
(Pietro's, and the agents' that build narry with him) around a browser.

## Where the band came from

Until 27 December the home page showed how the work was going, for people who followed it. With version 0.3.0 the library was complete: it had the functions of the Python array standard. So the page had to speak to somebody who had
never heard of it. The band is the part that changed most often on the way:

1. **Seven films, all dark.** The first preview opened with a large film of the snow globe and six smaller ones. Pietro asked for a real opening, less dark, and told us to look at
   the page of [D3](https://d3js.org/), a JavaScript library that draws data.
2. **A tilted wall of pictures**, beside a large title and three buttons. This was the first to go online, on the evening of 27 December. It took too much height.
3. **Two straight rows that move slowly.** A tap makes a square large, with a few words and a button to its page. This is the band that went online in the morning of 28 December, a few hours after 0.3.0, together with the smoother tap below.
4. **A smoother tap.** On Pietro's phone the growing square stumbled, because the browser laid out the page again at each step. Now it only moves and scales a card that has its last size
   from the start.

The band had 24 squares then. We had picked them by eye, one good picture after the other, and nobody had counted. They came from 16 side quests out of 42: snow crystals and Julia sets had three squares
each, and 26 side quests had none.

## One square each

Now there are {squares} squares, one for each finished side quest. The page about the band counts both when it is built, and stops when the two numbers differ. The line under the squares says how many side quests
there are, and that number is counted from the same list.

The side quests about history or about speed have drawings and no figure to press: a family tree of arrays, a chart of times. Their squares stay still. They stand between squares that move,
which helps both: where everything moves, nothing stands out.

## A few films at a time

If every square moved at once, a reader would not know where to look, and a phone would have to load {(total / 1000):.1f} MB. Pietro's idea solves both: the films play at random, a few at a time, and when the mouse is over
a square, the others stop.

- About a third of the squares in sight play: four on a computer, two on a phone.
- When a film ends, its square goes back to its picture, and another one in sight starts. A film is loaded when its turn comes.
- All the films stand in a queue that is shuffled once. The one that has played goes to the end, so a reader does not see the same two again and again.
- Under a mouse, only that square plays. The others stop where they are and go on when the mouse leaves. On a phone, a tap opens the square and stops the rest.

The picture under a film is its last moment, for most of them. So a crystal grows, the film ends, and the grown crystal stays there.

## A new order at every visit

At first the squares always came in the same order, the one of our list, so the first ones were seen by everybody and the last ones by few. Pietro asked for a new order at every visit.

He also asked what happens when their number is odd. The squares stand in two rows and used to come round again in the same order. So 41 squares would leave a hole in the last column, and the hole would come round with them: we took a square away and saw it. Now the band
has no last column any more. It deals the squares like cards: each new column takes two from the deck, and when the deck is empty, all are shuffled again. A square that was dealt a moment ago has to wait, so it is
never in sight twice. What was dealt is remembered, so a reader who pushes the band back finds the same squares.

## How to film a page

Every film shows a figure of a post that does what a reader would do with it. A program of ours, `film.js`, opens the page in the browser Chromium with
Playwright, a library that lets a script use a browser. It presses the buttons, moves the slider or draws with a finger, and takes
a picture of each moment. For each figure we only have to say what to do, most often in a line or two of JavaScript. This one, a little shortened,
makes the film of the rainbow, where a slider sets how high the sun stands:
"""

nbText: """
```js
rainbow: { u: 'a-rainbow-from-one-drop', a: 'sky', n: 90, fps: 12,
  step: (p, f, t) => slide(f, 2 + 34 * there(t)) },
```

This is the post (`u`), the figure in it (`a`), 90 pictures (`n`), 12 a second (`fps`), and before each picture (`step`) the slider of the sun goes a little up, or down again. `t` is the part of the film that has passed, from 0 to 1.
`there(t)` goes from 0 to 1 and back, so `slide` moves the slider of the figure, `f`, from 2 to 36 and back to 2. `p` is the page, which this film does not need. At the end `ffmpeg`, a program for video, joins the pictures into a film.

For 22 of the 31 figures filmed in this way, the page's clock is ours too. The program stops it with a function of Playwright's, and moves it by the same small step before each picture. So the film is smooth even when a picture takes a second to paint, as
the glass ball does: its 120 pictures took more than three minutes, and the film lasts eight seconds.
The other nine figures do not wait for a clock that is stopped: most of them compute beside the page, on a graphics card for example. There the clock runs, and the program waits a fixed time before each picture. For two of them it also decides what time the figure sees.

Here are six of the films, as six moments of each, evenly apart:
"""

let moments = encode(readFile(here / "moments.webp"))
nbSvg "<svg viewBox=\"0 0 920 920\" role=\"img\" aria-label=\"Six films, six moments of each\"><image width=\"920\" height=\"920\" href=\"data:image/webp;base64," & moments & "\"/></svg>",
  "Six of the films, six moments of each: once around the glass ball; a digit that is drawn and recognised; a picture built by adding up simple ones; a shaken snow globe; the Mandelbrot set, one turn of its rule after the other; and the orbit of a planet, which changes when one of the sightings it was computed from is moved."
nbHowMade """
`film.js` made the pictures of each film from the built pages of the posts, as told above. Six of each, evenly apart, were put side by side. The films are in `docs/assets/band/`.
"""

nbText: &"""
Three figures needed more care:

- **Figures painted by a graphics card.** The machine that films has none. Chromium can pretend to have one, and paints with the processor. It has several settings for this. With one the page worked, and the
  pictures of it were empty; with another they were right, and that one is in `film.js`.
- **A figure that computes for as long as it has time.** The snow crystal grows for 40 milliseconds, then shows itself. With a stopped clock those 40 milliseconds never ended, and it was fully grown in
  the first picture. For this film the clock moves a little each time the page looks at it.
- **Python.** Three posts run Python in the page. The film waits until it has woken up, then draws, types or presses *Run*.

## A film that blinked

Pietro saw that the film of [Type a formula, see its landscape](../type-a-formula/) was too fast. Its waves went from dark to light and back about four times a second, over nearly the whole picture. Such flashes disturb, and in some people they can
start a seizure: the [accessibility guidelines of the web](https://www.w3.org/WAI/WCAG22/Understanding/three-flashes-or-below-threshold.html) allow at most three in a second.

On its own page the figure is calm. We had made it fast: it moves with the computer's clock, and our program needed longer to take a picture than the film shows it for, so the wave went further between two pictures than it should. This is one of the two figures where the program now decides what time the figure sees: the same step for each picture, however long the picture took. A wave takes three seconds.

A script, `blink.py`, now measures every film against that rule. It follows the brightness of each small piece of the picture, and says how much of the picture flashes more than three times in a second. In this film it was 94%, in the film of [You cannot hear the shape of a drum](../two-drums-that-sound-the-same/) 21% and in that of [A town of arrays](../a-town-of-arrays/) 13%, and all three are slower now. Of all the films, the one that flashes most is now at 6%. The tool that makes them stops with an error above 10%. The guidelines allow more, a quarter of the middle of the view, but several of our films play at once.

## The films found a broken page

The film of [Guess the digit you draw](../guess-the-digit-you-draw/) never began: the figure did not wake up. It was not the film's fault. This figure runs Python in the page, and narry can be installed in Python too, from a file that the site keeps. The page asked for the file of narry 0.2.1, and since
28 December the site has only the one of 0.3.0. So on the real site the figure had not worked for a day, and none of our checks saw it, because a missing file inside a figure is not
a broken link. It works again, and every figure now takes the file's name from one place, so the next release cannot leave one behind.

## What it costs

A reader of the home page loads all the pictures, and a film only when its turn comes. These are the six heaviest of the {films.len} films:
"""

block:
  let t = tabella(films[0 ..< 6]):
    tabHeader("The heaviest films")
    colsLabel {"title": "square", "seconds": "seconds", "kB": "kB"}
    fmtNumber(@["seconds", "kB"], decimals = 0, useSeps = false)
    optCssTheme()
  nbTable t

nbText: &"""
All {films.len} films together are {(total / 1000):.1f} MB, in the repository and on the site. The {squares} pictures, which everybody loads, are {weights["pictures_kB"].getFloat.toInt} kB. The films are 420 pixels wide, enough for
a square that has grown on a phone.

Filming took about ten minutes of the machine, a third of it for the glass ball. The film of the snowman, from [Drawing with distances](../drawing-with-distances/), is the only one that was not taken from a page. There the sun only goes up and down in one place. In the film it crosses the sky as a day passes. A program of its own paints it, and takes ten minutes more.

## What this changes for narry

- **A new side quest brings its square**, and a film when it has a figure that moves. The page [How the home page is made](../../home-page/) says how, and stops the build when a square is missing.
- **A figure that fetches a file can break without anybody noticing.** The films press the buttons of 31 figures on the built pages, so making them again is also a test of those figures. It is not in the
  checks of every change: it would take too long.
- Nothing changes in the library.

What we did not try: a real iPhone, where Low Power Mode stops films that start by themselves. There the pictures stay.

## Sources

- Pietro's decisions on the home page, with their dates: [Human decisions](../../human-decisions/).
- The band as it went online: [pull request 401](https://github.com/pietroppeter/narry/pull/401). The snowman, the town and the page about the band: [pull request 421](https://github.com/pietroppeter/narry/pull/421).
- [Playwright's clock](https://github.com/microsoft/playwright/blob/main/docs/src/clock.md), which stops a page's time and moves it.
"""

nbSave
