## devlog: 26 Dec 2026 07:30 build.25 | A triangle, and the answer that misses least | SciPy's `solve_triangular`, `cho_solve` and `lstsq`, written as a user of narry would write them: right to the last digits, and what such a user was missing.
## kind: build
import std/[strutils, strformat, json, math]
import nimib, tabelline, tabelline/nimib
import narry except solveTriangular, choSolve
import ../blocks
import ../../tools/[referee, conformance]
import ../../reference/scipy/linalg as theirs
import ../../examples/scipy/linalg
import data/a_triangle_and_a_least_squares/picture
import data/a_planet_lost_and_found/orbit

nbInit
nb.usePost()
nb.builtWith("tests/test_scipy_linalg.nim", "the test, on every backend")
nb.builtWith("tools/fits.py", "SciPy's answers and the exact ones")
nb.builtWith("src/narry/systems.nim", "the solver inside the library")

let here = docsDir / "devlog" / "data" / "a_triangle_and_a_least_squares"
let measured = parseFile(here / "times.json")
proc ns(who, name: string; n: int): float = measured[who][name][$n].getFloat
proc times(x: float): string = (if x >= 10: $int(round(x)) else: formatFloat(x, ffDecimal, 1))
proc beside(name: string; n: int): string = times(ns("nim", name, n) / ns("scipy", name, n))
proc micro(who, name: string; n: int): string = times(ns(who, name, n) / 1000.0)

# what ways.nim printed: a line for each way with its cases, then a line for each size with its times
let tried = readFile(here / "ways.txt").strip.splitLines
proc wayTime(way: int): float =
  for line in tried:
    if line.startsWith("200 1 "): return line.splitWhitespace[2 + way].parseFloat
proc wayLost(way: int): float = tried[way].split("almost-no-answ ")[1].split("/")[0].parseFloat

# every case again, for the table of how far
type Line = object
  name: string
  cases: int
  ours, scipys: string
var lines: seq[Line]
let file = parseReference(linalgCases)
proc toArray(a: RefArray): Array =
  var ok = true
  result = asarray(toValues(a, ok))
proc away(c: RefCase; got: Array): float =
  let exact = toArray(answer(c, "exact"))
  if size(exact) == 0: return 0.0
  let off = abs(got - exact)
  toFloat(max(where(off == 0.0, 0.0, off / maximum(toArray(answer(c, "reach")) * finfo(dtype(exact)).eps, 1e-300))))
var refused = 0
for f in ["solveTriangular", "choSolve", "lstsq"]:
  var line = Line(name: "`" & f & "`")
  var a, b = 0.0
  for c in file.cases:
    if c.function != f: continue
    if answerText(c, "refused") == "yes":
      inc refused
      continue
    inc line.cases
    proc said(name: string): bool = hasArg(c, name) and arg(c, name).boolValue
    let rights = toArray(arrayArg(c, "b"))
    let got =
      if f == "solveTriangular":
        solveTriangular(toArray(arrayArg(c, "a")), rights, trans = (if hasArg(c, "trans"): arg(c, "trans").intValue else: 0),
          lower = said("lower"), unitDiagonal = said("unitDiagonal"))
      elif f == "choSolve": choSolve((c: toArray(arrayArg(c, "c")), lower: said("lower")), rights)
      elif hasArg(c, "cond"): lstsq(toArray(arrayArg(c, "a")), rights, arg(c, "cond").floatValue).x
      else: lstsq(toArray(arrayArg(c, "a")), rights).x
    a = max(a, away(c, got))
    b = max(b, away(c, toArray(answer(c, "x"))))
  line.ours = formatFloat(a, ffDecimal, 2)
  line.scipys = formatFloat(b, ffDecimal, 2)
  lines.add line

nbText: &"""
narry, our array library for Nim, follows the Array API standard. The standard's linear algebra ends where a few of the calls of scikit-learn, the Python library of machine learning, begin. For those scikit-learn calls SciPy, and this step takes three of them: a system of equations whose table is a triangle, a system from a Cholesky factor (a triangle made from the table, explained below), and a least squares. This step wrote them as an example, the
way any user of narry would, with nothing from inside the library.

- **All three are as right as SciPy's**, on Nim 2, on Nimony (the new Nim compiler) and in JavaScript: {file.cases.len} cases, each compared with the exact answer, worked out with 120 digits. The farthest is off by less than what one rounding of the numbers given can do to an answer.
- **`lstsq` is a dozen lines** on top of `svd`, the singular value decomposition, and costs nothing by being outside the library.
- **The triangle is what a user was missing.** Written in a program that uses narry, and not inside the library, it takes {beside("solveTriangular", 200)} times SciPy's time with 200 equations, and solving from a Cholesky factor that was kept is slower than calling `solve`, which starts from the table. The fast code is inside
  the library already, where a program cannot call it: [a proposal](../../decisions/#0111-solving-with-a-triangle-joins-the-library) says to open that door.
- **The quick way around it**, calling `solve` on the triangle, **is wrong** on some triangles, by all its digits, and nothing warns.

The code on this page is Nim, and its examples ran when the page was built. The times were taken beforehand, narry's and SciPy's one after the other, on one thread of a cloud machine, with narry compiled by Nim 2. We did not write down which processor it had.

## A triangle

Solving a system of equations is hard work, and when the table is a triangle nearly all of it is done. The first row has one unknown. Once that is known, the second row has one left, and so on down:
"""

nbCode:
  # 3x = 6,  2x + y = 5,  x + y + z = 7
  let steps = asarray([[3.0, 0.0, 0.0], [2.0, 1.0, 0.0], [1.0, 1.0, 1.0]])
  echo solveTriangular(steps, asarray([6.0, 5.0, 7.0]), lower = true)

nbText: &"""
Nobody writes down a triangle to begin with. They come out of a decomposition: `qr` gives one, and `cholesky` gives a triangle `L` for which `L ∙ L.T` is the table it was given (`∙` is narry's matrix product). This `L` is the Cholesky factor, and it is the most used in statistics. It is made once. Then, to solve the system for a new right side, one solves two triangles: `L` going down the rows, and `L.T` going up.

The whole solver is this. The unknowns of one half are found first, taken out of the equations of the other half, and then the other half is a smaller triangle. `t` is the triangle, `b` the right sides, and `ones` says that the diagonal is all ones:

{codeOf("linalg_that_day.nim", "substitute")}

No number is written in place, so it also runs on `bkTape`, the part of narry that writes down what a program asks and computes it later, and refuses most writes into an array. What `solveTriangular` adds is checks, and SciPy's options. Its three small helpers are left out here: `checkTable` refuses a table with a NaN or an infinity, `rightSides` makes `b` a table with a right side in each column, and `common` gives the dtype of the answer. `fail` raises narry's error, `ArrayError`:

{codeOf("linalg_that_day.nim", "solveTriangular", "choSolve")}

## What it is for: eight looks at a thermometer

scikit-learn calls these two from its Gaussian processes, a way to guess a curve from a few of its points, and to say how unsure the guess is. Somebody looked at a thermometer eight times in a day (the numbers are made up). What was the temperature in between?

The idea is that hours near each other have temperatures that go together. `alike` says by how much: fully at the same hour, hardly at all eight hours apart. It is a bell curve. The 36 is the square of 6 degrees, how unsure we are of the temperature far from any look. (Minus eighteen is the usual -2 times a length squared, here three hours: with a longer one, hours farther apart would still go together. Written first as `-(a - b) ^ 2 / 18.0`, it was wrong: in Nim the minus is taken [before the power](../../guide/), and `cholesky` refused the table.) The rest is the usual recipe of a Gaussian process. `alike(hours, hours)` is a table of the looks against each other, and `L` its Cholesky factor. `choSolve` gives each look a weight, and the guess at an hour is the sum of the weights, each times how much that hour goes with its look. `unsure` starts from the 6 degrees, and `solveTriangular` gives what the looks take away from them:
"""

nbCode:
  let hours = asarray([1.0, 4.0, 6.0, 7.5, 9.0, 14.0, 20.0, 22.0])
  let degrees = asarray([9.0, 7.5, 8.0, 10.5, 14.0, 21.0, 14.5, 12.0])

  proc alike(a, b: Array): Array = 36.0 * exp((a[_, newaxis] - b) ^ 2 / -18.0)

  let L = cholesky(alike(hours, hours) + 0.09 * eye(8))         # a look is off by 0.3 degrees
  let weights = choSolve((c: L, lower: true), degrees - mean(degrees))

  let day = linspace(0.0, 24.0, 97)                             # every quarter of an hour
  let guess = mean(degrees) + alike(day, hours) ∙ weights
  let known = solveTriangular(L, alike(hours, day), lower = true)
  let unsure = sqrt(36.0 - sum(known ^ 2, axis = 0))
  echo "at noon: ", round(guess[48] * 10.0) / 10.0, " degrees, give or take ", round(2.0 * unsure[48] * 10.0) / 10.0

proc floats(a: Array): seq[float] = values(a).f
let sk = parseFile(here / "gaussian.json")
var gap = 0.0
for i in 0 ..< 97:
  gap = max(gap, max(abs(floats(guess)[i] - sk["mean"][i].getFloat), abs(floats(unsure)[i] - sk["unsure"][i].getFloat)))
doAssert gap < 1e-10, $gap

nbSvg dayPicture(floats(day), floats(guess), floats(unsure), floats(hours), floats(degrees),
  "A curve of temperature through eight looks, with a band around it that is narrow at the looks and wide between them"),
  """**The guess, and where it may be.** The band is narrow where somebody looked and wide where nobody did for hours, as between 14 and 20. It is twice what the guess is unsure by, on each side."""

nbHowMade """
The lines above the picture compute it. The drawing is this:
""" & codeOf("docs/devlog/data/a_triangle_and_a_least_squares/picture.nim", "dayPicture") & """

**References**: the method is Algorithm 2.1 of Rasmussen and Williams, *Gaussian Processes for Machine Learning* (2006), as scikit-learn's own code names it. The two numbers of `alike`, 36 and 3, are chosen by hand here; scikit-learn can look for the best ones.
"""

nbText: &"""
scikit-learn's `GaussianProcessRegressor`, with the same settings, gives the same {2 * 97} numbers, to {int(floor(-log10(gap)))} decimals.

## The way around, and where it fails

There seems to be a shorter way to write all this. A triangle is a table too, so why not `solve(tril(a), b)`, with the library's function for any table? With 10 or 50 equations it is much faster, and on ordinary triangles of up to 17 rows as good. Here are two equations where it is not. The first is 0.001 x = 0.001, so x is 1:
"""

nbCode:
  let two = asarray([[0.001, 0.0], [1.0, 0.001]])
  let right = asarray([0.001, 1e18])
  echo "as a triangle: ", solveTriangular(two, right, lower = true)
  echo "as any table:  ", solve(two, right)
doAssert toFloat(solve(two, right)[0]) == 0.0

nbText: &"""
`solve` says that x is 0. It is made to divide by the largest number of a column, so it takes the second equation first, and there x is lost beside 1e18. Its promise is about the table as a whole: put the answer back, and the equations miss by little beside the largest numbers in them. It keeps it: they miss by 0.001, which is nothing beside 1e18. A triangle deserves a better promise, that
each unknown is right beside the numbers of its own equation, small as they may be. Going down the rows keeps it here, because x is found from the first equation alone, before 1e18 comes in. LAPACK, the library of linear algebra that SciPy calls, has a routine of its own for triangles, and scikit-learn calls SciPy's function for it by name.

We tried a mix of the two before choosing: cut the triangle in halves as above, but stop at 16 rows and give those to `solve`. With 200 equations it is {times(wayTime(1) / wayTime(3))} times faster than the solver above. But on one of the hard triangles among our test cases its answer is {wholeNumber(wayLost(3) / 1e6)} million roundings away from the exact one, where the solver above is less than one away. (One rounding is how far the exact answer can move when every number given is rounded once.)

## The answer that misses least

A system with more equations than unknowns has no answer, as a rule. Twenty people measure the same two things, and no two numbers satisfy them all. A least squares gives the numbers whose misses, squared and added up, are least. It is what is under a straight line drawn through points.

{codeOf("linalg_that_day.nim", "lstsq")}

The answer, `LeastSquares`, is a tuple: `x`, the sum of the squares of the misses, how many columns of the table add something, and the singular values. The singular value decomposition does the work. It says along which directions the table stretches, and by how much. Along each direction the answer is how much of `b` there is, divided by the stretch. Along a direction with no stretch, a larger or a smaller number changes none of the misses, so every number is as good. 0 is taken, which gives the shortest answer: the one whose own numbers, squared and added up, are least.

The textbook has a shorter way, the normal equations: `solve(X.T ∙ X, X.T ∙ y)`. It is much faster and loses twice as many digits, because a table times itself has every stretch squared, so the largest and the smallest are much farther apart. Here are 21 points of a curve that is the sum of the first powers of t, each taken once, so every number of the right answer is 1:
"""

nbCode:
  let t = arange(0.0, 21.0) / 2.0
  for powers in [5, 7, 9]:
    let X = t[_, newaxis] ^ arange(powers)
    let y = sum(X, axis = 1)
    let ours = toFloat(max(abs(lstsq(X, y).x - 1.0)))
    let textbook = toFloat(max(abs(solve(X.T ∙ X, X.T ∙ y) - 1.0)))
    echo powers, " powers: ", int(floor(-log10(ours))), " digits right, the textbook's way ", int(floor(-log10(textbook)))

nbText: """
And a test that was waiting. [*A planet lost, and found with least squares*](../a-planet-lost-and-found/) found Ceres again with `pinv`, the pseudoinverse, in the place of a least squares, and asked for the same orbit when there would be one. The functions below are that post's: `piazzi` has the nights on which Giuseppe Piazzi saw Ceres in 1801, `guess` a first orbit, `missesOf` how far an orbit misses what he saw, and `slopes` how much each miss changes with each of the orbit's six numbers. Each turn of the loop is one least squares, and makes the orbit better:
"""

nbCode:
  let sky = piazzi()
  var path = guess(sky)
  for turn in 1 .. 12:
    path = path - lstsq(slopes(path, sky), missesOf(path, sky)).x
  let was = bestOrbit(sky, guess(sky))                          # the post's own, with pinv
  echo "farthest apart: ", toFloat(max(abs(path - was))) < 1e-9
  echo "half its length: ", round(elements(path).size * 1000.0) / 1000.0, " times the earth's distance from the sun"
doAssert toFloat(max(abs(path - was))) < 1e-9

nbText: """
## Beside SciPy: how right
"""

let farTable = tabella(lines):
  tabHeader("The farthest answer, in roundings", "beside the exact one, over all cases")
  colsLabel:
    name: ""
    cases: "Cases"
    ours: "narry"
    scipys: "SciPy"
  fmtMarkdown "name"
  optCssTheme()
nbTable farTable

nbText: """
SciPy's digits are not a fair thing to ask for: it rounds too. So each case also has the exact answer, and how far that answer moves when every number given moves by one rounding. The table counts in that unit. Under 1 means: no farther from the truth than writing the question down in floats already put it. Among the cases are a triangle whose unknowns double at each
step, a table with a column that is the difference of two others, tables of complex numbers, and tables with no rows.

In one thing we differ. `lstsq` also gives the sum of the squares of the misses. For a complex table SciPy gives it as a complex number; a sum of squares is a real number, and here it is one.

## Beside SciPy: how fast
"""

type Timed = object
  name, a, c, d: string
var timed: seq[Timed]
for (name, shown) in [("solveTriangular", "a triangle"), ("choSolve", "from a factor"), ("solve", "`solve`"), ("inside", "inside the library")]:
  timed.add Timed(name: shown, a: micro("nim", name, 10), c: micro("nim", name, 200), d: micro("nim", name, 1000))
for (name, shown) in [("solveTriangular", "SciPy, a triangle"), ("choSolve", "SciPy, a factor")]:
  timed.add Timed(name: shown, a: micro("scipy", name, 10), c: micro("scipy", name, 200), d: micro("scipy", name, 1000))
nbText: """
The rows are `solveTriangular`, `choSolve`, `solve` on the whole table, and the solver inside the library, on the two triangles that `solve` makes from the same table. The last two rows are SciPy's functions.
"""
let timedTable = tabella(timed):
  tabHeader("Microseconds for one right side", "one thread, with 10, 200 and 1000 equations")
  colsLabel:
    name: ""
    a: "10"
    c: "200"
    d: "1000"
  fmtMarkdown "name"
  optCssTheme()
nbTable timedTable

let byQr = (ns("nim", "qr", 1000) + ns("nim", "svd-triangle", 1000)) / ns("nim", "svd", 1000)
let (factored, afresh, inside) = (ns("nim", "choSolve", 200), ns("nim", "solve", 200), ns("nim", "inside", 200))
doAssert factored > afresh and inside * 20.0 < factored

nbText: &"""
"From a factor" should take far less time than `solve`, which starts from the table: a factor is kept so that a new right side costs little. With 200 equations it takes more: {micro("nim", "choSolve", 200)} microseconds from the factor, {micro("nim", "solve", 200)} from the start. So a user who writes these functions outside gets nothing for keeping the factor, until there are several hundred equations.

The arithmetic is not what costs. Each unknown is a division, a product and a subtraction of small arrays, and that takes about {times(ns("nim", "solveTriangular", 200) / 200.0 / 1000.0)} microseconds, however few the numbers in them: the time goes into making the small arrays and starting each operation on them. Two triangles of the same size in one loop, by the solver inside the library, take {micro("nim", "inside", 200)} microseconds, {times(factored / inside)} times faster, and faster than SciPy here. That solver makes no small arrays: for one right side it goes through the rows in a plain loop, and writes each unknown in the place of its right side.

`lstsq` has no such trouble, as nearly all its work is in one call, of `svd`. It takes {beside("lstsq-3", 20)} times SciPy's time for 20 rows and 3 columns, {beside("lstsq-5", 100)} for 100 and 5, {beside("lstsq-20", 1000)} for 1000 and 20, where SciPy is faster: that is how fast our `svd` is. For a table with far more rows than columns, a part of that time could go: a `qr` first, and then the `svd` of its small triangle, takes {byQr:.2f} of the time for 1000 rows and 20 columns. That belongs inside `svd`, where every caller gains,
and is written into a later step of the [roadmap](../../roadmap/), the one on faster decompositions.
"""

nbNote(&"""
scikit-learn calls `solve_triangular` and `cho_solve` five times each in its own code, `lstsq` three times ([*Two ways from here*](../two-ways-from-here/) counted them). Of the three only the first two need the library's help.

**The proposal** is to make `solveTriangular` and `choSolve` functions of narry, over the solver that is already inside, and to leave `lstsq` an example. narry takes its names from the Array API standard, and these would be two that the standard does not have, as `pointsAt`, which reads single items at pairs of positions, is already. The other way is to leave them outside: right, and slow. The record is
[0111](../../decisions/#0111-solving-with-a-triangle-joins-the-library), waiting for a yes or a no.

**Pietro's answer**, 26 December 2026: yes. `solveTriangular` and `choSolve` join narry, though the standard does not have them, and `lstsq` stays an example. As with the library's `cholesky`, a triangle is the lower one unless `upper = true` is said. [Decision 0111](../../decisions/#0111-solving-with-a-triangle-joins-the-library) is accepted, and says how the two are called.
""", nkQuestion, "For Pietro: should the library open this door?")

nbText: """
## What this changes for narry

- `examples/scipy/linalg.nim` has `solveTriangular`, `choFactor`, `choSolve` and `lstsq`. The next step, a principal component analysis (PCA) and a linear regression as scikit-learn writes them, stands on `lstsq` and `svd`.
- **What a user was missing is one thing**: a triangle solved in one call. Everything else could be written with the brackets, `svd` and `∙`, in fewer lines than its documentation.
- A lesson for the examples: a loop over the unknowns, one small array at a time, is right to write and slow to run. When a fast loop for it is inside the library already, it is worth asking whether to let it out.
- **Left out**: `pinvh` and NumPy's `multi_dot`, which scikit-learn also calls and which are a few lines each when somebody needs them; many tables solved in one call, which SciPy's functions take as an array with more axes; and the solvers for large tables that are nearly all zeros, which need another kind of array.
"""

nbNote(&"""
`tests/test_scipy_linalg.nim` runs the {file.cases.len} cases on every backend, on Nim 2, Nimony and JavaScript; one of them, a zero on the diagonal, must fail and does. An answer may be 4 roundings from the exact one, and none here is more than one. **Not checked**: other machines than the cloud's, and how long the functions take on Nimony.
""", nkDone, "What was checked")

nbText: """
## Sources

- SciPy 1.18.1, run for the values and the times, and its documentation: [`solve_triangular`](https://docs.scipy.org/doc/scipy/reference/generated/scipy.linalg.solve_triangular.html), [`cho_solve`](https://docs.scipy.org/doc/scipy/reference/generated/scipy.linalg.cho_solve.html),
  [`lstsq`](https://docs.scipy.org/doc/scipy/reference/generated/scipy.linalg.lstsq.html). The functions were written from what the documentation says, and `solve_triangular`'s and `lstsq`'s Python code was read for the shapes and dtypes of their answers.
- scikit-learn 1.10.0, run for the thermometer: [`GaussianProcessRegressor`](https://scikit-learn.org/stable/modules/generated/sklearn.gaussian_process.GaussianProcessRegressor.html). Its code names Algorithm 2.1 of C. E. Rasmussen and C. K. I. Williams, *Gaussian Processes for Machine Learning*, MIT Press, 2006. The book was not read for this step.
- [*Solving a system by halves*](../solving-a-system-by-halves/), for the solver inside, and [*Eigenvalues that were lost*](../eigenvalues-that-were-lost/), for how far an answer may be.
"""

nbSave
