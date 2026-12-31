## devlog: 26 Dec 2026 22:40 side.32 | Drawing with distances | A snowy valley to walk around in, with no model of it anywhere: one function that says how far away things are, and rays that walk by it. From a circle up.
## kind: side
import std/[strutils, strformat, os, tables, base64]
import nimib
import narry
import ../blocks
import data/drawing_with_distances/[shapes, figures, check]

nbInit
nb.usePost()

let here = docsDir / "devlog" / "data" / "drawing_with_distances"

proc wgsl(first, after: string): string =
  ## A piece of land.wgsl as a fence, from one text to another.
  let source = readFile(here / "land.wgsl")
  let start = source.find(first)
  let stop = source.find(after, start)
  doAssert start >= 0 and stop > start, "land.wgsl has no such piece: " & first
  "```wgsl\n" & source[start ..< stop].strip & "\n```\n"

proc photo(file, label: string; wide, high: int): string =
  ## A JPEG file as an SVG of its own.
  &"<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 {wide} {high}\" width=\"{wide}\" role=\"img\" aria-label=\"{label}\">" &
    &"<image width=\"{wide}\" height=\"{high}\" href=\"data:image/jpeg;base64,{encode(readFile(here / file))}\"/></svg>"

# times.txt: "C all" and the like, with the milliseconds and the distances asked
var took: Table[string, tuple[ms: float, asked: int]]
var pixels: Table[string, int]
block:
  var built = ""
  for l in lines(here / "times.txt"):
    let p = l.split(" | ")
    case p[0]
    of "built": built = p[1]
    of "picture": pixels[built] = parseInt(p[1]) * parseInt(p[2])
    of "apart": doAssert parseFloat(p[1]) == 0.0 and parseFloat(p[2]) == 0.0
    else: took[built & " " & p[0]] = (parseFloat(p[1]), parseInt(p[2]))
proc ms(what: string): string = wholeNumber(took[what].ms)
proc asked(what: string): string = insertSep($took[what].asked, ',')
proc more(a, b: string): string = formatFloat(took[a].ms / took[b].ms, ffDecimal, 1)
let perRay = (took["C those"].asked + pixels["C"] div 2) div pixels["C"]

nbText: """
There is no model of a landscape in this page. There is a function. Give it a point in space, and it answers with one number: how far it is to the nearest thing. That is enough to draw this.
"""

nbInteractive("land", landPanel(photo("land.jpg", "A snowman on a snowy plain, with a lake, a cabin, trees and mountains behind it", 960, 640), 14), """
**Drag the picture** to walk around the snowman. **The slider** moves the sun: below the horizon it is night, and the cabin has its lights on. Your GPU works out every pixel from the function. Above the picture are two times: of the quick picture that follows your finger, and of the finer one painted once when you stop.
""")

nbText: &"""
The short version:

- **A shape can be a formula that says how far away it is.** For a circle: the distance to its middle, less its radius.
- **Shapes are put together with ordinary arithmetic.** Outside two shapes, the smaller of the two distances is the distance to both together. Take a little off it where the two distances are nearly equal, and the shapes melt into one.
- **The distance tells a ray how far it can safely go.** It takes that step and asks again. In the picture we timed, a ray asks {perRay} times on average until it meets something, is far away, or runs out of steps. Light, shadow and the way a surface faces come from the same function.
- **narry, the array library of this site, draws the same landscape**, because a formula for one point is a formula for a table of points.

Pietro asked for this one, thinking of the work of [Inigo Quilez](https://iquilezles.org/), who has drawn whole worlds like this for many years, helped to make [Shadertoy](https://www.shadertoy.com/), and explains it all in short articles. Where one of the ideas below has an article of his, it is linked. The programs are ours.

## How far is a circle?

Take a circle of radius 0.46. How far is a point from it? Measure to the middle, and take the radius off:
""" & codeOf("shapes.nim", "circle") & """

Outside, that is the distance to the edge. On the edge it is 0. Inside it is less than 0, and says how deep the point is. A formula like this is called a **signed distance**, and it holds the whole shape: the circle is where the number is below 0.

A box takes more thought, and still no picture. By symmetry one corner is enough: `abs` mirrors every point into the upper right quarter, where it is as far from the box as before. `right` and `up` say how far that point is beyond the right side and beyond the top. If it is beyond both, the nearest thing is the corner, and Pythagoras gives the distance to it. If it is beyond only one, the distance is that number. The last term is for a point inside, where both numbers are less than 0:
""" & codeOf("shapes.nim", "box") & """

Here is a map of such distances, computed by narry for every tile. The circle drawn around the point has the distance as its radius, and it is the reason we want such numbers: for a point outside, **nothing of the shape is inside that circle**.
"""

nbInteractive("plane", planePanel(shCircle, 50, 0.55, 0.45), """
**Drag the point.** The circle around it just touches the shape, or, for the soft join, may stop a little short of it. Purple is inside, blue is outside, and each band is 0.1 wide. The buttons choose the shape, and **the slider** says how softly two of them flow together.
""")

nbText: """
narry needs nothing special for the map. `x` is a row, `y` a column, and the same `circle` that takes two numbers takes them:
"""

nbCode:
  let x = arange(5) * 0.5                       # a row of places, going right
  let y = expandDims(arange(3) * 0.5, 1)        # a column, going up
  echo circle(0.0, 1.0, 0.75)
  echo round(circle(x, y, 0.75) * 100) / 100

nbText: """
The article with [the formulas for flat shapes](https://iquilezles.org/articles/distfunctions2d/) has dozens more, and there is one for [shapes in space](https://iquilezles.org/articles/distfunctions/).

## Two shapes, and the soft join

With two shapes, the nearest thing is the nearer of the two. So the distance to *both* is the smaller number, and that is all it takes:

| We want | The formula |
|---|---|
| both shapes | `minimum(a, b)` |
| only where they overlap | `maximum(a, b)` |
| the first without the second | `maximum(a, -b)` |

In the last line, `-b` is less than 0 outside the second shape. So the larger of `a` and `-b` is less than 0 only for points inside the first shape and outside the second.

The smaller of two has a sharp fold where they are equal. Snow does not fold. To soften it, take a little off where the two numbers are close, and nothing where they are `k` or more apart:
""" & codeOf("shapes.nim", "softJoin")

nbSvg sheetOfShapes([(shBoth, 0.5, "minimum(a, b)"), (shSoft, 0.2, "softJoin(a, b, 0.2)"), (shSoft, 0.6, "softJoin(a, b, 0.6)"), (shSoft, 1.2, "softJoin(a, b, 1.2)")]),
  "A circle and a box, joined more and more softly. The two formulas have not changed, only how their numbers are put together."

nbHowMade """
narry computes the distance on a row of 120 places and a column of 80, and `floor` turns it into bands. Neighbours of one band become one piece of an SVG path. This way to soften the smaller of two is known as the *polynomial smooth minimum*, and Quilez has [an article](https://iquilezles.org/articles/smin/) on it and its relatives.
""" & codeOf("figures.nim", "distance", "mapOf")

nbText: """
Between the two, matter appears that belongs to neither. This is why the snowman above looks pressed together and not stacked, and why it grows out of the snow it stands on.

## A ray that walks

Now to space. As in [Rays through a glass ball](../rays-through-a-glass-ball/), each pixel sends a ray out from the eye and asks what it meets. There, a formula gave the place where a ray meets a ball. For a valley with a snowman in it there is no such formula.

But we have the distance. Where the ray stands, nothing is nearer than that number, in *any* direction. So the ray can go that far without looking. Then it asks again. In the open the steps are long, and near a surface they get short:
"""

nbInteractive("walk", walkPanel(0.06, 40), """
**Drag up and down to aim the ray.** Each circle is free of everything, so the ray may walk to its edge. **The slider** lets it take one step at a time. Aim just over the snowman's head to see what is hard for it.
""")

nbText: """
John Hart described this in a paper of the 1990s and called it **sphere tracing**. Joining shapes with the smaller and the larger of two numbers is older: he takes it from a paper by Ricci of 1974. In the shader, the program that the GPU runs for each pixel, it is a loop of a few lines. `land` is the function of the whole landscape, `gone` is how far the ray has walked, `free` is the distance that `land` answers, and `most` is the number of steps the ray may take:

""" & wgsl("fn walk(", "// Which way") & """

A ray that skims past an edge is the expensive one. While it passes close to the edge its steps are short, so it takes many of them and meets nothing in the end. That is why the loop also needs a limit.

## One landscape, taken apart

Here is the same valley, painted in seven stages. All of them ask the same thing: how far?
"""

nbInteractive("layers", layerPanel(photo("layers.jpg", "The landscape in grey, lit by one lamp", 960, 640), 4, 160), """
**Press the seven names in order**, and drag to walk around. **The slider** limits the steps of each ray. With few of them the world stays unfinished: rays that skim over the snow or past an edge give up on the way.
""")

nbText: """
**Which way does a surface face?** Go a little to the right, and see if the distance grows. The same for up and for forwards. The three answers together point straight away from the surface ([the article](https://iquilezles.org/articles/normalsSDF/)):

""" & wgsl("fn facing(", "// A second ray") & """

**Is it in the shadow?** Send a second ray from there towards the sun. If it meets something, it is. And the walk knows more than yes or no: it knows how near it passed. The edge of a real shadow is soft, because the sun is a disc and near the edge only a part of it is hidden. We imitate that: the nearer the ray passed, the less light the place gets, and this costs no extra steps ([the article](https://iquilezles.org/articles/rmshadows/)).

**Where do the hills come from?** From waves, as in [What is a shader?](../what-is-a-shader/). A few sines of different lengths are added, and for the mountains each is folded with `abs`, which makes a sharp crest where a sine passes through 0:

""" & wgsl("fn ridge(", "// The height above") & """

There is a catch. For the ground, the function starts from the height of the point above it, which is easy to work out. On a slope that height is *more* than the distance to the ground, so a ray that walked that far could go through a hillside. So the function answers with a part of the height: three quarters of it near by, and half in the mountains, which are steeper ([more on drawing terrain](https://iquilezles.org/articles/terrainmarching/)).

**How many trees are there?** One formula. Space is cut into squares of 6 metres, and `floor` says in which one a point is. Each point is measured from the middle of its own square, so one formula for a tree serves them all. Two sines of the square's number move the tree a little and change its size, so the trees are not all alike. This is [repetition](https://iquilezles.org/articles/sdfrepetition/), and a forest costs as much as a tree or two.

**Why does it look cold?** The sun is yellow and the sky is blue. In the shade only the sky lights the snow, so shadows are blue. Then [the air](https://iquilezles.org/articles/fog/) between us and the mountains takes on the colour of the sky behind them.
"""

nbSvg photo("hours.jpg", "The valley at night, at dusk, in the morning and at noon", 972, 652), "Night, dusk, morning and noon: four still pictures, for readers whose browser cannot use a GPU and so cannot move the sun."

nbHowMade """
The whole landscape is `land.wgsl`, about 320 lines, shown in full in the last fold of this page. This is the part that says how far everything is:

""" & wgsl("fn snowman(", "// ---- a ray walks") & """

The page sends nine numbers for a picture, among them where the eye is, how high the sun is, and which stage to show. While you drag, the picture is 480 by 320. When you stop, a finer one is painted once, with four rays for each pixel if the GPU is quick enough (the stages *steps* and *how far* always have one), and then the GPU rests.

**The ideas** are the common ones of this craft. The articles linked in the text explain them, and *Sources* says what we read.
"""

nbText: """
## A distance that is only safe

One mistake is worth telling, because nothing about it looked like a mistake in the code. The first shadows had a grain like wood:
"""

nbSvg photo("shadows.jpg", "Two grey pictures of the snowman from behind. On the left the snow has dark swirls, on the right it is smooth", 972, 320),
  "The stage *shadow* of figure 5. Left, the first version, with a grain on the snow that nothing casts. Right, as it is now."

nbText: """
The culprit was the forest. A point is measured against the tree of its own square. A tree of the next square could be nearer, so there is a second number, worked out from the distance to the edge of the square, that says how near another tree *could* be. For a step, the smaller of the two is right: it is never too long.

The soft shadow reads the number differently. To it, a small number means *something passed near by*, and it made half shadow out of trees that were not there.

So the function answers with two numbers: how far a step may go, and how far the nearest thing is that was really measured. The walk uses the first. The shadow takes its steps with the first too, and uses the second to say how near its ray passed.

## The same landscape with narry

A formula does not know if it is given one point or a table of them. We wrote the landscape a second time in Nim, once, and it takes both three floats and three arrays. This is narry's picture, with a table of 153,600 rays walking at the same time:
"""

nbSvg photo("narry.jpg", "The same landscape in grey, drawn by narry", 480, 320), "The valley in one grey stuff under one lamp, drawn by narry with no GPU."

nbHowMade """
All rays ask for their distance at once. Those that have met something are taken out of the table, so it gets shorter with each step:
""" & codeOf("march.nim", "walkThose", "clay")

let free = unsafe()
let same = sameBits()
doAssert same == 0.0
doAssert free.inside < free.asked div 10_000
proc inFull(said: string): string =
  ## "half within 4.1e-6" as 0.000004.
  formatFloat(parseFloat(said.split(' ')[^1]), ffDecimal, 6).strip(chars = {'0'}, leading = false)
let phone = readFile(here / "iphone.txt").strip.splitLines[^1].split("from ")[1].replace(" ms", "").split(" to ")
let gpuSaid = readFile(here / "gpu.txt").strip.split(" | ")

nbText: &"""
The table and the single point agree to the last bit, on both of narry's backends, the parts of the library that hold the numbers and compute. The GPU computes with 32 bits and narry here with 64. On SwiftShader, the program that stands in for a GPU in our tests, half of {gpuSaid[1]} came out within {inFull(gpuSaid[2])} metres of narry's distances and all of them within {inFull(gpuSaid[3])}.

There is one more thing to ask of a distance: is it safe? From {insertSep($free.asked, ',')} points we went as far as the number allows, each in one direction drawn at random. That ended inside something {(if free.inside == 1: "once" else: $free.inside & " times")}, by {free.deepest:.2f} metres. A slope in the mountains can be steeper than we allowed for.

### What a walk costs

The rays do not take the same number of steps, and that is hard on a table: a ray that has arrived keeps its place unless we take it out. These are three ways to walk the same rays; fewer milliseconds are better:

| Who walks | Distances asked | C | in JavaScript |
|---|---|---|---|
| a table, every ray until the last arrives | {asked("C all")} | {ms("C all")} ms | {ms("JavaScript all")} ms |
| a table, only the rays still walking | {asked("C those")} | {ms("C those")} ms | {ms("JavaScript those")} ms |
| a loop, one ray after the other | {asked("C loop")} | {ms("C loop")} ms | {ms("JavaScript loop")} ms |

The picture has {insertSep($pixels["C"], ',')} rays in C, and the counts are of that one. In JavaScript we timed a smaller picture, with a quarter of the rays, so the two columns of times cannot be compared with each other. Taking out the rays that have arrived makes the table {more("C all", "C those")} times faster. The loop is still ahead, {more("C those", "C loop")} times in C and {more("JavaScript those", "JavaScript loop")} in JavaScript,
and it works out each ray in one go, as a shader does. The GPU does the same with many rays at once. On an iPhone the valley follows the finger well, and the fine picture, painted once when the finger stops, takes {phone[0]} to {phone[1]} ms. The figures above say how long yours takes.

## What this taught narry

- **A formula written for a point is a formula for an array.** The landscape is generic Nim: a hundred lines that take floats or arrays. It needed four small functions for one number, with the names narry has for arrays (`maximum`, `minimum`, `where`, `clip`).
- **`x[mask]` is what makes a table bearable when its rows finish at different times.** `mask` is an array of true and false, and `x[mask]` keeps the rows where it is true: here, the rays still walking. That is already how the solver of many small problems in our examples (`examples/scipy/elementwise.nim`) works. Nothing to change.
- **A number can be right for one use and wrong for another.** The forest's safe step was a fine step and a bad distance. When a function gives a bound and not the value, its name should say so.
- The library lacked nothing, and no new quest is proposed. (A side quest is a small project beside the main work, such as this one.) Two more of this kind are already planned, on the page [Side quests](../../side-quests/).
"""

nbNote("""
That a table and a single point give the same bits, on narry's two backends. That the GPU's distances are narry's, as near as said above, on SwiftShader. How often a step of the free distance is not safe. The figures were pressed and dragged in a browser of a phone's size.
""", nkDone, "Checked")

nbNote("""
The time of the quick picture, the one painted while a finger moves, on a real GPU. The machine that built this page has none, and on the iPhone we noted only the time of the fine picture. Figure 1 shows both times for your device.

And the landscape does not compile as it is written on Nimony, the new Nim compiler, which narry supports too: there a generic function must say in advance [what its type can do](../../two-compilers/), and ours takes "a number or a table" without saying more.
""", nkWarning, "Not checked, or not there")

nbText: """
## Sources

- John C. Hart, [Sphere tracing: a geometric method for the antialiased ray tracing of implicit surfaces](https://graphics.stanford.edu/courses/cs348b-20-spring-content/uploads/hart.pdf), manuscript of 1994:
  the walk, and why a function whose slope is limited gives a safe step.
- Inigo Quilez's articles, [the whole list](https://iquilezles.org/articles/): [flat shapes](https://iquilezles.org/articles/distfunctions2d/), [shapes in space](https://iquilezles.org/articles/distfunctions/),
  [walking along a ray](https://iquilezles.org/articles/raymarchingdf/), [smooth minimum](https://iquilezles.org/articles/smin/), [normals](https://iquilezles.org/articles/normalsSDF/), [soft shadows](https://iquilezles.org/articles/rmshadows/),
  [repetition](https://iquilezles.org/articles/sdfrepetition/), [terrain](https://iquilezles.org/articles/terrainmarching/), [fog](https://iquilezles.org/articles/fog/). They are here for you to read. **We did not read them for this post**: his site asks AI programs to stay out, and Claude, which wrote this, is one.
  So the formulas were worked out again here, or are common knowledge, a difference from his articles is our doing, and the links to single articles are untried.
- Wikipedia on [signed distance functions](https://en.wikipedia.org/wiki/Signed_distance_function) and on [ray marching](https://en.wikipedia.org/wiki/Ray_marching).
- The posts [What is a shader?](../what-is-a-shader/) and [Rays through a glass ball](../rays-through-a-glass-ball/), for the frame around the shader and for the rays.
- The times are of `measure.nim`, on one core of a shared machine in a cloud, the best of three.
"""

nbAppScript "data/drawing_with_distances/app.nim"

nbSave
