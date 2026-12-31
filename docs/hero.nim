## How the home page is made, docs/home-page/index.html: the band of moving squares at its top, what was decided about it and why, how a square
## or a film is made, and the order of the sections under it. It counts the squares of docs/index.nim and weighs the files of
## docs/assets/band/ and of narry-media when it is built. Kept up to date: a pull request that changes the top of the home page changes this page too.
import std/[math, os, sequtils, strformat, strutils]
import nimib
import blocks, made

type Film = object
  title, shows: string
  weight: float   # in kB

# What each film shows, by the name of its square. A square that moves and is not here stops the build.
const shows = {
  "ball": "Once around the ball of glass.",
  "cache": "A product of two tables, step by step, and which numbers the cache holds at each.",
  "crank": "The crystal grows as the crank turns.",
  "crystal": "The crystal grows from one tile.",
  "digit": "A finger draws a 4, and the strokes take the colours of the answer.",
  "few": "One simple picture, then two, up to forty, added.",
  "flakes": "The sound of steps at -20 degrees, with the line that runs while it plays.",
  "formula": "The formula of a stone in water, which has the time in it.",
  "globe": "Shaken, and the snow settles.",
  "guns": "The glider gun shoots.",
  "heal": "Nine pixels in ten are lost, and come back.",
  "julia": "The place on the map moves, and its Julia set changes shape.",
  "ladybird": "The five frames of the clip, in turn.",
  "life": "The figure of the post, playing.",
  "line": "The line learns to part the points.",
  "mandelbrot": "Sixty turns of the rule, one at a time.",
  "missing": "One day after the other loses its temperature.",
  "modes": "The skin of the first drum after a stroke.",
  "nan": "Every other number of eight bits, from the smallest to NaN.",
  "pictures": "The same mosaic read with other shapes, until the dog appears.",
  "planet": "One sighting is moved, and the orbit follows.",
  "playground": "The Python program of the page grows a crystal.",
  "pyscript": "A program is typed and run.",
  "rainbow": "The sun rises and sets behind the reader, and the rainbow sinks and comes back.",
  "roots": "One number changes, and ten of the twenty roots leave the line.",
  "shader": "Five waves, painted by a shader.",
  "sound": "The same music seen through windows of three lengths.",
  "stars": "A tune plays, and its brightest points appear.",
  "town": "The town turns 75 degrees to each side and comes back. A full turn showed the dark side of the mountains.",
  "valley": "A day: the sun rises on the left, it is noon when the snowman faces us, and at dusk the cabin's windows light up. Then all of it backwards.",
  "walk": "Six walks, each made anew from the same numbers.",
  "why": "Four questions, and which places of the memory each has to visit.",
}

proc after(line, mark: string): string = line.split(mark, 1)[1].split('"')[0]
proc kilobytesOf(name: string): float =
  if name.endsWith(".mp4"): mediaSize("band/" & name).float / 1000 else: getFileSize(docsDir / "assets" / "band" / name).float / 1000

var films: seq[Film]
var squares, still = 0
var stills, moving = 0.0
for line in readFile(docsDir / "index.nim").splitLines:
  if not line.startsWith("  Tile(name: "): continue
  inc squares
  let name = line.after("name: \"")
  stills += kilobytesOf(name & ".webp")
  if "moves: true" notin line:
    inc still
    continue
  var what = ""
  for (key, words) in shows:
    if key == name: what = words
  doAssert what.len > 0, "docs/hero.nim does not say what the film of " & name & " shows"
  films.add Film(title: line.after("title: \""), shows: what, weight: round(kilobytesOf(name & ".mp4")))
  moving += kilobytesOf(name & ".mp4")

doAssert squares == finishedQuests().len, "the band of docs/index.nim has " & $squares & " squares, and " & $finishedQuests().len & " side quests are finished"
let heaviest = max(films.mapIt(it.weight)).toInt

nbInit
nb.doc.filename = docsDir / "home-page" / "index.html"
nb.usePage(section = "The home page", title = "How the home page is made · narry", homeHref = "../",
           description = "How narry's home page is made: the band of moving squares, its films, the decisions behind it, and how to change it.")
nb.builtWith("docs/band_app.nim")
nb.builtWith("tools/clips", "how the pictures and the films of the band are made")

nbTitle "", "How the home page is made", """
The [home page](../) opens with a band of squares that moves slowly sideways. This page says what the band is, which decisions are behind it, and how to
change a square or make it move.
"""

nbToc

nbText: &"""
## The band

There are {squares} squares in two rows, one for each finished [side quest](../side-quests/). A new side quest gets a square, or this page does not build.

- **It moves by itself**, 18 pixels a second. A finger or a wheel pushes it, and a mouse over it stops it.
- **The order is drawn at random**, at every visit, so no side quest is always first. All the squares pass before one comes back, in a new order each time. The same square never stands in two places in sight,
  and an odd number of squares leaves no hole at the end, because there is no end.
- **A few films play at a time.** {films.len} squares have a short film without sound. A third of the squares in sight play, about four on a computer and two on a phone. They are chosen
  at random. When a film ends, its square shows its picture again and another one starts, and every film has a turn before one plays twice.
- **Under a mouse only one plays.** The film of the square under it starts, and the others stop where they are. They go on when the mouse leaves.
- **A tap makes a square large**, with its film, a title, a sentence or two, and a button to its page. The others stop. A tap anywhere else makes it small again.
- **It can be stopped** with the word *pause* under it. For a reader whose device asks for less motion, nothing moves until they press *move*.
- **Without JavaScript** the squares are links, in a row that scrolls.

## The films

The other {still} squares are still: their side quests have drawings, and no figure that moves.
"""

var rows = "| Square | What the film shows |\n|---|---|\n"
for f in films: rows.add &"| {f.title}, {f.weight.toInt} kB | {f.shows} |\n"
nbFold "What each film shows":
  nbText: rows

nbText: &"""
The films weigh {moving.toInt} kB together, the heaviest {heaviest} kB, and the {squares} pictures {stills.toInt} kB. A film is loaded only when its turn comes, so a reader who goes on
after ten seconds has loaded a few of them. Under each film lies a picture, for most of them its last moment, so nothing jumps when the film ends. The reader sees that picture
while the film loads, and when a browser refuses to play it: an iPhone in Low Power Mode does.

No film blinks. `films.sh` measures each one after the [rule of the web's accessibility guidelines](https://www.w3.org/WAI/WCAG22/Understanding/three-flashes-or-below-threshold.html), which allows three flashes in a second,
and stops when more than a tenth of the picture flashes more often than that.

## What was decided, and why

| Decision | Why |
|---|---|
| The page opens with things made with narry, mostly side quests | They show what the library can do before a word is read |
| Light colours | The first version was all dark films |
| Squares in straight rows that move slowly, not a tilted wall | It takes less height, and the text below comes sooner |
| A tap makes a square large and does not leave the page | A reader can look at several, and chooses where to go |
| Only position, size and opacity change while a square grows | On a phone, any other change made the movement stumble |
| A square is a real picture of a figure of its post, never a drawing made for the band | What the reader sees is what narry computed |
| The snowman is seen from the front, with the mountains and the cabin | From behind it had no face |
| One square for each side quest | Some had three squares and 26 had none |
| A new order at every visit | Any order we picked would be unfair to somebody |
| No film blinks | It disturbs, and can harm some readers. So the page needs no warning |
| A few films at a time, at random, and only the one under a mouse | When everything moves, nothing stands out, and it would be too much to load |

They follow what Pietro asked for: his decisions, one by one, are in [Human decisions](../human-decisions/). The agents chose the numbers, such as the four films at most.
The post [A square for every side quest](../devlog/a-square-for-every-side-quest/) tells how the band got here.

## How to change it

1. **The list** is in `docs/index.nim`, a `Tile` for each square: its name, title, the words of its card (at most 150 characters), the link, and `moves: true` when it has a film.
2. **A picture** is taken from the built page of the post by `tools/clips/tiles.js`, cut by `crop.py`, and saved as `docs/assets/band/<name>.webp`, 360 pixels wide.
3. **A film** of a figure is a few words in `tools/clips/films.js`: which figure, which buttons to press, how a slider or a finger moves. `film.js` does it on the built page, moves the page's
   clock one picture at a time and saves each one, so a slow computer makes the same film. `bash tools/clips/films.sh NAME` joins them into `band/<name>.mp4` in a checkout of [narry-media](https://github.com/pietroppeter/narry-media), the repository with the films, and makes the picture under it.
   Push the film there first, then run `nim r tools/media.nim` here, which writes down that it exists.
   With `FRAMES=8`, `film.js` takes a quick sample of eight pictures.
4. **The snowman** has a script of its own, `snowman.js`, because its picture is painted by a program for a graphics card. Without such a card it takes about ten minutes: `bash tools/clips/films.sh valley`.
5. **The movement** is `docs/band_app.nim`, and the look is in `docs/theme.nim`, under `.band`.

What makes a good film: the end joins the beginning, one thing moves, and it reads at the size of a thumb. `films.sh` keeps it under 200 kB. A new film adds what it shows to this page, or
the page does not build.

## The rest of the page

Under the band the sections go from what an array is to how to use narry: what arrays are and where they come from, with links to the historical side quests; what narry is, with arrays drawn by narry itself; Python; things to play with; how fast it is; why and how it was built;
how to install it; the pages for users; what to do next. Two longer films stand among them: [the one of small tiles](../devlog/arrays-as-small-tiles/) where narry is introduced, and [the one in clay](../devlog/side-quests-in-clay/) with the side quests. Each shows a still picture, and is loaded only when a reader starts it. How it was built comes before how to use it because the aim today is to earn trust by being transparent.
"""

nbSave
