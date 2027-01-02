## devlog: 31 Dec 2026 19:20 tool.29 | Telling the Nim forum | The announcement of narry on the Nim forum, and the material for it: what to say, pictures of the home page at a phone's size, five short films, two longer ones, and what a post on the forum can show.
## kind: tooling
import std/[json, os, strformat]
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
narry is an array library for Nim, for Python and for Nimony, the new compiler from which Nim 3 will come. It is made by Pietro, who decides and reviews, and by Claude, an AI, which writes the code and these pages. Pietro announced narry on the Nim forum on 2 January 2027: [narry ❄️ Fun with arrays, everywhere 👑](https://forum.nim-lang.org/t/14368). That thread is the place for questions, and for
what you make with narry. This post, begun on 29 December, has the text of the announcement and the material that was collected for it: the things to say, the pictures and films, and under most of them the lines that show them in a post on the forum. The two longer films were part of this post at first, and have posts of their own since 31 December.
"""

nbNote &"""
- [**Tiles**]({mediaUrl}films/arrays-as-small-tiles.mp4), 2 minutes: lines of narry are typed, and small tiles do what the code says: they move to their places in a transposed array, or take the colors of a picture. [How it was made](../arrays-as-small-tiles/).
- [**Side quests**]({mediaUrl}films/side-quests-in-clay.mp4), 31 seconds, drawn to look like clay: a tile of narry's logo leaves the others and visits three side quests, small projects made with narry. [How it was made](../side-quests-in-clay/).

Each name is a link to the film alone, to send to somebody. Both have sound.
""", nkInfo, "The two films, to watch and to share"

nbText: """
## The announcement

Pietro wrote the text. Claude corrected the English, and added most of the links and the lines on how to install narry. It is easier to read [on the forum](https://forum.nim-lang.org/t/14368), where the pictures show. Here it is as it was typed:
"""
nbFold "The announcement, as it was typed in the forum":
  nbText "~~~text\n" & readFile(here / "announcement.txt") & "~~~"

nbText: """
## What to say

These are Pietro's points, as dictated before the announcement was written:
"""

nbText: &"""
- **What it is.** narry is an array library for Nim, Nimony and Python.
- **Where it works.** With Nim 2, compiled to C or to JavaScript, so also in the browser. With Nimony, compiled to C, from the same source. From Python. And from Python in the browser: with [PyScript](../narry-in-pyscript/), or in the [playground](../../playground/).
- **Fun with arrays.** There are already 42 side quests: small projects that use narry for something scientific, playful or historical, each with a post of its own. Pietro likes the number for the announcement.
- **Four days.** Pietro and Claude did it in basically four days, and then a bit more for some polish. From the first commit, on 23 December at 18:51 UTC, to the release of version 0.3.0, on 28 December at 03:08, it is four days and eight hours.
- **Still a lot to polish**, above all the prose of the articles, which sometimes cannot be understood. Claude wrote {release["posts"].getInt} of them before the release of 0.3.0, and going this fast Pietro could not do better for now. The hope is to polish them later.

Some facts that may help, with numbers counted at the release of 0.3.0:

- narry follows the [Python array API standard](https://data-apis.org/array-api/latest/), and has {release["done"].getInt} of the {release["wanted"].getInt} functions, constants and operators that it lists. The one left out, `__array_namespace__`, only makes sense in Python: a program calls it to learn which library an array comes from.
- narry's tests compare its answers with NumPy's in {release["cases"].getInt} calls. scikit-learn, the Python library for machine learning, has {release["learn"].getInt} tests of its own that check whether it works on the arrays of another library, and all of them pass with narry.
- The devlog had {release["posts"].getInt} posts: {sideThen} on side quests and {release["posts"].getInt - sideThen} on the rest of the work.
- narry is installed with `nimble install narry` for Nim, and with `uv add narry` for Python.

This table counts the posts of the devlog by kind, at the release and two days later:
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

Under the title of the home page there is a band of squares that moves slowly, with one square for each of the 42 side quests. In many squares something moves too: in one a town turns, in another a day goes by around a snowman. So a short film of the band shows many side quests at once.
The page puts the squares in another order at every visit. For this film we chose the ones that come first, and the band goes twice as fast as on the page, so that more squares pass.
"""
nbFilm "telling_the_forum/home.mp4", "The top of narry's home page on a phone: under the title, two rows of pictures move slowly to the left", "The top of the page.", 390, true
nbText """
The film above is an MP4. For the forum there is also a GIF of it. The GIF has fewer pixels and fewer colors, and it is still about five times as heavy: 4.4 MB, against 0.9 MB for the MP4. This is why most of the films in this post are MP4s.

These lines show the GIF in a post on the forum. They give its address, a description for who cannot see it, and its width:
"""
nbText film("home.gif", "The top of narry's home page, where two rows of pictures move slowly", 360)

nbText """
There are also two still pictures of the page. The first has the title, the squares and the line under them. The second is the same page with its list of contents open.
"""

nbFilm "telling_the_forum/home-top.png", "The top of narry's home page on a phone: the title, two lines on what it is, and squares with pictures", "The top of the page.", 300
nbFilm "telling_the_forum/home-long.png", "The same page with the list of its eleven sections open under the squares", "The same, with the contents open.", 300

nbText: """
The forum can show two pictures beside each other, when each is told to take a bit less than half of the width. The long picture is much taller than the other one, so we also cut it in two,
and put the two halves beside each other in one picture:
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
**The snowman.** The film shows a snowman in a valley with mountains and a hut. Their shapes are not kept in a file. A function takes a point in space and says how far the nearest surface is. To find the color of a pixel, the program starts at the place from which we look and walks in the direction of that pixel,
each time as far as the function says is free, until it touches something, whose color the pixel takes. The film starts at noon. The sun goes down until the lights are on in the hut, and then a morning comes. The side quest is [Drawing with distances](../drawing-with-distances/), where you can walk around.
"""
nbFilm "telling_the_forum/snowman.mp4", "A snowman in a snowy valley with mountains and a hut, from noon to the night, and from the morning to noon", "The snowman's day.", 480, true
nbText film("snowman.mp4", "A snowman in a snowy valley, while a day goes by")

nbText: """
**The Mandelbrot set.** The film shows the figure of the side quest [A map of Julia sets](../a-map-of-julia-sets/), used with a finger. The large picture is the Mandelbrot set. Each point of it has a picture of its own, called its Julia set, and the square in the corner shows the one of the point in the middle, where there is a ring.
First the finger moves the large picture, so that the ring goes along the edge of the set, and the Julia set changes. Then the finger stops and the picture comes closer, more than three hundred
thousand times, until a small Mandelbrot set appears inside the large one.
"""
nbFilm "telling_the_forum/atlas.mp4", "The Mandelbrot set moves under a finger while a Julia set changes in a corner, then the picture goes deep into the set until a small copy of it appears", "Along the edge, and then inside.", 444, true
nbText film("atlas.mp4", "A finger moves the Mandelbrot set, the Julia set beside it changes, then the picture goes deep")

nbText: """
## How narry was built

This is the part *How it was built* of the home page, played from the first commit to this announcement. The work was divided into phases, each with a goal, such as linear algebra or the GPU, and each phase into steps. Each square is a step, a yellow one is a side quest, and it
appears at the moment the step was done. A snowflake is a release. The first seven phases end with 0.3.0, on 28 December, and the last one is the polish after it. At the end one phase
is pressed, and its squares fly to the posts of its steps, as they do on the site.
"""
nbFilm "telling_the_forum/built.gif", "Eight phases light up one after the other and fill with colored squares, while the date goes from 23 December to 2 January; then one phase opens and shows its posts", "Four days and some hours to 0.3.0, then the polish.", 420
nbText film("built.gif", "The phases of the work light up one after the other, and fill with squares", 400)

nbText: """
## Two films

Both are programs in Nim. In the first one narry computes what the code on the screen says, and in the second one it computes only the Game of Life, one of the three side quests that the film visits. Near the end of both, the tiles make narry's logo: an array of 2 by 2 with one tile of another color.

### Tiles

Lines of narry are typed, and small tiles show what each line does to the numbers of an array. The post [Arrays as small tiles, a film](../arrays-as-small-tiles/) has the code behind each scene and tells how the film was made.
"""
nbFilm "telling_the_forum/videos/tiles-mountains.mp4", "Lines of narry are typed under a title and small tiles move as they say. A snow crystal grows, four tiles make the mark of narry, and a prompt is typed for an agent", "*Tiles*, 2 minutes, with sound.", 1280

nbText: """
### Side quests

A tile of clay leaves the other three tiles of the logo, visits three side quests and comes home. The post [Side quests in clay, a film](../side-quests-in-clay/) tells how it was made, and shows a second film, which another AI agent made from a written description of ours.
"""
nbFilm "telling_the_forum/videos/clay-mountains.mp4", "Three blue tiles of clay wait while a yellow one visits a snow crystal, the Game of Life and a snowman, comes home and turns purple", "*Side quests*, 31 seconds, with sound.", 1280

nbText: """
## What the forum can show

A post on the forum is written in reStructuredText, and the forum also accepts much of Markdown. We read [its source](https://github.com/nim-lang/nimforum) and gave some posts to the function
that turns them into a page. This is what came out:

| In a post | What a reader sees |
|---|---|
| Links, lists, bold and code as in Markdown | what you expect |
| A picture as in Markdown | an exclamation mark and a link, no picture |
| `.. image::` with the address of a PNG, a JPEG or a GIF | the picture; a GIF moves |
| `.. image::` with the address of an MP4 | a film that starts by itself, without sound, again and again |
| Two `.. image::` with `:width: 48%` | the two pictures beside each other |
| `.. image::` with a line `:target:` and an address | a picture that is a link |
| The address of a YouTube video | a link |

The forum keeps no files: a picture has to be on another site. The ones here are in a repository of their own, [narry-media](https://github.com/pietroppeter/narry-media), so whoever installs narry does not download them.

A GIF is the safe choice
for a short film. An MP4 is much smaller, so it is better for the two longer ones. But we only ran the forum's function on our own machine, and have not tried an MP4 in a real post: the announcement has GIFs and still pictures. An iPhone may not play it inside the page.

We found no post on the forum with a film in it. The ones that announce something with a film, such as [Enu](https://forum.nim-lang.org/t/6858), give a link to YouTube.

In the announcement the two longer films are two still pictures beside each other. Under `.. image::`, a line with `:target:` and the address of the film makes the picture a link, so the film opens alone, with its sound.
"""

nbText: """
## What this changes for narry

Nothing in the library. The site's pages are Nim programs, and they have a new template, `nbFilm`: one line of it shows a GIF, a screenshot or a film that is a file of its own.

## Sources

- The source of the forum: [nim-lang/nimforum](https://github.com/nim-lang/nimforum), its page of help on what can be typed (`public/rst.rst`) and `src/utils.nim`; and the module of Nim that writes the page, [`rstgen`](https://nim-lang.org/docs/rstgen.html).
- For the film of how narry was built, the moment each step was done: the data of the post [The build-up, replayed](../the-build-up-replayed/).
"""

nbSave
