## devlog: 26 Dec 2026 18:40 side.28 | A 3D town made only with arrays | Hills, houses, paths, lamps and snow, and a finger that turns them all. There is no 3D engine behind this town: each thing you see is made by an operation that an array library has, and the article shows which one.
## kind: side
import std/[json, os, strformat, strutils]
import nimib
import narry except round
import ../blocks
import data/a_town_of_arrays/[town, view, stages, svg, pal, check]

nbInit
nb.usePost()

let here = docsDir / "devlog" / "data" / "a_town_of_arrays"
let speed = parseFile(here / "speed.json")
let t = buildTown(7)
let s = sceneOf(t)
let corners = shape(s.mesh.corners)[0]
let faces = shape(s.mesh.faces)[0]
let furthest = toFloat(max(take(t.walks.time.reshape([-1]), t.homes)))
let nearest = toFloat(min(take(t.walks.time.reshape([-1]), t.homes)))
const sources = [staticRead("data/a_town_of_arrays/land.nim"), staticRead("data/a_town_of_arrays/town.nim"), staticRead("data/a_town_of_arrays/paths.nim"),
                 staticRead("data/a_town_of_arrays/view.nim")].join("\n")
func bare(code: string): string = code.multiReplace((" ", ""), ("\n", ""))
proc shownCode(code: string): string =
  ## The narry of a step, in colours. Each piece must be in the program, whatever its line breaks are.
  for piece in code.split("\n\n"): doAssert piece.bare in sources.bare, "not in the town's program: " & piece
  "<pre><code class=\"nohighlight nim hljs\">" & highlightNim(code.replace("\n\n", "\n")) & "</code></pre>"
proc took(target, what: string): string = formatFloat(speed[target][what].getFloat, ffDecimal, 1)
let targets = block:
  var decided: seq[string]
  var rows = ""
  for line in readFile(here / "targets.txt").strip.splitLines:
    let parts = line.split(" | ")
    decided.add parts[1].strip
    rows.add "| " & parts[0] & " | the same three towns |\n"
  doAssert decided.len == 3 and decided[0] == decided[1] and decided[1] == decided[2]
  rows

nbNote(&"""
- **An array library is enough for a small 3D scene.** narry, our array library for Nim, computes where every corner of this town is, what colour each face has and which face is in front. The browser only fills the polygons.
- **Each thing in the town is an array operation that is useful elsewhere too**: a Fourier transform makes the hills, a weighted draw places the houses, a stack of matrix products turns them, the smallest of eight neighbours, asked for again and again, finds the paths, broadcasting and a sum light the lamps, and a comparison lays the snow.
- **To turn the town is one matrix product**, {corners} corners by a table of 3 by 3, and a sort puts the far faces first. narry needs {took("js", "turn")} ms for it in JavaScript, on a cloud machine; filling the polygons takes longer.
- **Two gaps of the Array API standard**, the list of functions that narry shares with NumPy and other array libraries, **showed up again**: counting into bins, and a border around a table. Nothing changes in `src/`, the library itself.
""", nkDone, "What was found")

nbText: """
## The town

**Drag it sideways to turn it.** Then slide the hour past sunset, and take the snow away.

We wanted to know how far an array library gets in a job that people usually give to a 3D engine, the kind of library that games are made with. So narry computes everything you see, in your browser while you read, on whole arrays and on the processor. We did not write the town a second time with loops, so we cannot say which would be faster.

| What you see | What narry does |
|---|---|
| the hills and the lake | `rfftn` and `irfftn` on a table of random numbers, and a `sort` |
| where the houses and the firs stand | `choice` with weights, a random draw |
| houses that look in different directions | `∙`, the matrix product, one small table for each house |
| the paths | `minimum`, repeated until nothing changes |
| the light of the lamps | broadcasting and `sum` |
| the snow | a comparison with the direction of each face, and `clip` |
| the town when you turn it | `∙` on all the corners at once, and `argsort` |

Plain loops in Nim only go from one family, round or step to the next. The program, as all the code on this page, is written in Nim. It is compiled to JavaScript for this page, and the browser's canvas fills the polygons it is given. The town is made up, and so are the numbers that decide how steep or how snowy it is.
"""

nbInteractive("town", framed(svgOf(seen(s, 0.3), lit(t, s, palette(), 17.3, 1.0), palette(), 17.3, "A small town with a church between a lake and mountains, at dusk")), """
**A town in the snow.** *Another town* gives narry's random numbers another seed, so the mountains, the lake and the houses are others. The same number always gives the same town. The hour runs from noon to nine in the evening, on a short winter day.
""")

nbHowMade """
**1. The town** is built from a seed by `buildTown`, which calls the steps below in order:
""" & codeOf("town.nim", "buildTown") & """

**2. The colours** are worked out again when the hour or the snow changes. Every face has a paint, snow on top of it if it looks up, and light from three places: the sky, the sun or the moon, and the lamps.
""" & codeOf("view.nim", "lit") & """

**3. The drawing** is a list of polygons, painted from the farthest to the nearest. The browser's canvas fills them; where they are and in which order comes from narry (`seen`, in the section *Turning the town*).

**References**: none for the town, which is made up. The colours are in the look of this site, and the houses are drawn from memory of the Alps.
"""

nbText: """
## The same town, one operation at a time

Here is the town again, built in seven steps. **Under each picture is the line of narry that makes what is new in it.** You can turn this one too.
"""

nbInteractive("trades", inWords(shownCode), """
**Seven steps, and the narry in each.** Red paint on the land shows the numbers that the step works with. The lines are copied from the program, and the sections below explain them. In the brackets, `_` is a whole axis, as `:` in NumPy, and `newaxis` is NumPy's.
""")

nbText: """
Each step has a section below, most of them with more of the code. The longer pieces for the firs (`plant` in `town.nim`), the shadows (`shade` in `view.nim`) and the snow (in `lit`, `view.nim`) are at the end of the page, in *Everything else this page was built with*, where the whole program is. The land is a square table of 73 by 73 heights. We call each of these places a *post*, as if a surveyor had driven one into the ground there. It ends up round because, before there are any heights, the posts are moved from a square into a circle, with a formula
Philip Nowell published in 2005: every row and column bends a little, and the four edges become the rim. In the code, `posts` is 73, and `{.raises: ArrayError.}` says that a procedure can fail with an error of narry's:
""" & codeOf("land.nim", "plate") & """

### Hills: a Fourier transform

Take a table of random numbers. It looks like gravel. Now take it apart into waves, as a sound is taken apart into notes: long ones that cross the whole land, short ones that go up and down between two posts. The numbers of the gravel have nothing to do with each other, and then all the waves are about equally strong.
Make each wave weaker the shorter it is, put them together again, and the gravel has become hills.
""" & codeOf("land.nim", "waves") & """

`rfftn` takes apart and `irfftn` puts together. The mountains, the lake (the lowest tenth of the land, which `sort` finds) and the places where firs grow all start here. How fast the waves weaken decides
how rough the land is, and that has a [side quest of its own](../../side-quests/) waiting, *Mountains from noise*. (A side quest is a post beside the main work, often something playful made with narry, like this one.)

### Plots: a draw where good places count more

Where do people build? Where it is flat, dry and near the middle. Each of these is a number for every post, and the wish is their product. Then families arrive one at a time. Each draws a plot by chance, a good one more often than a bad one,
and nobody may build on a neighbour's. In the code, `steepness` is how much the land climbs around each post, `away` is how far every post is from one of them, and `soften` mixes each number with the ones around it, so that the shore is a little wider than the lake:
""" & codeOf("town.nim", "settle") & """

`choice` with weights is how statisticians draw a sample in which not everyone is equally likely. Here it is what keeps the town from looking planned.

### Houses: one matrix product turns them all

There are five patterns of a house, each drawn once around its own middle: a table of corners, three numbers each. To build one, make it larger or smaller, turn it, and carry it to its plot. Turning is a matrix product. Here is
a post at the east side of a house, turned a quarter to the left:
"""

nbCode:
  let quarter = asarray([[0.0, 1.0], [-1.0, 0.0]])
  echo asarray([1.0, 0.0]) ∙ quarter       # what was in the east is in the north
  echo asarray([[1.0, 0.0], [0.0, 1.0], [2.0, 3.0]]) ∙ quarter

nbText: """
Each row of the table says where one direction goes: east becomes north, north becomes west. Every other corner is a mixture of the two, so it follows. That is all a matrix product is here, and a whole house goes through it in one step.

So does a whole street. The turns of all the houses are a stack of small tables, one for each house, and narry multiplies stack by stack:
""" & codeOf("town.nim", "copies") & &"""

The {t.trees.size.size} firs and the {t.lamps.size.size} lamps go through the same procedure. Robots, satellites and characters in a game are turned this way too; SciPy keeps it in
[`Rotation`](https://docs.scipy.org/doc/scipy/reference/generated/scipy.spatial.transform.Rotation.html).

### Paths: the smallest of eight neighbours, again and again

On Sunday everyone goes to church, and takes the way that costs least: short, not steep, and not across the lake or through a neighbour's house. Where many people pass, the snow is worn. That is how the paths of this town are made. Nobody drew them.

The trick is to ask the question from the other end. The church is 0 minutes from the church. Everybody else asks their eight neighbours: how long is it from you, and how long from me to you? They keep the best answer, and ask again. At first nobody but the church knows an answer, so the others start with a very long time, 99 in this small example:
"""

nbCode:
  # five houses in a row, the church first, and the minutes between one and the next
  let far = 99.0
  let gap = asarray([4.0, 1.0, 5.0, 2.0])
  var time = asarray([0.0, far, far, far, far])
  for round in 1 .. 4:
    let throughLeft = concat([asarray([far]), time[0 .. ^2] + gap])
    time = minimum(time, throughLeft)
    echo time

nbText: &"""
The news travels one house further each round. On the land all {posts * posts} posts ask at once, and after {t.walks.rounds} rounds nobody finds anything better. `neighbour(a, k)` gives each post the number of the post next to it in direction `k`, and infinity past the edge of the land. `downs` and `acrosses` hold the eight directions. The 40, 5 and 6 say
how much dearer a climb, the lake and the ground of a house make a step. They are this program's own numbers, and we wrote down no source for them:
""" & codeOf("paths.nim", "walks") & &"""

Now everybody knows which neighbour to step to, and `take` moves all the walkers together, one step at a time. The house farthest away on foot takes {formatFloat(furthest / nearest, ffDecimal, 1)} times as long as the nearest one.
""" & codeOf("paths.nim", "tread") & """

Phones that show the way, and games whose characters walk around a wall, solve this problem. The method is Bellman and Ford's, which SciPy has as
[`bellman_ford`](https://docs.scipy.org/doc/scipy/reference/generated/scipy.sparse.csgraph.bellman_ford.html), and scikit-image finds the cheapest way [through a picture](https://scikit-image.org/docs/stable/api/skimage.graph.html).

Our walkers ignore each other. Real ones prefer to step where others have stepped, and in 1997 Dirk Helbing, Joachim Keltsch and Péter Molnár built a model on that habit, in which trails like those of real parks grow by themselves.

### Firs and flat ground: another draw, and `argmin`

Firs like slopes, company, and distance from doorsteps. *Company* is a second random table, made of waves as the hills are. Where it is high, a fir is more likely to be drawn, and high places lie together, so the firs do too. The draw is `choice` again, 190 places at once.

One step is not in the figure. Once the plots are drawn, and before the houses stand and the paths are found, the program makes the land flat under every house. For that each post must know which house it is nearest to. The program computes how far every post is from the plot of every house, the church included, and `argmin` picks the nearest one for each post. `rise` goes smoothly from 0 to 1, so the flat place runs out gently into the land around it:
""" & codeOf("town.nim", "levelled") & """

Every place assigned to its nearest centre is also a step of k-means, one of the best known ways to [find groups in a table](https://scikit-learn.org/stable/modules/clustering.html#k-means).

### Lamps: every face against every lamp, added up

There is a lamp at the busiest place on the paths, then at the next busiest that is not yet near a lamp. The town is made of *faces* with four corners, such as a tile of the ground or a wall of a house. How bright is a tile? Every lamp gives it light, less the farther it is: twice as far, a quarter. So put every face beside every lamp, and add up:
""" & codeOf("view.nim", "glowing") & """

This is broadcasting: a column of places against a row of lamps gives a table of all pairs, and nobody writes a loop. The pull of stars on each other and the sound of many loudspeakers in a room are sums of the same shape. (The lamps have no shadows. That
would be a longer story.)

The sun does have shadows. For each post the program follows the ray of light back towards the sun, one step at a time. If the land, a building or a fir there stands higher than the ray, the post is in the shadow.

### Snow: what looks up turns white

Every face has a direction it looks in. Snow stays on a roof, slides off a wall, and does not stay long on a cliff. So the amount of snow is a comparison with how much the face looks up. The height of the face counts a little too, because it is colder up there: slide the snow in the first figure slowly, and it begins on
the mountains.

## Turning the town: one matrix product

The seven steps make the town. In the end it is two tables: one of corners, three numbers each, and one of faces, which says for each face which four corners it has. Four neighbouring posts of the land are a face, and so is each wall and each side of a roof. `joined` in `town.nim` puts the faces of the land, the houses, the firs and the lamps one after another.

One more step shows the town to you. A finger on the picture gives an angle, and the angle gives a table: one turn around the town, one turn down towards it, multiplied into a single table of 3 by 3. The town's own `eye(0.7, 0.52)` makes that table, for somebody who has gone 0.7 radians around the town and looks down at it at an angle of 0.52. narry's `eye(3)` is the same as NumPy's:
"""

nbCode:
  let table = eye(0.7, 0.52)
  echo narry.round(table * 100.0) / 100.0
  echo all(abs(table ∙ table.T - eye(3)) < 1e-12)

nbText: &"""
The last line says that the table times its own transpose, which is the table flipped over its diagonal, is the table that changes nothing. Each number in that product is one row of the table times another. A row times itself gives 1, so the direction it stands for keeps its length. Two different rows give 0, so their directions stay at right angles. That is what makes it a turn: no house gets longer or crooked on the way.

All {corners} corners go through this table at once. Dividing by how far away they are makes far things small, which is all there is to perspective. `argsort` puts the faces in order, the far ones first, so that near
things are painted over them, and then the faces that look away from you are dropped:
""" & codeOf("view.nim", "seen") & &"""

This runs again for every step of your finger, the sorting too, because other faces are near then. There is no 3D library here, only narry and the browser's plain canvas. A library such as three.js would hand the same table to the graphics card, which is made to turn corners and paint faces, and could give the lamps their shadows.

This is how long each part takes when Nim compiles the program to C, and to JavaScript:

| | build a town | light it | turn it |
|---|---:|---:|---:|
| C | {took("c", "build")} ms | {took("c", "light")} ms | {took("c", "turn")} ms |
| JavaScript | {took("js", "build")} ms | {took("js", "light")} ms | {took("js", "turn")} ms |

Measured on {speed["machine"].getStr}, JavaScript in Node {speed["node"].getStr}, without the drawing itself. Filling the polygons on the canvas comes on top, {toInts(seen(s, 0.3).order).len} of them at the angle the first figure starts with, once the faces that look away are dropped: a whole step of a turn took about 37 ms in a Chromium without a graphics card, so most of the time is paint.

## Is it right?

We usually check narry by comparing its answers with NumPy's. NumPy has no town to compare this one with, but some things must hold in every town: no house in the lake, no two on one plot, everybody reaches the church, each step comes nearer to it, and turning changes no length. `check.nim` runs again when this page is built:
"""

nbCode:
  for number in 7 .. 9: echo checkTown(number)

nbText: &"""
The three ways to compile the program, to C, to JavaScript, and with Nimony, the new Nim compiler, also agree on where the church stands, where the first people settled and how many posts are in the lake:

| target | |
|---|---|
{targets}

**Not checked**: the figures were pressed in a desktop Chromium at the size of a phone, not on a phone.

## What this taught narry

Nothing changes in `src/`. The town used waves, random draws, stacks of matrices, brackets with arrays, sorting and reductions together, and nothing gave a wrong answer.

1. **Counting into bins is missing, again.** Two walkers on one post must count twice, and `passed[places] += 1` counts them once, as in NumPy: it reads the numbers at all the places, adds 1 to each, and writes them back, so the second walker writes the same number as the first. NumPy has `add.at` and `bincount` for this; the standard has neither. `uniqueCounts` is the way around, a sort for every
   step. We added this town to the item on the page [Upstream debt](../../upstream/), our list of what other projects could take from narry or add.
2. **A border around a table is missing, again.** The walkers and the shadows both look over the edge of the land, and both write the land into a larger table first (`wide` in `neighbour` and in `shade`), which NumPy's `pad` does in one call. The item about borders on that page names this town now too.
3. **Size 0 is a good way to hide something.** In the figure with the seven steps, the things of a step that has not come yet are there already, at size 0. No list changes its length, so the code that puts the town together needs no special case for a town without lamps.
4. **An object filled in step by step does not compile on Nimony**, where an array that is not there yet is an error. The first version of `buildTown` handed a half-empty town from step to step. Now each step gives back what it made, and the program reads better.

### Whose hand builds the town?

Pietro, who started this project, looked at the first pictures and thought of [Townscaper](https://www.townscapergame.com/), Oskar Stålberg's toy, first released in 2020. It is a good comparison, because it works the other way round. Here the program decides everything, and the reader looks at it from all sides. There the player adds
or removes a block and picks its colour, and the program finds the roofs, gardens and stairs that fit it to its neighbours.

[Tommy Thompson's account](https://www.gamedeveloper.com/game-platforms/how-townscaper-works-a-story-four-games-in-the-making), with an interview of Stålberg, says how. Three ideas from his earlier work come together:

- **The ground is a grid that is not square.** A grid of hexagons is cut into shapes of four sides, those are cut again, and some of the points are moved. So the streets bend, as old streets do.
- **A rule says which pieces may stand beside each other.** The method is called wave function collapse. At first every place could hold any piece, and each piece that is placed rules out others around it, as a number does in a sudoku.
- **A piece is a corner of a building**, not a whole block. The places of such a grid differ in shape, and it is easier to put corners together so that they fit one.

The second idea is array work too. For each place, a row of true and false says which pieces are still possible, and the news of a choice spreads from neighbour to neighbour, as the walk to church did above. Townscaper does it again at every press, so a large town takes
longer to finish its details. And when no piece fits, it says nothing and carries on: Stålberg's example is steel supports that hang loose, not properly connected to anything.

So the one side quest proposed here is **A town that grows under a finger**, which the reader builds by pressing.

## Sources

- Chamberlain Fong, [*Analytical Methods for Squaring the Disc*](https://arxiv.org/abs/1509.06344), 2014: Philip Nowell's mapping of 2005, which makes the land round (section 6). Nowell's own post was not read.
- Dirk Helbing, Joachim Keltsch and Péter Molnár, [*Modelling the evolution of human trail systems*](https://arxiv.org/abs/cond-mat/9805158), Nature 388 (1997).
- Tommy Thompson, [*How Townscaper Works: A Story Four Games in the Making*](https://www.gamedeveloper.com/game-platforms/how-townscaper-works-a-story-four-games-in-the-making), Game Developer, 6 April 2022, with an interview of Oskar Stålberg.
- The documentation of [SciPy](https://docs.scipy.org/doc/scipy/), [scikit-learn](https://scikit-learn.org/stable/) and [scikit-image](https://scikit-image.org/), for the pages linked in the text.
- This repository: [Fourier transforms](../fourier-transforms/), [The same random numbers](../the-same-random-numbers/) and [A write that is not lost](../a-write-that-is-not-lost/), whose functions the steps use.
"""

nbAppScript "data/a_town_of_arrays/app.nim"

nbSave
