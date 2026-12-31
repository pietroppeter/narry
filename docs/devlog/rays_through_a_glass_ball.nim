## devlog: 26 Dec 2026 19:00 side.29 | Rays through a glass ball | A small ray tracer written with narry, and a ball of glass to go around with a finger. Why it turns the world upside down, how a ball that is not there found two mistakes, and what whole tables of rays cost beside a loop.
## kind: side
import std/[strutils, strformat, math, tables]
import nimib
import tabelline, tabelline/nimib
import ../blocks
import narry
import data/rays_through_a_glass_ball/[tracer, check, app, photo]
import data/what_does_a_plus_b_times_c_cost/chart

nbInit
nb.usePost()
nb.builtWith("docs/devlog/data/what_does_a_plus_b_times_c_cost/chart.nim", "The bar chart, from the post What does a + b * c cost?")
nb.builtWith("docs/devlog/data/where_a_fit_spends_its_time/watch.nim", "The backend that holds a stopwatch, from the post Where a fit spends its time.")

let here = docsDir / "devlog" / "data" / "rays_through_a_glass_ball"

# ---- What was measured: times-*.txt, where.txt, profile.txt

proc timesOf(files: varargs[string]): Table[string, float] =
  ## The better time of the files for each thing timed, in milliseconds. A key is what computed, how it was built, the dtype, the way and the rows of
  ## the picture. Only pictures traced in one go: the strips are read by `strips`.
  for file in files:
    var built = ""
    for line in readFile(here / file).splitLines:
      let p = line.split(" | ")
      if p[0] == "built": built = p[1]
      if p.len < 6: continue
      let rows = parseInt(p[3])
      if p[4] != "1" and parseInt(p[4]) != rows * rows * 4 div 3: continue
      let way = if p[4] == "1": p[2] else: p[2].split(", ")[1]
      let key = [built, p[0], p[1], way, p[3]].join("|")
      result[key] = min(result.getOrDefault(key, Inf), parseFloat(p[5]))
let mac = timesOf("times-mac.txt")
let cloud = timesOf("times-cloud-1.txt", "times-cloud-2.txt")
proc loop(m: Table[string, float]; rows: int; cores = "one core"): float = m["cpu|a loop for each ray|float64|" & cores & "|" & $rows]
proc tables0(m: Table[string, float]; built, backend: string; rows: int; dtype = "float32"; way = "onlyThose"): float =
  m[[built, backend, dtype, way, $rows].join("|")]
proc ms(x: float): string = (if x < 9.95: formatFloat(x, ffDecimal, 1) else: wholeNumber(x))
proc times(x: float): string = formatFloat(x, ffDecimal, 1)

let whole = readFile(here / "where.txt").splitLines[0].split(" | ")
let requests = parseInt(whole[1])
let numbers = parseInt(whole[3])
let nanoseconds = parseFloat(whole[2]) * 1e6 / float(numbers)      # for each number, on average
const rays240 = 240 * 320
let perRay = float(numbers) / rays240

let jsBuilt = block:
  var name = ""
  for key in cloud.keys:
    if key.startsWith("javascript"): name = key.split("|")[0]
  name
let jsLoop = cloud[jsBuilt & "|a loop for each ray|float64|one core|240"]
let jsTables = cloud.tables0(jsBuilt, "bkCpu", 240, "float64")

proc turned(m: Table[string, float]): string =
  ## How many times as long narry's backend takes with a row for each ray, in `float32`: the least and the most over the sizes.
  var ratios: seq[float]
  for rows in [120, 240, 480, 960]: ratios.add m.tables0("cpu-row", "bkCpu", rows) / m.tables0("cpu", "bkCpu", rows)
  times(min(ratios)) & " to " & times(max(ratios))

# what the text says of them
doAssert nanoseconds < 0.7      # "well under a nanosecond"
doAssert jsLoop > 1.5 * jsTables
doAssert mac.tables0("cpu", "bkCpu", 960) < mac.tables0("gpu", "bkGpu", 960)
doAssert cloud.tables0("arraymancer4", "bkArraymancer", 960) < cloud.tables0("cpu", "bkCpu", 960)
for line in readFile(here / "targets.txt").strip.splitLines: doAssert "failed" notin line, line

nbText: """
Hold a ball of glass in front of your eyes and the room behind it hangs upside down. To draw that on a computer, follow the light: for every point of the picture, ask along which line the light came, and bend that line where it meets the glass. This is
**ray tracing**. The figure below does it in your browser, with narry, our array library for Nim, which gives NumPy's answers. Each of its rays is a column of one table.
"""

nbInteractive("look", lookPanel(photo("ball.jpg", "A ball of glass over a chequered floor. In it the floor is above and the sky below", 640, 480)), """
**Drag the picture** to walk around the ball. **The slider** says how much the ball bends light, and the buttons put it where water, glass and diamond are. A ball of *air* bends nothing and is gone: only its shadow stays. While you move, the picture is made of 4,800 rays; when you stop, a finer one is drawn over
it, strip by strip.
""")

nbText: &"""
What came out of it:

- **The tracer is about 150 lines, nearly all formulas**, with no loop over rays. It runs unchanged when it is compiled with Nim 2, with Nimony, the new Nim compiler, or to JavaScript for a browser. It also runs on four of narry's backends, one of them on a GPU. A backend is the part of narry that holds the numbers and computes. The figure above is this program compiled to JavaScript, on the backend that computes on your device's processor, not on its GPU. The still pictures of the ball further down were traced beforehand, by the same program.
- **A ball that bends nothing must be invisible.** Asking for that found two mistakes that a comparison between two programs had not.
- **Whole tables are not the fast way to trace rays on a processor.** With whole tables, the program does each step of the arithmetic for all the rays before the next step. A plain loop, which finishes one ray before the next, is about {times(mac.tables0("cpu", "bkCpu", 960) / mac.loop(960))} times faster on a Mac. In a browser the tables are faster, because there the loop spends most of its time copying small objects.
- **Of the backends, narry's own was the fastest at this on the Mac**, on one core, ahead of the Mac's GPU and of Arraymancer, an array library for Nim that narry can compute with.

The idea is from Mamy Ratsimbazafy, the author of Arraymancer. In 2020 Mamy wrote [Trace of Radiance](https://github.com/mratsim/trace-of-radiance), a ray tracer in Nim after Peter Shirley's book *Ray Tracing in One Weekend*, and told [the Nim forum](https://forum.nim-lang.org/t/6367)
about it. It is a serious one: light is scattered at random, up to 50 times, and the work is spread over all the cores. Ours is a small toy beside it.

## A table of rays

Real light leaves the sun, bounces off things, and a very small part of it enters the eye. Following all of it would waste nearly all the work. A ray tracer goes **backwards**: it sends a line from the eye through each pixel of the picture, and asks what
that line meets. Light takes the same path in both directions, so the answer is the same.

A ray is then six numbers: where it starts (x, y, z) and which way it goes (x, y, z again). The usual program has a type for a ray and a loop over the pixels. Here all the rays of the picture are two tables, of 3 rows and one column for each ray. `eye` makes them, for a picture of 240 rows and 320 columns:
"""

nbCode:
  let one = scene()
  let rays = eye(camera(), one, 240, 320, zeros([1]), 0, 240)
  echo rays.start.shape, " ", rays.way.shape
  echo round(rays.way[_, 0 .. 2] * 1000) / 1000

nbText: """
The last lines are the directions of the first three rays, at the top left of the picture (`_` is NumPy's `:`, and `0 .. 2` includes the 2). The array `zeros([1])` is there only for its dtype and its backend, which the new tables take, and `0, 240` are the rows of the picture to make rays for. For each pixel,
`eye` starts from the direction straight ahead, adds how far the middle of the pixel lies to the right and upwards, and makes the result one long.

Every question about a ray becomes a formula on the tables. The first one: how far away is a ball?

A line passes a ball at some smallest distance from its centre. If that is more than the radius, it misses. Otherwise Pythagoras says how much of the line is inside, and half of that, taken back from the nearest point, is where the line goes in.
""" & codeOf("tracer.nim", "distance") & """

`dot` multiplies two tables and adds up each column, so it gives one number for each ray. The `maximum` keeps the square root away from negative numbers, for the rays that miss, and `where` then puts `never`, a very large number, in their place. There is no `if`: all rays go through all the
arithmetic, and the choice comes last. A meeting nearer than `tiny`, 0.001, does not count, because that ray has only just left the surface of the ball. `centre` takes `rays.start` for its dtype and its backend, and `{.raises: ArrayError.}` says how the procedure can fail.

The colours of the floor, of the painted balls and of the sky are more of the same, in the procedure `colours`. It computes the distance to the floor and to each painted ball, and with `where` keeps the nearest for each ray. From the points found there, a second table of rays goes towards the sun: where one of them meets a painted ball, the point is in shadow.
Last comes the haze: the farther a thing is from the middle of the scene, the more its colour is mixed with that of the sky. The code is in the fold *How this picture was made*, further down.

## The bend

Light is slower in glass than in air. Where it goes in at a slant it changes direction, towards the inside of the glass. How much is one number for each material, its **refractive index**: 1 for air, about 1.33 for water, 1.5 for common glass, 2.42 for diamond. The rule is Snell's:
"""

nbMath("\\sin(\\text{angle inside}) = \\frac{\\sin(\\text{angle outside})}{n}", "Both angles are measured from the line that stands straight up on the surface, and *n* is the index.")

nbText: """
A ball bends light twice, on the way in and on the way out, both times towards its axis, the line through its centre along which the light travels. This is the ball cut in half, with light from the top of a tree and from its foot:
"""

nbInteractive("bend", bendPanel(150), """
**The slider** is the same as above: the more the ball bends light, the closer to it the rays meet. The tree is far away on the left, so the light from its top (purple) arrives as rays side by side, and so does the light from its foot (blue). After the ball each bundle comes together in a point. The two points have changed places: that is the picture upside down.
The eye is on the right, beyond the points.
""")

nbText: &"""
Straight through the middle nothing bends, so the ray from the top of the tree goes on downwards, and the one from the foot goes on upwards. The ball bends the other rays from the top so that they cross the first of these two at one point, or close to it, and the other rays from the foot do the same with the second. So behind the ball there is a small picture of the tree on its head, hanging in the air, and that is what we look at.

How far behind? Optics books have a formula for rays near the axis: `n / (2 (n - 1))` radii from the middle. For glass that is 1.5, half a radius outside the ball. The tracer does not use this formula: it only follows the rays. So we can check one against the other. `focus` traces a ray very near the axis and says where it crosses the axis:
"""

nbCode:
  for index in [1.33, 1.5, 1.8]:
    echo index, ": traced ", round(focus(index) * 10000) / 10000, ", formula ", round(index / (2 * (index - 1)) * 10000) / 10000

nbText: """
The formula is only for rays near the axis. Those that go in near the rim cross it sooner, as the figure shows, and this is why the picture in a glass ball is smeared at its edge.

The whole meeting of light and glass is one procedure, for all the rays at once:
""" & codeOf("tracer.nim", "meet") & """

There is a shortcut in it that only a ball allows. Inside a ball a ray meets the surface at the same angle every time, because a straight line through a ball makes the same angle with the surface at both its ends, and a mirrored ray leaves the surface at the angle at which it came. So the angles are computed once, and each further bounce only repeats the four lines of the loop at the end.

## A part of the light is mirrored

At the surface not all the light goes in. A part is mirrored, and the more slanted the ray, the larger that part: a window is clear when you look straight at it and a mirror from the side. Augustin-Jean Fresnel found the formula two hundred years ago, and it is the four lines of `meet` from `across` to
`share`. Light that is inside meets the surface again on its way out, and again a part is turned back. These pictures show each part of the light alone, for the ball above:
"""

nbSvg(photo("parts.jpg", "Four pictures of the ball: a faint mirrored sky, the world upside down, a very faint third one, and the sum", 1292, 972), """
Top left, what is mirrored on the outside: the sky and the floor in front of the ball, bright only at the rim. Top right, what comes straight through, which is nearly everything. Bottom left, what bounced once inside before it came out, with the little that would bounce again. Bottom right, the three together.
""")

block:
  let straight = ((1.0 - 1.5) / (1.0 + 1.5)) ^ 2
  nbText: &"""
Straight on, glass mirrors {wholeNumber(straight * 100)}% of the light, and at the rim all of it. The tracer follows the light through one bounce inside the ball. After it a small part would bounce again, and the program lets that part out too, so that no light is lost. This is the code:
""" & codeOf("tracer.nim", "seenInGlass") & """

The procedure `trace` puts the picture together. It computes the colours of all the rays as if the glass were not there. Then a mask, one bool for each ray, picks the columns of the rays that meet the glass before anything else. `seenInGlass` computes the colours of those, and `result[_, mask] = seen` writes them over the first ones.
"""

nbText: "With another index the same ball is made of something else:"

nbSvg(photo("stuffs.jpg", "The ball with four indices: gone, a large soft picture, the picture of glass, and a small one with a bright rim", 1292, 972), """
Top left 1.0, no ball at all, only a shadow. Top right 1.33, a ball of water. Bottom left 1.5, glass. Bottom right 2.42, diamond, which mirrors much more: 17% straight on. In all but the first, the floor is at the top.
""")

nbHowMade """
**1.** `eye` makes a ray for each pixel (or nine, to soften the edges), `trace` finds their colours, and `picture` puts them in rows and columns:
""" & codeOf("tracer.nim", "eye", "trace", "picture") & """

**2.** What a ray sees in the world without the glass:
""" & codeOf("tracer.nim", "colours", "sky", "shadow") & """

**3.** `pictures.nim` traced the still pictures and `pictures.sh` saved them as JPEG files. The two figures you can touch run the same `tracer.nim`, compiled to JavaScript.

The shadow of the ball is not right, and is not meant to be: glass gathers the sun into a bright spot, and here it only dims it. Following the light backwards cannot find that spot without much more work.

**The idea** is from [Ray Tracing in One Weekend](https://raytracing.github.io/books/RayTracingInOneWeekend.html) by Peter Shirley, Trevor David Black and Steve Hollasch. The formulas are the common ones, and no code was taken.
"""

nbText: """
## The ball that is not there

How do you know that a picture like this is right? It looks right, but so does one with a small mistake.

The first check was a second program: the same tracer with a loop for each ray and no array, in `plain.nim`. Pixel by pixel, the two agreed to the thirteenth digit. That proves that the tables do what the loop does. It proves nothing about what both got wrong, because the same head wrote both.

So we asked for something that must be true whoever writes the program. **A ball with index 1 bends nothing, so nobody can see it.** The picture with it must be the picture without it, from every side. It was not:
"""

nbSvg(photo("mistake.jpg", "Two pictures. On the left the top of the small purple ball is cut off, on the right it is whole", 1292, 480), """
A ball of glass with index 1, which should not show. Left, the first version: the invisible ball has bitten the top off the small purple one. Right, as it is now.
""")

nbText: """
Two mistakes, in both programs:

- **The glass was drawn over what stood before it.** The program asked if a ray meets the glass, and never if it meets something else sooner. From the front, where we had always looked, nothing stands before the glass.
- **The haze started again behind the glass.** Far things fade into the sky, and how much they fade depended on how far the ray had gone. But behind the glass a new ray begins, and its distance started again from zero, so the world seen through the ball was a little too clear. Now the haze depends on how far a thing is from the middle of the scene, whichever ray meets it.

*Ray Tracing in One Weekend* tells of similar trouble. The first glass balls of that book came out wrong too, and it says how one could tell from the picture: "The world should be flipped upside down and no weird black stuff."

A third thing would have shown in the same way, had we made it. How much light is mirrored has two formulas in use, a long one by Fresnel and a short one by Christophe Schlick. This is what each says for a ball with index 1, looked at straight, at a slant, and near the rim:
"""

nbCode:
  let steep = asarray([1.0, 0.5, 0.1])                 # how squarely the ray meets the surface
  let n = 1.0
  let inside = sqrt(1.0 - (1.0 - steep * steep) / (n * n))
  let across = (steep - n * inside) / (steep + n * inside)
  let upright = (n * steep - inside) / (n * steep + inside)
  echo "Fresnel: ", round((across * across + upright * upright) / 2 * 100) / 100
  let r0 = ((1 - n) / (1 + n)) ^ 2
  echo "Schlick: ", round((r0 + (1 - r0) * (1.0 - steep) ^ 5) * 100) / 100

nbText: """
Many programs, the book's too, use the short one, and it is close for glass. But with index 1 it still mirrors more than half of the light near the rim, so the ball that is not there would have a shiny edge. That is why the tracer has the long one.

These are the checks, run while this page was built. In the first line, *the loops* are the second program, and small pictures made with tables are compared with its picture. In the second, *a direction one long* means that every direction keeps length 1, and *the way back* that a ray sent back comes out where the first one went in:
"""

nbCode:
  for line in checkTracer(): echo "- ", line

nbText: &"""
They passed the same way in JavaScript and on Nimony.

## What a table of rays costs

Now the same picture is timed two ways: with whole tables, on narry's own backend, on Arraymancer and on a GPU, and with the plain loop. This is one picture of 960 by 1,280, more than a million rays, on one of the Macs that GitHub lends for tests:
"""

nbSvg(barChart(@[
    Bar(name: "a loop for each ray, four threads", value: mac.loop(960, "four threads"), colour: 0),
    Bar(name: "a loop for each ray, one core", value: mac.loop(960), colour: 0),
    Bar(name: "tables, narry's own backend, one core", value: mac.tables0("cpu", "bkCpu", 960), colour: 1),
    Bar(name: "tables, the Mac's GPU", value: mac.tables0("gpu", "bkGpu", 960), colour: 2),
    Bar(name: "tables, Arraymancer, one core", value: mac.tables0("arraymancer", "bkArraymancer", 960), colour: 2)],
  "milliseconds for a picture, less is better", "Times of one picture: the loop is fastest, then narry's own backend, the GPU, Arraymancer"),
  "One picture of 1,228,800 rays on a virtual Apple M1. The tables are in `float32`, the loop in `float64`.")

nbText: """
On our Linux machine the loop is the fastest too. The rows that begin with *the same* are the tables on narry's own backend with one thing changed, and the text under the table says why each matters:
"""

block:
  type Row = object
    what, small, large: string
  proc row(what: string; f: proc (rows: int): float): Row = Row(what: what, small: ms(f(240)), large: ms(f(480)))
  let t = tabella(@[
      row("A loop, one core", proc (r: int): float = cloud.loop(r)),
      row("A loop, four threads", proc (r: int): float = cloud.loop(r, "four threads")),
      row("Tables, narry's backend", proc (r: int): float = cloud.tables0("cpu", "bkCpu", r)),
      row("the same, `float64`", proc (r: int): float = cloud.tables0("cpu", "bkCpu", r, "float64")),
      row("the same, a row for each ray", proc (r: int): float = cloud.tables0("cpu-row", "bkCpu", r)),
      row("the same, also bending the rays that miss the glass", proc (r: int): float = cloud.tables0("cpu", "bkCpu", r, way = "everyRay")),
      row("Tables, Arraymancer, one core", proc (r: int): float = cloud.tables0("arraymancer", "bkArraymancer", r)),
      row("Tables, Arraymancer, 4 cores", proc (r: int): float = cloud.tables0("arraymancer4", "bkArraymancer", r))]):
    tabHeader "And on our Linux machine", "milliseconds for a picture, the better of two runs, less is better; the loop in float64, the tables in float32 unless the row says otherwise"
    colsLabel {"what": "", "small": "240 × 320", "large": "480 × 640"}
    fmtMarkdown "what"
    colsAlign(alRight, ["small", "large"])
    colsWidth {"what": "50%", "small": "25%", "large": "25%"}
    optCssTheme()
  nbTable t

nbText: &"""
**Why the loop wins.** To see why the plain loop is faster, we counted what the program with whole tables asks of narry's backend, the part of the library that stores the arrays and computes with them. For one picture of 240 by 320, the program makes {insertSep($requests, ',')} requests, and the backend computes
{insertSep($numbers, ',')} numbers, about {wholeNumber(perRay)} for each ray. The backend computes each number in well under a nanosecond, which is quick. But for most requests the backend writes a whole new table to memory, and for the next request it reads that table back. The plain loop avoids this traffic, because it keeps
a ray in the processor's registers, the small storage inside the processor itself, until the ray's colour is known.

The plain loop can also skip work. When it finds that a point is in the shadow of one ball, it does not check the other balls for that point. The program with whole tables checks every ball for every point, because each request computes a whole table.

**What helped the tables:**

- **A column for each ray, not a row.** All the x lie side by side in memory, and the processor takes several at once. With a row for each ray, so that the x, y and z of one ray are side by side, the picture above takes {times(mac.tables0("cpu-row", "bkCpu", 960) / mac.tables0("cpu", "bkCpu", 960))} times as long on the Mac. The formulas are the same.
- **Bending only the rays that meet the glass.** The simplest program bends every ray and throws most answers away. Picking the rays of the ball with a mask, `rays.way[_, mask]`, more than halves the time on narry's own backend.
- **`float32`**, which is plenty for a picture.

**Arraymancer, and the GPU.** This post is a side quest, a small project made for fun. It began with a hope that ray tracing would be work at which another backend beats narry's own. On one core Arraymancer does not. We timed it with four cores only on Linux. There, in `float32`, it beats narry's backend on one core in one case, the largest picture, of 960 by 1,280 ({ms(cloud.tables0("arraymancer4", "bkArraymancer", 960))} ms against {ms(cloud.tables0("cpu", "bkCpu", 960))}).
What Arraymancer is strongest at is the product of large tables, and a ray tracer has none. It also has a way to write a whole formula as one loop over tensors, its arrays. But narry asks a backend for one operation at a time, so that way
is never used, and these times say more about how narry calls Arraymancer than about Arraymancer. We did not time a tracer written that way. Trace of Radiance, by the same author, does not use Arraymancer either: it loops over rays, and shares the loop among cores with Weave, another of Mamy's libraries.

The GPU loses time in memory as the processor does, and more of it: most requests read and write whole tables. It is faster than Arraymancer on one core from 240 by 320 up, and comes near narry's own backend only on the largest picture. A GPU is good at ray tracing when all the work for a ray is one program, run for each pixel. That is a *shader*, and has
[a post of its own](../what-is-a-shader/).

### In a browser

In JavaScript the tables win. A picture of 240 by 320 takes {ms(jsTables)} ms with narry and {ms(jsLoop)} with the loop, on Node. That surprised us, so we looked where the loop's time goes, and four fifths of it is `nimCopy`. The loop has a small type for a vector, with three fields, and Nim's JavaScript copies such an object, field by field, each time a
procedure hands one back. The arithmetic is at most about an eighth of the time. So this is not a victory of tables over loops: a loop on plain numbers, with no vector type, would very likely be the fastest here too. We did not write it.

What the tables do give is a program with the formulas of the books in it, that is fast enough for the reader to turn the ball with a finger. Whoever writes it does not need to know about those copies.
"""

nbNote("""
We compared the pictures with those of the second program, on the two backends that are always in narry, on Arraymancer and on the GPU backend, in `float64` and `float32` (the GPU has only `float32`). We checked the law of refraction, the mirror, the focus, and that light can go back the way it came, on Nim, JavaScript and Nimony. The checks of the GPU backend ran on Linux, where the processor does the work of a GPU; its times are from a real GPU, in GitHub's Mac.
""", nkDone, "Checked")

nbNote("""
The Mac is a virtual machine that shares its hardware with others, and its times move from run to run. An iPhone was not timed: the figure at the top shows your own numbers. Colours that bend by different amounts, which give glass and diamonds their rainbows, are left out, and so is the bright spot that real glass makes in its shadow.
""", nkWarning, "Not checked, or not there")

nbText: &"""
## What this taught narry

- **Look for a case whose answer is nothing.** A second program written by the same hand agrees with the mistakes of the first. A ball that must be invisible does not. This advice is now in the [guidelines for side quests](../../about-side-quests/).
- **A formula with many steps is where whole arrays lose to a loop**, because the answer of every step goes through memory. A planned step of the roadmap joins a whole formula into one kernel, first for the GPU, where a kernel is a program that runs for each number. When it is done, this tracer should be timed again.
- **Vectors go in columns**, a row for all the x. A program that keeps its points as rows of three, as most data comes, takes {turned(mac)} times as long on narry's own backend on the Mac, and {turned(cloud)} times on Linux, in `float32`. On Arraymancer, on one core, the difference is much smaller, except for the largest picture on Linux ({times(cloud.tables0("arraymancer-row", "bkArraymancer", 960) / cloud.tables0("arraymancer", "bkArraymancer", 960))} times).
- Nothing was missing from the library: the tracer needed no function that narry does not have.
- One quest proposed: **a rainbow from one drop**. The same `meet`, on a ball of water, with an index that changes a little with the colour. It should give the 42 degrees at which the common rainbow stands.

## Sources

- Mamy Ratsimbazafy, [Trace of Radiance](https://github.com/mratsim/trace-of-radiance), and [the thread on the Nim forum](https://forum.nim-lang.org/t/6367) (2020).
- Peter Shirley, Trevor David Black and Steve Hollasch, [*Ray Tracing in One Weekend*](https://github.com/RayTracing/raytracing.github.io), version 4.0.2: the chapter on glass, and Schlick's formula.
- Wikipedia on [ray tracing](https://en.wikipedia.org/wiki/Ray_tracing_(graphics)), on [a ball as a lens](https://en.wikipedia.org/wiki/Ball_lens), where the formula of the focus is, and on [Fresnel's equations](https://en.wikipedia.org/wiki/Fresnel_equations).
- Turner Whitted's paper of 1980, *An improved illumination model for shaded display*, is where mirrored and bent rays were first followed one after the other. We know it from Wikipedia and could not read the paper itself.
- The posts [Arraymancer as a backend](../arraymancer-as-a-backend/), [An array in a GPU](../an-array-in-a-gpu/) and [Where a fit spends its time](../where-a-fit-spends-its-time/). The last one made the backend that counts and times each request, which we used here.
"""

nbAppScript "data/rays_through_a_glass_ball/app.nim"

nbSave
