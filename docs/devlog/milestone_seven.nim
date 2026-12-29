## devlog: 27 Dec 2026 20:15 plan.11 | Milestone M7: complete, for Nim and for Python | The release of narry 0.3, tried on five systems before it is made. What the last phase before the announcement built in a day, what went badly, and what the first months start with.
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
- **The milestone is reached.** narry installs from nothing on five systems, as a Nim package and as a Python one. There it gives NumPy's numbers, runs the {examples} examples of the user guide, and passes scikit-learn's {learn} tests for arrays that are not NumPy's.
- **The phase took less than a day**, from the evening of 26 December to the next: {built.len} steps and {phase["quests"].len} side quests.
- **The library is as fast as it needs to be.** A typical program takes {typical("whole_cloud.json")} times NumPy's time in the cloud and {typical("whole_mac.json")} on Pietro's Mac.
- **What went badly is mostly about us and not the library**: rules that grew too long to read, tests run for changes they could not see, and a wrong reason given with confidence.
- **Next** is the release, 0.3.0. For Pietro there is one question about it and one about the side quests, [near the end](#what-waits-for-pietro).
""", nkDone, "In short")

nbText: &"""
## The milestone

**M7 · Complete, for Nim and for Python.** Complete means two things here. Every function of the [Array API standard](https://data-apis.org/array-api/latest/) is there, with its two extensions, for linear algebra and for Fourier transforms. And who wants an array can have it without knowing how narry is made: `nimble install narry`, or `pip install narry`.

A release that fails does so on somebody else's computer, on the first day. So Pietro asked for this post to come before the release and not after: what it finds can still be mended. Its proof is a **rehearsal**. A rehearsal does everything that the release will do, on every system it is for, except publishing.

## The rehearsal

The rehearsal runs on GitHub Actions, the service that also runs our CI: the tests that start by themselves at every change. It is the same service, but another set of checks. CI tests the code in the repository, mostly on Linux. The rehearsal tests what a user will download, and runs before a release.

GitHub starts a new machine for each check, with no copy of narry installed. On five systems, the rehearsal tries three things:

1. **As a Nim package.** nimble installs narry in an empty folder. The installed copy, not ours, is compared with NumPy's answers, on C and on JavaScript, and runs the {examples} examples of the [user guide](../../guide/) on both.
2. **As a Python package.** A *wheel*, the file that `pip` downloads, is built, and installed in a clean environment for each version of Python we try. There it runs our {ourTests} tests. Then come two suites that are not ours: the standard's own, and the tests in which scikit-learn hands its models arrays that are not NumPy's.
3. **As a library ready to link**, for who calls narry from C. A C program uses it, and then narry's own tests do.

| System | Nim: examples | Python: ours | scikit-learn's | The standard's |
| --- | ---: | ---: | ---: | ---: |
""" & (block:
  var t = ""
  for (id, name) in systems:
    let s = rehearsal["systems"][id]
    let py = s["python"]
    t.add &"| {name} | 2 × {examples} | {py[\"pythons\"].len} × {py[\"pythons\"][0].getInt} | {py[\"learn\"][0].getInt} | {py[\"standard\"][0].getInt} |\n"
  t) & &"""

All of it passed, and the library for C on each of the five too. The slowest system needed {wholeNumber(slowest)} minutes. *2 ×* is once on C and once on JavaScript; *3 ×* is three Pythons, the oldest we support, the newest, and the newest without its global lock; and *6 ×* is the same three on two kinds of Linux, which differ in their C library.

The standard's count differs by one between systems, because one of its tests fails in NumPy too, on some of them, and we do not count those as passed. No test failed with narry alone.
"""

nbNote(&"""
The three parts ran in three pull requests, on the same `src/`, `python/` and tests ([the package](https://github.com/pietroppeter/narry/commit/{rehearsal["commits"]["nim"].getStr}), [the wheels](https://github.com/pietroppeter/narry/commit/{rehearsal["commits"]["python"].getStr}), [the library](https://github.com/pietroppeter/narry/commit/{rehearsal["commits"]["library"].getStr})). The number of the version was still 0.2.1. The pull request
that raises it to 0.3.0 runs all three again, together, before the release can be made.

**Not checked:** Windows with an ARM processor, for which we make no files; a graphics card from NVIDIA or AMD; a real phone, though Safari on Apple's simulator was. nimble downloads the package from our own folder here, and from GitHub only once it is released.
""", nkDone, "What was checked, and what was not")

nbText: """
### What the rehearsal found

**A door left open.** The library for C was tested when its own files changed, and when a release was already published. Since the last release the matrix product has [a file in C](../the-wide-product-elsewhere/), which that library must hold too, and nobody would have built it before the day itself. It does build. Now a pull request that raises the version tries it as well.

**Two functions that did not agree.** `zeros(5)` makes a row of five zeros. `full` makes an array filled with a number you choose, so `full(5, 0.5)` should make a row of five halves. It did not compile: the length had to be in brackets, `full([5], 0.5)`. We changed it before the release, and now both functions take a plain number:
"""

nbCode:
  import narry
  echo zeros(5)
  echo full(5, 0.5)

nbText: &"""
## What the phase built

It opened with {history["at_the_start"].len} steps on the roadmap, and Pietro chose which of them come before the announcement. {built.len} are done. Two were left when this post was written: the new home page and the release itself. {built.countIt(it["id"].getStr notin history["at_the_start"].getElems.mapIt(it.getStr))} of the ones done were not there when it opened: some came from its plan, and the others from what Pietro asked or answered on the way.

"""

block:
  let lines = {
    "plan-6": "The order, and what may wait until after the announcement.",
    "homes": "Which library each function of NumPy, SciPy and scikit-learn goes in, so that none is written twice.",
    "sparse-research": "Tables that are nearly all zeros: a small start, one day.",
    "last-names": "Arrays lent to PyTorch and back without a copy, and an error that says there is no answer.",
    "python-package": "`import narry as ny`, with scikit-learn's tests passing.",
    "ready-made-libraries": "A file to link from C, for five systems, with each release.",
    "python-extras": "Random numbers, drawings in a notebook and two solvers, from Python.",
    "python-gpu": "The same arrays on a GPU, from Python, by naming it.",
    "browser-test": "Every test in Chrome, Firefox and Safari. They found nothing wrong, and now we know.",
    "largest-on-a-mac": "`max` was five times slower than NumPy's. For `float32` it is two to three times faster than it was.",
    "wide-elsewhere": "The fast matrix product on Nimony and on a Mac too.",
    "every-number": "`vectorize`: your own function of one number, on every number of an array.",
    "page-words": "What nine libraries call it when a page gets its numbers back from a GPU. Ours is `fetch`.",
    "agents-guide": "What a coding agent must know, found by letting three of them try.",
    "build-up-replayed": "Four days in half a minute, on a slider.",
    "effort-article": "The hours, the tokens and the estimate, for all of it.",
    "the-stage": "The rules, the tools and the site, ready for another library.",
    "performance-review": "Fourteen whole programs, on every way to run narry."}
  var t = "| Step | Kind | What came of it |\n| --- | --- | --- |\n"
  for s in built:
    let said = lines.filterIt(it[0] == s["id"].getStr)
    doAssert said.len == 1, "no line for " & s["id"].getStr
    t.add &"| [{s[\"title\"].getStr}](../{s[\"post\"].getStr}/) | {s[\"kind\"].getStr} | {said[0][1]} |\n"
  nbText: t & &"""

**The new home page** is not in the table, because it went online a few hours after this post. The old one told how narry is made, for who follows the work. [The new one](../../) is for who wants to use narry: it opens with pictures made with it, then says what narry is and how to install it.

In git the phase is {merges.len} merges, {claims} of them claims (a small change that says *this step is mine*) and {merges.countIt(it["library"].getBool)} with a change to the library. This is what stands on what:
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
""", "Most of it stands on the Python package. *The last names* came first: it added the last three functions of the standard and corrected some answers, and the package was built on that.")

nbText: """
## The side quests

| Side quest | What it found |
| --- | --- |
"""& (block:
  let found = {
    "side-pyscript": "narry runs in a web page written in Python. On the way it found seeds that were wrong where an `int` has 32 bits.",
    "side-playground": "Seven short programs to change and run in the page. narry had no way to hand over its numbers as bytes.",
    "side-draw-a-digit": "Draw a digit and Python guesses it. The first model did well on its own test but often failed on digits drawn in the page, until it learnt from pictures drawn the same way as yours.",
    "side-formula-landscape": "Type a formula and move over its hills. A function of your own can lose a NaN that narry keeps.",
    "side-deep-zoom": "A map of Julia sets, and what to do when a number runs out of digits."}
  var t = ""
  for q in phase["quests"]:
    let said = found.filterIt(it[0] == q["id"].getStr)
    doAssert said.len == 1, "no line for " & q["id"].getStr
    t.add &"| [{q[\"title\"].getStr}](../{q[\"post\"].getStr}/) | {said[0][1]} |\n"
  t) & &"""

Three more, begun in the phase before, were finished in this one: [Drawing with distances](../drawing-with-distances/), [the game of life on a GPU](../the-game-of-life-on-a-gpu/) and [a rainbow from one drop](../a-rainbow-from-one-drop/). Nearly all of them answer a finger. Four of the five new ones run Python, or a formula that the reader types: the package gave people
who do not write Nim a way in, and the side quests went there first.

**The clean-up.** {phase["waiting"].getInt} quests were waiting when it began. One joined another that asks for the same thing:

""" & phase["merged"].getElems.mapIt(&"- *{it[0].getStr}* is now in *{it[1].getStr}*. Both ask how to find the few lowest tones of a drum or a plate described by thousands of points, without computing all the others.\n").join("") & &"""

By the rule, a quest that the clean-ups of two different phases passed over leaves the list. That is {phase["by_the_rule"].len} of them now. We think the rule has done its work, and that is the second question for Pietro.

## Looking back

### What went well

- **The whole way was walked early.** Version 0.2.1, with the Python package in it, came out in the middle of the phase. So the path from a button on GitHub to `pip install` has been tried with a small release, before the one that people will hear of.
- **Other people's tests were the judge.** scikit-learn's {learn} tests and the standard's own knew nothing of narry. They found corners that ours did not ask about.
- **A new place to run finds mistakes in the old ones.** Python in a page showed that seeds were wrong wherever an `int` has 32 bits. The free-threaded Python made the library ask what happens when two threads call it.
- **Questions with both ways written down.** Six proposed decisions were answered the same day. Once the reasons side by side turned Pietro round: a program builds from source, where the first thought was a library.
- **There are pages now for who does not follow the work**: a guide for agents, a playground, the speed of every way to run narry in one picture.

### What went badly

- **A wrong reason, given with confidence.** A program sometimes has to know that a table has no inverse, and not only that something failed. We advised against a second kind of error, because, we wrote, it would not work on Nimony. It works. Nobody had tried it, and Pietro was asked to decide on it. We found out while answering
  a review of the post that said it.
- **Tests for changes they cannot see.** A claim changes one line of the roadmap. It ran the whole suite on two compilers, two GPUs and three browsers. Of the {merges.len} merges of the phase about half touched only the site.
- **Rules that nobody can read whole.** The [rules for agents](../../agents/) grew with every step and are now almost 20,000 words, six times the first evening's. Every thread reads them before it does anything. A rule in the middle of so many is a rule that is missed.
- **The guide for agents was tried by helpers that knew too much.** We wanted agents that had never seen narry. In the cloud they could not sign in, so the ones that tried it knew this project's rules. The stricter test waits for Pietro's Mac.
- **The stage has made no second library yet.** The [plan](../the-plan-for-the-complete-library/) said that its step ends when another repository has been made with it. One is made and checked at every change, and thrown away. The first real one will find what that does not.

These are of this phase. What we would do otherwise in the whole project is a list of six in [What narry took](../what-narry-took/#what-we-would-do-otherwise).

### The human decisions

The record of the phase has {own + ok + handed} entries. Pietro decided {own} alone or against what we advised, and accepted what was recommended in {ok}{(if handed > 0: ", and handed " & $handed & " back to the agents" else: "")}. It is long because everything about releases is filed under this phase, from version 0.1 on Christmas Day. Together the entries say:

- **More in the package, not less.** Pietro took back a small plan for a larger one a quarter of an hour after choosing it, and said no to a Python package with only the standard's names: *add all that can be useful*.
- **What people type is worth a stop.** `fetch` took a look at nine other libraries first. `ny`, `vectorize(f, x, y)` and the error with no answer were Pietro's to choose.
- **What is said in public comes in order.** A post for each release, the look back before it, one post on speed that reviews everything, and the announcement when the library is complete.
- **Let us not assume that there are users.** The next phase is called *The first months* for that reason.
- **Show what it can do.** The new home page opens with the side quests, and the ones still planned are in sight too.

What was sent back: the roadmap on the home page, more than once, until a phase opened under a finger and the planned steps were in it; the code under figures; and the kind of the post about speed.

The whole list:
"""

nbHumanDecisions 6

proc secondsOf(when0, job: string): float =
  if job in ci[when0]: ci[when0][job]["median"].getFloat else: 0
proc median(when0, job: string): string =
  if job in ci[when0]: $int(secondsOf(when0, job)) else: "–"
proc failedIn(job: string): int = ci["failed"].getElems.countIt(it["jobs"].getElems.anyIt(it.getStr == job))
const jobs = [("nim (library)", "Tests on Nim and JavaScript"), ("nim (variants)", "The same with what a program can add"), ("nim (backends)", "With other backends"),
              ("nim (memory)", "Under a memory checker"), ("nimony (library)", "Tests on Nimony"), ("nimony (variants)", "The same with what a program can add, and a GPU"),
              ("gpu (ubuntu-24.04)", "On a GPU played by Linux"), ("gpu (macos-15)", "On a Mac's GPU, and from Python"), ("browsers (chrome firefox)", "In Chrome and Firefox"),
              ("browsers (safari)", "In Safari"), ("stage", "A new repository from the stage"), ("pages", "Building the pages")]
var all, skipped: float
for (job, _) in jobs:
  all += secondsOf("last_twenty", job)
  if job notin ["stage", "pages"]: skipped += secondsOf("last_twenty", job)

nbText: &"""
## The checks

CI ran {ci["runs"].getInt} times in the phase. {ci["cancelled"].getInt} runs were cancelled by a newer push, and {ci["failed"].len} failed, all on pull requests, {failedIn("pages")} of them while building the pages. `main` never failed.

The middle time of twenty runs, in seconds (of eight, for the stage, which is new):

| Job | At the start | At the end |
| --- | ---: | ---: |
""" & (block:
  var t = ""
  for (job, said) in jobs: t.add &"| {said} | {median(\"first_twenty\", job)} | {median(\"last_twenty\", job)} |\n"
  t) & &"""

The Mac with a GPU became the slowest, because it now runs scikit-learn's tests on the GPU too. A push waits for it, seven to eight minutes.

**What changes now.** When a change touches nothing but the site, the jobs that test the library are skipped: it is the same library that was tested the time before. A claim, a post or a mended sentence then costs {int((all - skipped) / 60 + 0.5)} minutes of GitHub's machines and not {int(all / 60 + 0.5)}, and waits only for the pages. Any other change starts a few seconds later, after the question is asked.
Once a week everything runs, whatever changed.

## What changes in the rules

| What went badly | What changes |
| --- | --- |
| A wrong reason, given with confidence | A reason against the other way is tried before Pietro reads it: a small program that shows that it fails. Otherwise the reason says *not tried*. |
| Tests for changes they cannot see | CI skips them, as above. |
| A library nobody would have built | The pull request that raises the version runs the three workflows of the rehearsal. |
| Rules that nobody can read whole | A step of the next phase, [Shorter rules for agents](../../roadmap/): a file for what every step needs, and one for each kind of work. |

## The split into phases

The build-up ends with the release. It took seven phases, counting the research at the start, and the order changed once in an important way: Pietro asked to use the library before giving it linear algebra. What it took, in hours and in tokens, is told in [What narry took](../what-narry-took/), and how fast it became in [How fast is narry?](../how-fast-is-narry/).

| Phase | What it is |
| --- | --- |
| **7.** The first months | The first phase of the upkeep. It has {phase["next_phase"].len} steps that the complete library did not need, and none of them is a promise: what people say comes first. |

It has what a phase needs before it opens:

- **A goal.** People use narry and say what hurts, and that is mended.
- **A milestone, M8: names that stop changing.** Version 1.0, when people who did not make narry have written programs with it, and a program written for the last 0.x compiles unchanged.
- **A plan step**, [The plan for the first months](../../roadmap/), which waits on purpose. A plan written now would be about what we imagine.

Until then only two things have a reason to start: the guide for agents tried by newcomers, and the shorter rules.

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

- The [roadmap](../../roadmap/): the milestone is reached, and phase 7 has its own, a plan step, and the step for shorter rules.
- CI skips the library's tests when only the site changed, and the rehearsal tries the library for C.
- One new rule in the page [for agents](../../agents/), and the [side quests](../../side-quests/) have one less.
- Nothing in `src/`.

## Sources

- What the five systems said is read from GitHub's logs by `rehearsal.py`; the merges and the steps from git by `history.py`; the runs of CI by `ci.py`; the roadmap of the day by `phase.py` (all in the fold below).
- The numbers of speed are those of [How fast is narry?](../how-fast-is-narry/).
- The wrong reason is told in [The last names](../the-last-names/), and the helpers that knew too much in [A guide for agents](../a-guide-for-agents/).
"""

nbSave
