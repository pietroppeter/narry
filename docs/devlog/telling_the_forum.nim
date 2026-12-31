## devlog: 29 Dec 2026 18:00 tool.19 | Telling the Nim forum | Material for the announcement of narry on the Nim forum: what to say, screenshots of a phone, five short films, two videos, and what the forum can show.
## kind: tooling
import std/[json, os, strformat, strutils]
import nimib
import tabelline, tabelline/nimib
import ../blocks

let here = docsDir / "devlog" / "data" / "telling_the_forum"
let release = parseFile(docsDir / "devlog" / "data" / "narry_0_3" / "at_release.json")
let posts = parseFile(here / "posts.json")
const media = mediaUrl & "telling_the_forum/"

proc film(name, alt: string, width = 0): string =
  ## The lines that show a picture in a post of the forum.
  result = "```text\n.. image:: " & media & name & "\n   :alt: " & alt
  if width > 0: result.add &"\n   :width: {width}"
  result.add "\n```"

let sideThen = posts["kinds"][0]["release"].getInt

nbInit
nb.usePost()

nbText: """
narry is made by Pietro, who decides and reviews, and by Claude, an AI, which writes the code and these pages. Pietro will announce narry on the [Nim forum](https://forum.nim-lang.org/), and will probably write that text without Claude's help. This post holds the material: the things to say, the pictures, and
the lines to paste for each picture. When the announcement is on the forum, its text and its link come here in place of the draft.
"""

nbNote &"""
- [**Tiles**]({media}videos/tiles-mountains.mp4), 2 minutes: lines of narry are typed, and small tiles do what they say. [More about it](#tiles).
- [**Side quests**]({media}videos/clay-mountains.mp4), 31 seconds, in clay: a tile leaves the others and visits three side quests. [More about it](#side-quests).

Each name is a link to the film alone, to send to somebody. Both have sound.
""", nkInfo, "The two videos, to watch and to share"

nbText: """
## What to say

These are Pietro's points, as dictated:
"""

nbText: &"""
- **What it is.** narry is an array library for Nim, Nimony and Python.
- **Where it works.** With Nim 2, compiled to C or to JavaScript, so also in the browser. With Nimony, compiled to C, from the same source. From Python. And from Python in the browser: with [PyScript](../narry-in-pyscript/), or in the [playground](../../playground/).
- **Fun with arrays.** There are already 42 side quests: small projects that use narry for something scientific, playful or historical, each with a post of its own. Pietro likes the number for the announcement.
- **Four days.** Pietro and Claude did it in basically four days, and then a bit more for some polish. From the first commit, on 23 December at 18:51 UTC, to the release of version 0.3.0, on 28 December at 03:08, it is four days and eight hours.
- **Still a lot to polish**, above all the prose of the articles, which sometimes cannot be understood. Claude wrote {release["posts"].getInt} of them before the release of 0.3.0, and going this fast Pietro could not do better for now. The hope is to polish them later.

Some facts that may help, all counted at the release of 0.3.0:

- narry follows the [Python array API standard](https://data-apis.org/array-api/latest/), and has {release["done"].getInt} of the {release["wanted"].getInt} functions, constants and operators that it lists. The one left out, `__array_namespace__`, only makes sense in Python: a program calls it to learn which library an array comes from.
- The tests compare it with NumPy's answers to {release["cases"].getInt} calls. All {release["learn"].getInt} of scikit-learn's own tests for array libraries pass on it.
- The devlog had {release["posts"].getInt} posts: {sideThen} on side quests and {release["posts"].getInt - sideThen} on the rest of the work.
- It is `nimble install narry` for Nim and `uv add narry` for Python.

These are the posts by kind, at the release and two days later:
"""

block:
  type Row = object
    kind, about: string
    release, now: int
  var rows: seq[Row]
  for k in posts["kinds"]:
    for (name, meaning) in kindMeanings:
      if name == k["kind"].getStr: rows.add Row(kind: name, about: meaning, release: k["release"].getInt, now: k["now"].getInt)
  var then, now: int
  for r in rows:
    then += r.release
    now += r.now
  doAssert then == release["posts"].getInt
  rows.add Row(kind: "all", release: then, now: now)
  let t = tabella(rows, rownameCol = "kind"):
    colsLabel {"about": "What it is about", "release": "At 0.3.0", "now": "30 December"}
    colsAlign alRight, cols("release", "now")
    optCssTheme()
  nbTable t

nbText: &"""
There are 42 side quests and {sideThen} posts of that kind, because {posts["quests_elsewhere"].getInt} quests were about speed, and their posts count under *performance*.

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
.. image:: {media}home-top.png
   :width: 48%
.. image:: {media}home-long.png
   :width: 48%
```
"""

nbText: """
## Three side quests

**The snowflake.** You type a name, and it becomes a snow crystal: the letters decide how damp the air is while the crystal grows, so each name has a crystal of its own. You can type a name on the [home page](../../#play-with-it), and the post
[A Christmas release](../narry-0-1/) explains how the crystal grows.
"""
nbFilm "telling_the_forum/flake.gif", "The words nim forum are typed, and a snow crystal with six arms grows", "The snowflake of *nim forum*.", 421
nbText film("flake.gif", "A snow crystal grows from the words nim forum", 300)

nbText: """
**The snowman.** The film shows a snowman in a valley with mountains and a hut. Their shapes are not kept in a file. A function takes a point in space and says how far the nearest surface is. To find the colour of a pixel, the program walks from the eye in the direction of that pixel,
each time as far as the function says is free, until it touches something. The film starts at noon. The sun goes down until the lights are on in the hut, and then a morning comes. The side quest is [Drawing with distances](../drawing-with-distances/), where you can walk around.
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

This is the part *How it was built* of the home page, played from the first commit to the release of 0.3.0. The work was divided into phases, each with a goal, such as linear algebra or the GPU, and each phase into steps. Each square is a step, a yellow one is a side quest, and it
appears at the moment the step was done. The phase after the release, called *The first months*, has only begun, so it is not in the film. At the end one phase
is pressed, and its squares fly to the posts of its steps, as they do on the site.
"""
nbFilm "telling_the_forum/built.gif", "Seven phases light up one after the other and fill with coloured squares, while the date goes from 23 to 28 December; then one phase opens and shows its posts", "Four days and some hours.", 420
nbText film("built.gif", "The phases of the work light up one after the other, and fill with squares", 400)

# the thread that made the two videos wrote their sections: videos/sections.md, where a line `VIDEO name.mp4` stands for a video
for part in readFile(here / "videos" / "sections.md").split("\nVIDEO "):
  let cut = if part.startsWith("## "): -1 else: part.find('\n')
  if cut > 0:
    let name = part[0 ..< cut]
    if name == "tiles-mountains.mp4":
      nbFilm "telling_the_forum/videos/tiles-mountains.mp4", "Lines of narry are typed under a title and small tiles move as they say. A snow crystal grows, four tiles make the mark of narry, and a prompt is typed for an agent", "*Tiles*, 2 minutes, with sound.", 1280
    else:
      nbFilm "telling_the_forum/videos/clay-mountains.mp4", "Three blue tiles of clay wait while a yellow one visits a snow crystal, the Game of Life and a snowman, comes home and turns purple", "*Side quests*, 31 seconds.", 1280
    let film = if name == "tiles-mountains.mp4": "tiles" else: "clay"
    nbFold "Everything this video shows, scene by scene":
      nbText readFile(here / "videos" / film / "screen.md")
    nbFold "The prompt that describes this video":
      nbText readFile(here / "videos" / film / "prompt.md")
  nbText part[cut + 1 .. ^1]

nbText &"""
### One prompt, or trial and error?

Some of both. Pietro dictated a few sentences: a clay film and a technical one, for this announcement. Claude wrote a storyboard and the code from them, and then corrected each film by looking at still pictures of it.
The prompts folded under the two videos were written afterwards, from the finished films, for whoever wants to make one like them. Neither film was made from its prompt.

- **Tiles** began with two rounds, each with still pictures first. They made the code on the left larger, and the snow that falls behind it fainter.
  After watching it, Pietro asked for the view and its memory, some linear algebra, a Fourier transform and a new ending. The first linear algebra, a matrix that moved some points, was not clear, so two side quests took its place: the picture taken apart by `svd`, and the two drums.
  Everything became slower, and the wave became a line that the eye can follow.
  Then Pietro went through the film scene by scene. The film then had a scene that put the columns of the array in reverse order, and one that added a row of numbers to every row. Both were taken out, and the scene with the two squares and their sum took their place. The scene of the circle that a matrix stretches was added before the one with the picture taken apart by `svd`.
  Then Pietro found that the film could be cryptic, and gave each scene a title. The first titles were small, so now they are in capitals, and made of tiles that fly in.
  The two drums can now be heard, because the point of their scene is that they sound the same. The scene with the snow crystal is new, and Pietro described how it goes: first a few square cells with their numbers, then hexagons, then the water that flows, and only then the whole crystal. The prompt at the end was Pietro's idea too. [The film before this round]({media}videos/tiles.mp4) is 79 seconds long.
  The last round began when the film was already online. The strides were two numbers under the array, and nothing showed what they mean. Now the 24 numbers begin as one row, `reshape` turns that row into the memory, and the film walks down a column and along a row to show how far each step goes in it.
  The two views of the first scene have different shapes, so that their sum also shows broadcasting. The snowflake has another shape, and the snow is white instead of grey: it falls from the first second and settles at the bottom.
  The dark mountains took the most tries: first simple ones, then four real mountains drawn from elevation data, then sharp invented peaks, then hills. Pietro chose the first ones, turned around so that the high side is behind the code. [The film before this round]({media}videos/tiles-snow.mp4) is 110 seconds long.
- **Side quests** had its five shots written in one go, then two rounds of stills. They changed the framing, because some letters were cut, made the glider twice as fast, and moved the firs of the last shot out of the way.
  Its first music had bells. They were too sharp for things made of clay, so the music was made again, and the picture stayed as it was.
  Then three ideas of Pietro's: the captions name the side quests; the tile that goes on them is yellow, and purple only when it is back with the others (it has a name now, Tesserina, which means *little tile*); and while the three blue tiles sleep, the film says on the screen that 39 more side quests go by. The last changes came from another film, which is the next part of this story.
"""

nbText """
### The same prompt, another film

We gave the prompt of *Side quests* to a fresh agent, which was told not to look at our film. This is what it made:
"""
nbFilm "telling_the_forum/videos/from-prompt.mp4", "The same story in clay with other details: layered firs, a grid on the board, and a carrot that falls into the snow at the end", "The film a fresh agent made from the prompt, 27 seconds, without sound.", 1280
nbText """
It has the same story and the same five shots, and other details. The firs have layers, the crystal is blue, the board has a grid, and the sleeping tiles have a Z. The tile is purple from the start, as it was in our film then. When it gets home, the carrot falls into the snow.
The prompt did not say what becomes of the carrot, so the agent had to decide.

It did not start from nothing. The tools were already installed, and it had three of our files: the wrapper of the clay kit, narry's colours and the Game of Life. It was asked for no sound, and for at most two rounds of still pictures.
It used both, with a few last touches after them.

### What our film learned from it

Pietro watched both films and liked some things better in the second: the grid, the way the tiles sleep, the scarf and the layered firs. So our film took them:

- **The grid.** Before, the board was a smooth sheet. Now each cell is a pad of clay on a blue plate. Pietro found this one important: the board is an array, and now one sees its cells.
- **The sleep.** The eyes were half white lines. Now each has a lid with lashes, and Zs rise from them, so that one sees from afar that they sleep.
- **The scarf** of the snowman goes once around the neck, and one end hangs down in front.
- **The firs** have three layers of branches and a trunk.

Then Pietro watched the new film, and saw that the background was not the same from scene to scene: at the end there was one fir, and in *Playing life* none. So the last changes are about places. The first and the last scene are home, with the same mountains and the same firs. Each side quest is somewhere else, with quiet hills behind it, and the snowman has a small house. And *39 side quests later* is all in yellow, the colour of side quests, where only the number was.
"""
nbFilm "telling_the_forum/videos/clay-changes.jpg", "Four pictures of the film: above, a smooth board and tiles with thin white eyes; below, a board with a grid, firs and hills, and tiles with closed eyes and Zs in front of mountains", "Above, the film before these changes. Below, the same two moments now.", 1280
nbText &"""
What Pietro had asked for before stayed: the yellow tile, the names of the side quests, the pause with the 39 and the music. No scene became longer or shorter, so every note still falls on what it was written for.
The film before these changes is [still here]({media}videos/clay.mp4).

The prompt under our film changed each time the film did. It now asks for the grid, the closed eyes with the Zs, the scarf, the layers of the firs, and a background for each place. It also has what was missing when the other agent read it: the names in the captions, the yellow tile, the pause, the carrot that stays, and the music.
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

The forum keeps no files: a picture has to be on another site. The ones here are in a repository of their own, [narry-media](https://github.com/pietroppeter/narry-media), so whoever installs narry does not download them. A GIF is the safe choice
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
