## devlog: 29 Dec 2026 18:00 tool.19 | Telling the Nim forum | Material for the announcement of narry on the Nim forum: what to say, screenshots of a phone, five short films, two videos, and what the forum can show.
## kind: tooling
import std/[json, os, strformat, strutils]
import nimib
import ../blocks

let here = docsDir / "devlog" / "data" / "telling_the_forum"
let release = parseFile(docsDir / "devlog" / "data" / "narry_0_3" / "at_release.json")
const raw = "https://raw.githubusercontent.com/pietroppeter/narry/main/docs/devlog/data/telling_the_forum/"

proc film(name, alt: string, width = 0): string =
  ## The lines that show a picture in a post of the forum.
  # GitHub sends an MP4 from there as plain bytes, so a film comes from the site
  let home = if name.endsWith(".mp4"): "https://pietroppeter.github.io/narry/devlog/data/telling_the_forum/" else: raw
  result = "```text\n.. image:: " & home & name & "\n   :alt: " & alt
  if width > 0: result.add &"\n   :width: {width}"
  result.add "\n```"

nbInit
nb.usePost()

nbText: """
Pietro will announce narry on the [Nim forum](https://forum.nim-lang.org/) and will probably write the text without us. This post holds the material: the things to say, the pictures, and
the lines to paste for each picture. When the announcement is on the forum, its text and its link come here in place of the draft.

## What to say

These are Pietro's points, as dictated:
"""

nbText: &"""
- **What it is.** narry is an array library for Nim, Nimony and Python.
- **Where it works.** With Nim 2, compiled to C or to JavaScript, so also in the browser. With Nimony, compiled to C, from the same source. From Python. And from Python in the browser: with [PyScript](../narry-in-pyscript/), or in the [playground](../../playground/).
- **Fun with arrays.** There are already 42 side quests made with narry, scientific, playful and historical. Pietro likes the number for the announcement.
- **Four days.** It was done in basically four days, and then a bit more for some polish. The first commit is of 23 December at 18:51 UTC, and version 0.3.0 was published on 28 December at 03:08.
- **Still a lot to polish**, above all the prose of the articles, which sometimes cannot be understood. Going this fast it could not be better for now; the hope is to polish it later.

Some facts that may help, all counted at the release of 0.3.0:

- narry follows the [Python array API standard](https://data-apis.org/array-api/latest/), and has {release["done"].getInt} of its {release["wanted"].getInt} names.
- The tests compare it with NumPy's answers to {release["cases"].getInt} calls. All {release["learn"].getInt} of scikit-learn's own tests for array libraries pass on it.
- The devlog had {release["posts"].getInt} posts.
- It is `nimble install narry` for Nim and `pip install narry` for Python.

## The home page, on a phone

The squares under the title move slowly, one for each of the 42 side quests, and in many of them something moves too: the town turns, and a day goes by around the snowman. One picture of this shows many side quests at once.
The page puts the squares in another order at every visit. For this film we chose the ones that come first, and they go twice as fast as on the page, so that more of them pass.
"""
nbFilm "telling_the_forum/home.mp4", "The top of narry's home page on a phone: under the title, two rows of pictures move slowly to the left", "The top of the page.", 390, true
nbText """
For the forum there is a GIF of it, in fewer pixels and colours, because a GIF of this is more than four times as heavy as a film. Most of the films in this post are MP4s for the same reason.
"""
nbText film("home.gif", "The top of narry's home page, where two rows of pictures move slowly", 360)

nbText """
Standing still, the page gives two pictures. The first has the title, the squares and the line under them. The second is the same page with its contents open.
"""

nbFilm "telling_the_forum/home-top.png", "The top of narry's home page on a phone: the title, two lines on what it is, and squares with pictures", "The top of the page.", 300
nbFilm "telling_the_forum/home-long.png", "The same page with the list of its eleven sections open under the squares", "The same, with the contents open.", 300

nbText: """
The forum can show two pictures beside each other, when each is told to take a bit less than half of the width. The long picture is much taller than the other one, so we also joined
the two halves of it in one picture:
"""
nbFilm "telling_the_forum/home-side-by-side.png", "On the left the top of the home page, on the right its contents", "The top of the page and its contents, in one picture.", 600
nbText film("home-side-by-side.png", "The top of narry's home page, and its contents")
nbFold "Two pictures beside each other":
  nbText &"""
```text
.. image:: {raw}home-top.png
   :width: 48%
.. image:: {raw}home-long.png
   :width: 48%
```
"""

nbText: """
## Three side quests

**The snowflake.** You type a name, and it becomes a snow crystal: the letters choose the weather it grows in. It is on the [home page](../../#play-with-it), and the post
[A Christmas release](../narry-0-1/) explains it.
"""
nbFilm "telling_the_forum/flake.gif", "The words nim forum are typed, and a snow crystal with six arms grows", "The snowflake of *nim forum*.", 421
nbText film("flake.gif", "A snow crystal grows from the words nim forum", 300)

nbText: """
**The snowman.** There is no model of this valley. One function says how far each point is from the nearest thing, and that is enough to draw it. The film starts
at noon. The sun goes down until the lights are on in the hut, and then a morning comes. The side quest is [Drawing with distances](../drawing-with-distances/), where you can walk around.
"""
nbFilm "telling_the_forum/snowman.mp4", "A snowman in a snowy valley with mountains and a hut, from noon to the night, and from the morning to noon", "The snowman's day.", 480, true
nbText film("snowman.mp4", "A snowman in a snowy valley, while a day goes by")

nbText: """
**The Mandelbrot set.** This is the figure of the side quest [A map of Julia sets](../a-map-of-julia-sets/), used with a finger. The point in the ring has a picture of its own, its Julia set,
in the square. First the finger takes the point along the edge of the set, and the Julia set changes. Then it stops and the picture comes closer, more than three hundred
thousand times, until a small Mandelbrot set appears inside the large one.
"""
nbFilm "telling_the_forum/atlas.mp4", "The Mandelbrot set moves under a finger while a Julia set changes in a corner, then the picture goes deep into the set until a small copy of it appears", "Along the edge, and then inside.", 444, true
nbText film("atlas.mp4", "A finger moves the Mandelbrot set, the Julia set beside it changes, then the picture goes deep")

nbText: """
## How narry was built

This is the part *How it was built* of the home page, played from the first commit to the release of 0.3.0. Each square is a step of the work, a yellow one is a side quest, and it
appears at the moment the step was done. The last phase, *The first months*, has only begun, so it is left out. At the end one phase
is pressed, and its squares fly to the posts of its steps, as they do on the site.
"""
nbFilm "telling_the_forum/built.gif", "Seven phases light up one after the other and fill with coloured squares, while the date goes from 23 to 28 December; then one phase opens and shows its posts", "Four days and some hours.", 420
nbText film("built.gif", "The phases of the work light up one after the other, and fill with squares", 400)

# the thread that made the two videos wrote their sections: videos/sections.md, where a line `VIDEO name.mp4` stands for a video
for part in readFile(here / "videos" / "sections.md").split("\nVIDEO "):
  let cut = if part.startsWith("## "): -1 else: part.find('\n')
  if cut > 0:
    let name = part[0 ..< cut]
    if name == "tiles.mp4":
      nbFilm "telling_the_forum/videos/tiles.mp4", "Lines of narry are typed and small square tiles move as they say, until four of them make the mark of narry", "*Tiles*, 79 seconds.", 1280
    else:
      nbFilm "telling_the_forum/videos/clay.mp4", "Three blue tiles of clay wait while a yellow one visits a snow crystal, the Game of Life and a snowman, comes home and turns purple", "*Side quests*, 31 seconds.", 1280
    let film = name[0 ..< name.find('.')]
    nbFold "Everything this video shows, scene by scene":
      nbText readFile(here / "videos" / film / "screen.md")
    nbFold "The prompt that describes this video":
      nbText readFile(here / "videos" / film / "prompt.md")
  nbText part[cut + 1 .. ^1]

nbText """
### One prompt, or trial and error?

Some of both. Pietro dictated a few sentences: a clay film and a technical one, for this announcement. Claude wrote a storyboard and the code from them, and then corrected each film by looking at still pictures of it.
The prompts folded under the two videos were written afterwards, from the finished films, for whoever wants to make one like them. Neither film was made from its prompt.

- **Tiles** began with two rounds, each with still pictures first. On the way the code on the left became larger, the code of the Mandelbrot set became complete, copies of the yellow row were drawn going down to each row, and the snow behind the code became fainter.
  After watching it, Pietro asked for the view and its memory, some linear algebra, a Fourier transform and a new ending. The first linear algebra, a matrix that moved some points, was not clear, so two side quests took its place: the picture taken apart by `svd`, and the two drums.
  Everything became slower, and the wave became a line that the eye can follow.
  Then he went through the film scene by scene. The reversed columns and the row added to every row went, for two squares that sum to a third, and a circle that a matrix stretches now comes before the picture.
- **Side quests** had its five shots written in one go, then two rounds of stills. They changed the framing, because some letters were cut, made the glider twice as fast, and moved the firs of the last shot out of the way.
  Its first music had bells. They were too sharp for things made of clay, so the music was made again, and the picture stayed as it was.
  Then three ideas of Pietro's: the captions name the side quests; the tile that goes on them is yellow, and purple only at home; and while the others sleep, we read how many side quests go by.
"""

nbText """
### The same prompt, another film

We gave the prompt of *Side quests* to a fresh agent, which was told not to look at our film. This is what it made:
"""
nbFilm "telling_the_forum/videos/from-prompt.mp4", "The same story in clay with other details: layered firs, a grid on the board, and a carrot that falls into the snow at the end", "The film a fresh agent made from the prompt, 27 seconds, without sound.", 1280
nbText """
It has the same story and the same five shots, and other details. The firs have layers, the crystal is blue, the board has a grid, and the sleeping tiles have a Z. The tile is purple from the start, as it was in our film then. When it gets home, the carrot falls into the snow.
The prompt did not say what becomes of the carrot, so the agent had to decide.

The prompt under our film was changed after this. It now names the three side quests in the captions, makes the tile yellow while it is away, has the pause with the number of side quests, says that the tile keeps the carrot, and describes the music.

It did not start from nothing. The tools were already installed, and it had three of our files: the wrapper of the clay kit, narry's colours and the Game of Life. It was asked for no sound, and for at most two rounds of still pictures.
It used both, with a few last touches after them.
"""

nbText: """
## What the forum can show

A post on the forum is written in reStructuredText, and the forum also accepts much of Markdown. We read [its source](https://github.com/nim-lang/nimforum) and gave some posts to the function
that turns them into a page:

| In a post | What a reader sees |
|---|---|
| Links, lists, bold and code as in Markdown | what you expect |
| A picture as in Markdown | an exclamation mark and a link, no picture |
| `.. image::` with the address of a PNG, a JPEG or a GIF | the picture; a GIF moves |
| `.. image::` with the address of an MP4 | a film that starts by itself, without sound, again and again |
| Two `.. image::` with `:width: 48%` | the two pictures beside each other |
| The address of a YouTube video | a link |

The forum keeps no files: a picture has to be on another site. The ones here are in narry's repository and on its site, and are kept small: whoever clones narry gets them too. A GIF is the safe choice
for a short film. For the two longer ones an MP4 is much smaller, but we have not tried it on the forum, and an iPhone may not play it inside the page.

We found no post on the forum with a film in it. The ones that announce something with a film, such as [Enu](https://forum.nim-lang.org/t/6858), give a link to YouTube.

## A draft

This uses Pietro's points and two of the GIFs: the home page, which shows many side quests at once, and how narry was built. The other pictures stay in this post for whoever wants them.
It is only there to be changed, or not used at all.
"""
nbFold "The draft, as it would be typed in the forum":
  nbText "~~~text\n" & readFile(here / "draft.txt") & "~~~"

nbText: """
## What this changes for narry

Nothing in the library. The site has a new block, `nbFilm`, which shows a GIF, a screenshot or a film that lies beside a post.

## Sources

- The source of the forum: [nim-lang/nimforum](https://github.com/nim-lang/nimforum), its page of help on what can be typed (`public/rst.rst`) and `src/utils.nim`; and the module of Nim that writes the page, [`rstgen`](https://nim-lang.org/docs/rstgen.html).
- The moment each step was done: the data of [The build-up, replayed](../the-build-up-replayed/).
"""

nbSave
