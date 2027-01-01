## devlog: 25 Dec 2026 W research.11 | Which piece of SciPy | Three candidates typed with narry and compared with SciPy: a root finder, a solver for things that move, and the gamma distribution. All three work, one gives the same bits, and one says what an array is not for.
## kind: research
import std/[strutils, strformat, os, json, math, tables]
import nimib
import ../blocks
import narry, narry/draw
import data/which_piece_of_scipy/[roots, orbits, gamma, questions, pictures]

nbInit
nb.usePost()

let here = docsDir / "devlog" / "data" / "which_piece_of_scipy"
let survey = parseFile(here / "survey.json")
let moves = parseFile(here / "moves.json")

proc table(path: string): Table[string, seq[string]] =
  ## Lines of `name | value | value`, by name.
  for line in readFile(here / path).strip.splitLines:
    var cells = line.split("|")
    for c in cells.mitems: c = c.strip
    result[cells[0]] = cells[1 .. ^1]
let onNim = table("targets/nim.txt")
let onJs = table("targets/js.txt")
let onNimony = table("targets/nimony.txt")
let timesC = table("timings/c.txt")
let timesJs = table("timings/js.txt")
let timesScipy = table("timings/scipy.txt")
for t in [onNim, onJs, onNimony]: doAssert t.len == 35 and "ERROR" notin $t

proc same(t: Table[string, seq[string]]; name: string): tuple[same, all: int] =
  let words = t[name][0].splitWhitespace
  (parseInt(words[0]), parseInt(words[2]))
proc power(s: string): string =
  ## "3e-14" as a reader writes it.
  if s == "0": return "0"
  let parts = s.split("e")
  const up = {'-': "⁻", '0': "⁰", '1': "¹", '2': "²", '3': "³", '4': "⁴", '5': "⁵", '6': "⁶", '7': "⁷", '8': "⁸", '9': "⁹"}.toTable
  result = parts[0] & " × 10"
  for c in parts[1]: result.add up[c]
proc power(x: float): string =
  let s = formatFloat(x, ffScientific, 0).replace(".", "").split("e")
  power(s[0] & "e" & $parseInt(s[1]))
proc total(node: JsonNode; leave: varargs[string]): int =
  for k, v in node:
    if k notin leave: result += v.getInt
proc code(file, first: string): string =
  ## The declaration of a file that starts with `first`, up to the next empty line, as a fence.
  let lines = readFile(here / file).splitLines
  var i = 0
  while i < lines.len and not lines[i].startsWith(first): inc i
  doAssert i < lines.len, file & " has no line starting with " & first
  var j = i + 1
  while j < lines.len and lines[j].len > 0: inc j
  "```nim\n" & lines[i ..< j].join("\n") & "\n```\n"
proc ms(t: Table[string, seq[string]]; name: string): string =
  let x = parseFloat(t[name][0])
  if x >= 10: $int(round(x)) elif x >= 1: formatFloat(x, ffDecimal, 1) else: formatFloat(x, ffDecimal, 2)
proc ratio(a, b: string): float = parseFloat(timesC[a][0]) / parseFloat(timesScipy[b][0])

const rootNames = ["success", "status", "x", "f_x", "nfev", "nit", "left", "right", "f_left", "f_right"]
for t in [onNim, onJs, onNimony]:
  for name in rootNames:
    let c = same(t, "cubic " & name)
    doAssert c.same == c.all
for name in rootNames:
  let k = same(onNim, "kepler " & name)
  doAssert k.same == k.all
for t in [onNim, onJs, onNimony]:
  for name in ["eight", "eight-close", "foxes"]: doAssert same(t, name & " nfev") == (1, 1)

let nim = survey["narry"]
let elementwise = survey["scipy"]["elementwise"]

nbText: &"""
narry is an array library for Nim, built in phases by coding agents (the "we" of this page) and Pietro, its author, who decides. The phase that has begun [uses the library](../two-ways-from-here/) on a piece of scikit-learn and a piece of SciPy, to find out what narry lacks. Which
piece of SciPy was left open, with one warning: a piece that is too easy teaches nothing. So three candidates were typed
with narry, each a small port of SciPy's own code, and compared with SciPy 1.18.1.

The three programs, `roots.nim`, `orbits.nim` and `gamma.nim`, are in this post's folder, and the end of the page shows them whole. So `findRoot`, `solveIvp` and `gammainc` below are
not functions of narry. narry gives them the arrays and what is done to whole arrays: arithmetic, broadcasting, masks, the matrix product. The loops around that are plain Nim. The code on this
page that prints something ran when the page was built, compiled to C, except the three lines about Nimony near the end. The comparisons with SciPy and the times were made before, and are kept in files.

## What we found

- **All three work**, on Nim, on Nimony (the new Nim compiler) and in JavaScript, and none needed a function that narry does not have. They took
  {nim["roots"].getInt}, {nim["orbits"].getInt} and {nim["gamma"].getInt} lines.
- **The root finder gives SciPy's bits**, all of them, compiled to C. It solves an array of equations at once, and it leans on masks (arrays of bools that pick items) more than
  anything written with narry so far.
- **The solver takes SciPy's steps**, the same number of them, and ends as near to SciPy as SciPy is to itself on another processor.
- **The gamma distribution should not be written with arrays.** It can be, and it is right, but a plain loop over the numbers is
  {int(round(parseFloat(timesC["gamma 100000"][0]) / parseFloat(timesC["gamma, a loop 100000"][0])))} times as fast. narry has no way to say "do this to every number".
- **On Nimony `1/3` is a number of 32 bits**, also in a variable of 64. It is silent, and it is the kind of thing a phase like this is for.
- **We recommend the root finder**, with the three functions that share its loop: `scipy.optimize.elementwise`, whole.

## What we asked of a candidate

SciPy is 17 packages of very different kinds. A piece for this step had to be one that:

- **needs no matrix decomposition and no Fourier transform**, which come after this phase. That leaves out `scipy.signal`, most of
  `scipy.interpolate` and the solvers for stiff equations;
- **is Python over arrays**, more than C over numbers, since it is the array we want to test. That leaves out `scipy.ndimage` and the
  integrals of `quad`, where the work is in compiled loops;
- **scikit-learn does not call**, or hardly, so that the two halves of the phase test different things;
- **has an answer that can be compared**, to the bit or within something measured.

The plan named two: a distribution with the gamma function under it, and an integration. The third came from looking at which files of SciPy are
written for any array of the [Array API standard](../the-array-api-standard/): a small family of functions that
solve many problems at once.

## First, a root finder: where does it cross zero?

Give `find_root` a function and two places where it has opposite signs, and it finds a place between them where it is zero. The simplest way is to
look in the middle and keep the half where the sign changes, again and again. Chandrupatla's method of 1997, which SciPy
uses, does better: when the last three points look like a smooth curve it draws a parabola through them, and looks where that crosses.

What makes it a test of an array is that it solves **a whole array of problems at the same time**, and they do not end together. This is Kepler's
equation, which says where a planet is on its orbit at a time of its year. Here for 40 times on 5 orbits, from the Earth's, almost a circle, to
that of Halley's comet. `times` is a column and `shapes` a row, so broadcasting makes 200 problems of them:
"""

nbCode:
  import narry
  let times = linspace(0.05, 3.1, 40)[_, newaxis]
  let shapes = asarray(@[0.0167, 0.2056, 0.5, 0.9, 0.967])
  let found = findRoot(kepler, asarray(0.0), asarray(PI), @[times, shapes])
  echo shape(found.x), " ", all(found.success)
  echo found.x[20, _]            # half way through: the five are not in the same place
  echo sum(found.nfev, axis = 0) # how often each orbit asked

nbText: """
The three answers are the shape and whether every problem was solved, the five places on the orbits at one of the times, and how many looks at the function each orbit needed, its 40 times added up (one call of `kepler` is a look for every problem still open). A year is 2π long here, so
the 40 times cover its first half, and `[20, _]`, the row in the middle, is about a quarter of a year. `kepler` is the function to bring to zero, where `E` is the
angle we look for, `args[0]` the time and `args[1]` the shape of the orbit. `{.canFail.}` marks a procedure that may raise an error:
""" & code("questions.nim", "proc kepler") & """
Between two calls `findRoot` chooses the next place to look, one for each problem. The problems that are done are taken out of every array with a mask, as in `w.x1 = w.x1[still]`, and the others go on. `found.nit` is how many rounds each problem took, so the picture compares it with the number of the round:
"""
nbFigure "**A quarter of the way through the year on the five orbits, one a row, the Earth's on top; a column is one more look at the function.** Dark tiles are problems still open. After the last dark tile of a row the problem has left the arrays.":
  let still = found.nit[20, _][_, newaxis] > arange(toInt(max(found.nit)))
  draw(still, numbers = false, header = false)

nbText: &"""
The middle of the method is where a mask earns its place. `x1` is the newest place of each problem, `x2` the other end of the stretch where the sign changes, and `x3` the end that was let go last; `f1`, `f2` and `f3` are the values there.
`j` marks the problems where a parabola can be trusted, and only they get one. Its two inequalities are Chandrupatla's: `xi1` says where `x1` lies between the other two places, `phi1` the same for the values, and the two must not be too far from each other.
`t` is how far to go from `x1` towards `x2`, and the problems without a parabola keep 0.5, the middle:

{code("roots.nim", "proc nextPlace")}
In the whole of `roots.nim` {survey["masked_writes_in_roots"].getInt} lines write through a mask or a list of positions, and {survey["masked_reads_in_roots"].getInt} reads pick with one. The post
[A write that is not lost](../a-write-that-is-not-lost/) gave narry these brackets, with a mask or a list of positions inside, and this is the first code to use all of them that was not written to show them.

**Is it right?** We gave SciPy and our port the same problems: six cubic equations, three of them without an answer (two with no change of sign, one with a NaN), and the 200 of Kepler. For each we compared the
ten things that SciPy answers, among them the root, the last two places, how often it called the function, and why it stopped. "The same bits" is said of all ten, and the counts in the table are of the roots:

| | Cubic, only `+ - *` | Kepler's roots, with a `sin` |
| --- | --- | --- |
| Nim, C | the same bits | the same bits |
| JavaScript | the same bits | {same(onJs, "kepler x").same} of {same(onJs, "kepler x").all}, the others within {power(onJs["kepler x"][1])} |
| Nimony | the same bits | {same(onNimony, "kepler x").same} of {same(onNimony, "kepler x").all}, the others within {power(onNimony["kepler x"][1])} |

JavaScript and Nimony have a `sin` of their own, which differs in the last digit now and then. A problem can then stop one look earlier or later:
{same(onJs, "kepler nit").all - same(onJs, "kepler nit").same} of 200 do. The root is as good, but how often it asked is not the same number.

**What was awkward.** SciPy keeps its twelve arrays in a dictionary and shrinks them in a loop. In Nim they are the fields of an
object, and there are twelve lines `w.x1 = w.x1[still]`. That is the language, not the array.

## Second, a solver: where will it be?

`solve_ivp` starts from where things are and a rule for how they change, and follows them through time. It walks in steps, and at each step computes the next place
twice, with two formulas of different precision. If the two agree within the tolerance it goes on; if not, it tries again with a shorter step. How far apart they are also gives the length of the next step: the nearer, the longer, up to ten times the last one.

Three stars of the same weight, started just so, chase each other along an eight for ever. Christopher Moore found this path in 1993, and Alain Chenciner and
Richard Montgomery proved in 2000 that it exists. The rule is each star pulled by the other two. `y` holds six numbers for the places, across and up for each star, and six for the speeds; the rule gives back how fast each of the twelve changes:

{code("questions.nim", "proc threeBodies")}
"""

nbText: """
Now one turn, which takes 6.32591398 units of time. `rtol` and `atol` say how large an error the solver may make in a step, relative and absolute, and `eight()` is where the stars start:
"""

nbCode:
  let once = solveIvp(threeBodies, 0.0, 6.32591398, eight(), rtol = 1e-6, atol = 1e-9)
  echo "steps: ", size(once.t) - 1, ", questions: ", once.nfev
  echo "farthest from the start after one turn: ", max(abs(once.y[_, ^1] - once.y[_, 0])) < 1e-4

nbText: """
The solver took 74 steps and called the rule 500 times: twice to begin, and six times for each step it tried, also for the 9 that were too long and were tried again shorter. After the turn every number is back within 0.0001 of where it started, which is what the last line asks.
"""
doAssert size(once.t) - 1 == 74 and once.nfev == 500 and toBool(max(abs(once.y[_, ^1] - once.y[_, 0])) < 1e-4)

block:
  var moments: seq[float]
  for k in 0 .. 240: moments.add 6.32591398 * k.float / 240
  let path = solveIvp(threeBodies, 0.0, 6.32591398, eight(), rtol = 1e-9, atol = 1e-12, at = moments)
  nbSvg(theEight(path.y, once.y), "**The three stars and the path of one of them.** The large dots are where they start. The small dots are the steps the solver chose for the first star, longer where the pull changes slowly.")

  nbHowMade """
The solver runs twice. The line is a precise run, asked for its answer at 241 moments; the small dots are the steps of the run shown above it. The start is six numbers for the places and six for the speeds:
""" & codeOf("questions.nim", "eight") & """

Both answers are arrays with a column for each time, and their first two rows are the first star, across and up:
""" & codeOf("pictures.nim", "theEight") & """

**References**

- The path: Richard Montgomery's page on [the figure eight](https://people.ucsc.edu/~rmont/NbdyB.html), and the numbers it starts from, by Carles Simó.
- The solver follows SciPy's [`rk.py`](https://github.com/scipy/scipy/blob/v1.18.1/scipy/integrate/_ivp/rk.py).
"""

nbText: &"""
The six answers of a step are kept as the rows of an array, `K`, and mixed with matrix products (`∙`). `h` is the length of the step, and `A`, `B` and `C` are the fixed fractions of the method. From `orbits.nim`:

```nim
for s in 1 ..< stages:
  K[s] = f(t + C[s] * h, y + K[0 ..< s].T ∙ A[s, 0 ..< s] * h)
let yNew = y + h * K[0 ..< stages].T ∙ B
```

**Is it right?** We compared three runs: the eight with two tolerances, and the equations of Lotka and Volterra, where rabbits multiply and foxes eat them. Our port calls the rule as often as SciPy does, in all three, with Nim compiled to C, with Nim compiled to JavaScript and with Nimony. The places are not the same bits, because narry's
matrix product adds its terms in another order than SciPy's, and each order rounds differently. How near is near enough? SciPy's own answer moves too: its products come from a library, OpenBLAS,
that has different loops for different processors. We asked it for the loops of {moves["processors"].len} processors. The last column is the largest difference between two of those {moves["processors"].len} answers of SciPy, and the number after each name is `rtol`:
"""

block:
  var t = "| The largest difference in a place | narry and SciPy | SciPy and SciPy |\n| --- | --- | --- |\n"
  for (id, title) in {"eight": "The eight, with the usual tolerance (1e-3)", "eight-close": "The eight, asked for much more (1e-9)", "foxes": "Rabbits and foxes (1e-6)"}:
    t.add &"| {title} | {power(onNim[id & \" y\"][1])} | {power(moves[\"cases\"][id & \"/y\"][\"farthest\"].getFloat)} |\n"
  nbText: t

nbText: &"""
narry is as far from SciPy as SciPy is from itself. The second row moves more though it is computed more precisely: near the limit of what 64 bits can tell, the two
formulas differ by little more than noise, the length of the next step is made from that noise, and the walks stop at slightly different
times. So a test should compare the places at **chosen times**. For the rabbits and foxes, at 50 chosen times, the two agree within {power(onNim["foxes-at y"][1])} of each number.

**What was awkward.**

- The next number after `t` is `toFloat(nextafter(asarray(t), asarray(Inf)))`: an array made for one number.
- The length of a vector, `vectorNorm`, waits for linear algebra, so it is `sqrt(sum(x * x))` here.
- A rule that uses variables around it needs `{{.closure, canFail.}}` written on it. One at the top of a file, as here, needs only `canFail`.

## Third, the gamma distribution: how long is the wait?

If buses come at random, three an hour, how likely are you to have waited an hour for the fifth? `scipy.stats.gamma` answers that. Under it are two functions of
`scipy.special`: the logarithm of the gamma function, which is the factorial for numbers that are not whole, and the share of its integral up to `x`.
"""

nbCode:
  let waits = asarray(@[0.5, 1.0, 2.0, 3.0])            # hours, for the fifth bus
  echo round(gammainc(asarray(5.0), 3 * waits) * 1000) / 1000
  echo round(gammaPpf(asarray(@[0.5, 0.95]), asarray(5.0)) / 3 * 1000) / 1000   # hours until half, and until 19 in 20, have it

nbText: &"""
The first line answers the question: after one hour the fifth bus has come with a probability of 0.185, so with 0.815 you are still waiting. The second line asks the reverse, by when a given share of people have their bus, and there the first candidate is at work: SciPy has a function of its own for that, and here `findRoot` finds it.

**Is it right?** Of 405 values of the distribution, compiled to C, {same(onNim, "cdf").same} have SciPy's bits. On JavaScript {same(onJs, "cdf").same} have them, and the others are within
{power(onJs["cdf"][1])} of the value; on Nimony {same(onNimony, "cdf").same}, and the others within {power(onNimony["cdf"][1])}. We ported only what is needed for shapes from 1.1 to 20 (the shape is the 5 of the fifth bus): the
rest needs two more formulas and a table of 625 numbers.

**What it teaches.** Each number wants its own road: one formula or another by its size, then a sum of as many terms as *it* needs. With arrays,
everybody waits for the slowest, and every road needs a mask. The same thing as a loop over plain numbers is shorter, easier to read, and faster. These are the times of all three candidates, on one thread, and less is better.
The pendulums are a fourth problem for the solver, with a large array: 50,000 of them swing at once, each with an angle and a speed, and the speed changes by minus the sine of the angle.
"""

block:
  var t = "| Milliseconds | narry, C | SciPy | narry, JavaScript |\n| --- | --- | --- | --- |\n"
  for (id, scipys, title) in [("roots 100", "roots 100", "Kepler, 100 problems"), ("roots 100000", "roots 100000", "Kepler, 100,000 problems"),
                              ("orbit 12", "orbit 12", "The eight, 12 numbers, 1e-9"), ("orbit 100000", "orbit 100000", "50,000 pendulums, 100,000 numbers"),
                              ("gamma 100000", "gamma 100000", "**Gamma, 100,000 numbers, with arrays**"),
                              ("gamma, a loop 100000", "gamma 100000", "**The same, with a loop**")]:
    t.add &"| {title} | {ms(timesC, id)} | {ms(timesScipy, scipys)} | {ms(timesJs, id)} |\n"
  nbText: t
  doAssert ratio("roots 100000", "roots 100000") < 3 and ratio("orbit 12", "orbit 12") < 3 and ratio("orbit 100000", "orbit 100000") < 3
  doAssert ratio("gamma 100000", "gamma 100000") > 5 and ratio("gamma, a loop 100000", "gamma 100000") < 3

nbText: """
The first two candidates are within three times of SciPy. In the third, arrays lose by a lot and the loop does not. SciPy does the same: its special functions
are C++ for *one* number, and NumPy carries them over an array. **narry has no such door**: it cannot carry a function of one number, written by its user, over an array. The user takes the numbers out, loops, and puts them back:
""" & code("gamma.nim", "proc gammaincLoop") & """

A procedure that does it for them, with broadcasting and on any backend that has its numbers at hand, is the one thing this step found
missing. It goes on the list that ends the phase.

## A trap on Nimony

The second candidate did not compile on Nimony at first, and the reason is worth a section. SciPy's tables are full of fractions such as `35/384`. Nim 2 divides two whole
numbers into a `float`, of 64 bits. Nimony, in the version we build with, has no `/` for whole numbers, and takes the one for `float32`:

```nim
let third: float = 1/3
echo third == 1.0/3.0      # Nim 2: true. Nimony: false, it is 0.3333333432674408
```

In a list the compiler noticed. In a variable, in `pow(x, 1/5)` or in `2.0 * (1/3)` it says nothing, and half of the digits are gone. We looked for such fractions in the library, the formulas, the
guide and the tests: there are none. So write `1.0/3.0`. The difference is now on the page [Nim 2 and Nimony](../../two-compilers/), which lists all that we know of.

## The choice
"""

nbText: &"""
| | Root finder | Solver | Gamma distribution |
| --- | --- | --- | --- |
| Tests of the array | Masks, positions, broadcasting, arrays that shrink | Matrix products, writing rows, small arrays | Little: it wants to be a loop |
| Compared how | The same bits on C, and near on the others | At chosen times, within a measured distance | Within a measured distance |
| All of it in SciPy | {total(elementwise)} lines for four functions and their loop | {total(survey["scipy"]["solve_ivp"], "implicit methods")}, and {survey["scipy"]["solve_ivp"]["implicit methods"].getInt} more that need to solve linear systems | {total(survey["scipy"]["gamma"], "every distribution's base")}, on a base of {survey["scipy"]["gamma"]["every distribution's base"].getInt} for every distribution |
| Can be finished in this phase | Yes | No, half of it | One distribution of more than a hundred |
| Called by scikit-learn | No | No | `gammaln` in {survey["scikit_learn"]["files that name the candidates"]["gammaln"].getInt} files, `gammainc` in {survey["scikit_learn"]["files that name the candidates"]["gammainc"].getInt} |
| Licence | BSD-3-Clause | BSD-3-Clause | BSD-3-Clause, SciPy's and Cephes' |

**The root finder**, as the whole of `scipy.optimize.elementwise`: `find_root`, `find_minimum`, and the two that find where to start, `bracket_root` and `bracket_minimum`: from a first guess they look for two places where the function has opposite signs, or for three with the lowest value in the middle.

- **It asks the most of what is youngest in the library.** Masks between the brackets were decided in the last phase
  ([decisions 0048 and 0053](../../decisions/), in the project's numbered records), and here they are used by the dozen on real code.
- **It can be checked to the bit**, so a difference is a mistake and not a matter of opinion.
- **It is small enough to be whole**, and other parts of SciPy use its loop: {survey["uses_the_loop"].len} files do, the 2 that hold these four functions and {survey["uses_the_loop"].len - 2} more, for derivatives, integrals and continued fractions.

Against it: it is the least known of the three. People come to SciPy for `solve_ivp`, not for this. That is our impression, not a count.

The solver is second, and what is here already draws a picture, so it goes to the [side quests](../../side-quests/), the playful pieces of work beside the plan. The gamma distribution waits
until a function of one number can be carried over an array.
"""

nbNote("""
1. **The root finder and its family** (recommended). It tests masks hardest and can be checked to the bit.
2. **The solver**, `solve_ivp` with its two or three explicit methods and events. More people know it, and it makes pictures; it tests less of
   the array and stays half done until linear systems can be solved.
3. **The gamma distribution**, if statistics matter most. It would begin with the missing door, a function of one number carried over an array.

The roadmap has the first as its next piece of SciPy. No work on it has started, so nothing is lost if the answer is another.
""", nkQuestion, "For Pietro: which piece?")

nbText: &"""
## Where the formulas that skip a missing number live

In narry a NaN stands for a missing number. Should the library have formulas that skip it, such as a mean of the numbers that are there? [Three ways to say that a value is missing](../a-number-that-is-not-there/) left the question to whoever tries SciPy. In SciPy the statistics have an
argument for it, `nan_policy`, which can say to skip a NaN. One wrapper of
{survey["nan_policy"]["lines of the wrapper"].getInt} lines goes around {survey["nan_policy"]["functions wrapped"].getInt} functions of `scipy.stats`. The root finder and the solver do not have it at all: to
them a NaN is a problem that failed, and the answer says so (in the root finder, `status` is then -3). scikit-learn calls NumPy's functions that skip NaN (`np.nanmean` and the like) in {survey["scikit_learn"]["calls that skip NaN"].getInt} places, each where it is needed, and has a few ways of its own.

So none of our candidates needs such formulas, and narry gets no module for them ([decision 0070](../../decisions/)). One is written beside the
estimator or the statistic that skips, with `isnan` and `where`. If a third program needs the same formula, it moves to a module that the programs share, outside the library.

## What this changes for narry

- The step *A piece of SciPy, on narry* builds `scipy.optimize.elementwise`, and says how it is compared: the same bits on C where the
  function uses only `+ - * /`; with a `sin` or an `exp`, the roots within a few units in the last place, and not the number of calls.
- A way to apply a function of one number to every item of an array is on the list of what the phase found missing, in the step that closes it.
- The page *Nim 2 and Nimony* has a new difference, `1/3`, and one less doubt: a procedure marked `.closure` does read the variables around it on Nimony.
- A new side quest: the eight, and other things that move.
- Decision 0070: a formula that skips a missing number is written where it is used.

## Sources

- SciPy 1.18.1: [`_chandrupatla.py`](https://github.com/scipy/scipy/blob/v1.18.1/scipy/optimize/_chandrupatla.py) and
  [its loop](https://github.com/scipy/scipy/blob/v1.18.1/scipy/_lib/_elementwise_iterative_method.py),
  [`rk.py`](https://github.com/scipy/scipy/blob/v1.18.1/scipy/integrate/_ivp/rk.py) and its neighbours,
  [`_axis_nan_policy.py`](https://github.com/scipy/scipy/blob/v1.18.1/scipy/stats/_axis_nan_policy.py).
- [xsf](https://github.com/scipy/xsf), the special functions under SciPy, at the commit SciPy 1.18.1 uses: `igam.h`, `gamma.h` and `lanczos.h`, translated from
  Stephen L. Moshier's Cephes.
- scikit-learn at the commit the formulas were read from, for what it calls. `survey.py` made every count on this page.
- T. R. Chandrupatla's method is cited by SciPy (*Advances in Engineering Software* 28, 1997); we read SciPy's code, not the paper.
- Richard Montgomery's page on [the figure eight](https://people.ucsc.edu/~rmont/NbdyB.html) for the numbers it starts from, by Carles Simó, and
  [a paper on such orbits](https://arxiv.org/abs/1312.7002) for who found and who proved it; both seen through a search and not read whole. That the path closes after 6.32591398 is
  checked here: the page computes it.
- Times are from a shared machine, one thread, the best of several runs: read the ratios.
"""

nbSave
