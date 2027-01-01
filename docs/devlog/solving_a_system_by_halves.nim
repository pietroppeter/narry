## devlog: 26 Dec 2026 05:10 build.22 | Solving a system by halves | `solve`, `inv`, `det`, `slogdet` and `cholesky` in plain Nim: a table is cut in two until 16 columns are left, and at each cut one matrix product takes what the left half found away from the right half.
## kind: build
import std/[strutils, strformat, json, math]
import nimib, tabelline, tabelline/nimib
import narry
import ../blocks, ../benchmarks
import ../../tools/decompositions
import data/heal_a_picture/[heal, scene, picture]
import data/solving_a_system_by_halves/[judged, work, pictures]

nbInit
nb.usePost()
nb.builtWith("src/narry/decompositions.nim", "the functions a user calls")
nb.builtWith("tests/test_systems.nim", "the test, on every backend")
nb.builtWith("tools/decompositions.py", "the hard tables, and the exact determinants")

let here = docsDir / "devlog" / "data" / "solving_a_system_by_halves"
let run = readBench(here / "run.json")
let measured = parseFile(here / "measured.json")

let all = judgedAll()
var worst, worstNumpy = 0.0
var refusals, lucky, determinants, closer, farther = 0
for j in all:
  doAssert j.found.ok, j.function & " " & j.label
  if j.refused: inc refusals
  if j.numpyRefused and not j.refused: inc lucky
  worst = max(worst, max(j.found.back, j.found.values))
  worstNumpy = max(worstNumpy, max(j.numpys.back, j.numpys.values))
  if j.function in ["det", "slogdet"] and not j.refused:
    inc determinants
    if j.found.values < j.numpys.values: inc closer
    if j.found.values > j.numpys.values: inc farther

proc times(x: float): string = (if x >= 10: $int(round(x)) else: formatFloat(x, ffDecimal, 1))
proc beside(name: string; side: int; program = "nim"): string = times(run.ratio("decompositions", name, side, program))
proc share(n: int): string =
  let w = workOf(n)
  $int(floor(100.0 * w.inProducts / w.total))
let largest = measured["large"][1]
let seconds = formatFloat(largest["ms"].getFloat / 1000.0, ffDecimal, 1)

nbText: &"""
narry is an array library for Nim, and it can now solve systems of equations, with `solve`. With it come `inv` (the inverse of a table), `det` (its determinant), `slogdet` (the sign of the determinant, and the logarithm of its size) and `cholesky` (a symmetric table with all its eigenvalues above zero, as a triangle times its own transpose). They were the last names missing from the standard's linear algebra extension, which is now complete. The solver is our own, in Nim. This post tells how it works, how right its answers are, and how fast it is.

- **Beside NumPy, on one thread**: `solve` with 200 equations takes {beside("solve(p, x)", 200)} times NumPy's time, `inv` {beside("inv(p)", 200)}, `cholesky` {beside("cholesky(p)", 200)}, so NumPy is faster. With 10 equations they take
  {beside("solve(p, x)", 10)}, {beside("inv(p)", 10)} and {beside("cholesky(p)", 10)}, so narry is.
- **The largest system in scikit-learn's examples**, {largest["n"].getInt} equations, takes {seconds} seconds. We did not time NumPy on it.
- **For a large table the speed is the matrix product's**, because the solver leaves most of its work to it. With 1000 equations, {share(1000)} multiplications in 100 are done by the library's own product. The solver is a few short procedures that cut a table in halves.
- **All {all.len} hard tables pass**, a collection made to trip a solver. They pass on every backend (the parts of narry that store arrays and compute with them) and on the three targets: Nim 2, the new compiler Nimony, and JavaScript. An answer is put back, into the equations or, for `cholesky`, as `L ∙ L.T` (`∙` is the matrix product), and must give what was asked; a determinant is compared with the exact one, computed with fractions.

We took the times beforehand, on a cloud machine ({parseFile(here / "run.json")["cpu"].getStr}), with narry compiled by Nim 2 and gcc where nothing else is said. The code on the page is all Nim. The examples ran when the page was built, and so did the picture healed near the end.

## What a system is

Two coffees and a cake cost 7. A coffee and three cakes cost 11. How much is each? Take half of the first order away from the second, and the coffees are gone: two and a half cakes cost 7.5. So a cake costs 3, and
then a coffee costs 2.

That is all there is to it. Each step takes a multiple of one row away from another, to make a zero, until the table is a triangle; then the last unknown is alone in its row, and the others follow, from the bottom up. For any number of equations, the
schoolbook way is this:
"""

nbCode:
  proc schoolbook(table: seq[seq[float]]; given: seq[float]): seq[float] =
    var a = table
    var b = given
    let n = b.len
    for c in 0 ..< n:                           # column by column, down to a triangle
      for r in c + 1 ..< n:
        let f = a[r][c] / a[c][c]
        for j in c ..< n: a[r][j] -= f * a[c][j]
        b[r] -= f * b[c]
    result = b
    for r in countdown(n - 1, 0):               # from the last row up
      for j in r + 1 ..< n: result[r] -= a[r][j] * result[j]
      result[r] = result[r] / a[r][r]
  echo schoolbook(@[@[2.0, 1.0], @[1.0, 3.0]], @[7.0, 11.0])
  echo solve(asarray([[2.0, 1.0], [1.0, 3.0]]), asarray([7.0, 11.0]))

nbText: """
## Why the largest number comes up

The schoolbook divides by the number it finds on the diagonal. When that is zero it cannot go on, and when it is very small it goes on and is wrong. Take these two equations: a very small number times `x`, plus `y`, is 1, and `x` plus `y` is 2.
Both `x` and `y` are 1, but for some twenty digits.
"""

nbCode:
  let tiny = @[@[1e-20, 1.0], @[1.0, 1.0]]
  echo schoolbook(tiny, @[1.0, 2.0])
  echo solve(asarray(tiny), asarray([1.0, 2.0]))

nbText: """
The schoolbook says that `x` is 0. It took the first row, times 1e20, away from the second, and the second row's own numbers, 1 and 2, were rounded away beside numbers of 1e20. So `y` comes out as 1, and the first row then gives `x` as 1 less 1, over 1e-20: zero. The cure is to look down the column first, bring up the row with the largest number, and divide by that: no multiple is ever larger than 1, so no row is drowned by another. LAPACK, the library of linear algebra that NumPy calls, does this, and so does `solve`. The search also shows when a system does not have exactly one answer, which is to say that its table has no inverse: if everything left in the column is zero, there is nothing to divide by, and `solve` fails.

## By halves

Three loops, one inside the other, are enough for a small table. For a large one they are slow, because the innermost loop is a subtraction that walks over the whole table again for every column. The matrix product does the same number of multiplications much faster, since it
goes [a block at a time](../a-product-as-wide-as-the-processor/). So the elimination is arranged to be mostly a matrix product:
"""

nbSvg halvesPicture(), """**The four steps.** Purple is what a step works out, blue is a matrix product, grey is done. The left half is made two triangles, U above and L below, by these same four steps on half as many columns. Then the block beside
it is solved: that gives the part of U on the right. Then everything the left half has to take away from the rest is taken away at once: L times U. What is left is a table with half the side, and goes through the same four steps."""

nbHowMade """
The picture is SVG written as text by a few lines of Nim, a square for each step and the same three pieces in each.
""" & codeOf("pictures.nim", "corner", "halvesPicture") & """

**References**: elimination that calls itself on halves of the columns is Sivan Toledo's, [*Locality of reference in LU decomposition with partial pivoting*](https://doi.org/10.1137/S0895479896297744) (1997), and LAPACK has it as
[`dgetrf2`](https://github.com/Reference-LAPACK/lapack/blob/v3.12.0/SRC/dgetrf2.f). Neither was read for this post: the steps follow from the picture.
"""

nbText: "This is the whole elimination. The first part is the loop for up to 16 columns (`few`), with the search for the largest number; the last lines, from `let h`, are the four steps: `eliminate` on the left half, `down`, `minusProduct`, and `eliminate` on what is left. " &
  "A `Place` is a block of the table: its floats `x`, where it starts in them (`o`) and how far on its next row is (`s`). `order` keeps which row went where, and `odd` whether the rows were swapped an odd number of times. `canFail` marks a procedure that can fail. " &
  "`w` is how many floats a number takes, 1 or, for a complex number, 2. `addTimes` adds a multiple of one row to another, `over` divides one number by another, `at` is the block that starts at a row and a column, and `down` solves a triangle for the block beside it. " &
  "`minusProduct`, shown further down, takes away a product." & codeOf("systems_that_day.nim", "eliminate")

type Share = object
  n: int
  share: string
var shares: seq[Share]
for n in [20, 50, 200, 1000, 6309]: shares.add Share(n: n, share: share(n))
let sharesTable = tabella(shares):
  tabHeader("Who does the multiplications", "of 100, how many are done by the library's matrix product")
  colsLabel:
    n: "Equations"
    share: "By the product"
  optCssTheme()
nbTable sharesTable

nbText: """
We counted by walking through the recursion without any numbers (`work.nim`, in this post's data folder). A product of fewer than 20,000 multiplications is done on the spot, because handing it to the library means copying its two sides. That is why the library's product does nothing in the elimination of 50 equations or fewer.

**From the triangles to the answer.** The table, with its rows in the new order, is now `L ∙ U`: `U` is what the elimination left, and `L` holds the multiples it used, with ones on the diagonal. For the coffees and the cakes:
"""

nbCode:
  echo asarray([[1.0, 0.0], [0.5, 1.0]]) ∙ asarray([[2.0, 1.0], [0.0, 2.5]])

nbText: """
So `L ∙ U ∙ x = b` is solved in two easy steps. `L ∙ y = b` goes from the first row down: `y` is 7, then 11 less half of 7, 7.5. `U ∙ x = y` goes from the last row up: a cake is 7.5 / 2.5 = 3, and a coffee (7 - 3) / 2 = 2.

These two steps go by halves in the same way, unless there is a single column to solve for, which goes row by row. `cholesky` works by halves too, and `inv` is `solve` with the identity, ones on the diagonal and zeros elsewhere, on the right side. All of them meet in one procedure, which computes `z - x ∙ y` in the place of `z`. It does a small product itself, row by row; for a large one it copies `x` and `y` into new tables, calls `matmul`, the library's product, on `bkCpu`, the backend that computes on the processor, and takes the result away:
""" & codeOf("systems_that_day.nim", "minusProduct") & """

The procedure also has a trick for **complex numbers**. The library's fast product is for real numbers, and the usual way to a complex product is four real ones. Here it is one real product, of larger tables. A complex number lies in memory as two floats, real part and imaginary part. The table on the left is read just so, as twice as many real columns. In the table on the right, every row becomes
two: the row itself, and the row times `i`. A row of the left table times those gives real and imaginary parts, in turn, just as the answer should lie in memory. For `(1 + 2i)(3 + 4i)` the two rows on the right are `3 + 4i` and, times `i`, `-4 + 3i`:
"""

nbCode:
  echo asarray([[1.0, 2.0]]) ∙ asarray([[3.0, 4.0], [-4.0, 3.0]]), " and ", (1 + 2'j) * (3 + 4'j)

nbText: """
## Half the work, when the table allows it

A table of covariances is symmetric, and its eigenvalues are above zero (or zero, when one of its columns is a sum of multiples of the others). A symmetric table with all its eigenvalues above zero is a triangle times itself on its side, `L ∙ L.T`, a square root of a kind. `cholesky` finds `L` with half the multiplications of an elimination, and never has to look for a largest number. It
is also the quickest way to ask whether the eigenvalues of a symmetric table are all above zero: it fails when they are not.
"""

nbCode:
  let covariances = asarray([[4.0, 2.0], [2.0, 5.0]])
  let L = cholesky(covariances)
  echo L, " ", L ∙ L.T

nbText: """
## How many digits an answer has

[A decomposition has more than one right answer](../when-two-decompositions-are-the-same/). A system has one, and still its digits cannot be compared with NumPy's, because the table decides how many of them can be known. Hilbert's table, whose first row is 1/1, 1/2, 1/3, ... and whose every row starts one step further, is
the famous bad one. Here the right side is made so that every unknown is 1. For three sizes the program prints how many digits of the unknowns are right, and how many digits of the right side come back when the answer is put into the equations:
"""

nbCode:
  for n in [4, 8, 12]:
    let i = arange(1.0, float(n + 1))
    let hilbert = 1.0 / (i[_, newaxis] + i - 1.0)
    let x = solve(hilbert, sum(hilbert, axis = 1))
    let away = toFloat(max(abs(x - 1.0)))
    let left = toFloat(max(abs(hilbert ∙ x - sum(hilbert, axis = 1))))
    echo n, " unknowns: ", int(floor(-log10(away))), " digits right; put back: ", int(floor(-log10(left))), " digits right"

nbText: """
The unknowns lose digits as the table grows, yet put back into the equations they give the right side to about the last digit. That is the most a solver can promise. So the judge, the program that decides whether an answer passes, puts the answer back into the equations and looks at the difference from what was asked. It counts that difference in roundings: one is the size of the table times the size of the answer, times the number of rows, times the epsilon of a float. The *size* here is how large the numbers are: the largest sum of a column, without the signs. NumPy's own answers go through the same judge.

**A determinant** is compared with the exact one. A float is a fraction, so a determinant of floats can be worked out without a single rounding, with Python's `Fraction`. How far may ours be away? The unit is how far the determinant would move if each number of the table moved by a rounding; that is worked out with
fractions too, and kept beside the exact determinant.
"""

type Line = object
  name: string
  cases: int
  ours, numpys: string
var lines: seq[Line]
for f in ["solve", "inv", "det", "slogdet", "cholesky"]:
  var line = Line(name: "`" & f & "`")
  var a, b = 0.0
  for j in all:
    if j.function == f:
      inc line.cases
      a = max(a, max(j.found.back, j.found.values))
      b = max(b, max(j.numpys.back, j.numpys.values))
  line.ours = formatFloat(a, ffDecimal, 2)
  line.numpys = formatFloat(b, ffDecimal, 2)
  lines.add line
let judgedTable = tabella(lines):
  tabHeader("The farthest answer, in roundings", &"the limit is {int(allowed)}")
  colsLabel:
    name: ""
    cases: "Hard tables"
    ours: "narry"
    numpys: "NumPy"
  fmtMarkdown "name"
  optCssTheme()
nbTable judgedTable

nbText: &"""
Of the {determinants} determinants and logarithms, narry's is nearer to the exact one {closer} times and NumPy's {farther} times; the others are equally near. Once a table is a triangle, its determinant is the product of the numbers on the diagonal, with the other sign if the rows were swapped an odd number of times. NumPy adds up their logarithms, and its `det` is the exponential of the sum.
Ours multiplies them, and keeps the power of two apart, so that no product on the way is too large or too small for a float. That is why this prints `-2.0`, where NumPy prints `-2.0000000000000004`:
"""

nbCode:
  echo det(asarray([[1.0, 2.0], [3.0, 4.0]]))
  # one with 400 zeros in front is too small for a float; its logarithm is not
  let d = slogdet(eye(400) * 0.1)
  echo det(eye(400) * 0.1), " ", d.sign, " ", round(d.logabsdet)

nbText: """
## A table without an inverse, by luck

The table that everybody types first has no inverse: its middle row is halfway between the other two. `solve` answers all the same:
"""

nbCode:
  let nine = asarray([[1.0, 2.0, 3.0], [4.0, 5.0, 6.0], [7.0, 8.0, 9.0]])
  echo solve(nine, asarray([1.0, 2.0, 4.0]))
  echo det(nine), " ", matrixRank(nine)

nbText: &"""
The last number to divide by should be zero, and is a rounding error instead, so the answer is a rounding turned upside down: about 1e16, and meaningless. On this machine NumPy refuses the table. But that is luck. When OpenBLAS, the library that does NumPy's linear algebra, is told to work as on an older processor
(`OPENBLAS_CORETYPE=Sandybridge`), one without the instruction that multiplies and adds with a single rounding, NumPy gives the same three numbers as narry, to the digits it prints, and the same determinant, `6.66133814775094e-16`.

narry rounds in the same way everywhere, so it gives the same answer everywhere: here, the unlucky one. A table that is exactly without an inverse, with two equal rows or a row of zeros, does fail. For a table like the one above, where the last number to divide by should be zero and comes out as a rounding error, there is no line to draw that is right for everybody, and `solve` does not draw one, as NumPy
does not. `matrixRank` asks the question properly: above it says 2, and a table of three rows with an inverse has rank 3. The [user guide](../../guide/#systems-of-equations) says so.

## A picture healed in one step

[*Healing a picture*](../heal-a-picture/) filled a hole by making each missing pixel the mean of its four neighbours, again and again, until nothing moved. But "each missing pixel is the mean of its neighbours" is a system, with an equation for each missing pixel, and can be solved at once. In the code `bay` is the picture, `hole` a mask of the lost pixels, and `at` their rows and columns, which `nonzero` finds. `scene`, `disc` and `lose` come from that post: they paint the bay, make a round mask and empty the pixels under it. `pointsAt` reads the items at a list of rows and columns, a pair for each, and `setPointsAt` writes them. The loop goes to the four neighbours of every lost pixel: a neighbour that is lost too is an unknown, and goes in the table `A`; one that is `known` goes to the right side, `b`.
"""

nbCode:
  let bay = scene()
  let hole = disc(28.0, 71.0, 11.0)
  let damaged = lose(bay, hole)
  let at = nonzero(hole)
  let many = size(at[0])
  var number = full([rows, columns], -1)            # which unknown a pixel is
  number[hole] = arange(many)
  let A = 4.0 * eye(many)                           # four times a pixel, less its neighbours, is nothing
  let b = zeros(many)
  for (down, right) in [(-1, 0), (1, 0), (0, -1), (0, 1)]:
    let beside = number.pointsAt(at[0] + down, at[1] + right)
    let known = beside < 0
    A.setPointsAt(arange(many)[not known], beside[not known], -1.0)
    b[known] += bay.pointsAt(at[0] + down, at[1] + right)[known]
  let whole = copy(damaged)
  whole[hole] = solve(A, b)

let slowly = heal(damaged, still = 1e-9)
let gap = toFloat(max(abs(slowly.settled - whole)))
doAssert gap < 1e-5

nbSvg panels([Panel(p: damaged, words: $many & " pixels lost"), Panel(p: whole, words: $many & " equations solved")], 2,
  "The bay with a round hole over the lighthouse, and the same picture with the hole filled by solving a system"), &"""**{many} missing pixels, {many} equations.** Letting the pixels settle, until none moves by more than a billionth in a turn, takes {slowly.settling} turns and gets to the same picture. Neither way knows that there
was a lighthouse: a mean cannot."""

nbHowMade """
The hole is a disc, and the lines above the picture build the system and solve it. The bay is painted by the post *Healing a picture*, and drawn by its code:
""" & codeOf("docs/devlog/data/heal_a_picture/scene.nim", "scene", "disc", "lose") & codeOf("docs/devlog/data/heal_a_picture/picture.nim", "panels") & """

**References**: that filling a hole with means is a system of equations, the discrete Laplace equation, is told in [*Healing a picture*](../heal-a-picture/), with its sources.
"""

nbText: """
## Beside NumPy
"""

type Timed = object
  name, a, b, c, ny, js: string
var timed: seq[Timed]
for name in ["solve(p, x)", "solve(p, s)", "inv(p)", "det(p / n)", "slogdet(p)", "cholesky(p)"]:
  let shown = (if name == "solve(p, x)": "solve, a column" elif name == "solve(p, s)": "solve, a table" else: name.split("(")[0])
  timed.add Timed(name: shown, a: beside(name, 10), b: beside(name, 50), c: beside(name, 200), ny: beside(name, 200, "nimony"), js: beside(name, 200, "js"))
let timedTable = tabella(timed):
  tabHeader("Times NumPy's time", "one thread, with 10, 50 and 200 equations; Nimony and JavaScript with 200")
  colsLabel:
    name: ""
    a: "10"
    b: "50"
    c: "200"
    ny: "Nimony"
    js: "JS"
  optCssTheme()
nbTable timedTable

let his = measured["inverse"]
nbText: &"""
Below 1 is faster than NumPy. Two things are left that make us slower than OpenBLAS: the blocks of up to 16 columns at the end of every cut, where a subtraction is too short to fill the processor's registers, and the copies around each product. We did not time the two apart. Pietro, narry's author, had [accepted](../what-to-borrow-for-speed/) that large tables take three to five times NumPy's time for now. On Nim 2 and Nimony only `cholesky` goes above that, by a little, so nothing more was done about it. On Nimony the matrix product is still the plain loop, without the processor's wide registers. The last column sets a browser's engine beside NumPy's machine code: a system of 200 equations takes {formatFloat(run.ns("js", "decompositions", "solve(p, x)", 200) * 8e6 / 1e6, ffDecimal, 1)} milliseconds there.

An inverse much older than NumPy, LAPACK and OpenBLAS is the one in a paper of 1967 on the array language APL, by Adin Falkoff and Kenneth Iverson, who made the language. The post [*Iverson's examples, run again*](../iversons-examples-run-again/) typed it line for line. `inv` agrees with it to {int(floor(-log10(his[2]["apart"].getFloat)))} digits on a table of 200 columns, and is
{times(his[2]["iverson"].getFloat / his[2]["inv"].getFloat)} times faster there ({times(his[0]["iverson"].getFloat / his[0]["inv"].getFloat)} times on one of 10).

## What this changes for narry

- **The linear algebra extension of the standard is complete** on the [coverage map](../../coverage/). `matrixPower` takes negative powers.
- Least squares by the textbook's formula is a line, `solve(X.T ∙ X, X.T ∙ y)`. We keep a [collection of formulas](../how-array-formulas-are-written/) from real programs and textbooks, and this is the 56th that can be written with narry; one still waits, for a median.
- The [user guide](../../guide/#systems-of-equations) has a section on systems, with the warning on tables that almost have no inverse.
- A faster matrix product now makes the solver faster too. The next step on linear algebra writes SciPy's `solve_triangular` and `cho_solve` as example programs, and starts from the solvers of triangles in this one.
- Side quests, playful posts beside the main work, that waited for this can start: *Lights out*, a puzzle that is a system of equations, among others on the [roadmap](../../roadmap/).
"""

nbNote(&"""
`tests/test_systems.nim` runs the {all.len} hard tables on every backend, on Nim 2, Nimony and JavaScript, then tables with 16, 17, 33 and 75 columns, real and complex. The last three are cut in halves that do not come out even. There solutions and inverses are put back, the logarithms of the determinants of a table and
its inverse add up to nothing, and `L ∙ L.T` is the table. In {lucky} cases narry answers where NumPy refuses: all are the table of nine numbers above, twice for `solve` and once for `inv`. There the test takes either a refusal or an answer that gives back what was asked, as narry's does. **Not checked**: other machines than the cloud's, and systems larger than {largest["n"].getInt} equations.
""", nkDone, "What was checked")

nbText: """
## Sources

- The Array API standard: [`solve`](https://data-apis.org/array-api/2025.12/extensions/generated/array_api.linalg.solve.html), [`slogdet`](https://data-apis.org/array-api/2025.12/extensions/generated/array_api.linalg.slogdet.html),
  [`cholesky`](https://data-apis.org/array-api/2025.12/extensions/generated/array_api.linalg.cholesky.html).
- NumPy 2.5.5, run for the values and the times. That it takes the exponential of a sum of logarithms is in [`umath_linalg.cpp`](https://github.com/numpy/numpy/blob/v2.5.5/numpy/linalg/umath_linalg.cpp).
- The solver was written from the method, not ported. LAPACK's routines for the same work are [`dgesv`](https://github.com/Reference-LAPACK/lapack/blob/v3.12.0/SRC/dgesv.f) and [`dpotrf2`](https://github.com/Reference-LAPACK/lapack/blob/v3.12.0/SRC/dpotrf2.f); they are named to compare with, and were not read for this step.
- [What to borrow for speed](../what-to-borrow-for-speed/), for the first trial of an elimination on our own product, and for the largest systems scikit-learn's examples ask for.
"""

nbSave
