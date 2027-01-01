## devlog: 31 Dec 2026 06:00 plan.12 | Milestone M8: a release that polishes | In the three days after 0.3.0 we worked mostly on the site, the checks and the tools. What came of it, what release 0.3.1 has for somebody who uses narry, and what we would do otherwise.
## kind: plan
import std/[json, os, sequtils, strformat, strutils]
import nimib
import ../blocks
import ../site
from ../../tools/humandecisions import readDecisions, count, dwHanded, dwOwn, dwChose, dwOk

nbInit
nb.usePost()

let here = docsDir / "devlog" / "data" / "milestone_eight"
let phase = parseFile(here / "phase.json")
let rehearsal = parseFile(here / "rehearsal.json")
let steps = phase["steps"].getElems
let open = steps.filterIt(it["status"].getStr != "done")
const released = "2026-12-31 05:48"   # 0.3.1; the phase went on after it, and its later decisions are not in this post
let decisions = readDecisions().filterIt(it.at <= released)
let (own, ok) = (decisions.count(phase = 7, weight = dwOwn) + decisions.count(phase = 7, weight = dwChose), decisions.count(phase = 7, weight = dwOk))
const systems = [("linux-x86_64", "Linux, Intel"), ("linux-aarch64", "Linux, ARM"), ("macos-arm64", "Mac, Apple"),
                 ("macos-x86_64", "Mac, Intel"), ("windows-x86_64", "Windows")]
for (id, _) in systems:
  let s = rehearsal["systems"][id]
  for kind in ["nim", "python", "library"]: doAssert s[kind]["ended"].getStr == "success", id & " " & kind
  doAssert s["python"]["only_with_narry"].getInt == 0
let examples = rehearsal["systems"]["linux-x86_64"]["nim"]["examples"][0].getInt
let learn = rehearsal["systems"]["linux-x86_64"]["python"]["learn"][0].getInt

nbNote(&"""
- **The milestone is reached.** narry is an array library for Nim and Python that follows NumPy. Its next release, 0.3.1, was installed on five systems that had no copy of it, for Nim and for Python, and gives NumPy's numbers there. A search for errors of memory found none.
- **For somebody who uses narry the release is small**: a tidier drawing of several arrays, less time, on average, for programs that use Arraymancer, Nim's best known array library, inside narry, and a new version of Nimony, the new Nim compiler. No name of a function changes.
- **Most of the work was not on the library.** Of the {phase["commits"].getInt} changes since 0.3.0, {phase["library"].getInt} touched its code in Nim. The others are about the site, the automatic checks, our tools, and the announcement on the Nim forum.
- **The phase had no plan.** We divide the work into phases, and a phase usually opens with a post that plans it. This one did not. Pietro directs this project, and AI agents write the code and the posts. He asked for one thing after another while he looked at the site, and gave the phase its name, *A bit of polish*, when most of it was done.
""", nkDone, "In short")

nbText: &"""
## The milestone

**M8 · A release that polishes.** Three things have to be true of version 0.3.1: it installs in a clean project, for Nim and for Python; all the tests pass on Nim 2, on Nimony 6.0.0 and in a browser; and lengi finds no memory that is lost, or used after it was freed. [lengi](https://github.com/MojzisekJan/lengi) is a tool that runs a program and watches every piece of memory it asks for ([how it works](../a-memory-checker/)).

For the first of the three, we tried the release as we did before 0.3.0: on GitHub's hosted machines, which start each run from a clean system, so a copy of narry left from before cannot hide a missing file. On each system, three things are tried:

- The Nim package is installed, and runs the {examples} examples of the user guide.
- The Python package is installed, and runs our own tests. Then it runs the {learn} tests in which scikit-learn, the machine learning library, works with arrays that are not NumPy's.
- A C program uses narry as a file of compiled code, which comes with each release.

[The post on the milestone before](../milestone-seven/#the-rehearsal) says more about each. All of it passed. The table shows how many examples and how many of scikit-learn's tests passed on each system:

| System | Nim: examples | scikit-learn's tests | The library for C |
| --- | ---: | ---: | --- |
""" & (block:
  var t = ""
  for (id, name) in systems:
    let s = rehearsal["systems"][id]
    t.add &"| {name} | {s[\"nim\"][\"examples\"][0].getInt} | {s[\"python\"][\"learn\"][0].getInt} | works |\n"
  t) & """

For the second, the pull request that raises the version runs our tests on Nim 2, on Nimony 6.0.0, and in Chrome, Firefox and Safari. They passed.

For the third, lengi ran the 46 test files of the library with Nim 2, and a program that uses the library for C. It found no error. On Nimony 6.0.0 it ran 38 of the 46, and found none either. The other eight write a number with a decimal point as text. Nimony 6.0.0 does this with a few lines of C, and the version of lengi that we use cannot run them. We ran these eight on the version of Nimony that we used before, with the same code of narry, and lengi found no error there.

What is new in the release, with a picture, is in [the post on 0.3](../narry-0-3/).

## What the phase built

The roadmap divides a phase into steps, and each step is one task. These are the steps of this phase, without this post and the release itself:

"""

block:
  let lines = {
    "arraymancer-and-numpy": "Fourteen programs that use Arraymancer inside narry took, on average, 1.6 times NumPy's time on one core. A part of that was the fault of our own code, which copied arrays for no reason and used a slow loop. Both are corrected, and the programs now take 1.3 times NumPy's time.",
    "fast-ci": "A pull request waited eight minutes for its automatic checks at the end of the phase before. The post says where the time went, and how the wait was cut without dropping a check.",
    "effort-page": "The page [Effort](../../effort/): the tokens that the agents used and the hours that Pietro gave, release by release.",
    "weight-page": "The page [Weight](../../weight/): how much somebody downloads to use narry. Who installs it with nimble, Nim's package manager, downloads the whole repository, and most of that is this site and the answers of NumPy that our tests compare with.",
    "look-page": "The page [The look](../../look/) shows every piece the site is made of, and the sliders of all the figures now come from one file.",
    "forum-announcement": "Films, pictures and facts for the announcement on the Nim forum. Pietro writes the announcement.",
    "every-quest-in-the-hero": "Every side quest, a small project made with narry for fun, has a square at the top of the [home page](../../), and 32 of the 42 can move, a few at a time.",
    "talk-review": "A reader can press the button Talk and say aloud what they think while they read a page. The page writes down their words, and what they pointed at.",
    "which-tools-in-nim": "Eight of our tools were in Python only because it was convenient. Now there is a rule for the next one: a tool is in Nim, unless it needs something that Nim cannot reach.",
    "tools-to-nim": "The first four of those eight are written in Nim now.",
    "films-elsewhere": "One post had brought 18 MB of films, GIFs and pictures, which nimble would have downloaded from the next release on. Films and GIFs are now in a repository of their own.",
    "clear-posts": "Agents that did not do the work rewrite the posts, so that somebody who did not follow the work understands every sentence. All the published posts go through it, a few at a time.",
    "nimony-6": "narry is tested on the first stable release of Nimony, and needed no change for it. With this Nimony, narry can be built without a C compiler, because Nimony can write the machine code by itself.",
    "architecture-views": "C4, a way to draw a program at four levels of detail, suits the project around narry and not the library. For the library, a list of its parts that a program compares with the code works better. A page with that list waits in the next phase."}
  var t = "| Step | What came of it |\n| --- | --- |\n"
  for s in steps:
    let said = lines.filterIt(it[0] == s["id"].getStr)
    doAssert said.len == 1, "no line for " & s["id"].getStr
    let title = if s["post"].getStr.len > 0: &"[{s[\"title\"].getStr}](../{s[\"post\"].getStr}/)" else: s["title"].getStr
    t.add &"| {title}{(if s[\"status\"].getStr != \"done\": \" (under way)\" else: \"\")} | {said[0][1]} |\n"
  nbText: t & &"""

{open.len} of the {steps.len} steps are still under way. The release does not need them, so it does not wait: {open.mapIt("*" & it["title"].getStr & "*").join(", ")}.

No side quest was made in this phase.

## Looking back

### What went well

- **Pietro used the site, and much of what he noticed was corrected within hours.** He saw that the signs between the arrays of a drawing, such as a plus, stood too low, and that the home page had lost its list of contents. He asked why the checks of a pull request took eight minutes. Each of these was corrected the same day.
- **A question about speed found our own mistake.** Pietro asked why narry with Arraymancer was slower than NumPy, when Arraymancer is known to be fast. Most of the time was spent in our own code and not in Arraymancer's. So our home page, which showed that time under Arraymancer's name, had been unfair to it.
- **Numbers that we had never looked at now have a page.** We did not know that nimble downloads 25 MB to install the 1.2 MB of narry, until we measured it.

### What went badly

- **The posts were not clear to readers.** Pietro marked sentence after sentence that sounded good and did not say what had happened. We had not noticed, because the agent that did the work also wrote the post, and knew what each short sentence stood for. Now an agent that knows nothing of the work reads each new post before it is published, and another one checks its facts.
- **18 MB of films, GIFs and pictures went into the repository.** They came in with one post. A check already stopped files over 1 MB, unless a list gives a reason for them, and the post had added its large files to that list. Git keeps every file that was ever committed, so after deleting the films a copy of the repository would still have downloaded them. So we also replaced that commit, and the two after it, on the main branch. We do not want to do that again, because whoever has a copy with the old commits must start from a new one. The check now refuses films and GIFs of any size.
- **The README still said 0.2 after 0.3.0 was out.** It is the first thing that somebody sees on GitHub, and no rule said to read it at a release. Now one does, and a check compares its version and its example with the library.
- **The phase was put together afterwards.** Its steps were first filed under *The first months*, the phase that is meant for what people ask for once they try narry. So the roadmap said that *The first months* had begun, when nobody had asked for anything yet.

### The human decisions

"""

nbText: &"""
The record of the phase has {own + ok} decisions of Pietro's: {own} in his own words, and {ok} where he accepted what we recommended. Most are about what a reader sees: the home page, the drawings, the review of a page, the words of the posts. Three wishes of his stand out:

- **Say it so that a stranger understands it.** This is behind the changes to the posts, to the lines of the changelog and to the texts of the home page.
- **Keep what a reader needs on a page that is kept up to date.** Effort, Weight, Ideas, The look and the Changelog are pages of this kind.
- **Be fair to others.** Our pages now show a time under Arraymancer's name only for the programs in which its own code does nearly all the work. This wish is not in the record, but in a note in the source of the home page.

The list below has the short notes of our record, one for each decision. What each was about is on the page [Human decisions](../../human-decisions/). *A bit of polish* is phase 7. *Operetta* is Pietro's name for what his projects with agents share, and *tabelline* and *nimib* are two libraries that this site is made with.
"""

nbHumanDecisions(7, released)

nbText: &"""
## What changes in the rules

| What went badly | What changes |
| --- | --- |
| The posts were not clear | Every new post is rewritten, checked and read by new agents before it is published (already a rule). |
| Films in the repository | Films go to a repository of their own, and a check refuses them here (already a rule). |
| The README was behind | It is read whole at every release (already a rule). |
| A phase put together afterwards | After a release, the small things that come up go into a phase of their own from the first day, which ends with a patch release, a small one such as 0.3.1. That phase needs no plan. |

## The split into phases

| Phase | What it is |
| --- | --- |
| **8.** The first months | {phase["next_phase"].len} steps that wait, and what people ask for. The milestone at its end is version 1.0, after which the names stop changing. |

*A bit of polish* went on after this release, under the name *Polish, better prose and easier feedback*, with the announcement on the Nim forum and what came up beside it: the [roadmap](../../roadmap/#phase-7-a-bit-of-polish) has the steps.

Phase 8 has a goal, a milestone, M9, and a step that plans it. The plan waits on purpose until people have tried narry for some weeks. Until *A bit of polish* got its name and became phase 7, *The first months* was phase 7 and version 1.0 was milestone M8. The posts written before 30 December 2026 use those older numbers.

## What this changes for narry

- Version 0.3.1 can be released.
- The [roadmap](../../roadmap/#phase-7-a-bit-of-polish) has this phase, and the page [for agents](../../agents/) a rule on the time after a release.

## Sources

- What the five systems said is read from GitHub's logs by `rehearsal.py`, and the roadmap and the number of changes by `phase.py` (both in the fold below).
- The sizes: the page [Weight](../../weight/). The minutes of the checks: [Why the checks took ten minutes](../why-the-checks-took-ten-minutes/).
"""

nbSave
