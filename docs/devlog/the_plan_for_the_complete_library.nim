## devlog: 26 Dec 2026 23:59 plan.10 | The plan for the complete library | The Python package already passes scikit-learn's own tests on five systems. What is left before the announcement, and what can wait until after it.
## kind: plan
import std/[json, os, strutils, strformat, tables, sequtils]
import nimib
import ../blocks

nbInit
nb.usePost()

let here = docsDir / "devlog" / "data" / "the_plan_for_the_complete_library"
let plan = parseFile(here / "plan.json")

var titles, kinds, state: Table[string, string]
for s in plan["steps"]:
  titles[s["id"].getStr] = s["title"].getStr
  kinds[s["id"].getStr] = s["kind"].getStr
  state[s["id"].getStr] = s["status"].getStr
for q in plan["quests"]: titles[q["id"].getStr] = q["title"].getStr

type System = object
  name: string
  built, kilobytes, learn, standard, alike, ours: int
  names: seq[string]
var systems: seq[System]
for (file, name) in {"Linux-x86_64": "Linux, Intel and AMD", "Linux-aarch64": "Linux, ARM", "Darwin-arm64": "Mac, Apple's chips", "Darwin-x86_64": "Mac, Intel",
                     "Windows-x86_64": "Windows, Intel and AMD"}:
  let d = parseFile(here / "systems" / file & ".json")
  let (standard, learn) = (d["standard"], d["sklearn"])
  doAssert learn["failed"].getInt == 0 and learn["error"].getInt == 0 and standard["error"].getInt == 0
  systems.add System(name: name, built: d["seconds_to_build"].getInt, kilobytes: d["kilobytes"].getInt, learn: learn["passed"].getInt,
                     standard: standard["passed"].getInt, alike: standard["numpy_too"].getInt, ours: standard["ours"].len, names: standard["ours"].mapIt(it.getStr))
doAssert systems.allIt(it.learn == systems[0].learn)
let dlpack = systems[0].names.countIt("dlpack" in it)
doAssert systems.allIt(it.names.countIt("dlpack" in it) == dlpack and it.names.countIt("pinv" in it) == 1)

let order = plan["order"].getElems
proc todo(stretch: JsonNode): seq[string] =
  for id in stretch["steps"]:
    if state[id.getStr] == "planned": result.add id.getStr
var before = 0
for stretch in order[0 ..< ^1]: before += todo(stretch).len
let after = todo(order[^1]).len

nbText: &"""
narry is an array library for Nim, with the functions of the [Array API standard](../the-array-api-standard/). This is the last phase before it is announced: one release of the whole library, for Nim and for Python. A plan is the first step of every phase, and this one had a surprise. The part that looked largest, a package for Python, is nearly there.

## In short

- **The Python package works.** With every function narry has today, a try-out of it passes all {systems[0].learn} of scikit-learn's own tests for other libraries' arrays, on Linux, on a Mac and on Windows.
- **What the standard's tests still find is small**: DLPack, by which libraries lend each other memory, one tolerance, and a few corners of complex numbers.
- **The phase had collected too many steps.** We propose {before} before the announcement, and {after} after it. Pietro chose three more the next day, so {before + 3} come before it and {after - 3} after.
- **For Pietro**: three questions [near the end](#what-waits-for-pietro), with his answers.

## What the phase is for

The milestone on the roadmap, M7, is one version that installs from Nim's list of packages and from Python's, runs the examples of the user guide, and passes scikit-learn's tests. Beside it, an article tells what the whole experiment took. And what we learned is in a form that the next library can start from.

Pietro has added to it since:

- **One release for Nim and Python**, not one after the other.
- **A home page that turns to its users**: what narry does, before how it was made.
- **The build-up, replayed**: a page where you move through time and see the library fill in.
- **The announcement comes when everything is ready**, and not before.

These four are fixed here. The question is what *everything* means.

## Is the Python package far away?

Python programs that work with arrays mostly expect NumPy's. Some, like scikit-learn, also take arrays from another library, if it has the functions of that standard. A [first try](../narry-for-python/) packed narry for such programs: the library in Nim, compiled to a
file that Python loads, and a thin layer in Python with the standard's names, which calls it through `ctypes`. narry does the arithmetic, on the processor. The linear algebra was missing then. [It came later](../a-pca-and-a-line/), and the Fourier transforms after it.

We added those last 14 functions to the layer, in 74 lines, and gave the package to two suites of tests that are not ours:

- **scikit-learn's own tests** for arrays of other libraries: do its models learn on narry's arrays?
- **The standard's own tests**, [array-api-tests](https://github.com/data-apis/array-api-tests): do narry's functions answer as the standard says?

Both ran on five systems: Linux on an Intel processor, where we work, and four others on machines that GitHub lends.
"""

block:
  var t = "| System | scikit-learn's tests | The standard's tests | Fail with NumPy too | Fail only with narry | Size of the library's file |\n| --- | ---: | ---: | ---: | ---: | ---: |\n"
  for s in systems:
    t.add &"| {s.name} | all {s.learn} | {insertSep($s.standard, ',')} pass | {s.alike} | {s.ours} | {s.kilobytes.float / 1000:.1f} MB |\n"
  nbText: t

nbText: &"""
The column to read is *Fail only with narry*. The tests that fail with NumPy too are mostly about dividing infinity with `//`, where NumPy and the standard disagree and [narry follows NumPy](../../decisions/).

Of ours, {dlpack} on every system are about one thing, **DLPack**. It is how two libraries lend each other an array without copying it: one says where the numbers lie, and the other reads them there. PyTorch and NumPy speak it, and narry does not yet. One more is about `pinv`, the pseudo-inverse. It can take a stack of tables, and the standard allows a tolerance for each of them, where narry
takes one number for all. The rest are corners: the sign of a NaN, `tanh` or `acosh` of a complex number with an infinity or a NaN in it, and `expm1` of a complex zero.

The count of those corners differs from system to system, though narry's answers do not: its formulas for complex numbers are its own. It is NumPy that changes. It asks the C library of each system, so on each system it fails in other corners, and a corner where NumPy fails too is not counted under *Fail only with narry*. The draw of the examples plays a part too: the tests pick their numbers at random. The next step, [The last names](../the-last-names/), corrects the corners where narry is wrong.
"""

nbNote("""
Windows was the only one that did not work at once. The library was built, and Python said that it could not load it, and no more. It was looking for files of the C compiler that nobody who installs a package has. With Nim's option `--passL:-static` they are inside the library. A user would have found that before us.
""", nkWarning, "What only a trial finds")

nbText: """
What the trial does not say: whether the package is fast, how it installs, or what happens when several threads use it at once. There is a kind of Python without the global lock, where threads really run at once. There, four threads that call narry together crash the program, as we saw in the [first try](../narry-for-python/). The first release will have to say so, or mend it: the step *The Python package* has it on its list.

## The order

We have put the steps before the announcement in five stretches. The steps of a stretch can run at the same time, and the side quests beside them. A side quest is a playful project, or a question to look into, and a stretch does not wait for its side quests. Of the ones below, *The record beside the array* is about who first wrote down an array's shape next to its numbers, and *Sums that do not forget* about the digits that a long sum loses.
"""

block:
  var t = "| Stretch | Steps | Beside them |\n| --- | --- | --- |\n"
  for i, stretch in order[0 ..< ^1]:
    let quests = stretch["side"].mapIt(titles[it.getStr])
    t.add "| **" & $(i + 1) & ". " & stretch["title"].getStr & "** | " & todo(stretch).mapIt(titles[it] & " (" & kinds[it] & ")").join("; ") & " | " & quests.join("; ") & " |\n"
  nbText: t

nbMermaid("""
flowchart TD
  names["last names"] --> package["package"]
  package --> release["release"]
  replay["replay"] --> home["home page"]
  effort["effort"] --> stage["stage"]
  release --> m7["milestone"]
  home --> m7
  stage --> m7
  m7 --> say["announcement"]
""", "**What waits for what.** Three chains of steps, and none waits for another: the files of the release, from the last names to the release; the pages, from the replay to the home page; and what was learned, from the article on the effort to the stage. They meet at the milestone. Not drawn: the tests in browsers, the ready-made libraries and the guide for agents, which wait for no other step of the phase.")

nbText: """
**1. The last names.** DLPack, the tolerance, the corners, and one thing scikit-learn asked for. When a table has no inverse, it wants to catch that error and go another way. narry has a single type of error, and only the words of its message say what went wrong, so the try-out reads the words. A user should not have to.

**2. The files of a release.** The package, with a file for each system. The library ready to download for whoever builds a Nim program and does not want to compile the loops each time. And the tests in Chrome, Firefox and Safari: we say that narry runs in a browser, and most of its tests for JavaScript run in Node.

**3. A reader who has never seen narry.** So far the site was for people who follow the work. A person who wants an array needs another first page, and so does a coding agent asked to use one.

**4. What was learned.** The article on the effort, and the stage. By *stage* we mean the rules, the tools and the site that this repository stands on. The libraries planned after narry could start from them on their first day: algy, for algorithms, after SciPy, and learny, for models that learn, after scikit-learn.

**5. Everything ready.** A rehearsal of the release in empty folders, then the release, then the milestone. The announcement is a post that is written and not yet published, with [a snow globe](../what-happens-in-a-snow-globe/) in it for the reader to shake.
"""

nbText: &"""
## What could wait

Sixteen steps had gathered in this phase, moved here from the ones before because it was the last. A side quest of this evening, [the game of life on a GPU](../the-game-of-life-on-a-gpu/), found two more things to make faster. With the five that this plan adds, that makes {before + after}. Of each we asked: **does somebody who installs narry on the first day miss it?** These are the {after} that could wait:

| Step | What it would give | Missed on the first day? |
| --- | --- | --- |
| {titles["python-doors"]} | Which way suits which library; asked by Pietro | No: we have chosen how Python calls narry, and it works |
| {titles["random-new"]} | NumPy's generator for new code | A little: the older one is there, and is the one scikit-learn takes |
| {titles["all-forms"]} | Forms of a function that SciPy has and the standard lacks, such as `eigh` with two tables, and the LU decomposition | No: they come with the first model that calls them |
| {titles["every-number"]} | Your own function, over a whole array, at full speed | A little: today it is a loop or a formula |
| {titles["largest-on-a-mac"]} | `max` and `min` are 5 to 9 times slower than NumPy's on a Mac | Perhaps: it is the first thing somebody times |
| {titles["wide-elsewhere"]} | Faster products of large matrices on a Mac and on Nimony, the new Nim compiler | Perhaps, for the same reason |
| {titles["page-memory"]} | Faster GPU programs in a page, because arrays use the same memory again | No |
| {titles["roll-in-a-kernel"]} | Faster formulas that shift an array (`roll`): the shift and the rest of the formula become one program on the GPU, a kernel | No |
| {titles["loops-in-webassembly"]} | Faster products and sorts in a page | No |
| {titles["only-needed-loops"]} | Smaller programs, for small devices | No |
| {titles["site-search"]} | Find a name by typing | A little |
| {titles["markdown-pages"]} | Pages to copy into a chat with an agent | No: the user guide and the Reference have it |

None is dropped. After the announcement comes the **upkeep**, the second part of a project: people use the library, say what hurts, and that decides what is next better than we can today.

### Three sizes

"""

nbText: &"""
| | Before the announcement | For it | Against it |
| --- | ---: | --- | --- |
| **A. Small** (we suggest this) | {before} steps | Every step is one the release or a promise needs | Somebody will time `max` on a Mac |
| **B. Small, and quick on a Mac** | {before + 2} steps | The first benchmark on a Mac is a kinder one | Two steps on speed, and those have been the hardest to foresee |
| **C. All of it** | {before + after} steps | Nothing left open | The announcement moves away, and most of it is for nobody in particular |

For A, the page [Benchmark](../../benchmark/) says already what is slow and why. That is an honest answer until the two steps on speed are done.

Until Pietro answers, nothing moves. The first three stretches are the same in all three.

## What can go wrong

- **A package that works here and not there.** A file for Linux has to be built against an old version of the system's C library, or it will not load on older systems. The [first try](../narry-for-python/) built such files and could not run them all. The rehearsal installs each in an empty folder on its own system.
- **The tool that builds the package.** Pietro would like nimlang, by which `uv add` brings Nim along. Its latest version, 0.0.3, brings Nim 2.2.6, and narry needs 2.4. If that has not changed when the step starts, GitHub's machines build each file with plain Nim, as in this trial.
- **A stage cleaned too early.** To make the stage we take out what is only narry's, and with one project to look at we can guess wrong about what that is. The stage step ends when a second repository has been made with it, and not before.
- **A home page about us.** We know how it was made and find that interesting. The test is a reader who does not.

## What waits for Pietro
"""

nbNote("""
**1. How large is the phase?** A, B or C, in [Three sizes](#three-sizes). We suggest A.

**Pietro's answer**, 27 December 2026: B, after a first answer of A the same morning. He also wants a function of your own over a whole array in the library, so phase 6 has 14 steps. The other nine are now in [phase 7, the first months](../../roadmap/#phase-8-the-first-months).
""", nkQuestion, "The size of the phase")

nbNote("""
**2. Which number has the complete release?** We suggest **0.3.0**, and to keep **1.0** for the end of the first months with users, in which what one types can still change. Then the number 1.0 itself says when those months are over.

The other way: 1.0 now, because the standard is complete. Then a change of a name after it needs a 2.0.

**Pietro's answer**, 27 December 2026: yes, 0.3.0. It is in the step for [the release](../../roadmap/#phase-6-the-complete-library-for-nim-and-for-python).
""", nkQuestion, "The version")

nbNote("""
**3. An account on PyPI**, Python's list of packages, where narry will be published. The name `narry` is free there today, as are `algy` and `learny`. Only the person who has the account can take it, and nothing is needed before the package is ready.

**Pietro's answer**, 27 December 2026: he has an account.
""", nkQuestion, "The name in Python's list")

nbText: """
Whether narry moves to SciNim, the organization of Nim's scientific libraries, is open too. It stops nothing here, and a move changes links, so we would ask again after the first months.

## What this changes for narry

- Phase 6 has its steps and its order on the [roadmap](../../roadmap/). Five steps are new: the last names, the release, the article on the effort, the stage and the milestone.
- The step for the Python package no longer plans to borrow linear algebra from NumPy, and says what Windows needs.
- Nothing in `src/`.

## Sources

- The trial is in the fold below: `door.nim` and `fourier.py` complete the package of the two earlier posts, `everywhere.sh` runs the two suites, `trial.yml` ran it on GitHub's machines, and `systems/` holds what came out. All on 26 December 2026.
- [scikit-learn](https://scikit-learn.org) 1.10.0, whose tests for arrays of other libraries were run on narry alone, with NumPy 2.5.5, SciPy 1.18.1 and Python 3.13.
- [array-api-tests](https://github.com/data-apis/array-api-tests) at commit a25c14f, with 20 examples for each test. The default is more examples. They are drawn at random from a fixed seed, so more examples, or another seed, can find a corner that these missed.
- [PyPI](https://pypi.org) was asked for the names and for nimlang's version on the same day.
- [DLPack](https://dmlc.github.io/dlpack/latest/) is described in the [standard](https://data-apis.org/array-api/latest/design_topics/data_interchange.html). That PyTorch speaks it is general knowledge, not checked here.
- The times on a Mac are from [The slow loops, one reason each](../the-slow-loops/) and the page [Benchmark](../../benchmark/).
"""

nbSave
