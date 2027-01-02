## devlog: 26 Dec 2026 23:55 plan.9 | Milestone M6, and a look back at the GPU | Two models learn on a GPU, and you can press a button to see them learn on yours. What a day with a GPU taught us, what went badly, and what comes before an announcement.
## kind: plan
import std/[json, os, sequtils, strformat, strutils]
import nimib
import ../blocks
import ../site
from ../../tools/humandecisions import readDecisions, count, dwHanded, dwOwn, dwChose, dwOk

nbInit
nb.usePost()
nb.builtWith("examples/scikit_learn/logistic_regression.nim", "The regression that learns.")
nb.builtWith("examples/scikit_learn/pca.nim", "The PCA.")
nb.builtWith("tests/test_half_the_digits.nim", "The test that holds both models to scikit-learn's answers in float32, on every backend.")

let here = docsDir / "devlog" / "data" / "milestone_six"
let phase = parseFile(here / "phase.json")
let history = parseFile(here / "history.json")
let ci = parseFile(here / "ci.json")
let merges = history["merges"].getElems
let claims = merges.countIt(it["claim"].getBool)
let decisions = readDecisions()
let (own, ok, handed) = (decisions.count(phase = 5, weight = dwOwn) + decisions.count(phase = 5, weight = dwChose), decisions.count(phase = 5, weight = dwOk), decisions.count(phase = 5, weight = dwHanded))

proc bestOf(model: string; rows, columns, classes: int; who: string): string =
  ## Milliseconds on the Mac, the better of the runs, in the version of the end of the phase.
  var best = 1.0e9
  for line in readFile(here / "fits_on_a_mac.txt").splitLines:
    if line.startsWith("=====") and "before" in line: break
    let p = line.split(" | ")
    if p.len > 6 and p[0] == model and p[1] == $rows and p[2] == $columns and p[3] == $classes and p[4] == who: best = min(best, parseFloat(p[5]))
  doAssert best < 1.0e9, model & " " & $rows & " " & who
  if best < 10: &"{best:.1f}" else: $int(best + 0.5)

let waits = block:
  ## How often the fit with 1,000 rows, 32 columns and 8 classes waited for the GPU, in the version of the end of the phase.
  let line = readFile(here / "fits_on_a_mac.txt").splitLines.filterIt(it.startsWith("regression | 1000 | 32 | 8 | gpu float32 |"))[0]
  line.split(" | ")[7]

proc learned(file: string): seq[seq[string]] =
  ## What `learn.nim` printed on a machine: a line for each table.
  for line in readFile(here / file).splitLines:
    if " | " in line: result.add line.split(" | ")
proc farthest(file: string): float = max(learned(file).mapIt(parseFloat(it[6])))
for file in ["linux.txt", "mac.txt"]: doAssert learned(file).len == 20 and farthest(file) < 1.0e-3

nbNote(&"""
- **The milestone is reached.** narry, an array library for Nim that follows NumPy, can now keep its arrays on a GPU. All of its tests pass there, on Linux and on a Mac, on every change. A logistic regression and a PCA learn there and give the answers they give on the processor. [You can run the proof on your own GPU](#the-proof-on-your-gpu).
- **It pays from some size on.** With 100,000 rows and 8 classes the regression learns about four times faster than on the processor. With 1,000 rows it is much slower.
- **The same backend**, the part of narry that holds the numbers and computes with them, **runs in a web page too**, which was a question, left for later, when the phase opened.
- **The worst mistakes were not in the GPU's code.** They were a clock that flattered us, a compiler that rewrote one line, and ten million lines committed by accident.
- **For Pietro**, narry's author: two questions, [near the end](#what-waits-for-pietro).
""", nkDone, "In short")

nbText: """
## The milestone

**M6 · An array on a GPU.** A GPU is a second computer inside a computer: thousands of small workers, with a memory of their own. It is where most of the world's large arrays are computed today. The milestone asked for two things: that narry's whole test suite passes with its arrays there, and that two programs written
long before, the logistic regression and the PCA of `examples/`, learn there without knowing about it.

A *logistic regression* learns to tell classes apart: this flower or that one, from a few measurements. A *PCA* finds the directions in which a cloud of points is widest. We wrote both in Nim with narry, after the models of the same names in scikit-learn. What a program does to have them learn on a GPU is to put the rows there. In Nim, with `X` for the rows, `y` for their classes and `bkGpu` for the GPU:

```nim
let model = logisticRegression().fit(X.to(bkGpu), y.to(bkGpu))
```

The regression learns in steps. In each, the GPU computes from all the rows how wrong the model is (the *loss*) and which way that goes down. The optimizer, which chooses the next coefficients from this, runs on the processor. So the rows stay on the GPU, and only a few numbers travel. [How a model learns](../a-model-that-learns-on-a-gpu/#how-a-model-learns) tells it in full.

## The proof, on your GPU

The rows are the ones that scikit-learn learned from when its answers were written down: nine tables for the regression, eleven for the PCA. The button sends each to your GPU, lets the model learn there and once more on the processor, both with `float32`, and shows how far apart the two answers are. One in a thousand is allowed.
"""

nbInteractive("proof", "", "**Two models learn on your GPU.** *Steps* are the steps the regression took to the lowest point. The last column is the largest difference between the GPU's answer and the processor's, in thousandths of the largest number.")

nbHowMade """
`learn.nim` lets a model learn twice and compares, and `app.nim` shows it, a table at a time, so that the page can breathe in between. The library, the examples and the answers are the ones of the repository, compiled with `nim js` when this page is built.
""" & codeOf("learn.nim", "learnRegression", "learnDirections")

nbText: &"""
On a Mac's GPU all {learned("mac.txt").len} differences are within {farthest("mac.txt") * 1000:.2f} thousandths of the largest number. On Linux, where llvmpipe, a program of the Mesa project, plays the GPU on the processor, they are within {farthest("linux.txt") * 1000:.2f} thousandths too. The PCA of tables this small asks the GPU for little: the means, and for a tall table one product. The directions themselves are found by the processor, whatever the backend, so there is often no difference at all. The same program on C prints it: `sh tools/gpu.sh r docs/devlog/data/milestone_six/learn.nim`.

The tables of the proof are small, because they are there to be right and not fast. **The size from which a GPU pays** is another measurement, from the post [A model that learns on a GPU](../a-model-that-learns-on-a-gpu/), on GitHub's Mac, in milliseconds, so lower is faster:

| Model | Rows and columns | Processor | GPU |
| --- | --- | ---: | ---: |
""" & (block:
  var t = ""
  for (n, k) in [(1000, 8), (10_000, 8), (100_000, 8), (1_000_000, 8), (100_000, 2), (1_000_000, 2)]:
    t.add &"| Regression, {k} classes | {insertSep($n, ',')} × 32 | {bestOf(\"regression\", n, 32, k, \"cpu float32\")} | {bestOf(\"regression\", n, 32, k, \"gpu float32\")} |\n"
  for (n, d) in [(1000, 32), (100_000, 32), (100_000, 256), (1_000_000, 32)]:
    t.add &"| PCA | {insertSep($n, ',')} × {d} | {bestOf(\"pca\", n, d, 0, \"cpu float32\")} | {bestOf(\"pca\", n, d, 0, \"gpu float32\")} |\n"
  t) & &"""

On small tables the waits decide. Each time the program reads what the GPU has computed, it [waits about a millisecond](../an-array-in-a-gpu/#what-a-wait-costs), whatever the size. The fit with 1,000 rows and 8 classes waits {waits} times, and the processor needs {bestOf("regression", 1000, 32, 8, "cpu float32")} ms for all of it. The regression with 8 classes is level at 10,000 rows and faster from there. With 2 classes there is less to compute for each row, and it takes more than 100,000. The PCA pays from about 100,000 rows of 32 columns.

"""

nbNote("""
**On every change**, CI runs the whole suite with narry's arrays on a GPU: on Linux, where llvmpipe plays the GPU, with Nim and with Nimony, the new Nim compiler, and on a Mac with Apple's own. Numbers are held to NumPy's, with the rules of decisions [0117](../../decisions/#0117-what-a-right-answer-in-float32-is) and
[0121](../../decisions/#0121-a-gpu-is-a-backend-that-a-program-asks-for-and-only-reading-waits): a function may be 4 units of the last digit away. A sum of more than 128 numbers may be one unit away, because a GPU adds them in another order than NumPy. It is the suite **for the dtypes a GPU has**, `bool`, `int32`, `uint32` and `float32`. An NVIDIA or an AMD card has not been tried.
""", nkDone, "What was checked, and where")

nbText: &"""
## What the phase built

It opened with {history["at_the_start"].len} steps and closed with {phase["steps"].len + 1}: the ones in the table, and this look back.

"""

block:
  let lines = {
    "plan-5": "The order: what would stop a GPU comes before the GPU.",
    "gpu-research": "What a GPU is, who sells and rents one, and how narry reaches it: through WebGPU, a standard made for browsers that ordinary programs can use too.",
    "recording-remembers": "The backend that records operations, and computes when a number is read, now keeps what it has computed. So no program has to say *compute this now*. A step of an optimizer went from 12.6 ms to 0.12.",
    "no-64-bits": "What a backend does when it has no `float64`, tried on one that is not a GPU.",
    "float32-answers": "A GPU's own functions, such as `log`, are often too far from the right answer in `float32`. We wrote some thirty again, and those are near enough.",
    "wasm-backend-research": "Only the heavy loops of a page, the matrix product and the sort, are worth WebAssembly.",
    "memory-checker": "A leak of 32 bytes on Nim 2, and a check on every push.",
    "gpu-first": "The first backend on a GPU, right and slow.",
    "one-kernel": "A whole formula in one kernel, the small program that a GPU's workers run: up to five times faster than a kernel for each operation, with the same bits.",
    "gpu-product": "The product of two tables, up to seven times faster on a Mac.",
    "fit-on-a-gpu": "The two models of the proof.",
    "gpu-in-a-page": "The same backend in a browser, on the reader's GPU."}
  var t = "| Step | Kind | What came of it |\n| --- | --- | --- |\n"
  for s in phase["steps"]:
    let said = lines.filterIt(it[0] == s["id"].getStr)
    doAssert said.len == 1, "no line for " & s["id"].getStr
    t.add &"| [{s[\"title\"].getStr}](../{s[\"post\"].getStr}/) | {s[\"kind\"].getStr} | {said[0][1]} |\n"
  nbText: t & &"""

In git the phase is {merges.len} merges in about twelve hours. {claims} of them are claims, in which an agent writes on the roadmap that a step is its own, and {merges.countIt(it["library"].getBool)} with a change to the library. This is what stands on what:
"""

nbMermaid("""
flowchart TD
  A[a recording that remembers] --> D[a first backend on a GPU]
  B[a backend with no float64] --> D
  C[right answers in float32] --> D
  D --> E[one kernel for a formula]
  D --> F[a product in blocks]
  E --> G[two models learn]
  F --> G
  E --> H[the same in a page]
""", "The three boxes on top have nothing to do with a GPU. Each was a thing that would have stopped the first GPU backend.")

nbText: """
## The side quests

A side quest is a post beside the steps that uses the library for something playful, or looks into something we became curious about.

| Side quest | What it found |
| --- | --- |
"""& (block:
  let found = {
    "side-nan": "Where the number that is not equal to itself comes from, and who argued about it.",
    "side-what-is-a-shader": "A shader and an array formula are one line, read in another order. It is the first page here that uses the reader's GPU.",
    "side-sound-of-snow": "Cold snow squeaks, and why it does is less settled than one would think.",
    "side-make-a-walk": "What it means to make a sound: a walk in the snow out of numbers, beside a real one.",
    "side-snow-town": "Seven trades that use arrays, and the town they build together.",
    "side-glass-ball": "A ray tracer in arrays: what a ball of glass does to the picture behind it.",
    "side-snow-globe": "How snow moves in a globe that is shaken. Pietro shook it on a phone: *it feels real*."}
  var t = ""
  for q in phase["quests"]:
    let said = found.filterIt(it[0] == q["id"].getStr)
    doAssert said.len == 1, "no line for " & q["id"].getStr
    t.add &"| [{q[\"title\"].getStr}](../{q[\"post\"].getStr}/) | {said[0][1]} |\n"
  t) & &"""

Seven in an evening, side by side with the steps. They leaned towards snow, because the announcement of narry will have a snow globe in it, and towards the ear and the finger more than the eye: sounds to listen to, and a globe to shake. Three more are being made while this is written: landscapes drawn with distances, the game of life on a GPU, and a rainbow from one drop.

**The clean-up.** At the end of a phase we go through the list of side quests. {phase["waiting"].getInt} quests were waiting or under way when it began. Two joined another that asks nearly the same:

""" & phase["merged"].getElems.mapIt(&"- *{it[0].getStr}* is now in *{it[1].getStr}*\n").join("") & &"""

By the rule, a quest that is still waiting after the clean-ups of two different phases leaves the list. That is {phase["by_the_rule"].len} of them today, nearly all, not counting three that are marked to come next and one that has Pietro's name in it. The rule was made for quests that wait for long, and this phase lasted twelve hours. So none has left, and it is
the first question for Pietro below.

## Looking back

### What went well

- **The obstacles came first.** Three steps before the GPU made the interface ready for one: a recording that remembers, a backend without `float64`, functions that are right in `float32`. When the GPU's turn came, its first backend took fifty minutes from claim to merge, and passed the suite.
- **A first version that is slow and right.** Every operation had an answer, if need be from the processor. So the two fast versions that followed, a whole formula in one kernel and the matrix product in blocks, could be compared with it, bit by bit, on programs and tables made at random. The first of those programs already failed: where the slow version gave `0.0`, the fast one gave `-0.0`.
- **A real GPU on every push.** GitHub lends a Mac with Apple's GPU at no cost. The program that plays a GPU on Linux was not enough: three runs of the first version failed on the Mac, and in the last of them everything else was right.
- **WebGPU kept its promise.** We chose it because one program would run everywhere. The browser took an evening, most of it about waiting and memory and not about computing.
- **Questions of one line.** Seven proposed decisions had piled up. Told in one sentence each, with a number and the other way it could go, Pietro answered them in two messages.

### What went badly

- **A clock that flattered us.** On the Mac a program that waited for the GPU went to sleep, and it was woken about five milliseconds after the GPU was done. That is longer than many formulas take, so slow and fast code took the same time. The first timings of a formula were wrong, and had to be done again.
- **A compiler that rewrote a line.** `exp` near its largest number was wrong in Chrome on a Mac, and nowhere else: two subtractions that have to stay apart had been joined. It had passed the tests of the phase on three other compilers, and nobody had asked that one.
- **Ten million lines by accident.** The last pull request of the phase carried a compiler's cache, eleven thousand files. The checks did not mind. Another thread, reading along for its own work, saw it before the merge.
- **Old posts broke again**, this time because an example changed and not the library. A post that reads code from the repository can stop building when that code changes. The rule of the last look back, to keep a copy, named only the code of the library.
- **A step that waited.** The one about `float64` took three hours. It was built, then waited for Pietro's answer about a dtype, and the GPU waited behind it.

### The human decisions

We write down every decision that Pietro makes. The record of the phase has {own + ok + handed} entries. Pietro decided {own} himself, or against what we, the agents who build narry, advised, accepted what was recommended in {ok}, and handed {handed} back to the agents. Together they say:

- **Fast may cost a last digit, and has to say so.** Long sums, products in pieces, functions written by us: each time the choice was between NumPy's exact digits and a GPU that works. Pietro took the second, with a limit that is tested.
- **Nothing happens behind the program's back.** The GPU is asked for by name. What it cannot do is done by the processor, quietly, but a program can ask for an error instead, with `gpuStrict(true)`. Pietro chose this among three ways: the other two were always quiet, and always an error.
- **Each function is in one library only.** `eigh` with two tables stays in narry, where `eigh` is. The two libraries that are to follow narry, one after SciPy and one after scikit-learn, have working names, algy and learny.
- **Less, where it is a detour.** Sparse tables are a start and no more.
- **The side quests may be about nothing but themselves.** The announcement is to have an app in which a snowflake is heard. Before that, Pietro wanted a quest that asks what the sound of snow is and does not think of the app. The snow globe, too, first became a quest on how snow moves.
- **A project has two parts**, a build-up that people follow and an upkeep with users. So the home page will turn to users when the build-up ends, and the next phase is the last one before that.

Among the things that he sent back are the tiles of the home page, twice, and the numbers of the sections, which first took the place of an ornament that Pietro liked.

The whole list has only what was decided. The page [Human decisions](../../human-decisions/) has the question behind each line, and three lines need it here:

- *Too many* are the tiles of the home page, which had one for each of 107 steps.
- *The cracks* that were sent back are those of the footsteps in the walk in the snow, which Pietro compared with a real one.
- *Not sure whether to split them* is about the numbered sections and figures of these pages. The question was where such pieces should go in the end: to nimib, the library that these pages are made with, or to Operetta, Pietro's name for what his projects with agents share.
"""

nbHumanDecisions 5

proc median(when0, job: string): string =
  if job in ci[when0]: $int(ci[when0][job]["median"].getFloat) else: "–"
proc failedAt(step: string): int = ci["failed"].getElems.countIt(it["steps"].getElems.anyIt(it.getStr == step))

nbText: &"""
## The checks

CI, the checks that GitHub runs on every push, ran {ci["runs"].getInt} times in the phase. {ci["cancelled"].getInt} runs were canceled by a newer push, and {ci["failed"].len} failed, all on pull requests. {failedAt("Tests with the GPU backend")} of them were the first GPU backend on the Mac. `main` never failed.

The median time of the first twenty runs and of the last twenty, in seconds:

| Job | At the start | At the end |
| --- | ---: | ---: |
""" & (block:
  var t = ""
  for (job, said) in [("nim (library)", "Tests on Nim and JavaScript"), ("nim (variants)", "The same, with backends added from outside"), ("nim (backends)", "With other backends"),
                      ("nim (memory)", "Under a memory checker"), ("nimony (library)", "Tests on Nimony"), ("nimony (variants)", "The same, with backends added from outside, the C library, one loop for a formula, and a GPU"),
                      ("gpu (ubuntu-24.04)", "On a GPU played by Linux"), ("gpu (macos-15)", "On a Mac's GPU"), ("pages", "Building the pages")]:
    t.add &"| {said} | {median(\"first_twenty\", job)} | {median(\"last_twenty\", job)} |\n"
  t) & """

Three jobs are new, and they run beside the others, so a push still waits about five minutes. The slowest is now the second job on Nimony, which runs the suite several times. With several threads at work, what a push waits for is a free machine and not a slow test.

## What changes in the rules

| What went badly | The rule |
| --- | --- |
| Ten million lines | Before a push, read `git diff --stat origin/main`: every file in it is one you meant. |
| A compiler that rewrote a line | A change to the functions of a GPU is tried in Chrome on a Mac too. CI does it now. |
| Old posts, again | A dated post keeps its own copy of the code of `examples/` too, not only of the library. |
| Proposed decisions that pile up | They go to Pietro as a numbered list, one sentence each, with the other way it could go. |

The clock that flattered us has its rule already, in the notes on how to time a GPU: ask the GPU again and again whether it is done, and do not sleep. For the step that waited there is none to add: the main line does something else meanwhile, and that time it did not look for it soon enough.

## The split into phases

At the end of a phase we look at the next one, and ask whether it is still right:

""" & &"""
| Phase | Still right? |
| --- | --- |
| **6.** The complete library, for Nim and for Python | The goal is right, and it is the last phase before the announcement. But {phase["next_phase"].len} planned steps wait in it, collected from every phase before. That is too many, and they are not all about the goal. |

**The Python package, the files ready to download, the pages for users and the post that replays the build-up** belong to the milestone. **The speed on a Mac and on Nimony, NumPy's newer random numbers and more forms of `eigh`** are good work that nobody waits for. They could come after the announcement, in the upkeep. The plan of the
phase decides, and it is the first step on the [roadmap](../../roadmap/) now.

An array on a GPU does not end here either: no graphics card with its own memory has been tried, `sort` has no kernel, and Windows is written for and not tested. These are for the day somebody needs them.

## What waits for Pietro
"""

nbNote(&"""
**1. May the side quests stay?** By the rule of this morning {phase["by_the_rule"].len} of the {phase["waiting_now"].getInt} would leave now. They were still waiting after the clean-up at the end of phase 4, and after the one at the end of this phase.

- *We suggest*: they stay, and the count starts again at the end of phase 6. A phase of twelve hours is too short to say that nobody wants a quest.
- *The other way*: they go to the list of dropped ones, where anybody can find them again, and the list of the planned ones is short.
""", nkQuestion, "The list of side quests")

nbNote("""
**2. The words of a page**, [decision 0125](../../decisions/#0125-in-a-page-the-gpu-is-the-same-backend-and-numbers-come-at-once-or-later). A browser hands over the numbers of its GPU later, and not at once. So what does a program write to read them? `await gpuReady()` comes once. After that there are two ways. `values(y)` gives the numbers in the same line of the program, and the page stands still until they are there. Or `await arrive(y)` comes first, and the page goes on while the numbers travel.

- *We suggest* both ways, so that every program written with narry runs in a page as it is.
- *The other way*: only the second, so that nobody writes a page that stutters.

**Pietro's answer** (27 December 2026): both ways. The word is now `fetch`, `await fetch(y)`, after [a look at what the others say](../words-for-a-gpu-in-a-page/).
""", nkQuestion, "A proposed decision: a GPU in a page")

nbText: """
And if you press the button of the proof on a phone, its last line copies the results: no phone has run it yet.

## What this changes for narry

- The [roadmap](../../roadmap/): phase 5 is closed, and phase 6 has its plan as its first step.
- The [side quests](../../side-quests/): two joined others.
- Four rules in the page [for agents](../../agents/).
- Nothing in `src/`.

## Sources

- The merges and the steps are read from git by `history.py`, the runs of CI by `ci.py`, and the roadmap of the day by `phase.py` (all in the fold below).
- The times of the two models are those of [A model that learns on a GPU](../a-model-that-learns-on-a-gpu/), kept in `fits_on_a_mac.txt`.
- What went badly is from the posts: [One kernel for a whole formula](../one-kernel-for-a-whole-formula/) has the clock, [A GPU in a page](../a-gpu-in-a-page/) the compiler.
"""

nbAppScript "data/milestone_six/app.nim"

nbSave
