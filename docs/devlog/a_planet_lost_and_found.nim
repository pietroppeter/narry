## devlog: 26 Dec 2026 05:30 side.21 | A planet lost, and found with least squares | In 1801 a new planet was followed for six weeks and lost behind the sun. The nineteen sightings of that winter, the orbit that fits them best, and where it says to look in December. Drag a sighting, and the orbit follows.
## kind: side
import std/[strutils, strformat, os, math]
import nimib
import ../blocks
import narry
import data/a_planet_lost_and_found/[sightings, orbit, study, pictures, check, app]

nbInit
nb.usePost()

let here = docsDir / "devlog" / "data" / "a_planet_lost_and_found"
for line in readFile(here / "targets.txt").strip.splitLines: doAssert "orbit: ok" in line, line
let checked = checkOrbit()
doAssert "orbit: ok" in checked

proc part(first: string): string =
  ## The procedure of orbit.nim that starts with `first`, as a fence.
  let lines = readFile(here / "orbit.nim").splitLines
  var i = 0
  while i < lines.len and not lines[i].startsWith(first): inc i
  doAssert i < lines.len, "orbit.nim has no line starting with " & first
  var j = i + 1
  while j < lines.len and lines[j].startsWith(" "): inc j
  "```nim\n" & lines[i ..< j].join("\n") & "\n```\n"

proc f(x: float; digits = 1): string = formatFloat(x, ffDecimal, digits)
proc root(m: Array): float = toFloat(sqrt(mean(m * m)))

# ---- the numbers the text speaks of
let sky = piazzi()
let first = guess(sky)
let best = bestOrbit(sky, first)
let round1 = bestOrbit(sky, first, circle = true)
let gauss = gaussFourth()
let e = elements(best)
let m = missesOf(best, sky)
let (off, offCircle, offGauss) = (offBy(best), offBy(round1), offBy(gauss))
let noise = toFloat(sqrt(sum(m * m) / float(2 * days - 6)))
let (most, circleMost) = (toFloat(max(abs(m))), toFloat(max(abs(missesOf(round1, sky)))))
let modern = withModernSun()
let offModern = offBy(bestOrbit(modern, best))
let doubt = unsure(best, sky, noise)
let flat = unsure(leaning(best, 0.1 - e.lean), sky, noise)
let there = zach()
let (foundLong, foundLat) = (toFloat(there.long[0] % 360.0), toFloat(there.lat[0]))
doAssert abs(off.along) < 1.0 and abs(offCircle.along) > 10.0 and flat > 2.0 * doubt

nbText: """
On the first evening of 1801 Giuseppe Piazzi, in Palermo, saw a small star that was in no catalogue. The next evening it had moved. He followed it
for six weeks, fell ill, and by the time the astronomers of Europe had his numbers it was in the sun's glare. It would come out on the other
side months later, somewhere. Where?

Here are his sightings, and an orbit that narry, our array library for Nim, fits to them in your browser:
"""

nbInteractive("planet", firstPanel(), """
**Drag a dot up or down.** The line of text under the first picture says how far the orbit then is from Ceres in December. The first picture shows how far north or south of the best orbit each sighting is, in seconds of arc: 60″ is a thirtieth of
the full moon. The other two show where the orbit sends you in December, and what it looks like (thick: the six weeks Piazzi saw). Then try *a wild one*, which moves the last sighting by 120″,
and change *least squares* to *least sizes*: they are two rules for choosing the best orbit, both explained below.
""")

nbText: """
Each time you move a dot, your browser fits the orbit again, with the program that this post explains: it is written in Nim and compiled to JavaScript. The tables and the other pictures were computed by the same code when the page was built.
narry does the arithmetic on arrays, so that many orbits and all the nights are computed in one call. It also solves the least squares and draws the random errors of a later section. The astronomy on top of it was written for this post.
"""

nbNote(&"""
- **Six weeks were enough.** Planets move on ellipses, and the ellipse that fits best misses Piazzi's numbers by {f(root(m))}″ (the root of the mean square). Ten months later it is {f(abs(off.along))}° from the place where the planet was
  found: less than two full moons. The circle that fits best is {f(abs(offCircle.along))}° off.
- **Gauss's own ellipse did better.** The one printed in December 1801, put in the same code, is {f(abs(offGauss.along))}° off, and gives the places in the sky that he printed for seven nights, to about a minute of arc.
- **A small error grows.** Move the last dot by 60″, and the place in December moves by two degrees. Least squares makes that worse than the other rule, least sizes, because it counts a miss by its square: it listens most to who shouts loudest.
- **We did not find least squares in Gauss's work of 1801.** The sources we read show that he put ellipses through three sightings, and then corrected them against the rest.
""", nkDone, "What was found")

nbText: """
## The story

A comet, or a planet? It had no haze, and it moved slowly and evenly. If it was a planet, it was the one people had been waiting for: the distances of
the planets from the sun seemed to follow a rule, Bode's, with an empty place at 2.8 times the distance of the earth. Piazzi named his Ceres Ferdinandea.

In September 1801 Franz Xaver von Zach printed all the sightings in his journal, the *Monatliche Correspondenz*. In
autumn everyone looked. The journal gave places to look at, from circles and from an ellipse of Burckhardt's, and nothing was there.

In December it printed the numbers of "Dr. Gauss in Braunschweig", who was 24. They sent the astronomers 6 to 7 degrees farther east than all the earlier orbits. Not everybody was persuaded. On 1 January
1802 old Lalande, the French astronomer, still wrote to Zach that a small arc fits any curve, and that the least error is enough to bend the orbit one way or another. A fair objection, and we can test it below.

Zach had by then seen it. On 7 December (an astronomer's day began at noon, so by our clocks it was almost seven in the morning of the 8th) he had noted a faint star he did not know, near the place Gauss gave. Then clouds, for weeks.
Only on the last night of the year was the sky clear enough to be certain: the star was gone from its place, so it had moved. The next night, a year to the day after Piazzi, Wilhelm Olbers found it on his own in Bremen. He wrote that without Gauss's work "I at least would not have looked for it so far
to the east".

## What a sighting says, and what it does not

A telescope gives two angles, and no distance. Each of the nineteen nights is a line from the earth into the sky, with Ceres somewhere on it. Here is
the first night as it was printed: the hour, the two angles, the longitude of the sun (each as three numbers: whole, minutes, seconds), and the logarithm of the sun's distance.
The sun is there because it tells where the earth was.
"""

nbCode:
  echo printed()[0, _]

nbFold "The whole table, and where it comes from":
  nbText "It is the table of the *Monatliche Correspondenz*, September 1801, page 280, read from a scan. The machine's reading of the old type is full of wrong digits. Each " &
    "number was settled with the others beside it, as the first lines of the file say. Piazzi found five more nights without a declination, and they are left out.\n\n" &
    codeOf("sightings.nim", "printed")

nbText: &"""
What we want is an **orbit**, and an orbit is six numbers: where the body is at one moment (three numbers) and how fast it goes (three). The sun does the rest. Thirty-eight angles, six
unknowns: more than enough, if the angles were perfect.

Going from an orbit to what is seen is the easy direction. The first half of it, where the body is on a given day, is one procedure. Three hundred years of astronomy fit in it, for many orbits and many days at once:

{part("proc along*")}
In this code `gauss` is a number: the angle, in radians, that the earth moves in a day. Gauss used it as a constant, and it ties the times to the distances. `size` is the length of an arrow, and `expandDims` adds an axis of length 1, so that orbits, nights and the three directions broadcast against each other.

The line in the loop solves Kepler's equation, which links the time to the place on the ellipse. A planet hurries near the sun and dawdles far from it, and no formula gives its place at a given time. So the
equation is solved by trying: guess, see how far off it is, correct. Eight times is plenty, for all orbits and days together.

The second half is another procedure, `seenFrom`. It subtracts the earth's place from the body's, which leaves an arrow from the earth to the body, and turns that arrow into two angles. Light takes some twenty minutes from Ceres to the earth, so `seenFrom` uses the place where Ceres was when the light left it. Its code is in `orbit.nim`, in the fold *Everything else this page was built with* at the end.

## The orbit that misses least

The way back, from what is seen to the orbit, has no formula either. So: start from some orbit, compare what it says with what Piazzi saw, and change it to miss less. **Miss less**
needs a meaning, for thirty-eight misses at once. Here is the one that Adrien-Marie Legendre printed in 1805, under the name of least squares: make the sum of their squares as small as it can be.
"""

nbMath(r"\min_{\text{orbit}} \; \sum_{i=1}^{38} \left(\text{seen}_i - \text{computed}_i\right)^2", "The seen and computed angles are the two of each night.")

nbText: &"""
If the misses changed along straight lines when the orbit changes, one step would do. They nearly do, when the step is small. So we take several, and each step has three parts. Compute
the misses. Nudge each of the six numbers a little and see how every miss answers, which gives a table of 38 rows and 6 columns, the slopes. Find the change of the six numbers that makes the sum of the squares
least, if the slopes stayed as they are. That last part is a system with more equations than unknowns, and `pinv`, the pseudoinverse of the table, times the misses is its least squares answer. narry makes `pinv` from a singular value decomposition, a way to take a table apart that it has had [since yesterday](../qr-eigenvalues-and-singular-values/).

In `bestOrbit`, the branch after `else` is for the other rule, least sizes. It multiplies each miss by a weight, one over the root of its size, so that the square of the product is the size of the miss.

A `Sky` holds the sightings and where the earth was at each. `misses`, also in `orbit.nim`, gives the thirty-eight angles seen minus the computed ones, in seconds of arc, with a row for each orbit. `missesOf` does the same for one orbit.

{part("proc slopes*")}
{part("proc bestOrbit*")}
To begin, a circle at Bode's 2.8 through the first sighting and the last. The misses shrink fast (a typical miss is the root of the mean square, and in December plus is east of the place where Ceres was found):
"""

block:
  var rows = "| steps | a typical miss | off in December |\n|---:|---:|---:|\n"
  for turns in 0 .. 5:
    let o = if turns == 0: first else: bestOrbit(sky, first, turns = turns)
    let r = root(missesOf(o, sky))
    rows.add &"| {turns} | {f(r)}″ | {f(offBy(o).along)}° |\n"
  nbText rows

nbText: &"""
When the orbit stops changing, half the length of the ellipse is {f(e.size, 3)} times the earth's distance, almost Bode's number. To check our code, we gave the same table to SciPy's least squares, with other formulas for the orbit. It finds the same orbit to six decimals.

A circle is an ellipse with two conditions more: the body moves at a right angle to the line to the sun, and at the one speed that keeps the distance the same. Fitted the same way, it cannot follow the sightings:
"""

block:
  let day = toFloats(sky.day)
  let bent = toFloats(3600.0 * (sightOf(round1, sky).long - sightOf(best, sky).long) * cos(sky.lat * (PI / 180.0)))
  nbSvg(strip(curve(day, bent, "his") & dots(day, toFloats(m)[0 ..< days]), "Sightings on a level line, and the best circle that bends away from them"),
    &"**The circle bends away.** How far east or west of the best ellipse the sightings are (dots), and the best circle (purple), in seconds of arc. The circle misses the sightings by up to {wholeNumber(circleMost)}″, the ellipse by {wholeNumber(most)}″ at most.")

nbHowMade """
**1.** The best ellipse and the best circle, from `bestOrbit`, with `circle = true` for the second. This adds two misses that come from no sighting: they are zero only when the direction and the size of the speed are those of a circle.

**2.** For each night, the longitude the circle gives minus the one the ellipse gives, and the longitude seen minus the ellipse's, both made smaller by the cosine of the latitude, so that they are lengths on the sky.

**3.** The drawing:
""" & codeOf("pictures.nim", "curve", "dots", "strip") & """

**References**

- The sightings: *Monatliche Correspondenz*, September 1801, page 280.
"""

nbText: """
## Where to look in December

Now let ten months go by. This is the sky when Zach looked, east to the left:
"""

let journal = (long: 165.0 + 22.0 / 60.0, lat: 10.0 + 23.0 / 60.0)
doAssert foundLong - journal.long > 8.0
let circleSight = sightOf(round1, there)
let ourSight = sightOf(best, there)
let gaussSight = sightOf(gauss, there)
nbSvg(skyMap([Mark(long: toFloat(circleSight.long[0] % 360.0), lat: toFloat(circleSight.lat[0]), class: "fill-round", name: "our circle", under: false),
    Mark(long: journal.long, lat: journal.lat, class: "fill-seen", name: "the journal's", under: true),
    Mark(long: foundLong, lat: foundLat, class: "fill-found", name: "found here", under: true),
    Mark(long: toFloat(ourSight.long[0] % 360.0), lat: toFloat(ourSight.lat[0]), class: "fill-ours", name: "our ellipse")], "A map of the sky with four places"),
  &"**Circles send you to the wrong place.** The black disc is where the journal's November issue, which assumed a circle, said to look on 7 December, {f(foundLong - journal.long)}° from where Ceres was. The lines of the map are longitudes, counted along the sun's path, and latitudes, counted up from it.")

let cloud = shaken(sky, best, 60)
let spread = toFloat(std(asarray(cloud.long)))
var marks: seq[Mark]
for i in 0 ..< cloud.long.len: marks.add Mark(long: cloud.long[i], lat: cloud.lat[i], class: "fill-round", small: true)
marks.add Mark(long: foundLong, lat: foundLat, class: "fill-found", name: "found here", under: true)
marks.add Mark(long: toFloat(gaussSight.long[0] % 360.0), lat: toFloat(gaussSight.lat[0]), class: "fill-his", name: "Gauss")
marks.add Mark(long: toFloat(ourSight.long[0] % 360.0), lat: toFloat(ourSight.lat[0]), class: "fill-ours", name: "ours")

nbText: &"""
Is {f(off.along)}° much? The misses of our orbit say that the sightings have errors of about {f(noise)}″: a little more than its typical miss of {f(root(m))}″, because the orbit was fitted to those same errors. Had they fallen another way, the orbit would be another. To see how far December moves for that reason alone, we made sixty other winters: what our best orbit
would have shown on the nineteen nights, plus errors of that size from narry's random numbers, fitted again each time.
"""
nbSvg(skyMap(marks, "A closer map: sixty small dots in a row, with the place found, Gauss's and ours", nearPart),
  &"**Sixty other winters.** A closer look at the same sky. Each small dot is where we would have looked, had Piazzi's errors fallen another way. They lie along a line: the sightings know the latitude well, and the longitude to about {f(spread, 2)}°.")

nbHowMade """
**1.** The misses of the best orbit give the size of one error. `standardNormal` draws thirty-eight errors of that size for each winter:
""" & codeOf("study.nim", "shaken") & """

**2.** The map, in longitude and latitude, and its discs:
""" & codeOf("pictures.nim", "skyMarks", "skyFrame", "skyMap") & """

**References**

- The place where it was found: Zach's sighting of 7 December, *Monatliche Correspondenz*, February 1802. He measured the angle along the equator, and only estimated the one up from it.
- The black disc of the map before this one: the same journal, November 1801, page 581.
- Making new data from a fit and fitting it again is the [parametric bootstrap](https://en.wikipedia.org/wiki/Bootstrapping_(statistics)).
"""

nbText: &"""
How far December spreads can also be computed from the slopes, without random numbers, because they say how the orbit moves with each sighting, and how December moves with the orbit. The standard deviation of its longitude is {f(doubt, 2)}°. The place found is {f(abs(off.along) / doubt)} times that far from ours, so Piazzi's errors alone are a poor excuse. A part comes from the sun. Every sighting is made from the earth, and we know where the earth was from the place of the sun: seen from the sun, the earth is in the opposite direction.
With the sun from a modern formula, in place of the tables of 1801, the same fit is {f(abs(offModern.along), 2)}° off, not {f(abs(off.along), 2)}°. We also leave out the nodding of the earth's axis, the few thousand kilometres between
Palermo and the middle of the earth, and the pull of the other planets. How much of the rest each of these explains, we did not measure.

Gauss was good, and a bit lucky. The ellipse on the map is the fourth and last that he printed in December 1801. Before he heard that Ceres was found he made a fifth, with a more careful calculation that did count the nodding and the place of Palermo. The fifth was farther off than the fourth, on the other side, and he himself called it chance that the fourth came closer.

## Was Lalande right?

He had said that the least error would bend the orbit. The sixty dots above say how much: errors of a few seconds of arc in winter become a third of a degree in December. Gauss had an answer ready, in a letter Zach printed. What saves us, he
said, is that the orbit **leans**: its plane makes an angle with the plane of the earth's orbit. Without that angle Ceres would always be seen on one line in the sky, the path of the sun, and its latitude would always be zero. So half of the thirty-eight angles would say nothing about the orbit,
and after a year the uncertainty could be a couple of signs of the zodiac, which are 30° each.

We can lean it. Take the best orbit, turn it about the line where the two planes cross, so that it leans more or less, and compute how unsure the longitude in December is, with the same nights and the same errors:
"""

block:
  var rows = "| the orbit leans by | December is unsure by |\n|---:|---:|\n"
  for lean in [0.1, 2.0, 5.0, e.lean, 20.0, 30.0]:
    rows.add &"| {f(lean)}°" & (if lean == e.lean: " (Ceres)" else: "") & &" | {f(unsure(leaning(best, lean - e.lean), sky, noise), 2)}° |\n"
  nbText rows

nbText: &"""
He was right about the direction: without the lean, we would be {f(flat / doubt)} times as unsure. But even then December is unsure by less than a degree, no disaster. Gauss had reasoned from three sightings. Without latitudes, he wrote, infinitely many ellipses go through three of them, and an ellipse that does cannot be far from the other sightings either, in so short a time. Our table counts all nineteen nights, and together they hold the orbit better than he feared.

## One wild sighting

Suppose the last night had gone wrong: a cloud, a tired eye, a 3 read as a 5. Press *a wild one* above, or look at this chart, for errors of up to 600″:
"""

const wilds = [0.0, 10.0, 20.0, 40.0, 60.0, 120.0, 200.0, 300.0, 400.0, 500.0, 600.0]
var bySquares, bySizes: seq[float]
for w in wilds:
  bySquares.add abs(offBy(bestOrbit(withWild(sky, w), best, turns = 30)).along)
  bySizes.add abs(offBy(bestOrbit(withWild(sky, w), best, sizes)).along)
doAssert abs(bySizes[^1] - bySizes[4]) < 0.01 and bySquares[^1] > 15.0
nbSvg(wildChart(@wilds, bySquares, bySizes, "Two lines: least squares goes up with the error, least sizes stays low"),
  &"**What a square does to an error.** Across, how far wrong the last latitude is. Up, how far off December is. At 120″ least squares is {f(bySquares[5])}° off. Least sizes is {f(bySizes[5])}° off, there and ever after.")

nbHowMade """
**1.** The last latitude is moved north by so many seconds, and both rules start from the best orbit of the true sightings:
""" & codeOf("study.nim", "withWild", "offBy") & """

**2.** Least sizes is computed by least squares again and again. A square divided by the size of the miss is the size again, so in each round a miss is multiplied, before squaring, by one over the root of its size in the round before. The code is in `bestOrbit`, above.

**3.** The drawing:
""" & codeOf("pictures.nim", "wildChart") & """

**References**

- Gauss, *Theoria motus* (1809), section 186, on both rules.
- [Iteratively reweighted least squares](https://en.wikipedia.org/wiki/Iteratively_reweighted_least_squares).
"""

let plain = bestOrbit(sky, best, sizes)
let met = toInt(sum(asarray(abs(missesOf(plain, sky)) < 0.05, dtInt64)))
doAssert met == 6
nbText: &"""
A miss of 100″ counts a hundred times as much as a miss of 10″, not ten times. So with least squares the orbit bends towards the wild sighting, and fits most of the good ones worse.

*Least sizes* adds up the sizes of the misses, without squares. That rule is older: it is Boscovich's, and Laplace used it too. Gauss knew exactly what it does. Such a solution, he wrote, meets as many of the angles perfectly
as there are unknowns, and the others only help to choose which. Our orbit has six unknowns, and of our thirty-eight angles the rule meets {met} to within a twentieth of a second, and misses the rest. If a sighting moves one second farther from the orbit, its miss grows by one second, and so it does for every orbit that passes on the same side of it. All their sums grow alike, and the best one stays the best. That is why it stays calm: once a sighting is on the wrong
side, how far wrong no longer matters.

Why square, then? Gauss's reason in 1809 was partly that the other even powers of the misses, the fourth or the sixth, lead "into the most complicated calculations". Least sizes costs more too: here one least squares fit takes a handful of steps, and least sizes takes dozens. His other reason was about ordinary errors, where small ones are common and large ones rare, as on a bell curve. For those, he showed, the orbit with the least squares is the most probable one.

## What did Gauss really do?

The story is often told as the first triumph of least squares. This is what the pages say.

- The *Monatliche Correspondenz* of December 1801 tells how he worked. He took three nights, 2 and 22 January and 11 February, and put an ellipse through them "by a method of his own". He made a second one in the same way and compared it with all the sightings. The misses were small but had a pattern, so he corrected the ellipse, twice. The fourth ellipse is the one that we used above. Squares are not mentioned.
- In 1805 Adrien-Marie Legendre printed the rule of least squares, with its name, for the orbits of comets. It puts among the errors, he says, "a sort of equilibrium" that keeps the extremes from having their way.
- In 1809 Gauss published his book, and wrote that he had used "our principle", least squares, since 1795. In the preface he adds that hardly a trace of resemblance remains between the way he first computed Ceres and the one in the book.

So a quarrel about who was first followed, and historians still discuss it. We can only say that these pages neither show least squares in the work of 1801 nor exclude it.

To compare Gauss's fourth ellipse with ours, we had to turn the numbers he printed into the six numbers of our orbits. This procedure does it: size, eccentricity (how far from a circle), the angles and a date go in, and six numbers come out.

{part("proc fromElements*")} For seven nights, from 25 November to 31 December 1801, the result gives the places he printed, all within 1.5 minutes of arc. The build of this page checks it.

## What this taught narry

- **Many orbits at once did away with a derivative.** The slopes need no formula of their own: twelve orbits, each with one number changed a little, are one array with a row each, and one call gives all the slopes. The price is in the code for the shapes: {readFile(here / "orbit.nim").count("expandDims(")} calls of `expandDims` in `orbit.nim`, to say which axis is the orbits, which the nights and which the three directions.
- **A number is welcome in some functions and not in others.** `x % 360.0`, `maximum(x, 0.01)` and `atan2(x, 1.0)` compile. `remainder(x, 360.0)` does not, though it is the same function as `%`. Filed on the [roadmap](../../roadmap/) as a small step, *A number in every function of two arrays*.
- **`pinv` stands in for `lstsq`.** `pinv(A) ∙ b` reads well and was right every time here. A `lstsq` is planned already, in the step on what lies beyond the standard, and this page is a test for it: the same orbit must come out.
- **One text, three targets.** The same source gives the same orbit with Nim, with Nimony (the new Nim compiler) and in JavaScript. A backend is the part of narry that computes. The one that first records the operations, and runs them when the numbers are read, gives the same misses to the last bit. Nimony refused two procedures that gave `result` a value only inside a loop: it wants one before the loop, as in `bestOrbit`, where `result = start` comes first. This is a known difference between the compilers.

What could come next, in the same spirit:

- **The pull of Jupiter.** Our ellipse is alone with the sun. Let nine bodies pull each other, step by step, and see how fast Ceres leaves its ellipse.
- **How wrong is a satellite?** The same least squares in your pocket: a receiver hears a few satellites and works out where it is, and the time as well.
- **A line that forgives.** One wild point, and rules between the square and the size (Huber's and others): drag the point and watch when each rule lets go.

## Sources

- Franz Xaver von Zach, editor, *[Monatliche Correspondenz](https://archive.org/details/bub_gb_MZwAAAAAMAAJ)*, volume IV, 1801: the sightings (September, page 280), the places to look at (November, page 581), Gauss's ellipses (December, pages 638 to 649).
- The same, *[volume V](https://archive.org/details/bub_gb_x3EEAAAAQAAJ)*, 1802: how Ceres was found again, with the letters of Lalande, Gauss and Olbers (February, from page 170).
- Giuseppe Piazzi, *Della scoperta del nuovo pianeta Cerere Ferdinandea*, Palermo, 1802: his own account.
- Carl Friedrich Gauss, *[Theory of the Motion of the Heavenly Bodies](https://archive.org/details/motionofheavenly00gausrich)*, translated by Charles Henry Davis, 1857: the preface, and sections 175 to 186.
- Adrien-Marie Legendre, *[Nouvelles méthodes pour la détermination des orbites des comètes](https://archive.org/details/nouvellesmthode00legegoog)*, 1805, pages 72 and 73.
- The German, Italian and French were read in machine-made text of the scans, and the translations are ours. What historians wrote since was not read.
"""

nbAppScript "data/a_planet_lost_and_found/app.nim"
nbSave
