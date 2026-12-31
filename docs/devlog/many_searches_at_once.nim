## devlog: 25 Dec 2026 AB build.15 | Many searches at once | SciPy's root finder and its three siblings, written with narry. They solve a whole array of problems together, and, with Nim 2 compiled to C, give SciPy's answers to the last bit.
## kind: build
import std/[strutils, strformat, os, json, math, tables]
import nimib
import ../blocks
import narry
import ../../examples/scipy/elementwise
import data/many_searches_at_once/[shot, pictures]

nbInit
nb.usePost()
nb.builtWith("examples/scipy/elementwise.nim", "The four searches, whole.")
nb.builtWith("tests/test_scipy_elementwise.nim", "The test beside SciPy, on the three targets.")
nb.builtWith("reference/scipy/elementwise.nim", "SciPy's answers.")
nb.builtWith("tools/fits.py", "The script that asks SciPy.")

let here = docsDir / "devlog" / "data" / "many_searches_at_once"

proc table(path: string): Table[string, float] =
  for line in readFile(here / path).strip.splitLines:
    let cells = line.split("|")
    result[cells[0].strip] = parseFloat(cells[1].strip)
let onC = table("timings/c.txt")
let onJs = table("timings/js.txt")
let ofScipy = table("timings/scipy.txt")

type Count = tuple[answers, numbers, moved, asked: int]
proc count(target: string): Count =
  ## "686 answers, 5368 numbers, 0 moved, asked 0 apart, far 0.0", as the test prints it
  let w = readFile(here / "targets" / target & ".txt").replace(",", "").splitWhitespace
  (parseInt(w[0]), parseInt(w[2]), parseInt(w[4]), parseInt(w[7]))
let nim = count("nim")
let js = count("js")
let nimony = count("nimony")
doAssert nim.moved == 0 and js.numbers == nim.numbers and nimony.numbers == nim.numbers and max(js.asked, nimony.asked) == 2
let cases = readFile(repoDir / "reference/scipy/elementwise.nim").count("\ncase ")

var ours = 0
for line in readFile(repoDir / "examples/scipy/elementwise.nim").splitLines:
  let l = line.strip
  if l.len > 0 and l[0] != '#': inc ours
var theirs = 0
for _, v in parseFile(docsDir / "devlog/data/which_piece_of_scipy/survey.json")["scipy"]["elementwise"]: theirs += v.getInt

const searches = ["findRoot", "findMinimum", "bracketRoot", "bracketMinimum"]
proc ratio(name: string; n: int; a, b: Table[string, float]): float = a[name & " " & $n] / b[name & " " & $n]
var worst = 0.0
for s in searches:
  worst = max(worst, ratio(s, 100_000, onC, ofScipy))
  doAssert ratio(s, 1, onC, ofScipy) < 1 and ratio(s, 100, onC, ofScipy) < 1
doAssert ratio("findRoot", 100_000, onC, ofScipy) < 1.2 and ratio("findMinimum", 100_000, onC, ofScipy) < 1.2
doAssert worst < 2.5 and worst == ratio("bracketMinimum", 100_000, onC, ofScipy)
var slowest, quickest = ratio("findRoot", 100_000, onJs, onC)
for s in searches:
  slowest = max(slowest, ratio(s, 100_000, onJs, onC))
  quickest = min(quickest, ratio(s, 100_000, onJs, onC))

nbNote(&"""
- **SciPy's `find_root`, `find_minimum`, `bracket_root` and `bracket_minimum` run on narry**, our array library for Nim: with Nim, with Nimony (the new Nim compiler) and in JavaScript. They are
  one file, [`examples/scipy/elementwise.nim`](https://github.com/pietroppeter/narry/blob/main/examples/scipy/elementwise.nim), written with what any user has. The file is our own port of SciPy's code, and `import narry` does not bring it: a program that wants these searches copies the file.
- **The answers are SciPy's bits.** {cases} cases, {nim.numbers} numbers: on Nim, compiled to C, not one bit differs. That includes why each search stopped and how often it asked the function for a value. In JavaScript and on Nimony a few last digits differ ([the table](#is-it-right)).
- **{ours} lines of code, where SciPy has {theirs}.** Part of that is checks of arguments that a typed language does not need. Part is that one call of `where`, which picks each item from one of two arrays, does what SciPy
  does with copies and masks (arrays of true and false).
- **Faster than SciPy for a hundred problems or fewer. For 100,000, narry compiled to C takes from about the same time as SciPy to {worst:.1f} times as long.** We timed both on a shared machine, with one thread. In JavaScript narry is {int(round(quickest))} to {int(round(slowest))} times slower than in C, and some of that can be won back.
- **The library lacked nothing it needed.** What was awkward is how the functions are called: an argument that may be left out, and a plain number where an array is wanted.
""", nkDone, "What we found")

nbText: """
## Two questions about a ball

You throw a ball. At which angle does it fly farthest? Everybody learns 45 degrees, and that is right if the ball leaves
from the ground. From your hand it is a little less, and from a balcony much less. Without air the distance is a formula (`{.canFail.}` marks a procedure that can raise narry's error):

""" & codeOf("shot.nim", "g", "reach") & """

`asarray` makes an array, and a `*` after a name only means that other files can use it.

So **where is this function highest?** And then: **which speed takes the ball to a mark 20 metres away?** That is where another
function, the distance minus 20, crosses zero. Neither needs a new formula. A search asks the function at one place, looks at the answer, and chooses the next place. Two places with the answer between them, or three with it among them, are called a *bracket*. One kind of search looks for a bracket, and the other brings its places closer together.

SciPy has four such searches in `scipy.optimize.elementwise`, in two pairs. One of each pair finds where to start, and the other finds the answer:

| | Where to start | The answer |
| --- | --- | --- |
| Where is it zero? | `bracketRoot`: two places with opposite signs | `findRoot` |
| Where is it lowest? | `bracketMinimum`: three places, the middle one lowest | `findMinimum` |

What makes them special is the word *elementwise*: they solve a separate problem for each item of an array. Here are three heights, and all three are solved together:
"""

nbCode:
  let height = asarray(@[0.0, 2.0, 10.0])      # the ground, a hand, a balcony
  let speed = asarray(14.0)                    # metres a second

  let start = bracketMinimum(short, asarray(10.0), args = @[speed, height])
  let best = findMinimum(short, start.bracket, @[speed, height])
  echo "angle:  ", round(best.x * 100) / 100
  echo "metres: ", round(-best.fX * 100) / 100
  echo "asked:  ", start.nfev + best.nfev

nbText: """
`short` is minus the distance, since the search looks for the lowest place. In the answers `x` is the place, `fX` the function there, and `nfev` how often the function was asked. We started from 10 degrees, a bad guess, to see it walk:
"""

block:
  var hunts: seq[Hunt] = @[]
  let names = [("ground", (12.0, 1.0)), ("hand", (1.0, 14.0)), ("balcony", (1.0, 26.0))]
  for i, h in [0.0, 2.0, 10.0]:
    var hunt = Hunt(name: names[i][0], at: names[i][1])
    let degrees = linspace(0.0, 90.0, 91)
    let far = toFloats(reach(degrees, speed, asarray(h)))
    for k, x in toFloats(degrees): hunt.curve.add (x, far[k])
    hunts.add hunt
  proc listening(brackets: bool): Elementwise =
    result = proc (x: Array; args: seq[Array]): Array {.closure.} =
      result = short(x, args)
      let metres = toFloats(-result)
      for k, h in toFloats(args[1]):
        let place = (toFloats(x)[k], metres[k])
        let which = if h == 0.0: 0 elif h == 2.0: 1 else: 2
        if brackets: hunts[which].brackets.add place
        else: hunts[which].finds.add place
  let first = bracketMinimum(listening(true), asarray(10.0), args = @[speed, height])
  let second = findMinimum(listening(false), first.bracket, @[speed, height])
  doAssert toBool(all(second.x == best.x)) and hunts[0].finds.len == toInts(second.nfev)[0] and hunts[2].brackets.len == toInts(first.nfev)[2]
  nbSvg(huntChart(hunts, (0.0, 90.0), (0.0, 30.0), "Distance against angle for three heights, with the places two searches asked"),
        "**How far the ball flies, by angle, from the ground, from a hand at 2 metres and from a balcony at 10.** A line is the whole function, which the searches never see. A dot is a place where one asked. " &
        "`bracketMinimum` starts around 10 degrees and climbs, with a step twice as long each time, until it has passed the top. `findMinimum` takes its last three places, and closes in.")
  nbHowMade """
The function given to the two searches is `short`, wrapped in one that writes down every place it is asked about. It is told the height with each place, so it knows
which curve the dot is on. The lines are `reach` at 91 angles. Then the dots and the lines become SVG.
""" & codeOf("shot.nim", "short") & codeOf("pictures.nim", "huntChart") & """
The formula is the usual one for a throw without air, solved for the moment when the height is zero.
"""

nbText: """
There is a formula for the best angle too, so we can check. And here is a lesson that belongs to the function and not to the search:
"""

nbCode:
  let exactly = atan(speed / sqrt(speed ^ 2 + 2 * g * height)) * (180 / PI)
  echo best.x
  echo exactly

doAssert toFloat(max(abs(best.x - exactly))) < 1e-5 and toFloat(max(abs(best.x - exactly))) > 1e-9

nbText: """
Only about half of the digits are right, and SciPy's are no better. At the top of a hill the ground is flat: a ten-millionth of a degree to the side changes the distance by less than a float can say, so no search can tell the two places apart.

Now the speed. `missing` is the distance minus the mark. Three marks, and the three heights, each thrown at its best angle: nine problems in a table, by broadcasting.
"""

nbCode:
  let marks = asarray(@[10.0, 20.0, 30.0])[_, newaxis]
  let between = bracketRoot(missing, asarray(1.0), xmin = asarray(0.0), args = @[best.x, height, marks])
  let speeds = findRoot(missing, between.bracket, @[best.x, height, marks])
  echo round(speeds.x * 100) / 100     # a row for each mark, a column for each height
  echo all(speeds.success)

nbText: &"""
## The loop they share

The nine problems do not end together. The four searches differ in how they choose the next place. The two that look for a bracket go away from the start, in growing steps unless they are given a limit. The two that find an answer guess it from the three places they keep: they draw a parabola through them and ask where it is zero, or lowest.
Where the parabola cannot be trusted, `findRoot` asks in the middle of the bracket, and `findMinimum` at a fixed part of its larger side. In everything else the four are alike: they all go round in the same way, and that is one procedure in SciPy
and one here. From the example's file:

{codeOf("examples/scipy/elementwise.nim", "search")}

`check`, `nextPlace` and `take` are the steps that each search writes for itself: which problems are done, where to ask next, and what to do with the answer. `room` makes empty arrays for the answers, and `put` writes the finished ones there. `watched` and `watch` are for a user who wants to follow the search.

`going` marks the problems still open. When some are done, their answers go to their places (`ended`), and every array keeps only the others, so the function is not asked
about them again. A search is an object full of arrays, and `keep` shrinks them all, whatever their names:

{codeOf("examples/scipy/elementwise.nim", "keep")}

(`checkedLater` is for Nimony, and the last table of this post says why.) The post that chose these functions, [Which piece of SciPy](../which-piece-of-scipy/), had a first draft of `findRoot`. In place of `keep` it had twelve lines such as `w.x1 = w.x1[still]`, one for each array, and it called them a cost of the language. They were not: Nim's `fields` walks through the fields of an object, on both compilers.

Why a search stopped is a number for each problem, and the first reason wins. SciPy writes that rule out at every check, three lines each time. Here it has a name:

{codeOf("examples/scipy/elementwise.nim", "settle")}

`status[...] = code` writes `code` where the mask is true: where the problem is still open and `which` holds. With `settle` a whole check reads as the list of reasons it is. This is `findRoot`'s:

{codeOf("examples/scipy/elementwise.nim", "check")}

`converged`, `invalidBracket` and `notFinite` are the reasons, numbers with a name. `fatol`, `frtol`, `xatol` and `xrtol` are the tolerances, under SciPy's names: for the function or for the place, as a distance or as a part of the size.
"""

nbFold "How findRoot chooses the next place":
  nbText: """
`x1` is the last place asked, `x2` the other end of the bracket, `x3` the place before. `trusted` says for each problem whether the parabola can be used, and `t` is how far to go from `x1` towards `x2`: 0.5, the middle, where it cannot. The method is Chandrupatla's (see the sources).

""" & codeOf("examples/scipy/elementwise.nim", "nextPlace")

nbText: &"""
## `where` instead of masks

We chose these functions because they would test masks the hardest, and masks are in every step of them. But the best lines came from using fewer. After each question, `findMinimum` has four places in hand, its three and the new one, and must keep three. SciPy splits the problems
in two groups, and each group in two again: 16 arrays are taken out through masks, changed through more masks, and put back. The same rule with `where`, in which `m.x2` is the lowest place so far, `m.x1` and `m.x3` are the two ends, and `x` is the new place:

```nim
let beyond = sign(x - m.x2) == sign(m.x3 - m.x2)    # the new place is on the side of x3
let higher = fx > m.f2                              # and it is no better than the middle one
let left = beyond != higher                         # so the end that moves is x1
m.x1 = where(left, where(higher, x, m.x2), m.x1)
m.x3 = where(left, m.x3, where(higher, x, m.x2))
m.x2 = where(higher, m.x2, x)
```

with the same three lines again for the values of the function there. `where` computes both sides of every choice, and that is cheap here, because both are numbers we already have. **A mask is for work that must not be done**, such as asking the
function again, or for writing in a few places. A choice between two numbers is a `where`.

Another shortcut came from the library. `bracketRoot` runs two searches for each problem, one to the left of the start and one to the right. When one finds a bracket, the other can stop. SciPy finds that other search with `searchsorted` and some thirty lines, most of them a comment that explains why it is
hard. With `isin`, which the Array API standard has now, it is two lines. `m.place` is the number of each search still open; those to the left count from 0 and those to the right from `m.n`, so the other search of a problem is `m.n` further, going around:

```nim
let found = m.place[m.state == converged]
settle(m.state, isin(m.place, (found + m.n) % (2 * m.n)), otherSide)
```

## Is it right?

The answers came first, from SciPy 1.18.1, with [the script](../two-answers-for-every-fit/) that asks SciPy and scikit-learn for the answers of whole programs. {cases} cases: numbers and tables, 60 random problems for each search,
`float32`, whole numbers, no problems at all, limits, no answer, a NaN, an infinity, too few steps, and a caller who says stop. For each, every number SciPy gives back.

The first case asks where `x³ - 2x - c` is zero, for six values of `c`. One of them is 5, and SciPy's stored answer for it is 2.0945514815423265, after asking 10 times. Ours:
"""

nbCode:
  proc cubic(x: Array; args: seq[Array]): Array = x * x * x - 2 * x - args[0]
  let one = findRoot(cubic, (left: asarray(0.0), right: asarray(3.0)), @[asarray(5.0)])
  echo one.x, " after asking ", one.nfev, " times"

nbText: &"""
This is the comparison for all the cases:

| | Numbers compared | Not the same bits | Asked more or less often by |
| --- | ---: | ---: | ---: |
| Nim, C | {nim.numbers} | {nim.moved} | {nim.asked} |
| JavaScript | {js.numbers} | {js.moved} | at most {js.asked} |
| Nimony | {nimony.numbers} | {nimony.moved} | at most {nimony.asked} |

Where the function only adds, multiplies and divides, the bits are the same everywhere. The {js.moved} and {nimony.moved} are all in the cases with a `sin` or an `exp`, which JavaScript and Nimony compute with a different last digit now and then. A search can
then ask once or twice more or less. The roots are still within 1e-14 of SciPy's, as a part of their size, and the lowest places within 1e-7: again, the flat top of the hill.

A backend is the part of narry that holds the numbers and computes with them, and a program may bring its own. The same test runs with [such a backend, a small one we wrote for the tests](../an-open-set-of-backends/), and found a mistake in it. It keeps with each array a count of the operations that made it, and an operation on two arrays adds their counts, so an array used twice
is counted twice. A search uses its arrays again at every step, so the count doubled at every turn, and overflowed. The count now stops at a million.

## How fast

The times are from a shared machine, one thread, the best of several runs, taken before this post by `measure.sh`: read the ratios.
"""

block:
  proc ms(x: float): string = (if x >= 10: $int(round(x)) elif x >= 1: formatFloat(x, ffDecimal, 1) else: formatFloat(x, ffDecimal, 2))
  var t = "| Milliseconds, less is better | narry, C | SciPy | narry, JavaScript |\n| --- | ---: | ---: | ---: |\n"
  for n in [1, 100, 100_000]:
    for s in searches:
      let key = s & " " & $n
      let inJs = if n < 100_000: "" else: ms(onJs[key])
      t.add &"| `{s}`, {insertSep($n, ',')} | {ms(onC[key])} | {ms(ofScipy[key])} | {inJs} |\n"
  nbText: t

nbText: &"""
For one problem or a hundred narry is faster, because SciPy pays for Python at every step. For 100,000 the loops over the arrays decide: the two that find are level with SciPy, and the two that say where to start take up to {worst:.1f} times as long; we did not look for the reason. JavaScript has times
only for the large ones, since its clock counts in milliseconds and the others take too few of them.

We looked at where JavaScript spends its time, in `bracketRoot` with 100,000 problems. **Almost a fifth goes in copying lists of positions** that a procedure has just made, when a mask or an array of positions picks items (`truesOf` and `wholeNumbers` in the CPU
backend). The post [Every loop over plain rows](../every-loop-over-plain-rows/) has the cure: such a list can be handed on without a copy. Doing that here is now a task of a later step of the [roadmap](../../roadmap/), *Where a fit spends its time*. We also tried to turn each mask into positions once, and use them for all the arrays. Compiled to C it was
no faster, so the masks stay.

## What was awkward

Nothing had to be worked around by reaching inside the library. These are the places where we stopped to think:

| | What happened | What we did |
| --- | --- | --- |
| **An argument that may be left out** | `xmin`, `right` and others are optional, and an `Array` has no value for *nothing* | One NaN with no axes stands for it, `notGiven()`. SciPy takes such a NaN as a bad start |
| **A number where an array is wanted** | SciPy takes `find_root(f, (0, 3))`. Here it is `asarray(0.0)` | Nothing: narry's operators take plain numbers, but a procedure whose argument is an `Array` does not |
| **Numbers and `float32`** | In NumPy a plain `0.0` beside `float32` gives `float32`. `asarray(0.0)` is `float64` for good, and turns the search into one | The defaults are made in the dtype of the arrays given. For a number of their own, callers have to give the dtype by hand |
| **The backend that records** (it notes the operations, and runs them when the numbers are read) | The answers go to their places through a list of positions, and [`bkTape`](../../backends/) cannot write there | A search on `bkTape` fails, with a message. The four searches need a backend that can write at a list of positions |
| **A generic on Nimony** | It is checked before the type is known, so `fields` finds nothing | `{{.untyped.}}` tells Nimony to wait. It is on the page [Nim 2 and Nimony](../../two-compilers/) |

The first two are the ones a user of `examples/` meets in the first call they type. Both could be answered by the library, and the second changes what a user types, so they go to the list of open questions that we look at when this phase of the roadmap ends.

**What is not the same as in SciPy.** `callback` is a function of the user's that `findRoot` and `findMinimum` show the answers so far, before the first step and after each. It answers true to stop the search, where Python raises `StopIteration`. `kwargs` has no meaning in Nim. And the tolerances are an object: `tolerances(xatol = 1e-3)`.

## What this changes for narry

- The folder `examples/` has a program. It is where programs written with narry live, apart from the library ([decision 0067](../../decisions/)). Its test runs in CI on Nim, on Nimony and in JavaScript.
- The list for the end of the phase has two more lines: an argument that may be left out, and a number where a function wants an array.
- The step *Where a fit spends its time* also looks at the copies in JavaScript when a mask picks.
- The page *Nim 2 and Nimony* has a new row, on generics and `fields`.
- SciPy uses the same loop for derivatives, integrals and continued fractions. In narry they would start from `search`.

## Sources

- SciPy 1.18.1, BSD-3-Clause: [`_chandrupatla.py`](https://github.com/scipy/scipy/blob/v1.18.1/scipy/optimize/_chandrupatla.py),
  [`_bracket.py`](https://github.com/scipy/scipy/blob/v1.18.1/scipy/optimize/_bracket.py),
  [`_elementwise.py`](https://github.com/scipy/scipy/blob/v1.18.1/scipy/optimize/_elementwise.py) and
  [the loop](https://github.com/scipy/scipy/blob/v1.18.1/scipy/_lib/_elementwise_iterative_method.py). Our file is a port of them.
- The two methods are Tirupathi R. Chandrupatla's, for a root (*Advances in Engineering Software* 28, 1997) and for a minimum (*Computer Methods in Applied Mechanics and Engineering* 152, 1998).
  SciPy cites them; we read SciPy's code and not the papers.
- SciPy's lines are counted in [Which piece of SciPy](../which-piece-of-scipy/), without comments and documentation; ours are counted here the same way.
"""

nbSave
