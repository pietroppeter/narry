## devlog: 27 Dec 2026 20:15 plan.11 | Milestone M7: complete, for Nim and for Python | The release of narry 0.3, tried on five systems before it is made. What the last phase before narry is announced built in a day, what went badly, and what the next phase starts with.
## kind: plan
import std/[json, os, sequtils, strformat, strutils]
import nimib
import ../blocks
import ../benchmarks
import ../site
from ../../tools/humandecisions import readDecisions, count, dwHanded, dwOwn, dwChose, dwOk

nbInit
nb.usePost()
nb.builtWith(".github/workflows/rehearsal.yml", "The workflow that installs narry with nimble on five systems.")
nb.builtWith("tools/installcheck.nim", "What it runs there.")
nb.builtWith("python/suites/run.sh", "scikit-learn's tests, and the standard's, on a wheel.")

let here = docsDir / "devlog" / "data" / "milestone_seven"
let phase = parseFile(here / "phase.json")
let history = parseFile(here / "history.json")
let ci = parseFile(here / "ci.json")
let rehearsal = parseFile(here / "rehearsal.json")
let built = phase["steps"].getElems.filterIt(it["id"].getStr notin ["home-for-users", "complete-release"])
let merges = history["merges"].getElems
let doneBefore = history["steps"].getElems.countIt(it["done"].getStr != "" and it["done"].getStr < merges[0]["when"].getStr)
doAssert doneBefore == 2
let atTheStart = history["at_the_start"].getElems.mapIt(it.getStr)
let putOff = atTheStart.countIt(it notin phase["steps"].getElems.mapIt(it["id"].getStr))
doAssert phase["next_phase"].getElems.countIt(it["id"].getStr in atTheStart) == putOff
let claims = merges.countIt(it["claim"].getBool)
let decisions = readDecisions()
let (own, ok, handed) = (decisions.count(phase = 6, weight = dwOwn) + decisions.count(phase = 6, weight = dwChose), decisions.count(phase = 6, weight = dwOk), decisions.count(phase = 6, weight = dwHanded))
let speeds = docsDir / "devlog" / "data" / "how_fast_is_narry"
proc typical(file: string): string = short(readBench(speeds / file).wholeTypical(("nim", "float64", "numpy", "Nim", "float64")))

const systems = [("linux-x86_64", "Linux, Intel"), ("linux-aarch64", "Linux, ARM"), ("macos-arm64", "Mac, Apple"),
                 ("macos-x86_64", "Mac, Intel"), ("windows-x86_64", "Windows")]
for (id, _) in systems:
  let s = rehearsal["systems"][id]
  for kind in ["nim", "python", "library"]: doAssert s[kind]["ended"].getStr == "success", id & " " & kind
  doAssert s["nim"]["targets"][0].getInt == 2 and s["nim"]["examples"].getElems.allIt(it.getInt == s["nim"]["examples"][0].getInt)
  doAssert s["python"]["only_with_narry"].getInt == 0
let examples = rehearsal["systems"]["linux-x86_64"]["nim"]["examples"][0].getInt
let ourTests = rehearsal["systems"]["linux-x86_64"]["python"]["pythons"][0].getInt
let learn = rehearsal["systems"]["linux-x86_64"]["python"]["learn"][0].getInt

var slowest = 0.0
for (id, _) in systems:
  for kind in ["nim", "python", "library"]: slowest = max(slowest, rehearsal["systems"][id][kind]["minutes"].getFloat)

nbNote(&"""
- **The milestone is reached.** narry, an array library for Nim and Python that follows NumPy, installs from nothing on five systems, as a Nim package and as a Python one. There it gives NumPy's numbers, runs the {examples} examples of the user guide, and passes scikit-learn's {learn} tests for arrays that are not NumPy's.
- **This phase, phase 6 and the last before narry is announced on the Nim forum, took less than a day**, from the evening of 26 December to the next: {built.len} steps, two of which were finished before it opened, and {phase["quests"].len} side quests.
- **The library is as fast as it needs to be.** A typical program takes {typical("whole_cloud.json")} times NumPy's time in the cloud and {typical("whole_mac.json")} on the Mac of Pietro, narry's author. Above 1, NumPy is faster. *Typical* is a mean over the fourteen small programs of [How fast is narry?](../how-fast-is-narry/).
- **What went badly is mostly about us and not the library**: our rules for agents grew too long to read, all the tests ran for changes that could not break the library, and we gave Pietro a wrong reason with confidence.
- **Next** is the release, 0.3.0. For Pietro there is one question about it and one about the side quests, [near the end](#what-waits-for-pietro).
""", nkDone, "In short")

nbText: &"""
## The milestone

**M7 · Complete, for Nim and for Python.** It ends phase 6: phases are counted from 0, and milestones from 1. Complete means two things here. Every function of the [Array API standard](https://data-apis.org/array-api/latest/) is there, with its two extensions, for linear algebra and for Fourier transforms. And who wants an array can have it without knowing how narry is made: `nimble install narry`, or `pip install narry`.

A release that fails does so on somebody else's computer, on the first day. So Pietro asked for this post to come before the release and not after: what it finds can still be mended. The proof that the milestone is reached is a **rehearsal** of the release. A rehearsal does everything that the release will do, on every system it is for, except publishing.

## The rehearsal

The rehearsal runs on GitHub Actions, the service that also runs our CI: the tests that start by themselves at every change. It is the same service, but another set of checks. CI tests the code in the repository, mostly on Linux. The rehearsal tests what a user will download, and runs before a release.

GitHub starts a new machine for each check, with no copy of narry installed. On five systems, the rehearsal tries three things:

1. **As a Nim package.** nimble, Nim's package manager, installs narry in an empty folder. The installed copy, and not the code in our repository, is compared with NumPy's answers, on C and on JavaScript (Nim can translate a program into either). The answers must be the same bits, except for functions such as `exp`, whose last digits change from machine to machine with NumPy too: there a [small difference is allowed](../../decisions/#0009-the-same-value-means-the-same-bits-except-where-numpy-itself-moves), as it is for Fourier transforms and some complex numbers. It also runs the {examples} examples of the [user guide](../../guide/) on both.
2. **As a Python package.** A *wheel*, the file that `pip` downloads, is built, and installed in a clean environment for each version of Python we try. There it runs our {ourTests} tests. Then come two suites that are not ours: the standard's own, and the tests in which scikit-learn hands its models arrays that are not NumPy's.
3. **As a library ready to link**: a file of compiled code, for programs that call narry from C, or that do not want to compile narry's loops. A C program uses the file, and then narry's own tests do.

The table shows how many examples and tests passed on each system:

| System | Nim: examples | Python: ours | scikit-learn's | The standard's |
| --- | ---: | ---: | ---: | ---: |
""" & (block:
  var t = ""
  for (id, name) in systems:
    let s = rehearsal["systems"][id]
    let py = s["python"]
    t.add &"| {name} | 2 × {examples} | {py[\"pythons\"].len} × {py[\"pythons\"][0].getInt} | {py[\"learn\"][0].getInt} | {py[\"standard\"][0].getInt} |\n"
  t) & &"""

All of it passed, and the library for C on each of the five too. The longest of these runs, the Python package on the Mac with an Intel processor, took {wholeNumber(slowest)} minutes. *2 ×* is once on C and once on JavaScript; *3 ×* is three Pythons, the oldest we support, the newest, and the newest without its global lock, a Python in which several threads can run at once; and *6 ×* is the same three on two kinds of Linux, which differ in their C library.

The standard's count differs by one between systems, because on some of them one test fails, with narry and with NumPy too, and we do not count it as passed. No test failed with narry alone. The tests of the standard that fail with both are mostly about dividing infinity with `//`, where NumPy and the standard disagree and narry [follows NumPy](../the-last-names/).
"""

nbNote(&"""
The three parts ran in three pull requests, on the same `src/`, `python/` and tests ([the package](https://github.com/pietroppeter/narry/commit/{rehearsal["commits"]["nim"].getStr}), [the wheels](https://github.com/pietroppeter/narry/commit/{rehearsal["commits"]["python"].getStr}), [the library](https://github.com/pietroppeter/narry/commit/{rehearsal["commits"]["library"].getStr})). The number of the version was still 0.2.1. The pull request
that raises it to 0.3.0 runs all three again, together, before the release can be made.

**Not checked:** Windows with an ARM processor, for which we make no files; a graphics card from NVIDIA or AMD; a real phone, though Safari on Apple's simulator was. nimble downloads the package from our own folder here, and from GitHub only once it is released.
""", nkDone, "What was checked, and what was not")

nbText: """
### What the rehearsal found

**The library for C was not tried on all five systems before a release.** CI tests it on Linux. The workflow that builds it on the five systems ran only when some of the library's own files changed, and when a release was already published. Since the last release the matrix product has [a file in C](../the-wide-product-elsewhere/), which must be compiled into that library too, and a change to that file did not start the workflow. On the other four systems a mistake would have been found on the day of the release. We tried it now, and the library builds on all five. From now on, a pull request that raises the version starts that workflow too.

**Two functions that did not agree.** `zeros(5)` makes a row of five zeros. `full` makes an array filled with a number you choose, so `full(5, 0.5)` should make a row of five halves. It did not compile: the length had to be in brackets, `full([5], 0.5)`. We met this while we wrote the [guide for agents](../a-guide-for-agents/), not in the rehearsal. We changed it before the release, and now both functions take a plain number, here in Nim:
"""

nbCode:
  import narry
  echo zeros(5)
  echo full(5, 0.5)

nbText: &"""
## What the phase built

It opened with {history["at_the_start"].len} steps on the roadmap, and Pietro chose which of them come before the announcement: {putOff} were put off to the next phase, and new ones were added. In the end the phase had {phase["steps"].len} steps, without this post. {built.len} are done. Two were left when this post was written: the new home page and the release itself. {built.countIt(it["id"].getStr notin atTheStart)} of the ones done were not there when it opened: some came from its plan, and the others from what Pietro asked or answered on the way. The two that were finished before it opened are the research on where each function lives and on sparse tables.

"""

block:
  let lines = {
    "plan-6": "The order, and what may wait until after the announcement.",
    "homes": "Which library each function of NumPy, SciPy and scikit-learn goes in, so that none is written twice.",
    "sparse-research": "narry gets no special array for tables that are nearly all zeros. A later library may get a small one.",
    "last-names": "Arrays lent to PyTorch and back without a copy, and an error for a correct call whose numbers have no answer, such as the inverse of a table that has none.",
    "python-package": "`import narry as ny`, with scikit-learn's tests passing.",
    "ready-made-libraries": "A file to link from C, for five systems, with each release.",
    "python-extras": "Random numbers, drawings in a notebook and two solvers, from Python.",
    "python-gpu": "The same arrays on a GPU, from Python, by naming it as the device. What it needs is an extra to install.",
    "browser-test": "Every test in Chrome, Firefox and Safari. They found nothing wrong, and now we know.",
    "largest-on-a-mac": "`max` was five times slower than NumPy's. For `float32` it is two to three times faster than it was.",
    "wide-elsewhere": "The fast matrix product now also works with Nimony, the new Nim compiler, and on a Mac.",
    "every-number": "`vectorize`: your own function of one number, on every number of an array.",
    "page-words": "What nine libraries call it when a page gets its numbers back from a GPU. Ours is `fetch`.",
    "agents-guide": "What a coding agent must know, found by letting three of them try.",
    "build-up-replayed": "Four days in half a minute, on a slider.",
    "effort-article": "The hours and the tokens that the whole project took, and the lines and days of work beside what we had guessed at the start.",
    "the-stage": "A command that writes a new repository with our rules, tools and site, ready for another library.",
    "performance-review": "Fourteen whole programs, on every way to run narry."}
  var t = "| Step | Kind | What came of it |\n| --- | --- | --- |\n"
  for s in built:
    let said = lines.filterIt(it[0] == s["id"].getStr)
    doAssert said.len == 1, "no line for " & s["id"].getStr
    t.add &"| [{s[\"title\"].getStr}](../{s[\"post\"].getStr}/) | {s[\"kind\"].getStr} | {said[0][1]} |\n"
  nbText: t & &"""

**The new home page** is not in the table, because it went online a few hours after this post. The old one told how narry is made, for people who follow the work. [The new one](../../) is for people who want to use narry: it opens with pictures made with it, then says what narry is and how to install it.

In git the phase is {merges.len} commits. {merges.countIt(it["library"].getBool)} of them change the library. {claims} change only the roadmap, and all but one of these are claims: a thread, which is one agent's conversation, writes on the roadmap that a step is its own, so that no other thread starts it. This is what stands on what:
"""

nbMermaid("""
flowchart TD
  A[the last names] --> B[the Python package]
  B --> C[more of narry in Python]
  C --> D[a GPU from Python]
  A --> E[a library for C]
  B --> F[a page that runs Python]
  B --> G[the rehearsal]
  D --> G
  E --> G
  H[max, products, vectorize] --> G
  G --> I[the release]
""", "An arrow goes from a step to one that builds on it or comes after it. Most of the phase stands on the Python package. The step *The last names* came first: it added the last three functions of the standard and corrected some answers, and the package was built on that.")

nbText: """
## The side quests

| Side quest | What it found |
| --- | --- |
"""& (block:
  let found = {
    "side-pyscript": "narry runs in a web page written in Python. It also showed a mistake: where an `int` has 32 bits, narry could not hold the larger seeds for random numbers.",
    "side-playground": "Seven short programs to change and run in the page. It showed that narry had no public way to hand over its numbers as bytes, which a picture needs.",
    "side-draw-a-digit": "Draw a digit and Python guesses it. The first model did well on its own test but often failed on digits drawn in the page, until it learnt from pictures drawn the same way as yours.",
    "side-formula-landscape": "Type a formula and move over its hills. It showed that a function you write yourself can lose a NaN (the float that means *not a number*) where narry's own function keeps it.",
    "side-deep-zoom": "A map of Julia sets, and what to do when a number runs out of digits."}
  var t = ""
  for q in phase["quests"]:
    let said = found.filterIt(it[0] == q["id"].getStr)
    doAssert said.len == 1, "no line for " & q["id"].getStr
    t.add &"| [{q[\"title\"].getStr}](../{q[\"post\"].getStr}/) | {said[0][1]} |\n"
  t) & &"""

Three more, begun in the phase before, were finished in this one: [Drawing with distances](../drawing-with-distances/), [the game of life on a GPU](../the-game-of-life-on-a-gpu/) and [a rainbow from one drop](../a-rainbow-from-one-drop/). Nearly all of them answer a finger. Four of the five new ones run Python, or a formula that the reader types: the package gave people
who do not write Nim a way in, and the side quests went there first.

**The clean-up.** At the start and at the end of a phase we go through the list of planned side quests, merge those that are alike and drop some. {phase["waiting"].getInt} quests were waiting when this clean-up began. One joined another that asks for the same thing:

""" & phase["merged"].getElems.mapIt(&"- *{it[0].getStr}* is now in *{it[1].getStr}*. Both ask how to find the few lowest tones of a drum or a plate described by thousands of points, without computing all the others.\n").join("") & &"""

By the rule, a quest that nobody has started leaves the list after the clean-ups of two different phases. That is {phase["by_the_rule"].len} of them now. The rule was made so that the list would not grow for ever, and now a finished quest adds one at most. We think the rule has done its work, and that is the second [question for Pietro](#what-waits-for-pietro).

## Looking back

### What went well

- **We tried the whole way to a release early.** Version 0.2.1, with the Python package in it, came out in the middle of the phase. So the path from the button on GitHub that publishes a release to `pip install` has been tried with a small release, before the one that people will hear of.
- **Other people's tests were the judge.** scikit-learn's {learn} tests and the standard's own knew nothing of narry. They found cases that ours did not ask about, such as `tanh` of a complex number with an infinity in it, where narry's answer is [now corrected](../the-last-names/).
- **A new place to run finds mistakes in the old ones.** Running Python in a page showed that narry could not hold the larger seeds for random numbers wherever an `int` has 32 bits. And the Python without a global lock made us work out what happens when two threads call the library at once: now the library has a lock of its own.
- **We asked Pietro questions with the reasons for both answers written down.** He answered six proposed decisions the same day. In one case the reasons, side by side, changed his mind. The question was whether a Nim program compiles narry from source or links the ready-made library when it does not say which. His first thought was the library, and he chose the source.
- **There are pages now for people who do not follow the work**: a guide for agents, a playground, the speed of every way to run narry in one picture.

### What went badly

- **A wrong reason, given with confidence.** A program sometimes has to know that a table has no inverse, and not only that something failed. We advised against a second type of error for this. On Nimony a procedure declares which errors it can raise, and we wrote that everything that calls `inv` would have to declare both types. That is not so: when the second type is a kind of the first, declaring the first is enough. Nobody had tried it, and Pietro was asked to decide with that wrong reason before him. We found out while answering
  a review of the post that said it.
- **Tests for changes they cannot see.** A claim changes only the roadmap, which is a page of the site. Yet each push of one ran the whole suite on two compilers and two GPUs, and later in three browsers as well. Of the {merges.len} commits of the phase about half touched only the site.
- **Rules that nobody can read whole.** The [rules for agents](../../agents/) grew with every step and are now almost 20,000 words, six times the first evening's. Every thread reads them before it does anything. A rule in the middle of so many is a rule that is missed.
- **The guide for agents was tried by helpers that knew too much.** We wanted to test it with agents that had never seen narry. Those have to run as separate programs, which could not sign in on our machine in the cloud. So the guide was tried by helpers, agents that our own thread starts, and they can read this project's rules. The stricter test waits for Pietro's Mac, where separate agents can sign in.
- **The stage has made no second library yet.** The *stage* is the command that writes a new repository with our rules, tools and site. The [plan](../the-plan-for-the-complete-library/) said that its step ends when another repository has been made with it. So far CI makes one at every change, checks it, and throws it away. The first real one will find what that does not.

This list is about this phase alone. For the whole project, there is a list of six things that we would do otherwise in [What narry took](../what-narry-took/#what-we-would-do-otherwise).

### The human decisions

We write down every decision that Pietro makes. The record of the phase has {own + ok + handed} entries. Pietro decided {own} himself (in his own words, or by choosing among options where we recommended none or another one), and accepted what was recommended in {ok}{(if handed > 0: ", and handed " & $handed & " back to the agents" else: "")}. It is long because everything about releases is filed under this phase, from version 0.1 on Christmas Day. Together the entries say:

- **More in the package, not less.** Pietro took back a small plan for a larger one a quarter of an hour after choosing it, and said no to a Python package with only the standard's names: *add all that can be useful*.
- **What people type is worth a stop.** Before choosing `fetch`, we looked at what nine other libraries say. `ny`, `vectorize(f, x, y)` and the error for numbers that have no answer were Pietro's to choose.
- **What is said in public comes in order.** Each release has a post, and the post that looks back at the phase comes before the release. One post on speed reviews everything, and the announcement waits until the library is complete.
- **Let us not assume that there are users.** The next phase is called *The first months* for that reason.
- **Show what it can do.** The new home page opens with the side quests, and the ones still planned are in sight too.

Among the things that Pietro sent back are these three. The first was the list of phases on the home page, more than once: now a tap on a phase opens the list of its posts and of the steps still planned. The second was the code under figures, which used names that the page never showed. The third was the kind of the post about speed: we had called it *research*, and it is *performance*.

The whole list follows. Its entries are the short notes of our record. *Operetta*, in some of them, is Pietro's name for what his projects with agents share.
"""

nbHumanDecisions 6

proc secondsOf(when0, job: string): float =
  if job in ci[when0]: ci[when0][job]["median"].getFloat else: 0
proc median(when0, job: string): string =
  if job in ci[when0]: $int(secondsOf(when0, job)) else: "–"
proc failedIn(job: string): int = ci["failed"].getElems.countIt(it["jobs"].getElems.anyIt(it.getStr == job))
const jobs = [("nim (library)", "Tests on Nim and JavaScript"), ("nim (variants)", "The same, with backends added from outside"), ("nim (backends)", "With the CPU backend as a library, and with Arraymancer as the backend"),
              ("nim (memory)", "Under a memory checker"), ("nimony (library)", "Tests on Nimony"), ("nimony (variants)", "The same, with backends added from outside and a GPU"),
              ("gpu (ubuntu-24.04)", "On a GPU that Linux simulates"), ("gpu (macos-15)", "On a Mac's GPU, and from Python"), ("browsers (chrome firefox)", "In Chrome and Firefox"),
              ("browsers (safari)", "In Safari"), ("stage", "A new repository from the stage"), ("pages", "Building the pages")]
var all, skipped: float
for (job, _) in jobs:
  all += secondsOf("last_twenty", job)
  if job notin ["stage", "pages"]: skipped += secondsOf("last_twenty", job)

nbText: &"""
## The checks

CI ran {ci["runs"].getInt} times in the phase. {ci["cancelled"].getInt} runs were cancelled by a newer push, and {ci["failed"].len} failed, all on pull requests, {failedIn("pages")} of them in the job that builds and checks the pages. No run on `main` failed.

The table shows how long each job takes in seconds: the median of the first twenty runs that passed and of the last twenty (of eight, for the stage, which is new). A dash means that the job did not exist yet. A *backend* is the part of narry that holds the numbers and computes, and a program can add its own.

| Job | At the start | At the end |
| --- | ---: | ---: |
""" & (block:
  var t = ""
  for (job, said) in jobs: t.add &"| {said} | {median(\"first_twenty\", job)} | {median(\"last_twenty\", job)} |\n"
  t) & &"""

The job on a Mac's GPU became the slowest, because it now runs scikit-learn's tests on the GPU too. The jobs run side by side, so whoever pushes a change waits for this one, seven to eight minutes.

**What changes now.** When a change touches nothing but the site, the jobs that test the library are skipped: it is the same library that was tested the time before. A claim, a post or a mended sentence then costs {int((all - skipped) / 60 + 0.5)} minutes of GitHub's machines and not {int(all / 60 + 0.5)}, and waits only for the pages. The tests of any other change start a few seconds later, because CI first looks at which files changed.
Once a week everything runs, whatever changed.

## What changes in the rules

| What went badly | What changes |
| --- | --- |
| A wrong reason, given with confidence | A reason against the other way is tried before Pietro reads it: a small program that shows that it fails. Otherwise the reason says *not tried*. |
| Tests for changes they cannot see | CI skips them, as above. |
| The library for C was not tried on five systems before a release | The pull request that raises the version runs the three workflows of the rehearsal. |
| Rules that nobody can read whole | A step of the next phase, [Shorter rules for agents](../../roadmap/): a file for what every step needs, and one for each kind of work. |

## The split into phases

The *build-up*, the part of the project in which the library is made, ends with the release. After it comes the *upkeep*, in which people use the library. The build-up took seven phases, counting the research at the start, and the order changed once in an important way: Pietro asked to use the library before giving it linear algebra. What it took, in hours and in tokens, is told in [What narry took](../what-narry-took/), and how fast it became in [How fast is narry?](../how-fast-is-narry/).

| Phase | What it is |
| --- | --- |
| **7.** The first months | The first phase of the upkeep. It has {phase["next_phase"].len} steps that the complete library did not need, {putOff} of them put off from phase 6. None of them is a promise: what people say comes first, and the phase's plan may change them. |

Phase 7 has what a phase needs before it opens:

- **A goal.** People use narry and say what hurts, and that is mended.
- **A milestone, M8: names that stop changing.** Version 1.0, when people who did not make narry have written programs with it, and a program written for the last 0.x compiles unchanged.
- **A plan step**, [The plan for the first months](../../roadmap/), which waits on purpose. A plan written now would be about what we imagine.

Until that plan is written only two steps have a reason to start: the guide for agents tried by newcomers, and the shorter rules.

## What waits for Pietro
"""

nbNote("""
**1. When does 0.3.0 come out?** Everything it needs is built. The pull request with the version, the new home page and the release's own post can be ready in an evening; then it takes your button on GitHub.

- *We suggest*: the release first, and the word on the Nim forum a day or two later, once you have read the home page and the post on your phone.
- *The other way*: both on the same day.

**Pietro's answer**, 27 December 2026: the release first, and the forum a day or two later. The step *The release of the complete library* of the [roadmap](../../roadmap/) carries it out.
""", nkQuestion, "The release")

nbNote(&"""
**2. Do the planned side quests stay?** {phase["waiting_now"].getInt} are waiting, and by the rule {phase["by_the_rule"].len} would leave today.

- *We suggest*: they all stay, and the rule stops counting. It was made so that the list would not grow for ever. Now a finished quest adds one at most, the site shows a short list of the next ones, and the others are ideas for whoever likes one.
- *The other way*: they go to the list of dropped ones, where they can still be found.

**Pietro's answer**, 27 December 2026: they all stay, and the rule stops counting. The [guidelines](../../about-side-quests/) say so now.
""", nkQuestion, "The list of side quests")

nbText: """
## What this changes for narry

- On the [roadmap](../../roadmap/) this milestone is reached, and phase 7 has a milestone of its own, a plan step, and the step for shorter rules.
- CI skips the library's tests when only the site changed, and the rehearsal tries the library for C.
- One new rule in the page [for agents](../../agents/), and one [side quest](../../side-quests/) fewer on the list.
- Nothing in `src/`: `full` was changed in [a pull request before this one](https://github.com/pietroppeter/narry/pull/390).

## Sources

- What the five systems said is read from GitHub's logs by `rehearsal.py`; the merges and the steps from git by `history.py`; the runs of CI by `ci.py`; the roadmap of the day by `phase.py` (all in the fold below).
- The numbers of speed are those of [How fast is narry?](../how-fast-is-narry/).
- The wrong reason is told in [The last names](../the-last-names/), and the helpers that knew too much in [A guide for agents](../a-guide-for-agents/).
"""

nbSave
