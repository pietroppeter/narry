## devlog: 25 Dec 2026 22:55 build.21 | The eigenvalues of any table | `eig` and `eigvals` in plain Nim: a table that is not symmetric can turn, so the answers are complex numbers, and one solver serves real and complex tables.
## kind: build
import std/[strutils, strformat, json, os, math]
import nimib, tabelline, tabelline/nimib
import narry
import ../blocks, ../benchmarks
import ../../tools/decompositions
import data/the_eigenvalues_of_any_table/[judged, pictures]

nbInit
nb.usePost()
nb.builtWith("src/narry/decompositions.nim", "the functions a user calls")
nb.builtWith("tests/test_factors.nim", "the test, on every backend")

let here = docsDir / "devlog" / "data" / "the_eigenvalues_of_any_table"
let run = readBench(here / "run.json")

# the library of today must pass every table of today; the numbers shown are the ones of the day of the post
for j in judgedAll(): doAssert j.found.ok, j.label
let all = parseFile(here / "judged.json")["tables"]
var worst = 0.0
var refusals = 0
for j in all:
  if j["refused"].getBool: inc refusals
  for d in ["back", "square", "values"]: worst = max(worst, j[d].getFloat)

proc times(x: float): string = (if x >= 10: $int(round(x)) else: formatFloat(x, ffDecimal, 1))
proc beside(name: string; side: int; program = "nim"): string = times(run.ratio("decompositions", name, side, program))

# the two tables of the picture
proc points(x: Array): seq[tuple[re, im: float]] =
  let v = values(eigvals(x))
  for k in 0 ..< v.f.len div 2: result.add (v.f[2 * k], v.f[2 * k + 1])
let ring = roll(eye(7), 1, axis = 0)
let even = asarray(@[@[0.2, 0.5, 0.1], @[0.5, -0.3, 0.2], @[0.1, 0.2, 0.6]])
let onRing = points(ring)
let onLine = points(even)
var offCircle, offLine = 0.0
for p in onRing: offCircle = max(offCircle, abs(sqrt(p.re * p.re + p.im * p.im) - 1.0))
for p in onLine: offLine = max(offLine, abs(p.im))

nbText: &"""
narry is an array library for Nim, and it now has `eig` and `eigvals`, which give the eigenvalues and eigenvectors of any square table, symmetric or not; `eigvals` gives the eigenvalues alone. With them narry has every decomposition of the Array API standard, the list of functions that it follows, except `cholesky`. The solver is our own, in Nim. This post tells why the answers are complex numbers, how the solver finds them, how right they are and how fast.

- **All {all.len} hard tables pass the judge.** The tables are a collection made to trip a solver, and the judge is the program that decides whether an answer is right. They pass on every backend (the parts of narry that store arrays and compute with them) and on the three targets: Nim 2, the new compiler Nimony, and JavaScript. {refusals} of them hold a NaN or an infinity, and there the right answer is to fail, as NumPy does. For the others the farthest answer is {formatFloat(worst, ffDecimal, 1)} roundings from perfect, where the limit is {int(allowed)}; a rounding is about the error that the last digit of a float brings to a table of that size.
- **One solver, in complex numbers, serves real and complex tables.** LAPACK, the library that NumPy calls, has two. Ours is the shorter way, and it leaves a little dust on a real table (tiny imaginary parts, on numbers that should be real), which is swept: set to zero
  ([decision 0100](../../decisions/#0100-eig-is-computed-in-complex-numbers-and-sweeps-the-dust-of-a-real-table)).
- **Beside NumPy**: `eig` on a table with 200 columns takes {beside("eig(s)", 200)} times NumPy's time, `eigvals` {beside("eigvals(s)", 200)}. With 10 columns they take {beside("eig(s)", 10)} and {beside("eigvals(s)", 10)}, so there narry is faster.

The times and the results on the hard tables are those of the library on the day of the post, with Nim 2 where nothing else is said, on the backend that computes on the processor; the times come from a cloud machine ({run.data["cpu"].getStr}). The examples and the first picture were computed when the page was built.

## A table that turns

[`eigh`](../qr-eigenvalues-and-singular-values/) was for symmetric tables, which only stretch: multiply vectors by such a table, and some directions keep pointing the same way and just get longer or shorter. A vector along such a direction is an *eigenvector*, and the number it is multiplied by is its *eigenvalue* (below zero, the vector also points the other way). A table that is not
symmetric can also turn. A quarter turn of the plane moves every direction, so no arrow keeps pointing the same way, and there is nothing for an eigenvector to be.

Unless numbers may be complex. Then the quarter turn has two eigenvalues, `i` and `-i`: numbers of size one, which stretch nothing, a quarter of the way around the circle, one each way. The program prints their imaginary parts and their dtype, and then how far the table times each eigenvector is from the eigenvector times its eigenvalue:
"""

nbCode:
  let turn = asarray(@[@[0.0, -1.0], @[1.0, 0.0]])
  let e = eig(turn)
  template tidy(x: Array): Array = round(x * 1000.0) / 1000.0 + 0.0
  echo tidy(sort(imag(e.eigenvalues))), " ", name(dtype(e.eigenvalues))
  # the table times a vector is the vector times its value
  echo tidy(abs(astype(turn, dtComplex128) ∙ e.eigenvectors - e.eigenvectors * e.eigenvalues))

nbText: """
So `eig` always answers in complex numbers, as the standard says, also for a table whose eigenvalues all turn out real. Where an eigenvalue lies on the plane of complex numbers says what the table does along
its vector: how far from zero is how much it stretches, and the angle is how much it turns.
"""

let offText = formatFloat(offCircle, ffScientific, 0).replace(".e", "e")
nbSvg planePicture(onRing, onLine), &"**Where eigenvalues lie.** Circles: a table that moves seven places around a ring, each to the next. Seven moves bring everything back, so its eigenvalues are the seven numbers whose seventh power is one, evenly spaced on the circle of radius one (computed: within {offText} of it). Squares: a symmetric table, whose eigenvalues are on the real line (imaginary parts: {offLine})."

nbHowMade """
Both sets of points are what `eigvals` answers on this page, read out as pairs of floats:
""" & codeOf("", "points", "ring", "even") & """

and the drawing is SVG, written as text:
""" & codeOf("pictures.nim", "planePicture") & """

**References**: that the eigenvalues of a cyclic shift are the roots of one is in any text on circulant matrices, such as P. J. Davis, *Circulant Matrices* (1979), which was not read for this post; the page computes them instead.
"""

nbText: """
## How they are found

Three steps. The first two are close to those of [`eigh` and `svd`](../qr-eigenvalues-and-singular-values/), built before: mirrors that make zeros, then a walk over the table.
"""

nbMermaid("""flowchart TD
  A["a square table, as complex numbers"] --> B["mirrors from both sides:<br>almost a triangle, one diagonal left under the main one"]
  B --> C["the QR walk: turns, with a shift,<br>until that diagonal is nothing"]
  C --> D["a triangle: the eigenvalues are on its diagonal"]
  D --> E["the vectors of a triangle,<br>found from the bottom up"]
  B -.-> F["the mirrors and the turns, kept"]
  C -.-> F
  E --> G["turned back: the eigenvectors"]
  F --> G
""", "The three steps of `eig`. `eigvals` stops at the triangle, and does not keep the turns, the small rotations of the walk, which only the vectors need.")

nbText: """
**Mirrors.** A mirror is a multiplication that reflects space in a plane, chosen here so that, of the numbers of a column below the diagonal, all but the first become zero (a [Householder mirror](../qr-eigenvalues-and-singular-values/#a-mirror)). Multiplied from both sides, it does not change the eigenvalues. In `eigh` a symmetric table can be made thin, three diagonals, because a mirror from the left and the same one from the right empty a column and a row at once. A table that is not symmetric
keeps its upper half: what is left is a triangle with one more diagonal under it, a *Hessenberg* table.

**The walk.** The QR walk goes over the table again and again, until the diagonal under the main one is zero. Each sweep takes a number, the *shift*, away from the diagonal, turns the rows, two at a time, so that the diagonal under the main one becomes zero, turns the columns the same way, which fills that diagonal again, and puts the shift
back. The table keeps its eigenvalues through all of it. The shift is a guess at an eigenvalue, taken from the last two rows; the better the guess, the faster the last number under the diagonal goes to nothing. Then the last number of the main diagonal is an eigenvalue, and the walk goes on with a table one row shorter. For a table that turns, the guess is a complex number, which is why the walk is in complex numbers.

Here is a walk on a small table with one diagonal under the main one. A sweep can be written with `qr`, which gives the turns `Q` and the triangle `R` that they leave; `R ∙ Q` turns the columns. The shift is a simpler guess, the last number of the table. The program prints the number to the left of it, the last one under the diagonal, after each sweep:
"""

nbCode:
  var walked = asarray([[4.0, 1.0, 2.0], [1.0, 3.0, 1.0], [0.0, 1.0, 1.0]])
  for sweep in 1 .. 4:
    let shift = eye(3) * walked[2, 2]
    let (Q, R) = qr(walked - shift)
    walked = R ∙ Q + shift
    echo "sweep ", sweep, ": ", formatFloat(abs(toFloat(walked[2, 1])), ffScientific, 1)

nbText: """
The solver's guess needs this square root of a complex number:
""" & codeOf("schur_that_day.nim", "squareRoot") & """

That square root is where a real table becomes complex: the shift is one of the two eigenvalues of the small table in the last corner, two rows by two. They are the roots of a quadratic, and for a turn what is under the root is below zero.

**The vectors.** The eigenvalues of a triangle are on its diagonal, and its vector for each can be found one number at a time, from that place upwards. Two equal values would ask for a
division by zero there; the division is by a number of the size of a rounding instead. That is the same as moving one number of the diagonal by a rounding, so the answer is the vector of the nearest table that has one, a rounding away. A table like that (one whose equal
values share a single direction) is among the hard ones, and passes. Last, each vector is multiplied by the mirrors and the turns, which were kept, and so becomes a vector of the table that came in.
"""

nbFold "The walk, in full":
  nbText: codeOf("schur_that_day.nim", "walkToTriangle")

nbText: """
## One solver, and the dust it leaves

LAPACK has a solver for real tables that never leaves real numbers: it takes two shifts at a time, a pair of conjugates (two complex numbers that differ only in the sign of the imaginary part), so that the imaginary parts cancel before they are computed. Its real eigenvalues are exactly real and
its pairs exactly conjugate. It is also the longer code. Ours is one solver in complex numbers, and a real table goes through it as a complex one.

The price is dust: an eigenvalue that is really 2 comes out as 2 and an imaginary part some sixteen digits down. So for a real table, an eigenvalue whose imaginary part is within 4 roundings of the table's size is taken as real: that part is set to zero, and so are the imaginary parts of its vector. They are dust too. The vector of a real eigenvalue of a real table (one that no other equals) is a real vector, times perhaps one complex number, and the solver has already taken that number out, by making the vector's largest number real.

In the code, `eigOf` is the three steps, for one table `a`; `w` has its eigenvalues and `v` its vectors, real part and imaginary part in turn. `s.w == 1` says that the table was real, and `by` is the power of two that it was divided by at the start:
""" & codeOf("general_that_day.nim", "general") & """

Setting the dust to zero moves an answer by up to 4 roundings, well inside the 30 that the judge allows. LAPACK's own tests [allow 50](../when-two-decompositions-are-the-same/).
"""

nbNote("""
Decision [0100](../../decisions/#0100-eig-is-computed-in-complex-numbers-and-sweeps-the-dust-of-a-real-table) says one solver and a sweep. The part that a user sees: a real eigenvalue of a real table prints as `2.0+0.0j`, by a
rule that sweeps what is within 4 roundings of zero. The other way is LAPACK's second solver for real tables, which makes no dust and is about as much code again. Nothing waits for the answer: the second solver would come in behind the same two names, `eig` and `eigvals`.

**Pietro's answer**, 26 December 2026: one solver, in complex numbers, and always a complex answer. The decision is accepted.
""", nkQuestion, "For Pietro, narry's author: one solver and a sweep, or a second solver for real tables?")

nbText: """
## Judged on the hard tables

Each line is a table of the collection, by its name. The numbers say how far the answer of `eig` is from what it must satisfy, in roundings: one is the size of the table (how large its numbers are: the largest sum of a column, without the signs), times its number of rows, times the epsilon of its dtype.
"""

type Line = object
  table: string
  back, values: string
var lines: seq[Line]
proc shown(x: JsonNode): string = formatFloat(x.getFloat, ffDecimal, 1)
for j in all:
  let refused = j["refused"].getBool
  lines.add Line(table: j["table"].getStr.replace("-", " "), back: (if refused: "fails, as NumPy" else: shown(j["back"])), values: (if refused: "" else: shown(j["values"])))
let judgedTable = tabella(lines):
  tabHeader("eig on the hard tables", &"distances in roundings; the limit is {int(allowed)}")
  colsLabel:
    table: "Table"
    back: "Table times vectors, from vectors times values"
    values: "Sums of the values, from the table's"
  optCssTheme()
nbTable judgedTable

nbText: """
The vectors of `eigh` stand at right angles, and the judge asks for it. Those of `eig` need not, so the judge asks other things: the table times each vector is the vector times its value, each vector has length one, and the eigenvalues
and their squares add up to what the table itself says they must (its diagonal's sum, and that of its square). These two sums find an eigenvalue given twice in place of another, which the first check cannot see: each vector would still fit its value.
"""

nbNote("""
`tests/test_factors.nim` runs these on every backend, on Nim 2, on Nimony and on JavaScript, and asks that `eigvals` gives the same values as `eig`, to the bit. **Not checked**: tables larger than the 14 columns of the largest case, except by the benchmark, where the sum of the sizes of 200 eigenvalues must be NumPy's to nine digits.
""", nkDone, "What was checked")

nbText: """
## Beside NumPy
"""

type Timed = object
  name, a, b, c, ny, js: string
var timed: seq[Timed]
for name in ["eig(s)", "eigvals(s)", "eigh(h)"]:
  timed.add Timed(name: "`" & name.split("(")[0] & "`", a: beside(name, 10), b: beside(name, 50), c: beside(name, 200),
                  ny: beside(name, 200, "nimony"), js: beside(name, 200, "js"))
let timedTable = tabella(timed):
  tabHeader("Times NumPy's time", "square tables, one thread; the last two columns are Nimony and JavaScript at 200 columns")
  colsLabel:
    name: ""
    a: "10 columns"
    b: "50"
    c: "200"
    ny: "Nimony, 200"
    js: "JS, 200"
  fmtMarkdown "name"
  optCssTheme()
nbTable timedTable

nbText: &"""
Below 1 is faster than NumPy. `eigh` is there to compare. Three reasons make `eig` slower beside NumPy than `eigh` is: a real table is computed as a complex one, twice the arithmetic; each sweep turns whole rows and columns of a triangle, where
`eigh` had three diagonals; and LAPACK walks with several shifts at a time, in blocks, where ours takes one. The run is in this post's data folder (`run.json`), the group `decompositions` of `tools/bench/run.py` on the cloud machine, and the
[Benchmark](../../benchmark/#decompositions) page has it too.

## What this changes for narry

- The rows of `eig` and `eigvals` say done on the [coverage map](../../coverage/): with them every decomposition of the standard's linalg extension is there but `cholesky`, which belongs to the step on systems of equations.
- The [user guide](../../guide/#decompositions) has the quarter turn.
- For a symmetric table `eigh` stays the one to call: real numbers, in order, and {times(run.ns("nim", "decompositions", "eig(s)", 200) / run.ns("nim", "decompositions", "eigh(h)", 200))} times faster at 200 columns.
- scikit-learn never calls `eig`. We built it because the standard has it, and this phase of the work is about all of the standard's linear algebra.

## Sources

- The method is the textbook one: Householder's reduction to a Hessenberg table, Francis's QR walk with Wilkinson's shift, and the vectors of a triangle by substitution. It was written from the method and judged on
  the hard tables, not ported. LAPACK's routines for the same steps are [`zgehd2`](https://github.com/Reference-LAPACK/lapack/blob/v3.12.0/SRC/zgehd2.f),
  [`zlahqr`](https://github.com/Reference-LAPACK/lapack/blob/v3.12.0/SRC/zlahqr.f) and [`ztrevc`](https://github.com/Reference-LAPACK/lapack/blob/v3.12.0/SRC/ztrevc.f), and its solver for real tables is
  [`dhseqr`](https://github.com/Reference-LAPACK/lapack/blob/v3.12.0/SRC/dhseqr.f); they are named to compare with, and were not read for this step.
- The Array API standard, [`eig`](https://data-apis.org/array-api/2025.12/extensions/generated/array_api.linalg.eig.html): always complex, in no order.
- [When are two decompositions the same?](../when-two-decompositions-are-the-same/), for the judge and the tables.
"""

nbSave
