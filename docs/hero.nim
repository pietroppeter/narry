## How the home page is made, docs/home-page/index.html: the band of moving squares at its top, what was decided about it and why, how a square
## or a film is made, and the order of the sections under it. It counts the squares of docs/index.nim and weighs the files of
## docs/assets/band/ when it is built. Kept up to date: a pull request that changes the top of the home page changes this page too.
import std/[math, os, strformat, strutils]
import nimib
import blocks

type Film = object
  title, shows: string
  weight: float   # in kB

# What each film shows, by the name of its square. A square that moves and is not here stops the build.
const shows = {
  "life": "The figure of the post, playing.",
  "town": "The town turns 75 degrees to each side and comes back. A full turn showed the dark side of the mountains.",
  "roots": "One number changes, and ten of the twenty roots leave the line.",
  "valley": "A day: the sun rises on the left, it is noon when the snowman faces us, and at dusk the cabin's windows light up. Then all of it backwards.",
}

proc after(line, mark: string): string = line.split(mark, 1)[1].split('"')[0]
proc kilobytesOf(name: string): float = getFileSize(docsDir / "assets" / "band" / name).float / 1000

var films: seq[Film]
var squares = 0
var stills, moving = 0.0
for line in readFile(docsDir / "index.nim").splitLines:
  if not line.startsWith("  Tile(name: "): continue
  inc squares
  let name = line.after("name: \"")
  stills += kilobytesOf(name & ".webp")
  if "moves: true" notin line: continue
  var what = ""
  for (key, words) in shows:
    if key == name: what = words
  doAssert what.len > 0, "docs/hero.nim does not say what the film of " & name & " shows"
  films.add Film(title: line.after("title: \""), shows: what, weight: round(kilobytesOf(name & ".mp4")))
  moving += kilobytesOf(name & ".mp4")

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

There are {squares} squares in two rows, and each is a picture of something made with narry. Most come from a [side quest](../side-quests/).

- **It moves by itself**, 18 pixels a second, round and round. A finger or a wheel pushes it, and a mouse over it stops it.
- **A tap makes a square large**, with a title, a sentence or two, and a button to its page. A tap anywhere else makes it small again.
- **It can be stopped** with the word *pause* under it. For a reader whose device asks for less motion, nothing moves until they press *move*.
- **Without JavaScript** the squares are links, in a row that scrolls.

## The squares that move

{films.len} of the {squares} squares play a short film, without sound, again and again.
"""

var rows = "| Square | What the film shows |\n|---|---|\n"
for f in films: rows.add &"| {f.title}, {f.weight.toInt} kB | {f.shows} |\n"
nbText: rows

nbText: &"""
The films weigh {moving.toInt} kB together, and the {squares} pictures {stills.toInt} kB. A film is loaded when the band is on the screen, and it plays only then.
Under each film lies a picture, its first moment. The reader sees that picture while the film loads, and when a browser refuses to play it: an iPhone
in Low Power Mode does.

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
| About eight films at most | When everything moves, nothing stands out, and each film costs 25 to 350 kB |

The last one is a proposal of the agents. The others follow what Pietro asked for: his decisions, one by one, are in [Human decisions](../human-decisions/).

## How to change it

1. **The list** is in `docs/index.nim`, a `Tile` for each square: its name, title, the words of its card (at most 150 characters), the link, and `moves: true` when it has a film.
2. **A picture** is taken from the built page of the post by `tools/clips/tiles.js`, cut by `crop.py`, and saved as `docs/assets/band/<name>.webp`, 360 pixels wide.
3. **A film** of a figure is a line in `tools/clips/film.js`. It presses the figure's own buttons, moves the page's clock one picture at a time and saves each one, so a slow computer makes
   the same film. `films.sh` joins them into `docs/assets/band/<name>.mp4`. It takes about a minute.
4. **The snowman** has a script of its own, `snowman.js`, because its picture is painted by a program for a graphics card. Without such a card it takes about ten minutes: `bash tools/clips/films.sh valley`.
5. **The movement** is `docs/band_app.nim`, and the look is in `docs/theme.nim`, under `.band`.

What makes a good film: the end joins the beginning, one thing moves, it reads at the size of a thumb, and it weighs less than 350 kB. A new film adds what it shows to this page, or
the page does not build.

## The rest of the page

Under the band the sections go from what narry is to how to use it: what it is, with arrays drawn by narry itself; Python; things to play with; how fast it is; why and how it was built;
how to install it; the pages for users; what to do next. How it was built comes before how to use it because the aim today is to earn trust by being transparent.
"""

nbSave
