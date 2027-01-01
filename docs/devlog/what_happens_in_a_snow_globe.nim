## devlog: 26 Dec 2026 20:10 side.30 | What happens in a snow globe | Push a full globe and the water stands still. Turn it, and it swirls. A globe that feels which way your phone is held, whose water is fifty swirls, found with linear algebra.
## kind: side
import std/[strutils, strformat, json, math]
import nimib
import ../blocks
import narry except round
import data/what_happens_in_a_snow_globe/[water, globe, hand, pictures]

nbInit
nb.usePost()

let here = docsDir / "devlog" / "data" / "what_happens_in_a_snow_globe"
let study = parseFile(here / "study.json")
let (gestures, jumps) = (study["gestures"], study["ways"])

proc floats(j: JsonNode): seq[float] = j.to(seq[float])
proc percent(x: float): string = wholeNumber(math.round(100.0 * x)) & "%"
proc top(what: Gesture; key = "top"): string = percent(gestures[$what][key].getFloat)

var targets, timings = ""
for line in readFile(here / "targets.txt").strip.splitLines:
  doAssert "snow globe: ok" in line, line
  targets.add "| " & line.split(" | ")[0] & " | ok |\n"
for line in readFile(here / "speed.txt").strip.splitLines:
  let part = line.split(" | ")
  timings.add "| " & part[0] & " | " & part[1] & " |\n"

let glass = usual()
let falls = fallingFlat(glass) * 1000.0
let rate = glass.sticky / glass.dense / (glass.radius * glass.radius)
let reynolds = glass.dense * fallingFlat(glass) * 2.0 * glass.flake / glass.sticky
let rest = gestures[$push]["heights"][0].getFloat

var heapsSeen: seq[tuple[tilt: int; x, y: seq[float]]]
for h in study["heaps"]: heapsSeen.add (h["tilt"].getInt, floats(h["x"]), floats(h["y"]))
var speeds: seq[tuple[name: string; v: seq[float]]]
var most = 0.0
for what in Gesture:
  speeds.add ($what, floats(gestures[$what]["speeds"]))
  most = system.max(most, system.max(speeds[^1].v))
let ways = @[(name: "first globe", x: floats(jumps["first"]["x"]), y: floats(jumps["first"]["y"])),
             (name: "this globe", x: floats(jumps["this"]["x"]), y: floats(jumps["this"]["y"]))]

nbText: &"""
All the water in this globe is fifty numbers. The usual way to compute moving water cuts it into hundreds of thousands of small boxes, and solves a large system of equations at every step. Here the water is a mixture of fifty swirls, and each number says how much of one swirl there is.
Linear algebra [finds the swirls](#the-water-as-fifty-swirls) when the page opens, with `svd`, `cholesky`, `inv` and `eigh` of narry, our array library for Nim: four functions that take a table of numbers apart. After that a step only multiplies and adds, so your browser can move the water and {glass.many} flakes of snow while you shake the globe.

- **Snow falls where down is.** Tilt the phone, turn it over, lay it flat on your palm: the snow follows, in three dimensions.
- **Pushing a full globe does not stir it.** Turning it does. That is why you shake a globe from the wrist.
- **Smooth motion is a matter of memory**: small eddies in the water push each flake at random, and each push has to remember the one before it. In an earlier globe on this site, which was a little jerky, a flake got a new random push for each picture, and from one picture to the next its movement, speed and direction together, changed by {percent(jumps["first"]["jump"].getFloat)} of its speed. Here it is {percent(jumps["this"]["jump"].getFloat)}.
"""

nbInteractive("globe", still(heapsSeen[0].x, heapsSeen[0].y), "**A globe to play with.** Press a button, or drag around the globe to turn it. On a phone, press *Feel my phone* and allow it, then tilt, shake, twist, and lay it flat. The small mark at the edge says where the phone feels down.")

nbHowMade """
**1. The water.** When the page opens, it finds the fifty swirls, and a table that says how each swirl carries the others along. The sections below tell how.

**2. A step**, thirty times a second. The first half says where each flake would go:
""" & codeOf("globe.nim", "start") & """

The second half lets the flakes make room for each other, and the water feel them:
""" & codeOf("globe.nim", "finish") & """

**3. The drawing** is a flat canvas, painted flake by flake in `app.nim`. A flake is an ellipse, thinner when it is seen from the side, and brighter when it faces a lamp up on the left.

**References.** The way to move the water is after T. de Witt, C. Lessig and E. Fiume, [Fluid Simulation using Laplacian Eigenfunctions](https://www.dgp.toronto.edu/~tyler/fluids/FluidDynamicsLaplacianEigenfunctions.pdf) (2012). The ball, its swirls, the flakes and the heap are ours or named below.
"""

nbText: """
All the code on this page is Nim, and narry computes how the water and the flakes move in every picture; only the heap of snow at the bottom, where flakes make room for each other, is a plain loop. Not all the pictures are computed now:

| What | Computed by | When |
|---|---|---|
| The globe above | narry in JavaScript, in your browser | while you watch |
| Figures 2, 4 and 5, and the table of heights | `study.nim`, which runs the same globe compiled to C | once, before the page was built |
| Figure 3, and what the code on the page prints | narry compiled to C | when the page was built |

The toy is old. A report on the Paris exhibition of 1878 describes it already: "Paper weights of hollow balls filled with water, containing a man with an umbrella. These balls also contain a white powder which, when the paper weight is turned upside down, falls in imitation of a snow storm." In Vienna, the story goes, Erwin Perzy was after a brighter lamp for surgeons: he put particles in a ball of water to catch the light, and saw snow. Both are told by [Wikipedia](https://en.wikipedia.org/wiki/Snow_globe).

## Which way is down?

Hold a globe still and the snow falls down. Now push the globe to the right. The snow is left behind, so from inside the glass it falls to the left as well. Nothing in the globe can tell the two apart: the pull of the Earth and the push of your hand add up to **one pull**.

> pull in the glass = pull of the Earth − push of the hand

A phone feels the same sum. Inside is a tiny weight on springs, and what it reports is this pull, sixty times a second or so, as three numbers: along the width of the phone, along its height, and out of the screen. So the page needs no idea of how you hold the phone: it takes the three numbers and lets the snow fall that way. A shake is in them already.
"""

nbNote("""
Browsers call it `accelerationIncludingGravity`, and they do not agree on its sign. The [specification](https://www.w3.org/TR/orientation-event/) counts the push that holds the phone up: lying on a table with the screen up, it reports +9.8 along the axis that comes out of the screen. An iPhone reports −9.8, the pull itself. [WebKit](https://github.com/WebKit/WebKit), the browser engine of the iPhone, hands on what Apple's CoreMotion says. A page that does not know this lets the snow fall upwards on one of them.
""", nkWarning, "Two phones, two signs")

nbText: """
How fast the phone turns comes separately, in degrees a second, and we need that too. The next section says why.

## A push does nothing, a turn does everything

Press *Push it* above and look at the snow. It slides a little and stays down. The hand shakes the globe with two and a half times the pull of the Earth, and the water does not care.

The globe is **full**. Water can only move if other water makes room, so a push that is the same everywhere only presses the water against the far side. The pressure then grows evenly from the near side to the far side, and it holds every drop back exactly as hard as the push drives it. With an air bubble in it, a globe would slosh. Without one, the water moves with the glass as if it were ice.

A turn is different. The glass is round and slips past the water, which stays behind: seen from the glass, the water turns the other way. Then the glass drags the layer that touches it, that layer drags the next, and swirls grow.

On this page the water is a list of fifty numbers, and `pushed` says what a force does to each. In the code, `places` gives points all over the ball, each with the weight it has in a sum over the ball. We push with 1 everywhere, then twist with 1 around the vertical axis:
"""

nbCode:
  var w = newWater()
  let (x, weight) = places()          # points all over the ball
  let zero = zeros(shape(weight))
  let push1 = w.pushed(w.powers.at(x), stack([weight, zero, zero]))
  let twist1 = w.pushed(w.powers.at(x), stack([x[2, _], zero, -x[0, _]]) * weight)
  echo "swirls:             ", size(w.fades)
  echo "still after a push: ", vectorNorm(push1).toFloat < 1e-12
  echo "stirred by a twist: ", math.round(vectorNorm(twist1).toFloat, 3)

nbText: """
The `true` means that a push stirs less than a millionth of a millionth: nothing but rounding. Here is the whole globe, with its snow, after each button:
"""

nbSvg(stirred(speeds, step, most), "**How fast the water moves, in the mean** (the root of the mean square), in globe radii a second, for the four buttons. All on the same scale. The push does next to nothing: what little there is comes from the snow, which is heavier than the water. After a twist the water goes on for seconds.")

nbHowMade """
**1.** `study.nim` lets the snow come to rest, does each gesture, and writes the mean speed at every step to `study.json`. The gestures are written down as a hand would do them:
""" & codeOf("hand.nim", "moving") & """

**2.** The glass changes its turning at once, and the water, which knows nothing yet, turns the other way:
""" & codeOf("globe.nim", "turn") & """

**3.** `stirred` in `pictures.nim` draws the curves.
"""

nbText: &"""
The shake is odd. The water races while the hand moves, and stands almost still as soon as it stops: each turn of the wrist undoes the last one. If that were all, shaking would not make a storm. We come back to it.

## The water, as fifty swirls

The usual way to compute a fluid is a grid: a few hundred thousand little boxes, each with its own speed, and a large system of equations at every step so that nothing piles up. (Water cannot be squeezed, so as much must leave each box as comes in.) In 2012 Tyler de Witt, Christian Lessig and Eugene Fiume did it another way, for smoke. Take a list of **swirls**, movements of the whole fluid where nothing piles up anywhere, and describe the fluid by how much of each there is. For our globe that is a vector of 50 numbers instead of a grid. If nothing piles up in any of the swirls, nothing piles up in a mixture of them either, so the large system of equations is never needed.

Their swirls slip along the walls. Water in a glass sticks to it, so we need others, for a ball. Nobody has to know them in advance. We write down candidates and let linear algebra choose:

1. **Stand still at the glass.** Take any product such as *x*, *yz* or *x²y*, up to power four, and multiply by 1 − *x*² − *y*² − *z*², which is zero at the glass. There are 35 such products. The water's movement at a point is an arrow with three parts, along *x*, *y* and *z*, and each product can stand in any of the three: 105 candidates.
2. **Nothing piles up.** That is a linear condition on the candidates, a matrix. The `svd` gives all mixtures for which it is zero. There are 50.
3. **Fade without changing shape.** Thick water rubs, and swirls die. Most change shape as they do. `eigh` finds the mixtures that only shrink, and how fast. An eigenvector is just that: a thing that is only made longer or shorter.
"""

nbText: "In the code, `still` holds the candidates and `free` the 50 mixtures. For each two mixtures, the table `holds` has their arrows multiplied and added up over the ball. `rubs` has the same for their slopes, because water rubs where neighbouring water moves at another speed. A mixture only shrinks when friction takes the same share of all its movement. Finding such mixtures is an eigenvalue problem with two tables, and `eigh` takes only one. So `cholesky` writes `holds` as a triangle times its own transpose, and `inv` gives `back`, which undoes that triangle. With `back` on both sides, `holds` becomes the identity and drops out, and `rubs` becomes the one matrix for `eigh`.\n\n" & codeOf("water.nim", "swirlsOf")

nbText: """
This is done once, when the page opens. After it, the water has no system of equations left to solve: each step only multiplies and adds. Three of the fifty:
"""

nbSvg(swirls(w), "**Three swirls**, seen from a little above. Each arrow follows a drop. *Spin*: all the water goes round. *Wring*: the top goes one way and the bottom the other, as when you wring a cloth. *Roll*: up in the middle, down along the glass, as in a fountain. Pale lines are behind.")

nbHowMade """
**1.** Swirls that fade equally fast can be mixed freely, and `eigh` gives them in any mixture. So we ask for the one nearest to a simple movement:
""" & codeOf("pictures.nim", "swirl") & """

**2.** Drops are put on circles, and `flow` says at each moment how fast the water moves where they are:
""" & codeOf("pictures.nim", "follow", "swirls") & """

**References.** Swirls that stick to the wall and only shrink are known as Stokes modes. For a ball they can be written with Bessel functions; we find them as polynomials.
"""

nbText: """
Do the slowest swirls fade as fast as they should? For a ball the exact speeds of fading are known: the squares of the places where two wavy functions, the spherical Bessel functions *j*₁ and *j*₂, first cross zero. Ours come out of a matrix, and `w.fades` has them, the slowest first:
"""

nbCode:
  echo "spin:           ", math.round(w.fades[0].toFloat, 3), "   exact ", math.round(4.493409458 ^ 2, 3)
  echo "wring and roll: ", math.round(w.fades[3].toFloat, 3), "   exact ", math.round(5.763459197 ^ 2, 3)

nbText: &"""
Less than one part in a hundred. In our globe the spin fades to a third in {wholeNumber(math.round(1.0 / rate / w.fades[0].toFloat))} seconds.

From there on, the water moves like this. Each number *a* changes because swirls carry each other along, because the glass turns, because they fade, and because something pushes:
"""

nbMath(r"\frac{d a_k}{dt} = \sum_{i,j} C_{kij}\, a_i a_j \;+\; \sum_{j} R_{kj}\, a_j \;-\; \nu \lambda_k a_k \;+\; f_k", "How much there is of the swirl *k*. *C* is a table of 50 × 50 × 50 numbers, found once when the page opens. *R* follows from how fast the glass turns. ν is how thick the water is, λ how fast the swirl fades, *f* the drag of the snow.")

nbText: "A number of *C* says how much one swirl changes when a second one carries a third along. The program multiplies the arrows of the second by the slopes of the third and by the arrows of the first, and adds up over the ball. This is the longest part of the start, so the page does it a swirl at a time. The drag *f* comes from the flakes: each pushes the water where it moves through it, and `pushed`, the function of the push and the twist above, turns those pushes into changes of the fifty numbers.\n\n`change` is the first two parts of this formula, with *C* in `carry` and the tables for *R* in `round`. `flow` turns the fifty numbers into the arrows of the water at any points. It gives 12 numbers for each point: the three parts of the arrow, and how each of them changes along *x*, *y* and *z*:\n\n" & codeOf("water.nim", "change", "flow")

nbText: &"""
A step of the whole water is a few products of small matrices.

## How a flake falls

A stone falls faster and faster. A flake in thick water does not: almost at once the drag is as strong as its weight, and from then on it falls at **one speed**. For a thin disc that falls flat in a very thick liquid that is

> speed = weight in water / (16 · viscosity · radius)

where viscosity says how thick a liquid is: honey has thousands of times as much as water. On its edge the disc falls one and a half times as fast. A tilted flake does both at once, so it glides to the side. Our flakes are {2.0 * glass.flake * 1000.0:.1f} mm wide and a tenth of a millimetre thick, in a globe 7 cm wide, half water and half glycerine. They fall **{falls:.1f} millimetres a second** when flat, and need some ten seconds from top to bottom.

So the code of a flake has no force and no acceleration: its speed is the water's plus its fall. Three lines of arrays move all of them:
"""

nbText: """
```nim
let (u, slopes) = g.water.flow(g.much, here)
let sinks = (1.5 * down - 0.5 * (pull ∙ g.faces) * g.faces) * g.falls
let goes = u + sinks + g.small * shears * g.smooth
```

`u` is the water at each flake, `faces` the way each flat side looks. `pull` is the pull in the glass, `down` the same three numbers as a column, and `g.falls` the speed of a flake that falls flat. `slopes` says how the water changes around the flake, and that is what turns it over: water that goes faster above than below rolls a disc along. The rule is G. B. Jeffery's, of 1922: a disc with no thickness turns as a flat patch of the water itself would turn at that place. The flakes of the globe twinkle because they turn over like this.

The last part of the last line, `g.small * shears * g.smooth`, is a push for the swirls that are too small for our list, and the next section is about it. `small` is how large such swirls are, one number for the whole globe. `shears` is how much the speed of the water changes around each flake, and `smooth` is a random direction for each flake.

## What fifty swirls cannot see

Fifty swirls are large ones. In a real globe they break up into smaller ones, and those into smaller still. We left all of those small swirls, called *eddies*, out, and it shows:
"""

nbText: &"""
| how high the snow is afterwards, in the mean | with the fifty alone | with small eddies |
|---|---:|---:|
| at rest | {percent(rest)} | {percent(rest)} |
| Push it | {top(push, "topWithoutEddies")} | {top(push)} |
| Shake it | {top(shake, "topWithoutEddies")} | {top(shake)} |
| Twist it | {top(twist, "topWithoutEddies")} | {top(twist)} |

(For the three gestures this is the mean height of all the flakes, at its highest after the hand has stopped. 0% is the bottom of the ball, 100% the top.) With the large swirls alone, shaking a globe **lifts nothing**. The water goes out and back, and the snow with it. The storm is made of the small ones.

They cannot be computed here, so they are guessed, as weather models do. Joseph Smagorinsky's rule of 1963 says that small eddies are strong where neighbouring water moves at different speeds. So each flake gets a push of its own, as strong as that difference where it is, in a direction that changes little by little. And the large swirls lose a bit more, because the small ones feed on them: the program makes the water a little thicker, the more so the more its speed changes from place to place (`finish`, under the first figure, adds `g.small * g.small * g.shear`).

This is the part of the globe that is chosen and not derived. A real one would show finer curls.

## A heap

Snow that lands has to stop, lie on other snow, and slide when the glass is tilted. Each flake counts as a tiny ball. After each step, two that overlap are moved apart, one outside the glass is moved in, and this is done four times over. That is the way of games, *position based dynamics* (Matthias Müller and others, 2007). Friction then takes back part of the sideways movement. The deeper two flakes overlapped, the harder they press on each other, so friction takes back at most a share of the distance they were moved apart. A heap can stand until its slope is about {wholeNumber(math.round(radToDeg(arctan(0.45))))}°.
"""

nbSvg(heaps(heapsSeen), "**The same snow in a glass that is tilted.** The mark shows where the bottom was. At 15° the heap leans with the glass, and stays. At 45° it has slid down, and still does not lie level.")

nbHowMade """
**1.** `study.nim` lets the snow rest, tilts the glass in two seconds, and waits ten more. **2.** Two flakes that overlap move apart, half each, and friction keeps them from sliding past each other:
""" & codeOf("heap.nim", "part") & """

**3.** Each flake is a dot in the picture, seen from the front, so you see through the heap.

**References.** The friction follows Miles Macklin and others, *Unified particle physics for real-time applications* (2014).
"""

nbText: """
A heap made this way never quite stops: each step moves some flake a hair, and the heap shimmers. So a flake that touches another one or the glass, and that moved less in a step than a tenth of what it would fall in that time, stays where it was. After that nothing moves at all, and the page stops computing.

## Why the first one was jerky

This is the second snow globe of this site. Pietro, who started this project, found the first a little jerky, and asked for real gravity.

Here is one flake in each globe, for two and a half seconds, with a dot for each picture on the screen.
"""

nbSvg(ways(ways), "**The way of one flake**, on the same scale. Left, the first globe: every picture adds a random step, and the eye sees a tremble. Right, this one: the flake is carried.")

nbHowMade """
The first globe's motion is kept in `first_globe.nim`, as it was. `study.nim` runs both, sixty pictures a second. The random step was this line, a fresh normal number for each flake and each picture:

```nim
snow.x = snow.x + share * chance.normal(0.0, flutter, shape(snow.x)) * seconds
```

How much a flake's speed changes from one picture to the next is measured in both, over all falling flakes, beside the speed itself; the two percentages at the top of the post are the medians over those two and a half seconds.
"""

nbText: &"""
Three things made it tremble, and each has a cure that works for any animation:

- **Randomness without memory.** Air does not change its mind sixty times a second. Here a flake's own push remembers: each step keeps {percent(math.exp(-step / 0.15))} of the last one.
- **A switch.** The first globe waited for a hard enough shake, then turned gravity over for 0.6 seconds. Here nothing waits for anything: a small tilt does a little.
- **Steps as long as the pictures.** When a phone was late with a picture, the step was longer and the motion another. Here every step is a thirtieth of a second, whatever the screen does, and the screen shows a moment **between two steps** that are already known. The price is a delay of less than a tenth of a second.

A step takes this long, in milliseconds, on the machine in the cloud where this was made:

| | a step, with {glass.many} flakes |
|---|---:|
{timings}
At sixty pictures a second, a picture has 16.7 milliseconds, and the drawing needs some of them. So the page does half a step in one picture and the other half in the next.

## What was checked

`check.nim` asks the globe questions whose answers are known: that nothing piles up, that the water stands still at the glass, that swirls carrying each other along pass strength from one to another and add none, that a push stirs nothing, how fast the slowest swirls fade, that a lone flake falls at the speed of the formula, flat and on its edge, and that a heap comes to a full stop, inside the glass. We ran it in the three ways that narry has to work: compiled by Nim 2 to C, compiled by Nim 2 to JavaScript, and compiled by Nimony, a second and newer compiler for the same language.

| | |
|---|---|
{targets}
"""

nbNote(&"""
- **The formula for a falling disc is for very thick liquids.** Ours is at the edge of that: a real flake would fall a little slower, and prefer to lie flat. (For those who count this way, its Reynolds number is {reynolds:.1f}, and the formula wants much less than 1.)
- **No real globe was filmed.** The globe is held against formulas, not against a toy.
- **The sizes are a guess** at a common globe, not measurements of one.
- **One phone was tried, an iPhone.** Pietro held it and said it feels real. How long a step takes on it was not written down. Android was tested only with made-up movements in a browser on a computer.
""", nkInfo, "What is not checked")

nbText: """
## What this taught narry

- **The decompositions earn their place in a toy.** Decompositions are the functions that take a table apart, and this globe does not work without them. An `svd`, a `cholesky`, an `inv` and an `eigh` turn "water in a ball" into fifty numbers, in a browser, when the page opens. None of them is there to show off.
- **Adding into places is still missing.** Each flake pushes its neighbours, and several push the same one. As arrays that is "add these numbers at those positions", where a position may come many times. `scatter` keeps only the last, so the heap is a plain loop over floats. NumPy's `bincount` does it, and the Array API standard, which narry follows, has nothing for it. The page [Upstream debt](../../upstream/), our list of what other projects could take from narry or add, has this gap under *Counting into bins*, and that item now names this post.
- **Views beat `take`.** Every step needs a table of the powers of *x*, *y* and *z* at the places of the 1600 flakes, a row for each power. A row is an earlier row times *x*, *y* or *z*. At first `take` copied the earlier rows out of the table by a list of their positions. Now a slice reads neighbouring rows as a view, which copies nothing. We made this change together with another: the plain loop of the heap no longer checks every index. The two together made a step in the browser about twice as fast.
- **Nimony wants an object whole.** A globe filled in field by field compiles on Nim 2 and not on Nimony, which does not accept an object with an array that has no value yet, even for a moment. Building it in one go is also easier to read.

The globe is four small modules with no page in them, so another page can take it as it is.

## Sources

Read for this post:

- T. de Witt, C. Lessig, E. Fiume, [Fluid Simulation using Laplacian Eigenfunctions](https://www.dgp.toronto.edu/~tyler/fluids/FluidDynamicsLaplacianEigenfunctions.pdf), ACM Transactions on Graphics 31(1), 2012.
- H. P. Greenspan and L. N. Howard, [On a time-dependent motion of a rotating fluid](https://empslocal.ex.ac.uk/people/staff/gv219/classics.d/Greenspan_Howard63.pdf), Journal of Fluid Mechanics 17, 1963 (its first pages): how water in a vessel learns that the vessel turns.
- [Snow globe](https://en.wikipedia.org/wiki/Snow_globe) on Wikipedia, which quotes the report of 1878.
- The [Device Orientation and Motion specification](https://www.w3.org/TR/orientation-event/), and the source of [WebKit](https://github.com/WebKit/WebKit), for what a phone reports.
- [snowglobe](https://github.com/stoatworks-labs/snowglobe), another globe made with code, and a sister of this one in spirit: its water is the slowest swirl of a ball.

Used for a result that is well known, and not read again:

- G. B. Jeffery, *The motion of ellipsoidal particles immersed in a viscous fluid*, 1922.
- J. Smagorinsky, *General circulation experiments with the primitive equations*, 1963.
- G. H. Golub and J. H. Welsch, *Calculation of Gauss quadrature rules*, 1969, and G. B. Folland, *How to integrate a polynomial over a sphere*, 2001: how `water.nim` adds up over a ball without error.
- M. Müller, B. Heidelberger, M. Hennix, J. Ratcliff, *Position based dynamics*, 2007, and M. Macklin, M. Müller, N. Chentanez, T.-Y. Kim, *Unified particle physics for real-time applications*, 2014.
- The drag of a thin disc, 16 and 32/3 times viscosity, radius and speed, is in textbooks on slow flow.
"""

nbAppScript("data/what_happens_in_a_snow_globe/app.nim")
nbSave
