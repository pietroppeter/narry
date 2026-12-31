## devlog: 26 Dec 2026 22:30 side.34 | A rainbow from one drop | Light goes into a drop of rain, bounces once and comes back, brightest at 42 degrees. Bend every ray with narry, count where they land, and there is the rainbow, with the second one above it and the dark band between.
## kind: side
import std/[strutils, strformat]
import nimib
import ../blocks
import narry
import data/rays_through_a_glass_ball/[tracer, photo]
import data/a_rainbow_from_one_drop/[rainbow, colours, check, app]

nbInit
nb.usePost()
nb.builtWith("docs/devlog/data/rays_through_a_glass_ball/tracer.nim", "The ray tracer of the post Rays through a glass ball: `meet` bends the light.")
nb.builtWith("docs/devlog/data/rays_through_a_glass_ball/photo.nim", "Puts a JPEG in a figure, from the same post.")

proc one(x: float): string = formatFloat(x, ffDecimal, 1)
proc photoOf(file, label: string; wide, high: int): string = photo("../a_rainbow_from_one_drop/" & file, label, wide, high)

# ---- What the text says, computed
let red = waterIndex(asarray([660.0])).item([0]).toFloat
let blue = waterIndex(asarray([440.0])).item([0]).toFloat
let (red1, blue1, red2, blue2) = (bow(red, 1), bow(blue, 1), bow(red, 2), bow(blue, 2))
let table = skyTable({offTheDrop, oneBounce, twoBounces}, zeros([1]), rays = 20000)
let grey = bright(table)
let secondToFirst = toFloat(max(grey[480 ..< 580])) / toFloat(max(grey[380 ..< 440]))
let (edge1, edge2) = block:        # where each bow is half as bright as at its best, on the side of the dark band
  let g = toFloats(grey)
  var (a, b) = (380, 480)
  for i in 380 ..< 440: (if g[i] > g[a]: a = i)
  for i in 480 ..< 580: (if g[i] > g[b]: b = i)
  var (e, f) = (a, b)
  while g[e] > g[a] / 2: inc e
  while g[f] > g[b] / 2: dec f
  (float(e) / 10.0, float(f + 1) / 10.0)
doAssert abs(edge1 - 42.0) < 0.5 and abs(edge2 - edge1 - 8.5) < 0.5, "Newton's measures"
let (newton1, newton2) = (bow(4.0 / 3.0, 1), bow(4.0 / 3.0, 2))
doAssert int(newton1) == 42 and int(newton2) == 50
let insideToBand = toFloat(mean(grey[350 ..< 390])) / toFloat(mean(grey[440 ..< 490]))
let heights = evenly(100000, zeros([1]))
let kept = toFloat(mean(share(heights, red, 1)))
let places = reshape(seenAt(heights, red, 1), [-1])
let paths = reshape(share(heights, red, 1), [-1])
let crowd = toFloat(sum(paths * astype(places > red1 - 1.0, dtFloat64)) / sum(paths))       # of the light of one bounce
let nearBow = toFloat(sum(paths * astype(places > red1 - 5.0, dtFloat64)) / sum(paths))     # of the light of one bounce
let atBow = asarray([[0.861]])
let mixed = block:                 # the light of the first bow, by which way it swings
  let cosOut = sqrt(1.0 - atBow * atBow)
  let cosIn = sqrt(1.0 - atBow * atBow / (red * red))
  let across = ((cosOut - red * cosIn) / (cosOut + red * cosIn)) ^ 2
  let upright = ((red * cosOut - cosIn) / (red * cosOut + cosIn)) ^ 2
  let a = toFloat(((1.0 - across) ^ 2 * across).item([0, 0]))
  let u = toFloat(((1.0 - upright) ^ 2 * upright).item([0, 0]))
  a / (a + u)
let meanFirst = block:             # the same share, had the mean of the two been taken first
  let r = share(atBow, red, 0)
  toFloat(((1.0 - r) ^ 2 * r / share(atBow, red, 1)).item([0, 0])) - 1.0

nbText: """
To see a rainbow, stand with the sun behind you and rain in front. Each drop sends some sunlight back, and that light is brightest at one angle: about 42 degrees from the way it came. All the drops that you see at that angle make a circle in the sky.

This figure is computed in your browser, by bending sunlight in one drop of water. **Move the sun** and see how much of the circle stands above the ground. The program is Nim, compiled to JavaScript, and narry, our array library for Nim, does its arithmetic. At your first touch it bends 1,500 rays in each of 36 colours. Until then you see a picture that the same program painted before, with 20,000 rays in each colour:
"""

nbInteractive("sky", skyPanel(15, photoOf("sky.jpg", "A green field under a grey sky, with a bright rainbow and a fainter one above it, its colours turned round", 720, 480)), """
**The slider** raises the sun behind your back. The middle of the rainbow is always the shadow of your head, so when the sun goes up, the bow goes down. The dashes are the rest of its circle, which the ground hides. **The buttons** leave in the sky only the light that bounced once in the drops, or only the light that bounced twice.
""")

nbHowMade """
**1.** The light of the sun is a table of rays that go side by side into a drop of radius 1. `evenly` puts more of them near the rim, where a ring of the drop is larger. `meet`, from the post on the glass ball, bends them all:
""" & codeOf("rainbow.nim", "sunlight", "evenly", "seenAt") & """

**2.** For 36 colours of light, `skyTable` counts where the rays land, which gives a table with a row for each tenth of a degree:
""" & codeOf("rainbow.nim", "skyTable") & """

**3.** `paint` asks of every pixel how far it is from the shadow of your head, and takes that row of the table:
""" & codeOf("rainbow.nim", "view", "paint") & """

**What is computed, and what is chosen.** The angles, the colours and how bright one part of the rainbow is beside another are computed. The cloud, the hills and the field are three formulas made up to look pleasant, and how strongly the rainbow shows against the cloud is our choice: in nature it depends on how much rain there is.

**References.** The picture is a stereographic projection, which draws every circle of the sky as a circle. The index of water is a formula of the International Association for the Properties of Water and Steam (1997). How an eye sees each colour is the table of the CIE (1931), read by `colours.py`.
"""

nbText: &"""
What came out of it:

- **The rainbow is where many rays leave the drop at nearly the same angle.** After one bounce, red light comes back from a drop at every angle up to {one(red1)} degrees, but {wholeNumber(nearBow * 100)}% of it within five degrees of that largest angle, so the sky is bright there.
- **Each colour has its own circle.** Blue bends a little more than red, so its circle is smaller: {one(blue1)} degrees against {one(red1)}.
- **The second bow comes from two bounces.** It stands at {one(red2)} degrees for red and {one(blue2)} for blue, so its colours are turned round, and between the two bows the sky is darker.
- **It is one short program of formulas on whole tables**, the same on Nim, in the browser and on Nimony, a new compiler for Nim. It needed nothing that narry does not have.

## One drop

Here is a drop cut in half. Light comes from the sun on the left, goes in, bounces off the back and comes out towards the ground, where you stand. **Move the ray** from the middle of the drop to its rim, and watch the angle.
"""

nbInteractive("drop", dropPanel(500, 1), """
Above, one ray of white light, of which the red and the blue part are drawn. The thin grey lines are where 25 rays, side by side, come out of the drop: they crowd together at the edge of the fan. Below, the angle at which each ray is seen. The dots are the ray you chose. Where the curve is flat is the rainbow.
""")

nbText: &"""
A ray through the middle comes straight back. Further out the angle grows, but not for ever: at 86% of the way to the rim it reaches its largest value, and then it gets smaller again.

Near a turning point a curve is nearly flat. So a whole ring of the drop sends its light nearly the same way: of the red light that bounces once, {wholeNumber(crowd * 100)}% comes out within one degree of the largest angle, which is the edge of the fan. That is the rainbow. René Descartes found it in 1637 with a pen, one ray at a time. Here it is with a hundred thousand rays. `evenly` spreads them so that each stands for the same share of the light, and `seenAt` gives the angle at which each is seen, after one bounce or two:
"""

nbCode:
  let rays = evenly(100_000, zeros([1]))
  for index in [1.3314, 1.3403]:                 # water, for red light and for blue
    echo "once: ", round(max(seenAt(rays, index, 1)) * 100) / 100, "  twice: ", round(min(seenAt(rays, index, 2)) * 100) / 100

nbText: """
The *index* says how much water bends light, as in the post [Rays through a glass ball](../rays-through-a-glass-ball/), where we traced light through one. For red it is 1.331 and for blue 1.340. That is a difference of less than one part in a hundred, and it is all that a rainbow is made of.

There is a formula for the edge, too. With *k* bounces, the ray at the turning point, which comes out at the edge, enters at this height, where the middle of the drop is 0 and the rim is 1:
"""

nbMath("h = \\sqrt{1 - \\frac{n^2 - 1}{k\\,(k + 2)}}", "*n* is the index and *k* the number of bounces. For water and one bounce, *h* is 0.86.")

nbText: """
Our tracer does not use this formula. It is `meet`, the function from the post on the glass ball that bends a ray where it goes into a ball and where it comes out, and `seenAt` above calls it. It takes each ray through three steps, for all the rays at once. Going in, the ray bends by Snell's law: the sine of the angle between the ray and the perpendicular to the surface becomes *n* times smaller. At each bounce it turns as in a mirror. Coming out, the sine becomes *n* times larger again. `seenAt` then turns the direction in which the ray comes out into an angle from the shadow of your head. So `meet` only follows the rays. Still, for all 36 colours and both bows, its angle and the formula's agree to a ten-thousandth of a degree.

## Counting where the light lands

An angle for each colour gives thin lines. A real rainbow is soft, with white light inside it. To get that, ask how much light lands in each tenth of a degree of the sky.

That is a histogram: cut the sky into narrow cells, and add up the light that lands in each. NumPy has a function for it, `histogram`, but the Array API standard, which narry follows, has none. It can be built from four functions that the standard does have, one for each step:

1. `argsort` puts the rays in order, by where they land.
2. `cumulativeSum` keeps a running total of their light, in that order.
3. `searchsorted` finds, for each edge between two cells, how many rays land before it. The running total of that many rays is the light that lands before the edge.
4. `diff` takes the difference between each edge and the next, which is the light in the cell between them.

In the code:
""" & codeOf("rainbow.nim", "brightness") & """

The loop in the middle is the sun. It is not a point but a disc half a degree wide, so each ray is spread over nine slices of it. Each cell is a ring around the shadow of your head, and a ring further out covers more sky. The difference of two cosines in the last line is the size of that piece of sky, and dividing by it gives the brightness. `sunRadius` is 0.265 degrees, and `degree` is one degree in radians.

One more thing goes in: at each meeting with the surface, some light is mirrored and the rest goes through. Light also swings as it travels, across or upright, and a surface mirrors the two differently. `share` says how much of a ray takes each way. Its two fractions are Fresnel's formulas for a mirror, one for each swing, and `heights` is where the rays enter:
""" & codeOf("rainbow.nim", "share")

nbText: """
All this is done for each of 36 colours of light, from violet to deep red. A screen has only red, green and blue, so the brightness of each colour is multiplied by three numbers, which say how much red, green and blue an eye sees in that colour of daylight, and the 36 answers are added. The result is a table with a red, a green and a blue for each tenth of a degree. The sky at the top of the page is painted from it: every point of the picture takes the row for its angle from the shadow of your head.
"""

nbText: "And these are the two bows, straightened, from the inside of the first to the outside of the second:"

nbSvg(bowStrip(table), "The sky between 36 and 58 degrees from the shadow of your head, and under it how bright it is. The first bow has red on its outer side, the second on its inner side.")

nbText: &"""
Several things that can be seen in the sky are in this strip:

- **The sky inside the first bow is lighter.** The rays that did not come out close to the largest angle came out at a smaller one, and that is inside the bow. It is about {wholeNumber(insideToBand)} times as bright as the band outside it, counting only light from the drops.
- **The dark band** between the bows gets no light from one bounce or from two, and little else than what is mirrored on the outside of the drops. It is called Alexander's band, after Alexander of Aphrodisias, who described it about 1,800 years ago.
- **The second bow is fainter**, {wholeNumber(secondToFirst * 100)}% as bright as the first at its best, because light is lost at each bounce, and wider.
- **Only red is pure.** At the edge of the first bow there is red alone. Further in, each colour lies on top of the light of the ones before it, so blue is pale and the inside is white.

Little of the light does all this. Of the red light that meets a drop, {one(kept * 100)}% bounces once and comes out.

## Beside a real one, measured by Newton

Isaac Newton did more than explain the colours. In the *Opticks* he tells how he went out and measured:

> For once, by such means as I then had, I measured the greatest Semi-diameter of the interior Iris about 42 Degrees [...] The least distance between this Iris and the exterior Iris was about 8 Degrees and 30 Minutes.

An eye does not see where the last trace of red ends, so we have to say what an edge is. Take the place where a bow is half as bright as at its best. Then this is Newton's sky beside ours:

| | Newton measured | our drops |
|---|---|---|
| outer edge of the first bow | about 42° | {one(edge1)}° |
| from there to the second bow | about 8.5° | {one(edge2 - edge1)}° |

Newton also computed the angles, with an index of 4/3 for the least bent light: 42°2′ and 50°57′. For that index our rays give 42°{wholeNumber((newton1 - 42.0) * 60.0)}′ and 50°{wholeNumber((newton2 - 50.0) * 60.0)}′. The second is two minutes off, a thirtieth of a degree, and the formula
sides with the rays: it gives 50°{wholeNumber((formulaBow(4.0 / 3.0, 2) - 50.0) * 60.0)}′ too.

## Two rainbows that must be nothing

[The glass ball](../rays-through-a-glass-ball/) taught us to look for a case whose answer is nothing: a ball that does not bend light must be invisible, and ours was not, which showed us two mistakes. A rainbow has two such cases.

A drop that does not bend light at all, with index 1, must leave the sky empty. It does, to the last digit.

The other is a better test. Take water that bends every colour alike. There must still be a bow, because the crowd is still there. But it must have no colour. This is the rainbow Descartes could explain: he had the place of the bow, and the reason for its colours had to wait for Isaac Newton.
"""

nbSvg(photoOf("white.jpg", "Two pictures of the same field. On the left a white bow, on the right a rainbow", 1292, 427), """
Left, water that bends every colour alike: a white bow. Right, real water. The sun is 5 degrees above the ground.
""")

nbText: """
Here are all the checks, run while this page was built. *Turn back* is said of the angle, which stops growing at the edge of the fan. The mirror is compared with the share of light that `meet` gives. The sky is computed four times: on both of the library's backends (one computes at once, the other writes the steps down and runs them when the numbers are read), each with floats of 64 and of 32 bits.
"""

nbCode:
  for line in checkRainbow(): echo "- ", line

nbText: &"""
They passed the same way in JavaScript and on Nimony.

### What the glass ball had left out

`meet` also gives one number for the light that is mirrored. That is the mean of the two shares, for the light that swings across and for the light that swings upright. For the picture of a glass ball the mean is fine. For a rainbow it is not, because light that has met the surface once is no longer an even mix. Taking the mean at the
first surface would have made the first bow {wholeNumber(meanFirst * 100)}% too bright. So we wrote `share`, which follows the two apart and takes the mean at the end.

This can be seen. In the first bow {wholeNumber(mixed * 100)}% of the light swings the same way, along the arc: at the slant at which the light of the bow meets the back of the drop, water mirrors very little of the light that swings the other way. Polarised sunglasses let through only one of the two, so if you tilt your head while you look at a rainbow, parts of it fade away.
"""

nbNote("""
The angles against the formula, and against what Newton measured. The index of water against a published program. That no light is lost, on both of the library's backends and in both sizes of float.
""", nkDone, "Checked")

nbNote("""
We did not go out and measure a rainbow ourselves. Large drops are flattened by the air they fall through, and ours are round. Light is also a wave, which makes faint extra bands inside some rainbows, and turns the bow of a fog, whose drops are very small, nearly white. Rays know nothing of that.
""", nkWarning, "Not checked, or not there")

nbText: """
## What this taught narry

- **Nothing was missing.** The standard has no histogram, but `argsort`, `cumulativeSum`, `searchsorted` and `diff` make one, with weights, and it can blur by the sun's disc on the way.
- **A number that every ray shares may become a table one day.** `meet` takes the index as one number, so the 36 colours are a loop around it. Had it taken an array, all the colours would have bent in one call. A program for others to use should take an array there.
- **A mean taken too early is a quiet mistake.** The picture looked right with it. The question that finds it is: will this number be multiplied by another one that depends on the same thing? Here both are shares of light, and both depend on how the light swings.
- **A case whose answer is nothing can be made on purpose**: switch off the one cause of an effect, and the effect must go. Here the cause is that water bends each colour by its own amount. When every colour bends alike, the rainbow must come out white, and it does. Side quests to come, posts beside the main work that, like this one, use narry for something playful, can test themselves in the same way, so this advice is now in the [guidelines for side quests](../../about-side-quests/#guidelines), in the point called *It runs*.

This side quest proposes no new one: the list is long enough.

## Sources

- Wikipedia on [the rainbow](https://en.wikipedia.org/wiki/Rainbow), for the angles of both bows, how wide the sun is, Descartes and Newton, and on [Alexander's band](https://en.wikipedia.org/wiki/Alexander%27s_band).
- Isaac Newton, [*Opticks*](https://www.gutenberg.org/ebooks/33504), first book, second part, proposition IX: the angles, the measurements, and a glass globe full of water hung in the sun.
- [*Rainbow formation: from Descartes to Venus*](https://arxiv.org/abs/2603.15629), which works through Descartes' and Newton's numbers.
- The International Association for the Properties of Water and Steam, *Release on the Refractive Index of Ordinary Water Substance* (1997), as the Python package [iapws](https://github.com/jjgomera/iapws) has it.
- The CIE's table of how an eye sees colour (1931) and its daylight D65, from the Python package [colour-science](https://github.com/colour-science/colour).
- [Rays through a glass ball](../rays-through-a-glass-ball/), whose tracer bends the light here.
"""

nbAppScript "data/a_rainbow_from_one_drop/app.nim"

nbSave
