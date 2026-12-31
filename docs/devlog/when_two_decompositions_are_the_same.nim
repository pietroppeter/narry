## devlog: 25 Dec 2026 AU research.16 | When are two decompositions the same? | Two right answers can have other vectors in them, so we wrote down what makes an answer right, and collected the tables that break a solver.
## kind: research
import std/[strutils, strformat, json, os, sequtils]
import nimib, tabelline, tabelline/nimib
import ../blocks
import ../../tools/[referee, decompositions]
import ../../tests/decomposition_answers
import data/when_two_decompositions_are_the_same/[others, solvers, pictures]

nbInit
nb.usePost()
nb.builtWith("tools/decompositions.nim", "the judge")
nb.builtWith("tools/decompositions.py", "the tables, and the call to NumPy")
nb.builtWith("tests/decomposition_answers.nim", "right and wrong answers, made by hand")

let here = docsDir / "devlog" / "data" / "when_two_decompositions_are_the_same"
let ran = parseFile(here / "processors.json")

# the cases of the day of this post: those of systems of equations, and some tables of `eig`, came later
const laterTables = ["roots-one-to-twenty", "axes-of-many-sizes", "complex-axes-of-many-sizes", "single-precision-axes-of-many-sizes",
                     "a-large-turn-beside-a-small-one", "a-steep-lower-triangle", "almost-a-triangle"]
proc ofThatDay(c: RefCase): bool = c.function in ["eigh", "svd", "qr", "cholesky", "eig"] and c.label notin laterTables

# every case judged once: NumPy's own answers
var cases: seq[RefCase]
for text in decompositionCases(): cases.add parseReference(text).cases.filterIt(ofThatDay(it))
doAssert cases.len == 175
var worst = 0.0
var refusals = 0
for c in cases:
  let failed = answerText(c, "raises") != ""
  if failed: inc refusals
  let found = judge(c, if failed: @[refused()] else: c.answers)
  doAssert found.ok
  worst = max(worst, max(found.back, max(found.square, found.values)))

# the same questions to the tests of other projects
type Asked = tuple[name: string, ask: proc (c: RefCase; got: seq[RefArg]): Told {.nimcall.}]
let projects: seq[Asked] = @[("standard", standard), ("numpy", numpy), ("scipy", scipy), ("ours", ours)]
let shared = cases.filterIt(comparable(it))
var refusedBy: seq[seq[string]]
for p in projects: refusedBy.add shared.filterIt(p.ask(it, it.answers) == fails).mapIt(it.function & " " & it.label)
doAssert refusedBy[3].len == 0
let mistakes = wrongAnswers().filterIt(ofThatDay(it.c))
let asked = mistakes.filterIt(comparable(it.c))
proc tells(k: int; t: Trial): bool =
  ## Whether a check tells the wrong answer from the right one: it refuses the first and accepts the second.
  projects[k].ask(t.c, t.got) == fails and projects[k].ask(t.c, t.c.answers) == passes
proc caught(k: int): int = asked.countIt(tells(k, it))
doAssert caught(3) == asked.len

# another processor
var vectors, changed, signs, after = 0
for p in ran["processors"]:
  vectors += p["vectors"].getInt
  signs += p["sign"].getInt
  changed += p["sign"].getInt + p["direction"].getInt
  after += p["after_flip"].getInt
proc processor(word: string): JsonNode =
  for p in ran["processors"]:
    if word in p["processor"].getStr: return p
let widest = processor("AVX-512")
# svd_flip mended every vector that had only the other sign, and turned one that had not changed (a tie for the largest number)
doAssert after == changed - signs + 1

nbText: &"""
A **decomposition** writes a matrix, which this page calls a table, as a product of simpler ones. `eigh` does it for a symmetric table and finds its eigenvalues and eigenvectors. `svd`, the singular value decomposition, does it for a table of any shape.

narry, an array library for Nim that follows NumPy, will soon have `eigh` and `svd`, and the [referee](../the-referee/), the program that checks narry's answers against NumPy's, will have to say whether they are right. For every function so far it compared our numbers with NumPy's, one by one, to the last bit. Here that cannot work. This
post says what works instead. We wrote it before narry has a decomposition, so that we cannot be kind to it.

What works is a **judge**, a small program in Nim that takes a table, NumPy's answer and another answer, and says whether the other one is right too. narry computes nothing on this page. The judge is tried on three kinds of answers:

- **NumPy's own**, computed once by a script and kept in files;
- **wrong ones**, most of them NumPy's answers that we spoiled on purpose;
- **those of two trial solvers**, computed when this page is built. We wrote them in plain Nim for [the plan](../the-plan-for-linear-algebra/), which found that narry can have solvers of its own: on small tables plain Nim was as fast as LAPACK, the Fortran library that NumPy calls, and it also runs in a browser.

## In short

- **Two right answers can have vectors with no number in common.** The same NumPy on the same tables, told by a setting to use the instructions of a 2017 processor in place of a 2013 one, gives {widest["sign"].getInt + widest["direction"].getInt} other vectors out of {widest["vectors"].getInt}. All of them are right.
- **So we ask what a right answer must satisfy**: the parts give the table back, the vectors have length one and stand at right angles, the values are in order. Each distance is counted in *roundings*, the way LAPACK has tested itself for thirty years.
- **The judge sees more than the tests of NumPy and SciPy do**, on the same tables. Of NumPy's {shared.len} right answers, NumPy's own test refuses {refusedBy[1].len}, because of how it measures, and SciPy's refuses {refusedBy[2].len}. Of {asked.len} wrong answers, NumPy's test cannot tell {asked.len - caught(1)} from the right answer to the same table, and SciPy's cannot tell {asked.len - caught(2)}.
- **We leave the sign of a vector as it falls**, as NumPy does. Fixing it, as scikit-learn does, would still have left {after} vectors different, in place of the {changed} that changed between processors.
- **There are {cases.len} cases**, most of them tables chosen because they break a solver. The two trial solvers get all the finite `eigh` tables of `float64` right, except the one with huge numbers and the one with tiny numbers. Dividing the table by a power of two first mends those.

## Why there is more than one answer

A symmetric table stretches space along a few directions at right angles. The directions are its **eigenvectors**, the amounts its **eigenvalues**, and `eigh` finds both. The table `[[2, 1], [1, 2]]` makes the vector (0.7, 0.7) three times as long and leaves (0.7, -0.7) as it is, so its eigenvalues are 1 and 3. How free is `eigh` to choose?
"""

nbSvg(choicesPicture(), "**Two solvers, one solid and one dashed, and both are right.** Left: the values are different, so each direction is one line, but an arrow along it may point either way. Right: the values are equal, the circle has no long side, and any two directions at right angles will do.")

nbHowMade """
Two shapes and four pairs of arrows, written as SVG text when the page is built:
""" & codeOf("pictures.nim", "choicesPicture") & """

**References**: the standard says the same in words, in a warning under [`eigh`](https://data-apis.org/array-api/2025.12/extensions/generated/array_api.linalg.eigh.html).
"""

nbText: &"""
There are three freedoms:

1. **The sign.** If a vector is right, so is the same vector pointing the other way. For complex numbers it is worse: it may be multiplied by any number of size one.
2. **The plane.** With two equal eigenvalues, a whole plane is stretched by the same amount, and any pair at right angles in it is an answer. With three equal ones, any three directions at right angles in a space of three dimensions are.
3. **The last digits.** These change with the processor. The loops written for one may add in another order than those written for another, or multiply and add with one rounding in place of two, as we saw for the [matrix product](../a-product-that-fits-the-cache/).

The second one is the trap. Equal eigenvalues sound rare, but eigenvalues of zero count too: a table whose columns repeat each other has the eigenvalue 0 many times. And values that are *almost* equal behave as equal ones, because a change in the last digit of the table can turn their vectors
by any angle.

### The same NumPy on other processors

OpenBLAS, the library inside NumPy's package, has loops written for each family of processors, and an environment variable picks a family. So one machine can answer as another would. We gave NumPy {widest["vectors"].getInt} vectors to find and compared each with the one it finds with the instructions of an {ran["base"].getStr} processor:
"""

type Seen = object
  processor: string
  same, sign, direction, flipped: int
var seen: seq[Seen]
for p in ran["processors"]:
  seen.add Seen(processor: p["processor"].getStr, same: p["same"].getInt, sign: p["sign"].getInt,
                direction: p["direction"].getInt, flipped: p["after_flip"].getInt)
let seenTable = tabella(seen):
  tabHeader("Vectors that changed with the processor", "NumPy " & ran["numpy"].getStr & ", the same tables")
  colsLabel:
    processor: "Processor"
    same: "Same"
    sign: "Other sign"
    direction: "Other direction"
    flipped: "Still other after svd_flip"
  optCssTheme()
nbTable seenTable

nbText: &"""
*Same* means that no number of the vector moved by a millionth or more. The last column counts the vectors that still differ after scikit-learn's `svd_flip`, a rule that chooses the sign (more on it [below](#the-sign)). Every vector with another direction comes from a table with equal or almost equal values. Two values that are both tiny beside the largest one count as almost equal, because a rounding of the largest is larger than the difference between them. A random table of 200 rows is in there too, and none of its vectors turned.

So a file of NumPy's vectors is a file of *one* answer, and a test that compares with it, number by number, is a test of the processor.

## How others test theirs

We read the sources of six projects. The question to each: what do you ask of a decomposition, and how far may it be? Arraymancer is an array library for Nim. An *epsilon* is the size of one rounding, 2.2e-16 for `float64`.

| Project | What it asks | How far |
|---|---|---|
| [LAPACK](https://github.com/Reference-LAPACK/lapack/blob/v3.12.0/TESTING/EIG/dsyt21.f) | the parts give the table back; right angles | [50 roundings](https://github.com/Reference-LAPACK/lapack/blob/v3.12.0/TESTING/sep.in), relative to the table |
| [NumPy](https://github.com/numpy/numpy/blob/v2.5.5/numpy/linalg/tests/test_linalg.py) | `eigh`: the table times the vectors is the vectors times the values; `svd`: the product | each number to 11 digits of its own |
| [SciPy](https://github.com/scipy/scipy/blob/v1.18.1/scipy/linalg/tests/test_decomp.py) | the same, and right angles for `svd` | a fixed distance: 1000 epsilons, or six decimals |
| [Julia](https://github.com/JuliaLang/LinearAlgebra.jl/blob/master/test/svd.jl) (`svd`) | the product; right angles on two small tables | half of the digits, relative to the table |
| [The standard's tests](https://github.com/data-apis/array-api-tests/blob/master/array_api_tests/test_linalg.py) | dtypes and shapes; the order of an `svd`'s values | |
| [Arraymancer](https://github.com/mratsim/Arraymancer/blob/master/tests/linear_algebra/test_linear_algebra.nim) (`svd`) | the numbers of a known answer | two decimals, on average |

The standard's tests are honest about it: *TODO: Test that eigenvectors are orthonormal* stands in the code, and again for `eig`, for `svd`'s values and for the inverse. Julia says the reason in a comment: *SVD not uniquely determined, so just test we can reconstruct the matrices*.

### The same questions on hard tables

Each of these tests was written for its own few tables, mostly random numbers around one, and does its job there. We asked them about ours. For that, we wrote the checks of the standard, of NumPy and of SciPy again in Nim, from the sources (`others.nim`, at the end). Those three and our judge then got NumPy's answers to {shared.len} hard tables of `eigh` and `svd`, which are
right, and {asked.len} answers with one mistake each, all of them mistakes that a solver can make. Most are NumPy's answer, changed in one place (`tests/decomposition_answers.nim`):
"""

type Judged = object
  answer: string
  standard, numpy, scipy, ours: string
var rows: seq[Judged]
proc sign(k: int; t: Trial): string = (if tells(k, t): "✓" else: "no")
for t in asked:
  rows.add Judged(answer: t.what, standard: sign(0, t), numpy: sign(1, t), scipy: sign(2, t), ours: sign(3, t))
rows.add Judged(answer: "right answers refused, of " & $shared.len, standard: $refusedBy[0].len, numpy: $refusedBy[1].len,
                scipy: $refusedBy[2].len, ours: $refusedBy[3].len)
let judgedTable = tabella(rows):
  tabHeader("Which checks find which mistake", "✓: the right answer to that table passes, and this one does not. no: the check does not tell the two apart")
  colsLabel:
    answer: "The mistake"
    standard: "Standard"
    numpy: "NumPy"
    scipy: "SciPy"
    ours: "Ours"
  optCssTheme()
nbTable judgedTable

nbText: """
(*Singular values from the table times itself* are square roots of that product's eigenvalues. The squares of small values are lost there, beside those of the large ones.)

What goes wrong, and why:

- **Digits of its own.** NumPy's check asks each number for 11 right digits of *itself*. Where the answer is 0 and a solver says 1e-17, no digit is right, and a good answer fails. That is why it refuses NumPy's own answers to the table of ones and to the ring, a table with pairs of equal values.
- **A fixed distance.** SciPy allows 1000 epsilons for `eigh` and six decimals for `svd`, however large the numbers of the table are. That is too strict for a table of numbers near 1e300, whose right answers it refuses. For one near 1e-300 it accepts any product, because everything there is far smaller than the distance allowed.
- **Only half of the question.** For `eigh`, NumPy's and SciPy's checks ask whether the table times each vector is the vector times its value. That is true also when the same vector is given twice. A check of the right angles would notice, and of the three only SciPy's for `svd` has one.

## What we ask

LAPACK's way has none of these holes, so our judge measures as LAPACK does. A distance, such as the one between the table and the product of the parts, is divided by three things: how large the table is, how many rows or columns it has, and the epsilon of its dtype. What is left is a **number of roundings**, and it is of the order of one for any good
solver, whatever the table.

Here is the judge at work, in Nim, on the smallest table with two equal values, a 2 by 2 table with 2 on its diagonal and zeros beside it. NumPy answers with the two axes of the plane. (The text in quotes is a case as the referee's files keep it, with the bits of 2 and of 1 as long numbers. `parseReference` reads it, and `part` gives one part of an answer its name.) We give the judge two other answers: `turned`, the two axes turned by the same angle, and `twice`, one vector given two times.
"""

nbCode:
  import ../../tools/[referee, decompositions]
  let plane = parseReference("""
function eigh
case plane
in x float64 2,2 : 4000000000000000 0000000000000000 0000000000000000 4000000000000000
answer eigenvalues float64 2 : 4000000000000000 4000000000000000
answer eigenvectors float64 2,2 : 3ff0000000000000 0000000000000000 0000000000000000 3ff0000000000000
end""").cases[0]                                   # 2 on the diagonal; NumPy gives the two axes
  let twos = part("eigenvalues", floatArray("float64", @[2], @[2.0, 2.0]))
  let turned = part("eigenvectors", floatArray("float64", @[2, 2], @[0.6, -0.8, 0.8, 0.6]))
  let twice = part("eigenvectors", floatArray("float64", @[2, 2], @[0.6, 0.6, 0.8, 0.8]))
  echo judge(plane, @[twos, turned])
  echo judge(plane, @[twos, twice]).problems

nbText: &"""
No number of the turned vectors is NumPy's, and the judge says that the answer is right (`ok: true`), with every distance at zero roundings: `back` from the table, `square` from length one and right angles, `values` from NumPy's values. The second answer has a vector twice, and fails on two counts.

What `judge` asks, for each decomposition. The vectors are the columns of `V`, `U` and `Q`, and of `Vh` turned on its side; `Λ` and `Σ` have the values on their diagonal; ᴴ swaps rows and columns, and flips the sign of the imaginary parts. The right angles hold when the products in the third column have ones on the diagonal and zeros elsewhere.

| | Gives the table back | Right angles | And |
|---|---|---|---|
| `eigh` | `V Λ Vᴴ` is the table | `Vᴴ V` | values rising, and NumPy's |
| `svd` | `U Σ Vᴴ` is the table | `Uᴴ U` and `Vᴴ V`, the extra vectors of the full form too | values falling, none below zero, and NumPy's |
| `qr` | `Q R` is the table | `Qᴴ Q` | exact zeros under the diagonal of `R` |
| `cholesky` | `L Lᴴ` is the table | | exact zeros on the other side, a positive diagonal |
| `eig`, for a table `A` that need not be symmetric | `A V` is `V Λ` | not asked: only that each vector has length one | the values add up to the table's diagonal, and their squares to that of `A A` |

Four things are worth a word.

**The values are compared with NumPy's**, unlike the vectors. The eigenvalues of a symmetric table do not run away: change the table by a rounding, and each moves by a rounding at most (Weyl's inequality). The same holds for singular values. To see how good NumPy's values are, we also computed the true ones, with fifty digits: over {ran["values"].len} tables, NumPy is never more than {max(ran["values"].getElems.mapIt(it["roundings"].getFloat)):.1f} roundings away.

**But the distance is measured beside the largest value.** A small value beside a large one has few right digits, or none. One of our tables was made to have the value 1 once and 2.2e-16 nine times; making it takes roundings too, so its true values are a little different. Its smallest is truly {ran["values"].getElems.filterIt(it["table"].getStr == "one-large-rest-tiny")[0]["true_smallest"].getFloat:.2g}, NumPy says {ran["values"].getElems.filterIt(it["table"].getStr == "one-large-rest-tiny")[0]["smallest"].getFloat:.2g}, below zero, and that is a good answer, because beside the 1 the two are only about one epsilon apart. A program that takes
the square root of the eigenvalues of such a table has to expect it.

**The values of a table that is not symmetric are compared with the table, not with NumPy's.** Its vectors are not at right angles, and there may be too few of them. When the table changes by a rounding, its values can move by far more, so NumPy's may be far from the exact ones too. The judge checks their sums against the table instead. That finds a value given twice in place of another, but not every mistake: two sums cannot show that each value is right.
(The standard says of the vectors of `eig` that "these matrices must be orthogonal", which is not so for a table such as one with zeros under its diagonal; we follow NumPy.)

**A table that holds a NaN or an infinity** has no decomposition. NumPy fails for `svd` and `eig`, and gives NaN back for `eigh` and `qr`. The judge takes either, and refuses plain numbers.

## The tables that break a solver

{cases.len} cases, from [`tools/decompositions.py`](https://github.com/pietroppeter/narry/blob/main/tools/decompositions.py), for five decompositions. A case is one call: a table, the options and NumPy's answer. In {refusals} of them NumPy refuses the table. The families, and what each one breaks:

| Tables | What they break |
|---|---|
| no rows, no columns, one number, one row, one column | loops that start at 1, a division by a length of zero |
| zeros, ones, the identity | equal values, and a rotation computed from 0 over 0 |
| a ring of points, each tied to its neighbours | values in exact pairs |
| Wilkinson's table | pairs that agree in all digits but the last few: a solver repeats its steps, and its rule for stopping may wait until two values can be told apart |
| one large value and nine tiny, or the reverse; values that fall from 1 to epsilon | a stopping rule that compares with the neighbours, not with the table |
| Hilbert's table, 1/(i+j+1) at row i and column j | digits: its rows nearly repeat each other, so its smallest values are almost zero |
| Läuchli's table, a row of ones over a diagonal of 1e-8 | the short way to an SVD, through the table times itself, which loses the 1e-8; and Gram-Schmidt's QR, the schoolbook way, which loses the right angles |
| numbers near 1e300 and near 1e-300 | anything that squares a number |
| `float32`, complex numbers, stacks, a stack of none | everything written for one `float64` table |
| only the lower half filled in properly | a solver that reads the upper half: NumPy never does |

Most of these are old acquaintances: LAPACK's [own list](https://github.com/Reference-LAPACK/lapack/blob/v3.12.0/TESTING/EIG/ddrvst.f) for symmetric tables has the zeros, the identity, the evenly spaced, geometric and clustered values, and the same again multiplied by a very large and a very small number.

### The plan's two solvers on the hard tables

The plan for linear algebra tried two solvers for `eigh`, written in plain Nim, on random tables. *Jacobi* turns two axes at a time until only the diagonal is left. *Householder* uses mirrors to leave only the diagonal and the numbers beside it, and a method called QL finishes. Neither had seen a hard table. Here they are beside NumPy on the finite `eigh` tables of `float64`. For each answer the picture shows the largest of the judge's distances:
"""

var dots: seq[TableRow]
var allRight = true
for c in realCases():
  if arrayArg(c, "x").f.len == 0 or c.label.startsWith("holds"): continue
  var distances: seq[float]
  for way in Way:
    var d = farUlp
    try:
      let got = solve(c, way)
      let found = judge(c, got)
      # NumPy's values are not compared with themselves
      d = max(found.back, max(found.square, found.values))
      let mended = judge(c, solve(c, way, scale = true))
      if not mended.ok: allRight = false
    except AssertionDefect:
      let mended = judge(c, solve(c, way, scale = true))
      if not mended.ok: allRight = false
    distances.add d
  dots.add (name: c.label.replace("-", " "), roundings: distances)
doAssert allRight
doAssert dots.countIt(it.roundings.anyIt(it > allowed)) == 2

nbSvg(roundingsPicture(dots, Way.toSeq.mapIt($it), allowed),
  "**How many roundings away, on each hard table.** Left is better, and a step to the right is ten times more. The thick line is the limit. A cross is an answer too far away for the picture: the two trial solvers square numbers, and the square of 1e300 is infinite, that of 1e-300 is zero. Exact answers stand at the left edge.")

nbHowMade """
Each table goes to a solver, and its answer to the judge. A solver that stops with an error counts as far away.
""" & codeOf("solvers.nim", "solve") & """

The drawing is SVG, written as text:
""" & codeOf("pictures.nim", "roundingsPicture") & """

**References**: the tables are in `reference/decompositions/eigh.nim`; the solvers are explained in [The plan for linear algebra](../the-plan-for-linear-algebra/).
"""

nbText: &"""
On every table but two, both trial solvers are as right as LAPACK. The two are the one with huge numbers and the one with tiny numbers, and the cure is short: divide the table by a power of two so that its largest number is near one, and multiply the values back. A power of two changes no digit. With it, both solvers pass on all the tables of the picture (the page checks it when it is
built). LAPACK does the same. Householder's solver also meets a NaN badly: its second half, QL, repeats a step until the numbers beside the diagonal are small, which a NaN never is, and it stops with an error after 60 rounds. The work on narry's `eigh` starts with these two notes: scale the table, and look for a NaN first.

The limit is {int(allowed)} roundings. NumPy's farthest answer over the {cases.len} cases is {worst:.1f}, the two trial solvers stay below that too on the tables they get right, and LAPACK's own tests allow 50.

## The sign

The judge accepts either sign, but a user may want the same one each time. scikit-learn fixes it: after an SVD, `svd_flip` turns each vector so that its largest number is positive. Should narry do so inside `eigh` and `svd`, for every user?
"""

nbCards "the two choices":
  nbCard("Leave it as it falls", "", "what NumPy and SciPy do", nkNim):
    nbText "The standard allows it. A program that wants a rule applies one, as scikit-learn does, and it knows whether the largest number of the column of `U` or that of the row of `Vh` should decide the sign of both."
  nbCard("Fix it inside", "", "what scikit-learn does afterwards", nkReference):
    nbText "The same table gives the same arrows on more machines and backends. It costs one more walk over the vectors."

nbText: &"""
The numbers say that the rule buys little. Of the {vectors} vectors asked of the four processors, {changed} changed. Only {signs} had just the other sign, which is what a rule can mend, and `svd_flip` mended them all. The other {changed - signs} had another direction, because what was free was the plane and not the sign. The rule also turned one vector that had not changed, which makes the {after} of the table. That happens when two numbers tie for the largest: in a vector such as (0.7, 0.7) or (0.7, -0.7), which the table `[[2, 1], [1, 2]]` has, the last digit decides which of the two
becomes positive.

So we leave the sign alone, and say so in the documentation of the functions. scikit-learn's `svd_flip` will be a few lines in the example that needs it, the PCA (principal component analysis, which stands on an SVD).
"""

nbNote("""
Decision [0092](../../decisions/#0092-a-decomposition-is-judged-by-what-it-must-satisfy) is proposed: how a decomposition is judged, and that narry does not fix the sign. The first part is about how we work. The second is what a user sees, and is easy to add later and hard to take away, so nothing waits for the answer.

**The answer of Pietro**, narry's author (25 December 2026): leave it as it falls. The record is accepted, and [`qr`, `eigh` and `svd`](../qr-eigenvalues-and-singular-values/) say so in their documentation.
""", nkQuestion, "For Pietro: is it fine to leave the sign as it falls?")

nbText: &"""
## The judge, judged

A judge that lets everything through is worse than none, so it has its own test. It must accept {rightAnswers().len} answers that are right in another way than NumPy's, such as half of the vectors turned around, or two of them turned in their plane. And it must refuse {mistakes.len} wrong ones, *each for its own reason*:
"""

type Mistake = object
  function, what, says: string
var listed: seq[Mistake]
for t in mistakes:
  doAssert t.complaint in judge(t.c, t.got).problems
  listed.add Mistake(function: t.c.function, what: t.what, says: t.complaint)
nbFold &"The {mistakes.len} mistakes, and what the judge says":
  let mistakesTable = tabella(listed):
    colsLabel:
      function: ""
      what: "The mistake"
      says: "The judge"
    optCssTheme()
  nbTable mistakesTable

nbNote(&"""
- On Nim, on Nimony (the new compiler for Nim) and in JavaScript: NumPy's {cases.len} answers pass, and so do the {rightAnswers().len} other right ones; the {mistakes.len} wrong ones fail for the reason written beside each (`tests/test_decompositions.nim`).
- The judge has its own small arithmetic and uses nothing of the library, so a mistake in our matrix product cannot hide a mistake in our `svd`.
- Not checked: processors that are not Intel's or AMD's, and NumPy on a Mac, which calls Apple's library. We copied the checks of other projects by hand, so a mistake in those copies is ours, not theirs; Julia's and Arraymancer's were read and not run.
""", nkDone, "Checked")

nbText: """
## What this changes for narry

- The next step of the [roadmap](../../roadmap/), *QR, eigenvalues and singular values*, has its cases before its code: `reference/decompositions/`, and `judge` in `tools/decompositions.nim`. It starts by scaling the table and by looking for a NaN.
- *The eigenvalues of any table*, the step that builds `eig`, has its cases too.
- The committed vectors are one right answer. Nobody compares with their digits.
- A rule in *For coding agents*, under *The referee*, says so.
- The two models of scikit-learn that we will write as examples compare signs only after `svd_flip`, as scikit-learn's own tests do.

## Sources

- LAPACK 3.12.0, its tests: [dsyt21.f](https://github.com/Reference-LAPACK/lapack/blob/v3.12.0/TESTING/EIG/dsyt21.f) (the two ratios), [ddrvst.f](https://github.com/Reference-LAPACK/lapack/blob/v3.12.0/TESTING/EIG/ddrvst.f) (the 18 kinds of symmetric table), [dchkbd.f](https://github.com/Reference-LAPACK/lapack/blob/v3.12.0/TESTING/EIG/dchkbd.f) (the SVD), [sep.in](https://github.com/Reference-LAPACK/lapack/blob/v3.12.0/TESTING/sep.in) and [svd.in](https://github.com/Reference-LAPACK/lapack/blob/v3.12.0/TESTING/svd.in) (the limit of 50). LAPACK's written guide, on netlib.org, was not read.
- NumPy 2.5.5, [test_linalg.py](https://github.com/numpy/numpy/blob/v2.5.5/numpy/linalg/tests/test_linalg.py).
- SciPy 1.18.1, [test_decomp.py](https://github.com/scipy/scipy/blob/v1.18.1/scipy/linalg/tests/test_decomp.py).
- The standard's tests, [test_linalg.py](https://github.com/data-apis/array-api-tests/blob/master/array_api_tests/test_linalg.py), and the standard's own words on [`eigh`](https://data-apis.org/array-api/2025.12/extensions/generated/array_api.linalg.eigh.html), [`svd`](https://data-apis.org/array-api/2025.12/extensions/generated/array_api.linalg.svd.html) and [`eig`](https://data-apis.org/array-api/2025.12/extensions/generated/array_api.linalg.eig.html).
- scikit-learn 1.10.0, [`svd_flip`](https://github.com/scikit-learn/scikit-learn/blob/1.10.0/sklearn/utils/extmath.py).
- Julia, [svd.jl](https://github.com/JuliaLang/LinearAlgebra.jl/blob/master/test/svd.jl), and Arraymancer, [test_linear_algebra.nim](https://github.com/mratsim/Arraymancer/blob/master/tests/linear_algebra/test_linear_algebra.nim).
- Weyl's inequality, Wilkinson's, Hilbert's and Läuchli's tables are in any book on numerical linear algebra; here they are written from memory and checked by what they do.
"""

nbSave
