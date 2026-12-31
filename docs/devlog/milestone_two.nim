## devlog: 24 Dec 2026 W plan.1 | Milestone M2, and a look back at phase 1 | The array a logistic regression can stand on is here, shown on the page. Then what phase 1 did well, why it was messy, what changes, and whether the split into phases still holds.
## kind: plan
import std/[strutils, strformat, json, os, algorithm, sequtils]
import nimib
import ../blocks
import ../site
import narry
import ../../tools/referee
import ../../reference/formulas as formulaValues
import ../../formulas/formulas
import ../../reference/values/random_sample_values
import ../../reference/values/random_standard_normal_values
import ../../reference/values/random_permutation_values
import ../../tools/humandecisions

include narry/compat/canfail

nbInit
nb.usePost()
nb.builtWith("formulas/formulas.nim", "The formulas, as a user types them: the proof below runs the first five.")
nb.builtWith("tests/test_formulas.nim", "The test that compares every formula with NumPy on the three targets.")

let history = parseFile(docsDir / "devlog" / "data" / "milestone_two" / "history.json")
let phases = loadRoadmap()
let milestones = loadMilestones()
let normals = parseFile(docsDir / "devlog" / "data" / "the_same_random_numbers" / "normals.json")
let that = history["that_day"]          # the counts of the day of the post, so that they do not move later
let decided = readDecisions()

proc hasPost(slug: string): bool =
  fileExists(docsDir / "devlog" / slug.replace("-", "_") & ".nim")

proc phase(id: string): Phase =
  for p in phases:
    if p.id == id: return p

proc milestone(id: string): Milestone =
  for m in milestones:
    if m.id == id: return m

let one = phase("1")
let opening = history["opening"].getElems.mapIt(it.getStr)
let ever = history["steps"].getElems
let peak = history["sizes"].getElems.mapIt(it["steps"].getInt).max
let movedOut = ever.filterIt(it["phase_now"].getStr != "1")
let addedLater = ever.filterIt(not it["opening"].getBool and it["id"].getStr != "milestone-2")

nbText: &"""
## The milestone

**M2 · {milestone("M2").title}.** {milestone("M2").proof}

narry is an array library for Nim. Coding agents write it, and one person, Pietro, its author, decides. It has to work in three ways, which we call the three targets: Nim 2 compiles it to C or to
JavaScript, and Nimony, the new Nim compiler, compiles the same source. A unit in the last place is the distance between a
float and the next one that exists.

The milestones are numbered from phase 0, the preparation, which ended with M1. So M2 is the end of phase 1. The handoff from Nim Go Wild, the notes that an earlier experiment left for narry, described the goal of
this phase as "the smallest array that a real estimator can stand on". An estimator is a model that learns from data, as in scikit-learn.
This post does the three things a phase now ends with
([decision 0042](../../decisions/)): it shows the milestone, it looks back at the phase, and
it asks whether the split into phases still holds.

The short version:

- **The milestone is reached.** The formulas of a logistic regression, typed as a user types
  them, give NumPy's values on Nim, on Nimony and on JavaScript. The random numbers are
  NumPy's too. Both proofs run below. They are about values: speed is a part of phase 2.
- **The phase was messy.** It started with {opening.len} steps and held {peak} at its largest.
  {movedOut.len} were moved to later phases on its last day. The reasons are few, and each
  has a change that follows from it.
- **The split into phases holds**, with one question for Pietro: should we use the library
  before we build linear algebra? The plan of phase 2 has [its own article](../the-plan-for-phase-2/).

## The proof, run on this page

A logistic regression needs four formulas: the linear predictor, the sigmoid, the loss, and
the gradient of the loss. This is how they are written in `formulas/formulas.nim`, the file
where real formulas are kept as a user would type them. The first adds up the columns of the data `X` with the weights `w`, and a constant `b`; the second
turns that number into a probability, the third says how far the probabilities `p` are from the right answers `y`, and the fourth says
how the loss changes with each weight:

```nim
proc linearPredictor*(X, w, b: Array): Array = X ∙ w + b
proc sigmoid*(z: Array): Array = 1 / (1 + exp(-z))
proc logLoss*(y, p: Array): Array = -mean(y * log(p) + (1 - y) * log(1 - p))
proc logisticGradient*(X, y, w: Array): Array =
  let p = 1 / (1 + exp(-(X ∙ w)))
  result = X.T ∙ (p - y) / shape(y)[0]
```

`∙` is narry's matrix product, Python's `@`. NumPy computed the same four, and a fifth (one step of gradient descent: it copies `w`, then does `result -= rate * grad`), on the same
numbers, and its answers are kept in a file, bit for bit. The code below reads that file,
computes each formula with narry on every backend, and compares. A backend is the part of narry that stores the numbers and computes
with them. There are two: `bkCpu` computes at once, and `bkTape` records the operations and runs them when the numbers are read.
The second is there to keep the library from assuming that every backend computes at once.
`canFail` marks a procedure that may raise an error. The fifth formula writes into an array, so it is skipped on a backend whose
arrays cannot be written to (`capIndexed`). Both backends can. `RefArray` is an array as the file has it, `Values` is an array's numbers outside any
backend, and `compute` calls the formula of a given name.
"""

nbCode:
  proc toValues(a: RefArray; ok: var bool): Values =
    result = emptyValues(dtypeNamed(a.dtype, ok), a.shape)
    result.f = a.f
    result.i = a.i
    result.u = a.u

  proc toRef(v: Values): RefArray =
    RefArray(dtype: name(v.dtype), shape: v.shape, f: v.f, i: v.i, u: v.u)

  proc prove() {.canFail.} =
    const wanted = ["linear-predictor", "sigmoid", "log-loss", "logistic-gradient", "gradient-step"]
    for c in parseReference(formulaCases).cases:
      if c.label notin wanted: continue
      for backend in Backend:
        if writes(c.label) and not has(backend, capIndexed): continue
        var ok = true
        var arguments: seq[Array] = @[]
        for a in c.args: arguments.add asarray(toValues(a.arr, ok), backend)
        var known = false
        let got = compute(c.label, arguments, known)
        let verdict = compare(c, toRef(values(got)))
        echo c.label, " on ", backend, ": ",
          (if verdict.ok: "NumPy's values" else: "DIFFERENT"),
          ", farthest by ", verdict.maxUlp, " units in the last place"
        doAssert verdict.ok

  prove()

nbNote("""
This page is built by Nim 2, so what runs above is the C target. The same comparison, for
all the formulas, runs on Nimony and on JavaScript in CI on every push
(`tests/test_formulas.nim`). A formula with a matrix product, an `exp` or a `log` in it may
differ from NumPy by up to four units in the last place, because NumPy computes those three
with code of its own or borrowed. The file with NumPy's answers says how much is allowed for each formula, and the measurement behind it is in the post
[How array formulas are written](../how-array-formulas-are-written/).
""", nkDone, "What was checked, and where")

nbText: """
### The same random numbers

A test in scikit-learn starts from a seed, and expects the numbers that seed gives in NumPy.
Here are three draws from seed 0, compared with NumPy's file in the same way: five uniform
floats, five normal ones, and ten numbers shuffled. narry's generator is a port of the C code of NumPy's old one, the Mersenne Twister, so it draws
the same numbers in the same order. A name such as `0/5` is a case of the file: seed 0, five numbers.
"""

nbCode:
  proc caseOf(text, label: string): RefCase =
    for c in parseReference(text).cases:
      if c.label == label: return c
    doAssert false, "no case " & label

  proc draw() {.canFail.} =
    let floats = randomState(0).randomSample(5)
    let normal = randomState(0).standardNormal(5)
    let order = randomState(0).permutation(10)
    for (name, got, text, label) in [("uniform", floats, randomSampleCases, "0/5"),
                                     ("normal", normal, randomStandardNormalCases, "0/5"),
                                     ("shuffled", order, randomPermutationCases, "0/n10")]:
      let verdict = compare(caseOf(text, label), toRef(values(got)))
      doAssert verdict.ok
      echo name, ": ", got
      echo "  farthest from NumPy by ", verdict.maxUlp, " units in the last place"

  draw()

nbText: """
"The same" has one limit. Uniform floats, whole numbers, shuffles and choices are NumPy's bits
on the three targets: the referee, our program that compares narry with NumPy's stored answers, checks them case by case. Normal and exponential draws go through a logarithm, and each target has its own.
So on JavaScript and on Nimony some of these draws differ from NumPy's in their last bits. With 100,000 draws of each kind:
"""

block:
  var table = "| Draw | Compiled to C, on Linux | JavaScript | Nimony |\n| --- | --- | --- | --- |\n"
  for name in ["random_sample", "standard_normal", "exponential"]:
    var cells: seq[string]
    for target in ["c", "js", "nimony"]:
      for row in normals["rows"]:
        if row["target"].getStr == target and row["draw"].getStr == name:
          let n = row["n"].getInt
          let same = row["same_bits"].getInt
          cells.add(if same == n: "all the same"
                    else: &"{(n - same) / n * 100:.1f} in 100 differ, by {row[\"farthest\"].getInt} at most")
    table.add "| " & name.replace("_", " ").replace("random sample", "uniform") & " | " & cells.join(" | ") & " |\n"
  nbText: table & "\nThe distance is in units in the last place: 1 is the next float that exists. The post [The same random numbers](../the-same-random-numbers/) has the rest.\n"

nbText: """
### And a regression that learns

The formulas above are pieces. Here they are put together: twelve points on a line, labelled
1 when they are to the right of 2.5, and two hundred steps of gradient descent. Nothing here
is in the library: it is what a user would write with it today.
"""

nbCode:
  proc learn() {.canFail.} =
    let x = asarray(@[0.0, 0.5, 1.0, 1.5, 2.0, 2.4, 2.6, 3.0, 3.5, 4.0, 4.5, 5.0])
    let y = asarray(@[0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0])
    let X = stack(@[x, onesLike(x)], axis = 1)        # a column of x and a column of ones
    var w = zeros(2)
    for step in 1 .. 200:
      w = w - 0.5 * logisticGradient(X, y, w)
    let p = sigmoid(X ∙ w)
    echo "weights: ", round(w * 1000) / 1000
    echo "loss:    ", round(logLoss(y, p) * 1000) / 1000
    echo "the line crosses one half at x = ", round(-w[1] / w[0] * 100) / 100
    echo "right on ", sum(where(p > 0.5, onesLike(y), zerosLike(y)) == y), " of ", size(y)

  learn()

nbText: """
The point it gets wrong is 2.4: it is labelled 0, and lies just to the right of where the line crosses one half.
"""

nbText: &"""
## What phase 1 built

{one.done} of the {one.steps.len} steps of the phase are done. Each shipped with a post. The last one, this milestone, was added after the {movedOut.len} had moved out.
In the first title, *concepts* are Nim's way to list what a type must have, and a *capability* is one thing that a backend can do, such as
adding or sorting.
"""

block:
  var table = "| Step | Kind | Status |\n| --- | --- | --- |\n"
  for s in one.steps:
    let title = if s.post.len > 0 and hasPost(s.post): &"[{s.title}](../{s.post}/)" else: s.title
    table.add &"| {title} | {s.kind} | {s.status} |\n"
  nbText: table

nbText: &"""
Around them, the project now has {that["posts"].getInt} posts, {that["records"].getInt} decision records, a user guide whose examples run on
the three targets, and a Reference made from the source. narry follows the Array API standard, which says what functions an array library
has. Its core is {that["core"].getInt} names, the standard without its two extensions. The [coverage map](../../coverage/) is the page that lists them.
{that["core_done"].getInt} are done: they return NumPy's values on the three targets. {that["core_started"].getInt} more are started: they do so for a part of what the
standard asks, and most of them wait only for complex numbers.

## Looking back

### What went well

- **The referee came first.** NumPy's values were in files before the first function was
  written, so every step after it had something to be wrong against. No step argued about
  what the right answer was.
- **Every step shipped with its post**, and the posts carried the decisions: Pietro judged
  the design of `Array` from the code on the page, not from a description of it. Reading [that post](../one-array-two-backends/), he asked
  where the list of an array's operations had gone, and the post now answers.
- **The side quests found real things.** A side quest is a post beside the main work: something interesting and playful done with the library, or a piece of
  the history of arrays. [Are smaller strides faster?](../are-smaller-strides-faster/) and [What does
  `a + b * c` cost?](../what-does-a-plus-b-times-c-cost/) were detours. The first measured how much time a loop
  loses when it jumps through memory, and the second how much a formula loses because each operation makes a new array. Steps of phase 2 now start
  from these measurements.
- **The checks stayed fast.** The tests on the three targets and the pages take about a
  minute in CI.

### What was messy, and why

**The phase grew while it ran.** This is every step that was ever in phase 1, by its short name on the roadmap, in the order
it was added, and where it is now.
"""

block:
  var table = "| Added (UTC) | Step | There at the start | Now |\n| --- | --- | --- | --- |\n"
  for s in ever:
    let added = s["added"].getStr
    let now = if s["phase_now"].getStr == "1": s["status"].getStr else: "moved to phase " & s["phase_now"].getStr
    table.add &"| {added[8..9]} Dec {added[11..15]} | `{s[\"id\"].getStr}` | {(if s[\"opening\"].getBool: \"yes\" else: \"\")} | {now} |\n"
  nbText: table

nbText: &"""
{addedLater.len} steps were added after the start. Each was reasonable when it was added:
drawing an array was needed to explain one, operators were needed to type a formula, the docs
for agents followed from the Reference. But every one went into the phase that was running,
because the later phases were only outlines and had nowhere to put a step. The phase stopped
meaning "what the milestone needs" and came to mean "what we are doing now".

**A decision on syntax was proposed before its research.** The step *Operators and brackets*
proposed `@` for the matrix product, as Python has it. Pietro asked how other libraries spell
it; that became the research step *How array formulas are written*, which compared the spelling in NumPy, the standard, and six other
libraries and languages, and typed 34 real formulas. The answer changed to `∙`, with `matmul` beside it for who cannot type `∙`
(decision 0029). The order should have been the other way round.

**One step became a bucket.** *Faster loops, and what is left* collected whatever a step did
not finish: by the end it held speed, missing functions, a doc comment and a way of printing.
A step that holds everything cannot be claimed, sized or finished.

**Threads met in the same files.** Several threads, each the conversation of one agent, worked at once, and all of them edit the
roadmap: `docs/data/roadmap.json` has {history["roadmap_versions"].getInt} versions on `main`
in a day and a half. Every decision record has a number, and posts of one day have a letter each, and twice two threads took the same one. After that we
gave each thread its numbers and letters before it started. This worked, and left gaps, because not every number that was given out was used: the records go up to {that["last_record"].getStr} and there are {that["records"].getInt}.
How many merges had a conflict was not counted.

**The milestone had no owner.** It was a row in a table. Nobody was asked to show it, so
nobody noticed how far the phase had drifted from it until Pietro did.

### What Pietro decided

The [human decisions](../../human-decisions/) keep a record of what he decided. In phase 1 there
are {decided.count(phase = 1)}, and {decided.count(phase = 1, weight = dwOwn)} of them were his own: decided in his words, with no option offered or against the ones offered. The post
[The human decisions](../the-human-decisions/) reads them one by one. For this look back the
useful part is what he had to say because no rule said it. In short, three examples: *this phase has too much in it*,
*how do others spell this?*, *does the milestone get its own step?* Each is now a rule, so
that he does not have to say it twice.

## What changes

The rules for the agents are in the repository, in `AGENTS.md`. The last two rules here are new with this post. The others were added as the problems were met.

| What was messy | The rule |
| --- | --- |
| The phase grew while it ran | A new step goes to the phase it belongs to, not to the one under way, unless the milestone needs it. Every later phase is on the roadmap, so there is somewhere to put it. |
| Syntax before research | Before proposing a record about the public interface, read how the libraries a user comes from spell the same thing, and type real formulas with the proposal. (Added with the formulas step.) |
| The milestone had no owner | A phase opens with its plan and ends with its milestone, each a step with an owner and a post. |
| A bucket of leftovers | What a step leaves undone is written into the step that will build it, or becomes a step of its own with a test for being done. No step collects leftovers. |
| Threads in the same files | Numbers and letters are given with the task when threads run at once. The roadmap stays one file: a conflict there is resolved by step id, and is cheaper than a second place to look. |

## The split into phases

The road has five phases left. Does the split still hold, now that one phase of building is
behind us? The table names the milestone that each phase ends with.
"""

block:
  var table = "| Phase | What it proves | Still right? |\n| --- | --- | --- |\n"
  for (id, verdict) in {
      "2": "Yes. Its [plan](../the-plan-for-phase-2/) is written.",
      "3": "Yes. It needs the core of the standard, and perhaps little of linear algebra. Should it come before linear algebra? See the question below.",
      "4": "Yes, but how much of it to build depends on which functions our own programs turn out to call: see the question below.",
      "5": "Yes, and a part of its work is done: since phase 1, a program can already bring its own backend.",
      "6": "Yes. It waits for all the others."}:
    let p = phase(id)
    let before = outlineOf24December(id)
    var proof = ""
    for m in milestones:
      if m.after == id: proof = &"**{m.id}.** " & (if before.milestone.len > 0: before.milestone else: m.title)
    table.add &"| **{id}.** {(if before.title.len > 0: before.title else: p.title)} | {proof} | {verdict} |\n"
  nbText: table

nbNote("""
After phase 2, one phase builds linear algebra and Fourier transforms, and is next on the roadmap. Another, the usage phase, writes a scikit-learn estimator
and a piece of SciPy with the library. Neither needs the other to be finished: the regression
above learned with matrix products only, and L-BFGS, the kind of optimiser that scikit-learn's own uses, can be written with
products only too.

If the usage phase came first, we would learn from it which decompositions (ways to split a matrix into simpler ones) somebody really calls. That
answers a question that the phase of linear algebra leaves open: build all of them, in versions that are correct and slow, or only the ones in use.
The cost: the extensions of the standard, which are linear algebra and Fourier transforms, would be complete later, and the piece of SciPy
would have to be one that needs no decomposition.

We lean towards using the library first. The order stays as it is until Pietro says, and
nothing in phase 2 depends on the answer.

**Pietro's answer**, 25 December 2026: "using", so the usage phase comes first ([decision 0066](../../decisions/)). It is phase 3 now, linear algebra
is phase 4, and the table above has these numbers. The plan is in
[Two ways from here](../two-ways-from-here/).
""", nkQuestion, "For Pietro: use it before linear algebra?")

nbText: """
## What this changes for narry

- Milestone M2 is reached, and shown on a page that is rebuilt on every push. Its text on the
  [roadmap](../../roadmap/) used to promise NumPy's random numbers bit for bit. That is not true of normal draws everywhere, so it now says how far
  they are on each target.
- Two rules are new in AGENTS.md: no step collects leftovers, and numbers and letters are
  given with the task.
- Phase 5 loses an open question. It asked whether the set of backends opens there or earlier, and the answer is earlier: since the step
  *An open set of backends*, a program can add its own backend to narry's.

## Sources

- The history of `docs/data/roadmap.json` on `main`, read by `history.py` (in the fold below).
- The posts of phase 1, linked in the table above, the [decision records](../../decisions/) and
  the [human decisions](../../human-decisions/).
- The random draws: `normals.json`, from the post
  [The same random numbers](../the-same-random-numbers/).
- The handoff from Nim Go Wild for the goal of phase 1. It proposed the interface and a
  reference CPU backend, about thirty functions chosen for logistic regression, and NumPy's
  Mersenne Twister.
- The optimiser of scikit-learn's logistic regression (L-BFGS-B) is named in the same
  handoff. That a loop of it needs no decomposition is general knowledge, not checked here.
"""

nbSave
