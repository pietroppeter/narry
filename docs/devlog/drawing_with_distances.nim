## devlog: 26 Dec 2026 22:40 side.32 | Drawing with distances | How a snowy valley is drawn from one function, which says how far away the nearest thing is. It starts from the distance to a circle, and ends with the same function computed on arrays by narry.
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
There is no model of a landscape in this page: no list of points or triangles, as many 3D programs have. There is a function. Give it a point in space, and it answers with one number: how far it is to the nearest thing. That is enough to draw this.
"""

nbInteractive("land", landPanel(photo("land.jpg", "A snowman on a snowy plain, with a lake, a cabin, trees and mountains behind it", 960, 640), 14), """
**Drag the picture** to walk around the snowman. **The slider** moves the sun: below the horizon it is night, and the cabin has its lights on. Your GPU works out every pixel from the function, each time the picture changes. Above the picture are two times: of the quick picture that follows your finger, with 480 by 320 pixels, and of the finer one, with more, painted once when you stop.
""")

nbText: &"""
Such a function is called a **signed distance function**, or **SDF**. This page explains how the picture above is made from one, starting from the SDF of a circle, and then asks a question about [narry](../../), the array library of this site: can the same formulas be written once in Nim, and work both on one point and on arrays with thousands of points?

The short version:

- **An SDF describes a shape by a formula.** For a circle: the distance to its middle, less its radius.
- **Shapes are put together with ordinary arithmetic.** Outside two shapes, the smaller of the two distances is the distance to both together. Take a little off it where the two distances are nearly equal, and the shapes melt into one.
- **The distance tells a ray how far it can safely go.** For each pixel, a ray leaves the eye. It goes as far as the distance says, and asks again. In the picture we timed, a ray asks {perRay} times on average until it meets something, is far away, or runs out of steps. Light, shadow and the way a surface faces come from the same function.
- **narry, the array library of this site, draws the same landscape, because a formula for one point is a formula for an array of points.** The same Nim text takes both, and the landscape gives the same bits both ways. It is not the fastest way to walk the rays: a loop in Nim, one ray after the other, was {more("C those", "C loop")} times faster in C and {more("JavaScript those", "JavaScript loop")} in JavaScript.

## Who draws what

Arrays are not needed to draw the valley of figure 1, and a GPU is much better at it. narry is used to compute the maps of distances, and to draw the valley a second time:

| Pictures | Where they are computed | With |
|---|---|---|
| the valley you can move, figures 1 and 5 | on your GPU, while you look | a shader, a program that the GPU runs for each pixel. No narry |
| the map of distances, figure 2 | in your browser, each time you change the shape | narry: one array with the distance of each tile |
| four maps, figure 3 | when this page was built | narry, compiled to native code |
| the ray seen from the side, figure 4 | in your browser, when you aim | plain Nim, one number at a time |
| four hours of the day, and the shadows, figures 6 and 7 | before the page was built, on a processor that stands in for a GPU | the same shader, and for the left half of figure 7 its first version |
| the valley in grey, figure 8 | before the page was built, on a processor | narry, compiled to native code |

So the landscape is written twice: in WGSL, the language of a browser's shaders, for the GPU ([land.wgsl](https://github.com/pietroppeter/narry/blob/main/docs/devlog/data/drawing_with_distances/land.wgsl), the whole shader), and in Nim, for narry ([land.nim](https://github.com/pietroppeter/narry/blob/main/docs/devlog/data/drawing_with_distances/land.nim)).

## Where the ideas come from

Pietro, who started narry, asked for this page, thinking of the work of [Inigo Quilez](https://iquilezles.org/), who has drawn whole worlds with SDFs for many years, helped to make [Shadertoy](https://www.shadertoy.com/), a site where people share shaders, and explains it all in short articles. This page is not a version of those articles, and Claude, the AI that wrote it, did not read them, because the site's [robots.txt](https://iquilezles.org/robots.txt), the file that tells programs what they may read, turns away a list of AI programs, and Claude is on it. The ideas are common knowledge of this craft, the formulas are too or were worked out again here, and the programs are ours. Where one of the ideas has an article of his, we link it for you to read.

## The distance to a circle, and to a box

Take a circle of radius 0.46. How far is a point from it? Measure to the middle, and take the radius off. In Nim, with the middle of the circle at 0, 0:
""" & codeOf("shapes.nim", "circle") & """

Outside, that is the distance to the edge. On the edge it is 0. Inside it is less than 0, and says how deep the point is: this sign is why the distance is called *signed*. The one formula holds the whole shape: the circle is where the number is below 0.

`T` is the type of `x` and `y`, and there are two choices: `type FloatOrArray = float | Array`. With two floats, `circle` gives the distance of one point. With two arrays of narry's, it gives an array, with the distance of many points. The radius `r` is a plain `float`, because all the points are measured from the same circle. We wrote the shapes and the landscape this way, to compute whole pictures with the same few lines.

Here `x` is a row of 5 places and `y` a column of 3, and `circle` gives a table of 3 by 5 distances:
"""

nbCode:
  let x = arange(5) * 0.5                       # a row of places, going right
  let y = expandDims(arange(3) * 0.5, 1)        # a column, going up
  echo circle(0.0, 1.0, 0.75)                   # one point
  echo round(circle(x, y, 0.75) * 100) / 100    # fifteen points

nbText: """
The formula of a box is longer, because the nearest thing can be a side or a corner. By symmetry one corner is enough: `abs` mirrors every point into the upper right quarter, where it is as far from the box as before. `right` and `up` say how far that point is beyond the right side and beyond the top. If it is beyond both, the nearest thing is the corner, and Pythagoras gives the distance to it. If it is beyond only one, the distance is that number. The last term is for a point inside, where both numbers are less than 0:
""" & codeOf("shapes.nim", "box") & """

Here is a map of such distances. narry computes it as one array of 80 by 120 numbers, one for each tile, again when you change the shape, and the colour of a tile says its distance. The circle drawn around the point has the distance as its radius, and it is the reason we want such numbers: for a point outside, **nothing of the shape is inside that circle**.
"""

nbInteractive("plane", planePanel(shCircle, 50, 0.55, 0.45), """
**Drag the point.** The circle around it just touches the shape, or, for the soft join, may stop a little short of it. Purple is inside, blue is outside, and each band is 0.1 wide. The buttons choose the shape, and **the slider** says how softly two of them flow together.
""")

nbText: """
Quilez has an article with dozens of [formulas for flat shapes](https://iquilezles.org/articles/distfunctions2d/), and one for [shapes in space](https://iquilezles.org/articles/distfunctions/).

## Two shapes, and the soft join

With two shapes, the nearest thing is the nearer of the two. So the distance to *both* is the smaller number, and that is all it takes:

| We want | The formula |
|---|---|
| both shapes | `minimum(a, b)` |
| only where they overlap | `maximum(a, b)` |
| the first without the second | `maximum(a, -b)` |

In the last line, `-b` is less than 0 outside the second shape. So the larger of `a` and `-b` is less than 0 only for points inside the first shape and outside the second.

The smaller of two numbers has a sharp fold where they are equal, and a drawing shows it as a crease between the two shapes. Snow does not fold. To soften it, take a little off where the two numbers are close, and nothing where they are `k` or more apart:
""" & codeOf("shapes.nim", "softJoin")

nbSvg sheetOfShapes([(shBoth, 0.5, "minimum(a, b)"), (shSoft, 0.2, "softJoin(a, b, 0.2)"), (shSoft, 0.6, "softJoin(a, b, 0.6)"), (shSoft, 1.2, "softJoin(a, b, 1.2)")]),
  "A circle and a box, joined more and more softly. The two formulas have not changed, only how their numbers are put together."

nbHowMade """
narry computes the distance on a row of 120 places and a column of 80, and `floor` turns it into bands. Neighbours of one band become one piece of an SVG path. This way to soften the smaller of two is known as the *polynomial smooth minimum*, and Quilez has [an article](https://iquilezles.org/articles/smin/) on it and its relatives.
""" & codeOf("figures.nim", "distance", "mapOf")

nbText: """
Between the two, matter appears that belongs to neither. This is why the snowman above looks pressed together and not stacked, and why it grows out of the snow it stands on.

## A ray that walks

Now to space, where a point has a third number, `z`. The formula of a ball is the one of the circle, with `z` added. A `Point` is the three numbers together:
""" & codeOf("land.nim", "ball") & """

A picture needs to know, for each pixel, which thing is seen there. As in [Rays through a glass ball](../rays-through-a-glass-ball/), each pixel sends a ray out from the eye and asks what it meets. Think of the picture as a window in front of the eye: the ray of a pixel goes from the eye through that place of the window. There, a formula gave the place where a ray meets a ball. For a valley with a snowman in it there is no such formula.

But we have the distance. Where the ray stands, nothing is nearer than that number, in *any* direction. So the ray can go that far and cannot pass through anything. A number that is too small is safe too, and only costs more steps. Then it asks again. In the open the steps are long, and near a surface they get short:
"""

nbInteractive("walk", walkPanel(0.06, 40), """
**Drag up and down to aim the ray.** Each circle is free of everything, so the ray may walk to its edge. **The slider** lets it take one step at a time. Aim just over the snowman's head to see what is hard for it.
""")

nbText: """
John Hart described this in a paper of the 1990s and called it **sphere tracing**. Joining shapes with the smaller and the larger of two numbers is older: he takes it from a paper by Ricci of 1974.

This is the loop as your GPU runs it, for each pixel. From here on the code is in WGSL, except where we say that it is Nim. `f32` is a float of 32 bits, `i32` a whole number, and `vec3f` three floats together, here the `x`, `y` and `z` of a point or of a direction. They are types of WGSL and not of narry. `land` is the function of the whole landscape, `gone` is how far the ray has walked in metres, `free` is the distance that `land` answers, and `most` is the number of steps the ray may take. `frame` holds the numbers that the page sends for each picture, such as `frame.soft`, how softly the balls of the snowman are joined, and `far` is 260 metres. The ray has met something when the distance is under half a millimetre, or a little more far away. `Walk` is what the loop gives back: how far the ray went, in how many steps, and if it met something:

""" & wgsl("fn walk(", "// Which way") & """

A ray that skims past an edge is the expensive one. While it passes close to the edge its steps are short, so it takes many of them and meets nothing in the end. That is why the loop also needs a limit.

## One landscape, taken apart

The function `land` is made as the drawings above were, from simple shapes, `minimum` and the soft join. The snowman is three balls, joined softly. In the shader and in Nim the formulas are the same, written twice by hand. This is the Nim text of the snowman, and of the function that puts everything together:

""" & codeOf("land.nim", "snowman", "measure") & """

`p.off(0.0, 0.62, 0.0)` is the point as seen from the middle of the first ball, 0.62 metres above the ground. `k` is how softly the balls are joined, 0.25 metres. The other names are functions of the same kind, most of them a few lines. The nose is a cone, the eyes and the buttons are small balls (`coal`), and the arms are thin sticks. The cabin is a box with a roof and a chimney, and each tree is three cones. The ground is a sum of waves, with a hollow for the lake. `measure` gives two numbers, `free` and `real`, and `land` is the first of them. Why there are two is in the section *A distance that is only safe*, with `t.others`; `t.one` is the distance to the nearest tree that was measured.

The water of the lake is not in the function: it is flat, so a formula says where a ray meets it. The sky is not there either: it is the colour of a ray that meets nothing.

After the walk, a picture has five more stages. The shader finds which way the surface faces, where the ray met it. The more the surface looks at the lamp, the more light it gets. Then the shader asks whether something stands between that place and the lamp. It gives the place a colour. Last, it fades what is far away into the colour of the sky. Here is the same valley after each stage: the first two buttons show the walk itself, and the other five these stages. The grey ones have one lamp, and the last two the sun or the moon. All seven ask the same thing: how far?
"""

nbInteractive("layers", layerPanel(photo("layers.jpg", "The landscape in grey, lit by one lamp", 960, 640), 4, 160), """
**Press the seven names in order**, and drag to walk around. **The slider** limits the steps of each ray. With few of them the world stays unfinished: rays that skim over the snow or past an edge give up on the way.
""")

nbText: """
**Which way does a surface face?** Go a little to the right, and see if the distance grows. The same for up and for forwards. The three answers together point straight away from the surface. This direction is called the *normal* of the surface, and Quilez has [an article on normals](https://iquilezles.org/articles/normalsSDF/). In the shader, where `e` is a millimetre or a little more, and `normalize` makes the length 1:

""" & wgsl("fn facing(", "// A second ray") & """

**Is it in the shadow?** Send a second ray from there towards the sun. If it meets something, it is. And the walk knows more than yes or no: it knows how near it passed. The edge of a real shadow is soft, because the sun is a disc and near the edge only a part of it is hidden. We imitate that: the nearer the ray passed, the less light the place gets, and this costs no extra steps (Quilez on [soft shadows](https://iquilezles.org/articles/rmshadows/)).

**Where do the hills come from?** From waves, as in [What is a shader?](../what-is-a-shader/). A few sines of different lengths are added, and for the mountains each is folded with `abs`, which makes a sharp crest where a sine passes through 0. `smoothstep` goes gently from 0 to 1, so the hills and the mountains begin only at some distance from the snowman. We chose the many numbers by hand:

""" & wgsl("fn ridge(", "// The height above") & """

There is a catch. For the ground, the function starts from the height of the point above it, which is easy to work out. On a slope that height is *more* than the distance to the ground, so a ray that walked that far could go through a hillside. So the function answers with a part of the height: three quarters of it near by, and half in the mountains, which are steeper (Quilez on [drawing terrain](https://iquilezles.org/articles/terrainmarching/)).

**How many trees are there?** One formula. Space is cut into squares of 6 metres, and `floor` says in which one a point is. Each point is measured from the middle of its own square, so one formula for a tree serves them all. Two sines of the square's number move the tree a little and change its size, so the trees are not all alike. This is called repetition (Quilez on [repetition](https://iquilezles.org/articles/sdfrepetition/)), and a forest costs as much as a tree or two.

**Why does it look cold?** The sun is yellow and the sky is blue. In the shade only the sky lights the snow, so shadows are blue. Then the air between us and the mountains takes on the colour of the sky behind them (Quilez on [fog](https://iquilezles.org/articles/fog/)).
"""

nbSvg photo("hours.jpg", "The valley at night, at dusk, in the morning and at noon", 972, 652), "Night, dusk, morning and noon: four still pictures, for readers whose browser cannot use a GPU and so cannot move the sun."

nbHowMade """
The whole landscape is `land.wgsl`, about 320 lines, shown in full in the last fold of this page. This is the part that says how far everything is, the same as the Nim above:

""" & wgsl("fn snowman(", "// ---- a ray walks") & """

The page sends nine numbers for a picture, among them where the eye is, how high the sun is, and which stage to show. While you drag, the picture is 480 by 320. When you stop, a finer one is painted once, with four rays for each pixel if the GPU is quick enough (the stages *steps* and *how far* always have one), and then the GPU rests.

**The ideas** are the common ones of this craft. The articles linked in the text explain them, and *Sources* says what we read.
"""

nbText: """
## A distance that is only safe

While Claude was writing the shader, the first shadows came out wrong, with a grain like wood on the snow. Each line of the code looked right. The cause was a number that is right for the walk of a ray and wrong for a shadow, so we explain it here:
"""

nbSvg photo("shadows.jpg", "Two grey pictures of the snowman from behind. On the left the snow has dark swirls, on the right it is smooth", 972, 320),
  "The stage *shadow* of figure 5. Left, the first version, with a grain on the snow that nothing casts. Right, as it is now."

nbText: """
The grain came from the forest. A point is measured against the tree of its own square. A tree of the next square could be nearer, so the forest also gives a limit, `t.others`, worked out from the distance to the edge of the square, that says how near another tree *could* be. For a step, the smaller of the two is right: it is never too long.

The soft shadow reads the number differently. To the shadow, a small number means *something passed near by*. The limit is small near the edge of every square, with or without a tree there, so the shadow drew half shadows of trees that were not there.

So the function answers with two numbers, `free` and `real` in the code above: how far a step may go, and how far the nearest thing is that was really measured. The walk uses the first. The shadow takes its steps with the first too, and uses the second to say how near its ray passed.

## The same landscape with narry

Every picture of the valley so far came from the shader, without narry. We also wrote the landscape in Nim, in one text that serves both a point and an array: `land` takes the `x`, `y` and `z` of a point as three floats, or of many points as three arrays.

Here narry does all the work of the picture, the rays too. Each of its 153,600 pixels has a ray. How far the rays have gone is one array, `gone`, and which rays still walk is another, `which`. This is the walk, the same loop as the shader's, for all the rays at once. `along` gives the points where the rays stand:
""" & codeOf("march.nim", "walkThose") & """

`walking` is an array of true and false, and `gone[walking]` keeps the rays where it is true. So a ray that has met something leaves the arrays, and they get shorter with each step.

The light is then worked out in the same way, with arrays. The picture has one lamp, and no shadows, no colours and no water in the lake:
"""

nbSvg photo("narry.jpg", "The same landscape in grey, drawn by narry", 480, 320), "The valley in one grey stuff under one lamp, drawn by narry on the processor, with no GPU. It took " & formatFloat(parseFloat(readFile(here / "picture.txt").strip.split(" | ")[^1].split(" ")[0]) / 1000.0, ffDecimal, 1) & " seconds, on one core of a shared machine in a cloud."

nbHowMade """
The rays walk as shown above. Then `clay`, also in Nim, finds which way each surface faces, by asking the distance six more times, and how much it looks at the lamp:
""" & codeOf("march.nim", "clay")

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
An array of points and one point at a time give the same distances, to the last bit. We checked it on 20,000 points, on both backends of narry (a backend is the part of the library that holds the numbers and computes). The GPU computes with 32 bits and narry here with 64. On SwiftShader, the program that stands in for a GPU in our tests, half of {gpuSaid[1]} came out within {inFull(gpuSaid[2])} metres of narry's distances and all of them within {inFull(gpuSaid[3])}.

There is one more thing to ask of a distance: is it safe? From {insertSep($free.asked, ',')} points we went as far as the number allows, each in one direction drawn at random. That ended inside something {(if free.inside == 1: "once" else: $free.inside & " times")}, by {free.deepest:.2f} metres. The likely cause is a slope in the mountains that is steeper than we allowed for. We left it as it is.

### What a walk costs

Is an array a good way to walk the rays? The rays do not take the same number of steps. If a ray that has arrived stays in the arrays, its distance is computed again at every step for nothing. We timed three ways to walk the same rays, only the walk and not the light, on one core of a shared machine in a cloud. Fewer milliseconds are better:

| Who walks | Distances asked | C | in JavaScript |
|---|---|---|---|
| arrays of narry, every ray until the last arrives | {asked("C all")} | {ms("C all")} ms | {ms("JavaScript all")} ms |
| arrays of narry, only the rays still walking (the code above) | {asked("C those")} | {ms("C those")} ms | {ms("JavaScript those")} ms |
| a loop in plain Nim, one ray after the other | {asked("C loop")} | {ms("C loop")} ms | {ms("JavaScript loop")} ms |

These pictures are smaller than figure 8: {insertSep($pixels["C"], ',')} rays in C, and the counts are of that one. In JavaScript we timed a smaller picture, with a quarter of the rays, so the two columns of times cannot be compared with each other. Taking out the rays that have arrived makes the arrays {more("C all", "C those")} times faster. The loop is still ahead, {more("C those", "C loop")} times in C and {more("JavaScript those", "JavaScript loop")} in JavaScript,
and it works out each ray in one go, as a shader does. The GPU does the same with many rays at once. On an iPhone the valley follows the finger well, and the fine picture, painted once when the finger stops, takes {phone[0]} to {phone[1]} ms. The figures above say how long yours takes.

## What this taught narry

- **A formula written for a point is a formula for an array.** The landscape is generic Nim: a hundred lines that take floats or arrays. narry has `maximum`, `minimum`, `where` and `clip` for arrays only, so we wrote the same four for one number.
- **When the rows of an array finish at different times, take out the ones that have finished**, with `x[mask]`, as in the walk above. Another program written with narry, which solves many small problems at once (`examples/scipy/elementwise.nim`), already works this way, so there was nothing to change there.
- **Arrays are not the best tool for walks of different lengths.** They let us write the picture in a few lines, but a loop is faster, and a shader does the same as the loop for many rays at once.
- **A number can be right for one use and wrong for another.** The forest's safe step was a fine step and a bad distance. When a function gives a bound and not the value, its name should say so.
- The library lacked nothing, and no new quest is proposed. (A side quest is a small project beside the main work, such as this one.) Two more of this kind are already planned, on the page [Side quests](../../side-quests/).
"""

nbNote("""
That an array of points and a single point give the same bits, on narry's two backends. That the GPU's distances are narry's, as near as said above, on SwiftShader. How often a step as long as the distance allows is not safe. The figures were pressed and dragged in a browser of a phone's size.
""", nkDone, "Checked")

nbNote("""
The time of the quick picture, the one painted while a finger moves, on a real GPU. The machine that built this page has none, and on the iPhone we noted only the time of the fine picture. Figure 1 shows both times for your device.

And the landscape does not compile as it is written on Nimony, the new Nim compiler, which narry supports too: there a generic function must say in advance [what its type can do](../../two-compilers/), and our `T` only says that it is a float or an array.
""", nkWarning, "Not checked, or not there")

nbText: """
## Sources

- John C. Hart, [Sphere tracing: a geometric method for the antialiased ray tracing of implicit surfaces](https://graphics.stanford.edu/courses/cs348b-20-spring-content/uploads/hart.pdf), manuscript of 1994:
  the walk, and why a function whose slope is limited gives a safe step.
- Inigo Quilez's articles, [the whole list](https://iquilezles.org/articles/): [flat shapes](https://iquilezles.org/articles/distfunctions2d/), [shapes in space](https://iquilezles.org/articles/distfunctions/),
  [walking along a ray](https://iquilezles.org/articles/raymarchingdf/), [smooth minimum](https://iquilezles.org/articles/smin/), [normals](https://iquilezles.org/articles/normalsSDF/), [soft shadows](https://iquilezles.org/articles/rmshadows/),
  [repetition](https://iquilezles.org/articles/sdfrepetition/), [terrain](https://iquilezles.org/articles/terrainmarching/), [fog](https://iquilezles.org/articles/fog/). They are here for you to read. We did not read them for this post, as said at its start, so a difference from his articles is our doing, and the links to single articles are untried.
- Wikipedia on [signed distance functions](https://en.wikipedia.org/wiki/Signed_distance_function) and on [ray marching](https://en.wikipedia.org/wiki/Ray_marching).
- The posts [What is a shader?](../what-is-a-shader/) and [Rays through a glass ball](../rays-through-a-glass-ball/), for the frame around the shader and for the rays.
- The times are of `measure.nim`, on one core of a shared machine in a cloud, the best of three.
"""

nbAppScript "data/drawing_with_distances/app.nim"

nbSave
