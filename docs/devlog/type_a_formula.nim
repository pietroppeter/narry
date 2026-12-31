## devlog: 27 Dec 2026 13:30 side.39 | Type a formula, see its landscape | You type a formula of x and y, and it becomes a map with hills and seas that moves under your fingers. How a typed line becomes a function in a language that compiles first, why it should be read once and not once for every point, and a map full of rings that are not there.
## kind: side
import std/[base64, math, os, strformat, strutils, tables, algorithm]
import nimib
import narry
import ../blocks
import data/type_a_formula/[formula, ways, picture]

nbInit
nb.usePost()

let here = docsDir / "devlog" / "data" / "type_a_formula"

# ---- the times, in nanoseconds a point: the better of two runs
var times: Table[string, float]
var machine = ""
for line in readFile(here / "times.txt").splitLines:
  let p = line.split(" | ")
  if p[0] == "machine": machine = line[10 .. ^1].replace(" | ", ", ")
  elif p.len == 5:
    let key = p[0 .. 3].join("|")
    times[key] = min(times.getOrDefault(key, 1e30), parseFloat(p[4]))
const valleys = "log(1 + (x^2 + y - 11)^2 + (x + y^2 - 7)^2)"
proc ns(target, way: string; text = valleys; points = 99856): float = times[[target, way, text, $points].join("|")]
proc shown(x: float): string = (if x < 1: &"{x:.2f}" elif x < 10: &"{x:.1f}" else: insertSep(wholeNumber(x), ','))
proc gain(target, text: string): float = ns(target, "each", text) / ns(target, "arrays", text)

nbText: &"""
A line such as `sin(x) * cos(y)` gives a number for every place of the plane. Take that number for a height, and the line is a landscape. The figure below draws it while you type.

The figure is a program in Nim, compiled to JavaScript when this page was built, and it runs in your browser, on the processor and not on the GPU. narry, our array library for Nim, computes the heights and the colours. Plain Nim, without narry, reads the line you type.

What came out (the times were measured before, on a computer in the cloud, not on your phone):

- **Nim compiles a program before it runs, and yet the formula you type becomes a function**, with about 300 lines of Nim and nothing to download. They cut the line into a list of small steps.
- **The list is best read once, with every step done on a whole array.** Reading it again for every point gives the same numbers, and is slower. For about 100,000 points, compiled to C, reading for every point takes {shown(gain("C", valleys))} times as long for a formula of 18 steps. For `sin(x) * cos(y)` it takes {shown(gain("C", "sin(x) * cos(y)"))} times as long, because it also takes every sine and cosine again at every point.
- **For the colours, a function called for every point is faster than operations on whole arrays.** The colours come from a function with choices in it, such as whether a contour line passes here, and that function is known when the page is built. There `vectorize`, narry's new way to carry a function of your own over an array, is {shown(ns("Node", "paint arrays") / ns("Node", "paint each"))} times faster than arrays in JavaScript, and simpler to read.
- **A map can show what is not there.** Seen from far away, `sin(x^2 + y^2)` is a carpet of rings in rows. Only the ones around the middle are real.

## Play

Tap the picture to wake it: then one finger moves it, two zoom, and a tap tells the height of a place. The letters are x, y, **r** (how far from the middle), **a** (the angle) and **t** (the time in seconds, which makes the picture move). A multiplication may be left out, so `2x` is fine. Under the picture stands how many points it has and how many milliseconds it took.
"""

proc still(): string =
  "<div class=\"app-photo app-land\"><svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 600 600\" role=\"img\" aria-label=\"Hills and holes, one beside the other\">" &
    "<image width=\"600\" height=\"600\" href=\"data:image/jpeg;base64," & encode(readFile(here / "hills.jpg")) & "\"/></svg></div>"

nbInteractive("landscape", still(), "Blue is below 0 and deeper blue is lower. Land goes from green over gold and purple to white at the top. The dark lines join places of one height. *Copy a link* gives the address of your own landscape.")
nbHowMade(&"""
1. The line is cut into steps by `parse` (section 2), and the steps run on two arrays, a row of x and a column of y (section 3).
2. Every height gets a colour, some light and perhaps a contour line, by one function that `vectorize` carries over the picture (section 4).
3. While something moves, the picture has only as many points as take about 22 ms. When it rests, it has one for every point of the screen, up to 810,000.

The fingers are followed by `fingers.nim`, written for the explorer of Mandelbrot and Julia sets, another side quest (a small project that uses narry for something playful, as this one does).
{codeOf("app.nim", "examples")}""")

nbText: """
Three to try, if you want a place to start:

- *Four valleys* is David Himmelblau's function, a test for programs that look for the lowest point. It is 0 in exactly four places. Tap in a valley and see how close you come.
- Type `x^2 - y^2`, then add `+ 3sin(3x)`, one sign at a time. The map keeps the last formula that made sense, and says what it does not understand.
- `floor(x) + floor(y)` is a staircase, and `max(sin(x), sin(y))` is a roof.

## How a line becomes a function

When a Nim program runs, its compiler has gone home: it is not part of the program, so a page cannot ask it to compile your line. JavaScript could: a browser turns text into a function when asked. Python could too, and [narry runs in Python in a page](../narry-in-pyscript/), after a download of several megabytes. We wanted a figure that is there at once and shows how it is done, so it brings its own small reader of formulas.

The reader turns the line into a list of steps, and the steps work on a pile of numbers, which is an old trick. A number or a letter is put on the pile. An operation takes what it needs from the top and puts its answer there. These are the steps of `2x + sin(y)`:
"""

nbCode:
  let f = parse("2x + sin(y)")
  for step in f.steps: echo step.op, (if step.op == opNumber: " " & $step.value else: "")

nbText: """
So 2 and x go on the pile, `*` takes both and leaves 2x. Then y, and `sin` takes it and leaves sin(y). Then `+` takes the two that are left. No brackets are needed any more, because the order says it all.

The reader first cuts the text into numbers, names and signs. How does it know that `*` comes before `+`? From the way its procedures call each other. One, `expression`, reads a sum, and it asks another, `product`, for each of its parts. That one reads a product and asks a third for its factors, down to a letter or a pair of brackets, inside which a new sum begins. So a product is finished before it is added to anything. In the code, `p.on("+")` asks whether the next sign is a plus, `p.step()` goes past it, and `p.put(op)` adds a step to the list. `p.signed()` reads one factor, with a minus before it if there is one. The branch with `tkNumber` and `tkName` is for `2x`, where a number, a name or a bracket follows with no sign between, and `p.raised()` reads that factor with its power:
"""
nbText: codeOf("formula.nim", "expression(p: var Parser) =", "product")
nbText: """
Phones made some of the rules. An iPhone writes − for minus and starts a line with a capital letter, so both are understood. A bracket missing at the very end is taken as there, or the picture would go dim, as it does for a mistake, while you type. And because a formula can be read in more than one way, the figure says how it was read:
"""
nbCode:
  for text in ["-x^2", "x/2y", "2^-x", "xsin(y", "X² − 1", "2 + sinus(x)", "x + * y"]:
    let f = parse(text)
    echo text, "   ->   ", (if f.error == "": f.written else: f.error)
nbNote """
In a book -x^2 is -(x^2), and so it is here. In a Nim program `-x ^ 2` is `(-x) ^ 2`, because Nim ties a minus to what follows it first, and narry keeps Nim's rule for its arrays ([decision 0046](../../decisions/#0046-a-power-is-and-bits-are-nim-s-words)). A formula in this figure is read as a formula, not as Nim.
""", nkNim, "Not Nim's rule"

nbText: """
## Read it once, or for every point

Now there is a list of steps and there are a hundred thousand points. Something has to walk through both, and there are two orders. The first reads the list **once**, and does each step for all the points before it goes to the next. The pile then holds arrays.

The figure remembers the middle of the map and its width. From them it makes x, a row with a number for each column of the picture, and y, a column with a number for each row. When your fingers move the map, the middle and the width change, and the heights are computed again. In the code, `twoToOne` and `oneToOne` are the operations that take two numbers from the pile and those that take one. narry can keep and compute its arrays in more than one way, each called a backend, and `backend(x)` is the one that has x:
"""
nbText: codeOf("ways.nim", "overArrays")
nbText: """
The second takes one point after the other and reads the whole list **for each**. The formula is then a function of two numbers, and `vectorize` calls it for every point:
"""
nbFold "The function made from a list of steps":
  nbText codeOf("ways.nim", "heightOf")
nbText: "The two ways give the same bits, because for each point they do the same operations in the same order. Here is Himmelblau's function both ways, at three of its four lowest points and in the middle:"

nbCode:
  let himmelblau = parse("(x^2 + y - 11)^2 + (x + y^2 - 7)^2")
  let xs = asarray([3.0, -2.805118, 3.584428, 0.0])
  let ys = asarray([2.0, 3.131312, -1.848126, 0.0])
  let once = himmelblau.overArrays(xs, ys)
  let forEach = vectorize(heightOf(himmelblau), xs, ys)
  echo round(once * 1000) / 1000
  echo all(once == forEach)

proc row(name, text: string): string =
  &"\n| `{name}` | {shown(ns(\"C\", \"arrays\", text))} | {shown(ns(\"C\", \"each\", text))} | {shown(ns(\"Node\", \"arrays\", text))} | {shown(ns(\"Node\", \"each\", text))} |"

nbText: &"""
And the time they take, in nanoseconds for each of 99,856 points:

| formula | compiled to C: list read once | read for every point | JavaScript: read once | read for every point |
|---|---:|---:|---:|---:|{row("x^2 - y^2", "x^2 - y^2")}{row("sin(x) * cos(y)", "sin(x) * cos(y)")}{row("sin(x * y)", "sin(x * y)")}{row("log(1 + (x^2 + y - 11)^2 + …)", valleys)}{row("sin(5a) * r * e^(-r)", "sin(5a) * r * e^(-r)")}

Reading the list once is faster in every row, for two reasons.

**The reading is paid once.** To ask *what is this step?* costs more than the addition that follows. Read for every point, that question is asked 1.8 million times for the 18 steps of the long formula. Read once, it is asked 18 times. The cost shows in C: {shown(ns("C", "each"))} ns a point when the list is read for every point, and {shown(ns("C", "known"))} when the same formula is written into the program and there is no list. That is also how narry itself works, and NumPy: a Python program is slow at asking, so it asks once for a whole array.

**Work that would be repeated is done once.** In `sin(x) * cos(y)` the sine depends on x alone. x is a row of 316 numbers, so its sine is taken 316 times and not 99,856, and the same for y. Only the multiplication is done for every point. Nobody planned it: it falls out of broadcasting. In narry, as in NumPy, a row and a column become a table only at the operation that needs both. `sin(5a) * r * e^(-r)` gains the least: `r` and `a` need both x and y from the start, so its sine and its exponential are taken at every point in either order.

How good is reading once? We wrote the long formula into the program, where the compiler sees it, and carried it over the points with `vectorize`: that takes {shown(ns("C", "known"))} ns a point in C. The same formula as a list of steps, read once, takes {shown(ns("C", "arrays"))}. **Here a formula that arrives while the program runs loses nothing.** Read once, it also saves some work: x² and y² are taken for 316 numbers each, as the sine was. We did not measure how much of the difference that explains. In JavaScript, which we timed in Node, we also let the engine itself make a function of the text. That one takes {shown(ns("Node", "engine"))} ns, and the list read once {shown(ns("Node", "arrays"))}.

With few points it turns around. An operation on an array costs something before its first number, so for a single point, compiled to C, the list read once takes {shown(ns("C", "arrays", points = 1) / 1000)} microseconds and `vectorize`, which reads it for every point, {shown(ns("C", "each", points = 1) / 1000)}. At a hundred points the two are about even there ({shown(ns("C", "arrays", points = 100))} ns a point against {shown(ns("C", "each", points = 100))}). The figure uses this too: when you tap a place, it asks the function of two numbers for one height.
"""

nbText: """
## From heights to a map

A height is not a picture yet. Four things make it one.

**A scale.** The highest place should be white and the lowest dark. But `1/x` has a pole, a place where it grows without end, and beside it everything else would be flat. So the scale looks at the middle nine tenths of the heights, and leaves out what is far outside them. 0 is the shore whenever a map has both signs.

**Light.** The sun stands at the top left. A slope that faces it is bright and one that turns away is dark, and our eyes make a hill of that. The slope is the height to the right minus the height here, and the same with the one below.

**Lines.** A contour line runs where two neighbours stand on different floors: 0.39 and 0.41, when there is a line every 0.2. Where lines would come so close that they paint everything black, they fade.

**Nothing.** The root of -1 and the logarithm of -3 are not numbers. There the map stays blank.

First we wrote all of this with arrays, as one does in NumPy: some sixty operations, with a `where` for every choice. Then as a function of three heights, here, to the right and below. In it, `within` keeps a number between two limits, `table` holds the colours, and `here != here` is true only when the height is NaN, not a number. `finite` is false for NaN and for infinity. `relief`, `sunny` and `dark` are constants: how high the highest land stands, how bright flat ground is, and how dark a contour line is. The answer is one number that holds the red, the green and the blue:
"""
nbText: codeOf("picture.nim", "paint")
nbText: &"""
`vectorize(paint(…), here, right, below)` carries it over the picture. If `h` is the table of all the heights, `right` is `h[_ .. ^2, 1 .. _]` (in NumPy `h[:-1, 1:]`), the same heights moved by one. A few lines of JavaScript in `app.nim` then take each number apart and write its three colours into the canvas of the page. The colours of the two ways are the same, all of them.

| 99,856 colours, in ns each | compiled to C | JavaScript |
|---|---:|---:|
| sixty operations on arrays | {shown(ns("C", "paint arrays"))} | {shown(ns("Node", "paint arrays"))} |
| one function, with `vectorize` | {shown(ns("C", "paint each"))} | {shown(ns("Node", "paint each"))} |

This is the case `vectorize` was made for. The function is known when the page is built, so nothing has to be read or asked. It does not compute a contour line where there is none, and it needs no array for each thing in between. The figure paints with this one.

## Rings that are not there

Choose *rings that lie* in the figure. The formula is `sin(x^2 + y^2)`: rings around the middle that get closer and closer, and nothing else. The map shows a carpet of them, in rows. Zoom in on any but the middle one, and it dissolves.

The picture asks the formula only at its points. Far from the middle the sine goes up and down between one point and the next, near the edge more than once, and the picture never hears of it. At some places the wave goes round exactly once from point to point, so every point lands at the same spot of it. Neighbouring points then get nearly the same height, and the heights change faster the further you go from there. The real middle of the rings looks just like that, so the map shows a middle with rings around it here too. We call it a ghost.

It is easy to say where the ghosts are. Between a point and the next, a step `d` further, x² grows by about 2xd. A full turn of the sine is 2π, so the ghosts stand where 2xd = 2π, at x = π/d. Here is that place for a map 100 wide with 900 points on a side. Then come six heights on a line across the ghost, and six on a line across a real middle of rings, which starts from the ghost's height:
"""
nbCode:
  let d = 100.0 / 900.0
  let ghost = PI / d
  echo "a ghost at x = ", round(ghost * 100) / 100

  # the sine at six points of the picture around the ghost, and at the same distances from the true middle
  let steps = (arange(6) * 3 - 6) * d
  echo round(sin((ghost + steps) ^ 2) * 100) / 100
  echo round(sin((ghost ^ 2) + steps ^ 2) * 100) / 100
nbText: """
The last two rows are the same. At k points from the ghost, x² is (π/d + kd)², which is (π/d)² + 2πk + (kd)². The part 2πk is k full turns, which change nothing in a sine. What is left is the square of the distance from the ghost, as around the middle, added to (π/d)², which is the same for all the points. So around the ghost the points see the rings of the middle again, started from the ghost's height. While your fingers move the map it has fewer points, so `d` is larger and the ghosts stand elsewhere. They jump when you let go, and the real ring stays. It is a good test for any picture of this kind: **ask with another number of points, and see what moves.**

The name for this is *aliasing*. It is why a wheel in a film seems to turn backwards, and why [a sound is measured more than twice for each of its waves](../a-sound-as-a-picture/).

## What was checked
"""
nbNote """
On Nim, on JavaScript and on Nimony (a new compiler for Nim, which narry supports too), `check.nim` reads 40 formulas and asks for 120 heights, and Python gives the same ones, to the last digit or the one before it. 13 lines with a mistake are refused, each with the place of the mistake. 400 formulas made by chance give the same bits read once and read for every point, at 52,000 points. We asked 100 of the 400 again on the backend that records the operations and computes them later, with the same bits. The two ways to paint agree on every colour of 9 landscapes.

In Chromium at the size of an iPhone, with simulated touches: the page still scrolls under a finger until the picture is tapped, one finger moves it, two zoom it, a double tap comes closer, a link brings back its formula and its place.
""", nkDone, "Checked"
nbNote """
A real iPhone. Its keyboard, its zoom and its speed are not Chromium's.
""", nkWarning, "Not checked"

nbText: &"""
The times are the better of two runs of `measure.sh`, on a shared machine in the cloud ({machine}), so take the ratios and not the nanoseconds.

## What this taught narry

- **`vectorize` and a list of steps are for different things.** A function known when the program is built, with choices in it: `vectorize`. A formula that arrives while the program runs, from a reader or a file: read it once, each step on whole arrays. The [user guide](../../guide/) says so now, where it explains `vectorize`.
- **Your own function can lose a NaN that narry keeps.** The formulas made by chance found it in the first minute: Nim's `min(NaN, 0.5)` is 0.5, and narry's `minimum`, as NumPy's, gives NaN. So two lines in `ways.nim` look for a NaN before they compare. The guide says that too.
- **A function that holds what it needs is better than one that reads a global.** The function made from a list of steps needs the steps and a pile. Nimony refuses a global that two threads could write. A closure, which is a function that holds its own values, works on all the targets, and the code became shorter.
- No new side quest (a small, playful project such as this one) comes from this one. [A formula that knows its slope](../../side-quests/) already waits: a program that reads a formula and writes its derivative. The list of steps here is what it needs.

## Sources

- `vectorize`, which this page leans on, was added to narry shortly before. [Its post](../every-number/) tells how, and the rules for using it are in the [Reference](../../api/).
- D. M. Himmelblau, *Applied Nonlinear Programming*, McGraw-Hill, 1972, is where [Wikipedia](https://en.wikipedia.org/wiki/Himmelblau%27s_function) says the function was introduced. We did not read the book. The four lowest points are from Wikipedia too, and the page computes their heights itself.
"""

nbAppScript "data/type_a_formula/app.nim"
nbSave
