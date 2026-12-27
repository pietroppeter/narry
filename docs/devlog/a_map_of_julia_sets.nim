## devlog: 27 Dec 2026 14:00 side.40 | A map of Julia sets, and how deep it goes | An explorer for your finger: every point of the Mandelbrot set has a Julia set of its own, and the zoom goes on after the numbers run out of digits.
## kind: side
import std/[strutils, strformat, os, math]
import nimib
import ../blocks
import narry
import data/a_map_of_julia_sets/[digits, deep, spots, panel, ends, stills, arrays, check]

nbInit
nb.usePost()

let here = docsDir / "devlog" / "data" / "a_map_of_julia_sets"

proc power2(n: int): float = pow(2.0, -float(n))
const still = 780.0      # pixels across a picture of the explorer on a phone
let
  ends32 = whole.width / (still * power2(24))      # the numbers between 1/2 and 1 are this far apart in a float32
  ends64 = whole.width / (still * power2(53))
  closest = whole.width / places[4].width

proc kernel(): string =
  let source = readFile(here / "deep.wgsl")
  "\nThe kernel, in `deep.wgsl`:\n\n```wgsl\n" & source[source.find("@compute") .. ^1].strip & "\n```\n"

proc small(x: float): string =
  ## 1.6e-26 as 1.6 × 10⁻²⁶.
  let e = floor(log10(x) + 1e-9)
  let first = formatFloat(x / pow(10.0, e), ffDecimal, 1).replace(".0", "")
  result = (if first == "1": "" else: first & " × ") & "10⁻"
  for digit in $int(-e): result.add ["⁰", "¹", "²", "³", "⁴", "⁵", "⁶", "⁷", "⁸", "⁹"][ord(digit) - ord('0')]

proc targetsTable(): string =
  for line in readFile(here / "targets.txt").strip.splitLines:
    let f = line.split(" | ")
    result.add "| " & f[0] & " | " & f[1].replace("map of Julia sets: ", "") & " |\n"

proc shaderTable(): string =
  for line in readFile(here / "shader.txt").strip.splitLines:
    let f = line.split(" | ")
    if f.len < 8: continue
    let all = parseFloat(f[2])
    proc part(k: int): string = formatFloat(100.0 * parseFloat(f[k]) / all, ffDecimal, 1) & "%"
    result.add &"| {f[0]} | {part(3)} | {part(4)} | {part(5)} | {part(6)} |\n"

nbText: &"""
## The short version

- **The Mandelbrot set is a map.** Every point of it has a picture of its own, a Julia set, and where the point lies tells what that picture is like: one piece inside the map, dust outside.
- **The explorer below shows both at once.** Move the map with a finger, and the Julia set of the point in the ring changes with it. It is the best idea we found in the explorers that others have made.
- **A zoom ends when the numbers run out of digits**, not when the set does. On a phone's screen a `float32` ends about {insertSep($int(round(ends32 / 1000)) & "000", ',')} times closer than the whole map, and a `float64` about {power(ends64)} times.
- **There is a way around it.** Follow one point with many digits, and every other point as a small distance from that one. Then `float32` is enough for a picture {power(closest)} times closer, which *The deepest* shows.
- narry says both in a few lines: a wall of 266 Julia sets is one array with four axes, and the way around is a loop of seven lines.

## Explore it

**Tap the picture first**; until then a finger scrolls the page. Then drag to move, and pinch to go closer. The point in the ring is the one whose Julia set you see in the corner. Tap the corner, and the two change places.
"""

nbInteractive("atlas", stillAtlas(), """
**The Mandelbrot set and the Julia set of the point in its ring.** *Fly to* has five places worth the trip. *Show the path* draws where the number goes, turn after turn. *Same place in both* puts the two pictures at the same point and the same scale. *Full screen* gives each of them half of your phone.
""")

nbHowMade """
**1. One path with many digits.** When the picture stops moving, the point in the middle is followed with 168 binary digits after the point (`digits.nim` has these numbers, `follow` in `deep.nim` the path). The path is then sent to the GPU as ordinary `float32` numbers.

**2. All the other points on the GPU.** A kernel follows each pixel as a small distance from that path, and answers with three things: how many turns it stayed, how far it is from the set, and which way is uphill. It works in strips of a few rows, so that a finger that moves again can stop it. A quick, coarse picture comes first and the fine one after a short rest.

**3. While your finger moves**, nothing is computed: the last picture is moved and stretched, as a map does. New points come right after.

**4. The colours.** A second shader turns the answers into colours. The number of turns has a fraction, or there would be bands. The distance darkens the thin threads, which would otherwise fall between two pixels, and the uphill direction lights the picture from one side. In a browser without WebGPU, the same procedures in Nim do all of this on the processor, and more coarsely.
""" & codeOf("engine.nim", "see") & kernel() & """

**References**

- The small distances and the way back to 0: Claude Heiland-Allen, [*Deep zoom theory and practice*](https://mathr.co.uk/blog/2021-05-14_deep_zoom_theory_and_practice.html) and [*again*](https://mathr.co.uk/blog/2022-02-21_deep_zoom_theory_and_practice_again.html).
- The fraction of a turn, for further reading: Inigo Quilez, [*Smooth iteration count*](https://iquilezles.org/articles/msetsmooth/).
"""

nbText: """
Three things to try:

1. Drag the map slowly from its middle out over the edge. The Julia set in the corner gets thinner, and at the edge it falls to pieces.
2. Press *Rabbit*, then *Show the path*. The path goes round three places for ever, and three rooms of the rabbit meet at every joint.
3. Press *The deepest*. That small black shape is a whole Mandelbrot set.

## What the good explorers do

Pietro asked to look at other explorers first. We read about these three and opened them at the size of a phone:

| explorer | what it does best | what we took |
|---|---|---|
| [Mandala](https://mandalart.net/), by Kumar Saurabh | A long press on the map shows the Julia set of that point, and you drag to aim. Pinch, and the old picture stays until the new one is there. It changes to more digits by itself as you go down. | A Julia set that is alive while you aim. A picture that never goes blank. Digits that nobody has to choose. |
| [Mandelbrot Set Explorer](https://mandel.gart.nz/) | The Julia set of the point at the centre stands beside the map, and there is a list of places with names, such as *Seahorse Valley*. | The middle of the map is the point, so there is nothing to aim with. Places to fly to, and a link to where you are. |
| [Mandelbrot Viewer](https://math.hws.edu/eck/js/mandelbrot/MB.html), by David Eck | It goes on with as many digits as needed, says that this is much slower, and has a rich editor for colours. | It says which kind of number is at work, and when it ends. |

Two choices are ours. Mandala shows the Julia set only while you press, and here it is always there, because the pair is the point of this post. And here the GPU also draws the deep pictures, where Mandala's guide says that it hands them to the processor.

We left out what those programs do and a post does not need: turning the picture, saving posters, editing colours, other formulas.

## One rule, two pictures

Take two numbers, `z` and `c`, and repeat one thing: multiply `z` by itself and add `c`. Both are *complex* numbers, which is a way to say points on a plane. The places that `z` goes through are its **path**. Either the path stays near the middle for ever or it runs away, and once it is far enough it never comes back.

One rule with two numbers in it can be asked two questions:

- **Begin at `z = 0` and try every `c`.** The points `c` whose path stays are the **Mandelbrot set**.
- **Keep one `c` and try every beginning `z`.** The points `z` whose path stays are the **Julia set** of that `c`. (To be exact, they are the *filled* Julia set, and its edge is the Julia set.)

In narry both are the same procedure, because it does not care which of its two arrays is the picture:
""" & codeOf("arrays.nim", "stay") & """

`plane(x, y, width, rows, columns)` gives the points of a window as an array of complex numbers:
"""

nbCode:
  let window = plane(0.0, 0.0, 3.4, rows = 60, columns = 60)
  let zero = asarray(0.0) * 1'j
  let rabbit = asarray(-0.1226) + asarray(0.7449) * 1'j

  let map = stay(zero, window, turns = 50)            # one z, every c
  let julia = stay(window, rabbit, turns = 50)        # every z, one c
  echo map.shape, " and ", julia.shape
  echo "points that stay: ", sum(map == 50), " and ", sum(julia == 50)

nbText: """
## Why the map tells you

So each point of the map has a whole picture behind it. What does the map know about that picture?

In a Julia set, 0 is a special beginning. It is the only one that no other beginning shares its next step with: 2 and -2 both go to 4 plus `c`, but only 0 goes to `c`. A little over a century ago Gaston Julia and Pierre Fatou found that this one path decides for all the others:

- if the path from 0 **stays**, the Julia set is in **one piece**;
- if it **runs away**, the Julia set is **dust**: endless points, and no two of them joined.

There is nothing in between. And "the path from 0 stays" is what puts `c` in the Mandelbrot set. So the black part of the map is exactly the points whose Julia set is in one piece. This is what the line under the explorer says, and it works it out from the path of the point in the ring. It can follow only so many turns, so very close to the edge it may call a set whole that is dust.

Here is the map drawn with nothing but Julia sets, one for each of 14 by 19 points:
"""

nbSvg(still("wall.jpg", "Julia sets in 14 rows and 19 columns, which together have the shape of the Mandelbrot set", 798, 588),
  "**A wall of Julia sets.** Each tile is the Julia set of one point of the map, at the place of that point. Black is what stays. Where the tiles have black in them, the Mandelbrot set appears.")

nbHowMade """
All 266 pictures are one array with four axes: the row and the column of the tile, then the row and the column inside the tile. `c` has one number for each tile, `z` one for each place in a tile, and broadcasting makes all the pairs:
""" & codeOf("arrays.nim", "wall") & """
To lay the tiles out, the axes change places, so that the rows inside a tile come right after the rows of tiles. Then the array is read again with two axes: `reshape(permuteDims(sets, [0, 2, 1, 3]), [rows * size, columns * size])`. `pictures.nim` does it, colours it, and draws the thin lines.
"""

nbCode:
  let sets = wall(rows = 3, columns = 5, size = 8, turns = 30)
  echo sets.shape
  echo permuteDims(sets, [0, 2, 1, 3]).reshape([3 * 8, 5 * 8]).shape

nbText: """
### Twins

There is a finer kinship. Press *Twins* in the explorer: both pictures look at the same point, at the same scale.
"""

nbSvg(still("twin-map.jpg", "The Mandelbrot set around one point: thin branches", 390, 390),
  "**The map**, around the point *Twins*. The picture is 0.0004 wide.")
nbSvg(still("twin-julia.jpg", "The Julia set of the same point, around the same point: nearly the same branches", 390, 390),
  "**The Julia set of that point**, around the same place, at the same scale.")

nbText: """
Tan Lei proved in 1990 when this happens. The path from 0 has to come to a cycle that it was not in at the beginning. Around such a point, the closer you look, the more the map and the Julia set become the same picture, except that one may be turned and stretched against the other. *Twins* is a point of this kind.

## Where the numbers end

A `float32` keeps 24 binary digits and a `float64` 53. Around 0.75 the closest neighbour of a `float32` is 0.00000006 away. That sounds like enough, until you zoom. When a pixel is narrower than that, two pixels beside each other are the same number:
"""

nbCode:
  let x = asarray([-0.101096363, -0.101096364, -0.101096365], dtFloat64)
  echo astype(x, dtFloat32)[0] == astype(x, dtFloat32)[_]
  echo x[0] == x[_]

nbText: """
In the picture, columns and rows begin to repeat, then there are blocks, and at last one flat colour. Move the slider and watch the first picture go, then the second:
"""

nbInteractive("ends", stillEnds(), """
**The same place, computed in three ways.** Under each picture is how many of its 96 columns are still different numbers. A picture breaks a little before they become the same, because every sum on the way is rounded too. The `float32` ends first, the `float64` half a billion times deeper, and the third way does not end on this slider.
""")

nbHowMade """
The first two add the distance of the pixel to the place of the middle, in their own kind of number, and follow the path from there. For `float32`, every sum and every product is rounded to it. The third is `look`, which the next section explains.
""" & codeOf("ends.nim", "direct", "columns")

nbText: """
## One path, and small distances

More digits would do it, and they are slow: no processor has them ready, so each product becomes dozens of small ones, for each pixel and each turn. The way around needs them for one point only.

Say `Z` is the path of the point in the middle, followed with all the digits. A pixel beside it has a path close by, at `Z + d`, where `d` is tiny. One turn takes `Z` to `Z² + C`, and the pixel to `(Z + d)² + C + c`, where `c` is how far the pixel is from the middle. Take the first from the second, and the large parts cancel:
"""

nbMath(r"d \;\to\; (2Z + d)\,d + c", "`d` is how far the pixel's path is from the path of the middle, and `c` how far the pixel is from the middle.")

nbText: """
No place on the plane is in it any more, only small distances. A `float32` is bad at saying -0.7451185634795000624, but good at saying 0.0000000000000000003, because it keeps the zeros apart from the digits.

K.I. Martin made this known in 2013, with a program called SuperFractalThing. It had one weakness: sometimes the pixel's path passes near 0 while `Z` does not. Then `d` is as large as `Z`, the two almost cancel, and what is left has lost its digits. Pictures had wrong patches, and Pauldelbrot found a test for them, so that they could be mended with a second path. Zhuoran's remedy, told in the second of the articles below, needs no second path. When the pixel is nearer to 0 than to the path, **go on beside the same path from its beginning**, which is 0. Claude Heiland-Allen's two articles, in the sources, tell this story in detail.

With arrays:
""" & codeOf("arrays.nim", "stayBeside") & """

`path[at]` is the line to look at. After a while each pixel is at another place of the path, so `at` is a whole picture of positions, and the brackets fetch the right `Z` for every pixel at once.

Around *Twins*, in a window 10⁻²⁰ wide:
"""

nbCode:
  let spot = places[2]
  let known = follow(long(0.0), long(0.0), parseLong(spot.x), parseLong(spot.y), limit = 600)   # many digits, one point
  let path = asarray(known.x) + asarray(known.y) * 1'j

  let around = plane(0.0, 0.0, 1e-20, rows = 24, columns = 24)
  let plain = stay(zero, path[1] + around, turns = 600)
  let beside = stayBeside(path, around, turns = 600)
  echo "float64 alone: ", uniqueValues(plain).size, " different count for ", plain.size, " points"
  echo "beside a path: ", uniqueValues(beside).size, " different counts, from ", min(beside), " to ", max(beside)

nbText: &"""
Alone, every point of the window is the same `float64`, so all of them get one answer. Beside the path, each has its own.

*The deepest* in the explorer is {power(closest)} times closer than the whole map. If the first map were drawn at that scale on your phone, it would be more than a billion light years wide:
"""

nbSvg(still("deepest.jpg", "A tiny Mandelbrot set inside a wreath of spirals", 600, 600),
  &"**The deepest place of the explorer**, {small(places[4].width)} wide: a whole Mandelbrot set. Its middle is a point whose path comes back to 0 after 309 turns.")

nbHowMade """
Nobody finds such a place by hand. A small set hides wherever the path from 0 comes back to 0 after some number of turns. So we took a deep point near the seahorses, looked for the number of turns after which a small disc around it first covers 0, which was 309, and then solved "after 309 turns the path is at 0" for `c`, with Newton's method and many digits. Newton's method makes a guess, looks at the slope, and goes to where a straight line would reach 0, again and again.

The picture is `look` of `deep.nim`, with up to 9,000 turns and four points for each pixel, coloured by `colours.nim`.
""" & codeOf("deep.nim", "look")

nbText: &"""
The explorer stops at a width of {small(deepest)}. Further down a pixel is about as small as the smallest number that a `float32` can hold with all its digits, and that is another end, of the zeros this time.

## Is it right?

A wrong picture of this kind looks just as good as a right one, so we asked. The slow way, which nobody can doubt, follows every point with all the digits. `check.nim` compares it with the quick way on five windows of 14 by 14 points, and then the loops with narry's arrays on two windows:

| target | what it printed |
|---|---|
{targetsTable()}
The one wrong point is at *The deepest*, next to the edge of the small set, and it leaves about a hundred turns late.

The kernel is `float32` and the loops are `float64`. On 96 by 96 points for each place:

| place | the same turns | within one turn | further apart | one stays, the other leaves |
|---|---:|---:|---:|---:|
{shaderTable()}
The points that differ are close to the edge, where the smallest rounding sends a path another way. You cannot see it in the picture, but do not measure anything with it.
"""

nbNote("""
- An iPhone, or Safari. The fingers were tried in Chromium at a phone's size: a drag, a pinch, a tap, full screen.
- A real GPU. The kernel ran on a GPU made of software, so there is no number here for how fast it is on yours.
""", nkQuestion, "Not checked")

nbText: """
## What this taught narry

- **A picture of positions between the brackets works**, on the three targets: `path[at]`, with another position for each pixel, was typed as we thought it and was right at once.
- **`where` and one more line are all that a change of mind takes.** Going back to the beginning of the path is one mask and two calls to `where`. In the kernel it is an `if`.
- **The explorer's own pictures are not narry's.** Thousands of turns on every pixel, stopped as soon as a finger moves, is work for one kernel, and narry's GPU backend has no way to keep such a loop there. We say so and do not ask for it: the same thing was found with [the game of life](../the-game-of-life-on-a-gpu/).
- **narry needs no numbers with more digits for this.** Only one point is followed with them, by a small file in this post's folder. They are not worth a dtype.
- **For the figures of this site**: one that follows a finger waits for a tap, or the reader cannot scroll past it, and it listens on its whole frame. Our first test dragged on the small picture, and the page went away under the finger. `fingers.nim` has the drag, the pinch and the wheel, for the next figure that needs them.

One picture was left out, and it is proposed as a quest: the **Buddhabrot**, which marks every place that the leaving paths go through.

## Sources

Read:

- Claude Heiland-Allen, [*Deep zoom theory and practice*](https://mathr.co.uk/blog/2021-05-14_deep_zoom_theory_and_practice.html) (2021) and [*Deep zoom theory and practice (again)*](https://mathr.co.uk/blog/2022-02-21_deep_zoom_theory_and_practice_again.html) (2022): small distances, what went wrong with them, and going back to 0.
- Robert Munafo, [*Perturbation methods*](https://mrob.com/pub/muency/perturbationmethods.html): the history, back to 1992.
- Mandala's field guide: [*Julia sets*](https://mandalart.net/learn/julia/), [*Deep zoom*](https://mandalart.net/learn/deep-zoom/), [*How a frame gets fast*](https://mandalart.net/learn/performance/), and its [list of controls](https://mandalart.net/features). If you want to go on after this post, go there.
- David Eck, [*Mandelbrot Viewer, info and instructions*](https://math.hws.edu/eck/js/mandelbrot/MB-info.html).
- Wikipedia, [*Julia set*](https://en.wikipedia.org/wiki/Julia_set): one piece or dust, and where to find Tan Lei's theorem.

Not read, and good to know: Tan Lei, *Similarity between the Mandelbrot set and Julia sets*, Communications in Mathematical Physics 134 (1990), whose theorem we tell after Wikipedia and Mandala's guide. The desktop program XaoS and the iPhone app Frax are praised by many for moving smoothly, and we could not try them.

Here, before this: [A Mandelbrot set, broadcast](../a-mandelbrot-set-broadcast/) and [What is a shader?](../what-is-a-shader/).
"""

nbAppScript "data/a_map_of_julia_sets/app.nim"

nbSave
