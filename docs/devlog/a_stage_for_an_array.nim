## devlog: 23 Dec 2026 A tool.1 | A stage for an array | Where narry starts: two compilers checked on every change, the shape borrowed from nimaki, and a look called Abaco.
## kind: tooling
import std/[strutils, strformat, json, os]
import nimib
import tabelline, tabelline/nimib
import ../blocks, ../site

nbInit
nb.usePost()

let roadmap = parseFile(docsDir / "devlog" / "data" / "a_stage_for_an_array" / "roadmap_that_day.json")["phases"]
let measured = parseFile(docsDir / "devlog" / "data" / "a_stage_for_an_array" / "measured.json")
let buildSeconds = measured["nimony_build_seconds"].getInt
const pinThatDay = """
# What narry is measured against. Every page shows it in its footer (docs/blocks.nim), the
# setup script builds the Nimony named here, and CI uses the same versions.
# The Array API standard says which functions exist; NumPy says which values they return.
ARRAY_API=2025.12
NUMPY=2.5.5
NIM=2.4.4
NIMONY=26f2211905e14a2dd85bf632e31a509c88907201
NIMONY_DATE=23 December 2026
"""   # reference/PIN on 23 December 2026 (commit 8e83ebe): the file has moved on since
var beads: seq[(string, Status)]
for p in roadmap:
  for s in p["steps"]: beads.add (s["id"].getStr, toStatus(s["status"].getStr))

nbText: &"""
Pietro, the author of narry, wants to know how much of SciPy and scikit-learn can be written in Nim. Both stand on
NumPy's array, so the experiment starts there: one array library that compiles on Nim 2.4 and on
[Nimony](https://github.com/nim-lang/nimony), the new Nim compiler. It will take many steps and
many sessions: agents, copies of Claude, write the code and the pages, and Pietro decides and reviews, from a phone. Before the first array, the work needs a place to happen.
This post is about that place, which we call the stage:
a repository with tests on both compilers, a website and working rules, and no array in it yet. So narry does nothing in this post. What runs is a small test, which stands in for the library, and the program that builds these pages.

Nim has libraries for arrays already, and one of the next steps is to study them. There are two reasons to write another. In Python, parts of SciPy and scikit-learn are written against a shared description of an array, the
[Array API standard](https://data-apis.org/array-api/latest/), so they can run on other arrays than NumPy's; Nim's scientific libraries could share one in the same way. And a library written today for Nim 2 alone would have to be rewritten soon for Nimony.

## The findings, first

- **Both compilers run the tests from the first commit.** A small program in the style the
  library will be written in (a concept, a generic over it, a type that satisfies it, all explained below) compiles
  and runs on Nim 2.4.4 and on Nimony at commit `26f2211`. CI runs it on both for every
  change.
- **What narry is measured against is written in one file**, `reference/PIN`, which we call the pin: the version of the Array API standard, of NumPy, of
  Nim, and the commit of Nimony. Every page shows it in its footer.
- **The shape is that of nimaki**, Pietro's port to Nim of Pele, a program that draws diagrams: working rules for agents, a
  setup script, pages built by CI, a devlog, decision records, a roadmap where each step has an owner, and the review
  mode, with which a reader selects text on a page and comments on it. Almost everything was copied and renamed.
- **Three things are new**: a second compiler in the setup and in CI, a reference made of a
  standard (which functions exist) and a library (NumPy, which values they return), where nimaki is compared with Pele alone, and a look called Abaco.
- **Nimony takes about {(buildSeconds + 30) div 60} minutes to build** from source on {measured["cores"].getInt} cores.
  CI keeps the built compiler in a cache, so only a new pin pays for it.

## Operetta, and which parts were picked

Pietro's projects made with an AI agent share a way of working that he sketched and named
*Operetta*, in the second part of
[A month of building with Claude](https://pietroppeter.github.io/claude-artifacts/a-month-with-claude/).
It is a list of parts, not a tool. A project starts with a few, and adds others when it reaches the stage that needs them. For each stage the list names a sign that it is time: for the
benchmarks, that there is code that computes. It has no repository of its own yet, so the parts were taken from
[nimaki](https://github.com/pietroppeter/nimaki), the newest project that has them all
([decision 0005](../../decisions/#0005-the-setup-is-nimaki-s-taken-part-by-part)).

| Part | From nimaki | What changed for narry |
| --- | --- | --- |
| `AGENTS.md`, also a page | the working rules that the agents follow, nearly as they were | a section on writing for two compilers; no port map, nimaki's list of which file is a port of which |
| `tools/setup.sh` | installs Nim (a nightly build), PCRE and the libraries of the pages, at the commits of `deps.lock` | builds the pinned Nimony too; Nim 2.4 instead of 2.2 |
| `reference/PIN` | Pele's version and commit | the standard, NumPy, Nim and Nimony |
| Pages built by CI | `docs/all.nim`, a check of the links, and one that no page holds HTML or colours of its own | a job per compiler for the tests |
| Devlog, with a letter for each post of a day | unchanged | a post about writing code is of kind `build`, not `port` |
| Roadmap with owners | unchanged | |
| Decision records | the format | eight new records |
| Blocks and theme | the blocks | a new look; the diagram blocks left out |
| Review mode | unchanged; nimaki had it from tabelline, a library of Pietro's that makes tables | |

Left for later, each when its sign shows: a *referee*, the tool that compares narry's values with NumPy's, and a coverage map,
the page that lists the functions of the standard and which ones narry has (both in the next step),
benchmarks (with the first backend, the code that computes), a Python package, and skills, which are instructions for the agents that will use narry.
"""

nbNote """
tabelline, and nanuq, Pietro's library for data frames, write every behaviour as a requirement
with an example that runs, in the format of OpenSpec. Pietro chose not to start with OpenSpec here: the Array
API standard already says what most functions must do
([decision 0004](../../decisions/#0004-the-array-api-standard-says-what-exists-numpy-says-the-values-no-openspec-for-now)).
""", nkInfo, "Why no specs of our own"

nbText: """
## The pin

A library measured against moving things needs fixed versions to be right about. The pin is one
small file that the setup script, CI and the footer of every page read. This is what it said on the day of this post, printed by a few lines of Nim (`pinThatDay` is the text of the file):
"""

nbCode:
  for line in pinThatDay.splitLines:
    if line.len > 0 and not line.startsWith("#"): echo line

nbText: """
The standard says which functions an array library has: their names, arguments and rules. NumPy
says which values they return, because NumPy's values are what SciPy and scikit-learn's own tests
expect. The Nimony commit is the one used by an earlier experiment, in a project called Nim Go Wild, where one source was first compiled by both compilers. It was still the newest on
the day of this post.

## Two compilers

Nim has two compilers today. Nim 2 is the one everybody uses. Nimony is a new implementation,
still changing every day, with its own standard library. Nim 2 is here to stay, and scientific Nim needs an array that the users of both can share. Writing for
both also helps us: Nimony checks the body of generic code before anybody uses it, so it finds mistakes earlier, and what differs between the two is found while the library is small. So narry is written for both from the first line
([decision 0002](../../decisions/#0002-one-library-for-nim-2-4-and-nimony-generic-over-concepts)).

This is the test that keeps that true. A *concept* says what a type must be able to do: here,
be added to itself. A *generic* proc works for every type that satisfies the concept. Below, `Addable` is the concept, `twice` is
the generic proc, and `Pair` is a type of our own that satisfies the concept. `Self` stands for the type that is asked about. The program prints nothing: an `assert` that is false would stop it.
"""

nbText: "```nim\n" & readFile(repoDir / "tests" / "test_two_compilers.nim").strip & "\n```"

nbText: """
The page is built by Nim 2, so it cannot run Nimony here. CI does. While this stage was in
review, Pietro added a third way: the reference implementation, the plain backend that comes with narry, must also run on Nim's JavaScript
backend, so that an array can live in a web page
([decision 0008](../../decisions/#0008-the-reference-implementation-also-runs-on-nim-s-javascript-backend)).
So CI runs the tests three ways:

```sh
nim r tests/all.nim                 # on Nim, through C
sh tools/nimonytest.sh              # on Nimony
nim js -d:nodejs -r tests/all.nim   # on Nim, through JavaScript, which Node runs
```
"""

nbNote """
Writing this small stage already found two differences. `echo` lives in `std/syncio` on Nimony
and in `system` on Nim 2. And Nimony reads neither `config.nims` nor `nim.cfg`, and rejects the
pragma `{.warning[UnusedImport]: off.}` with *unsupported pragma*: so paths go on its command
line, and warnings are switched off for Nim 2 in a `config.nims`. Both are now in
[the rules](../../agents/#writing-for-two-compilers), where the list will grow.
""", nkNim, "What differed already"

nbNote &"""
Checked on 23 December 2026: the tests pass on Nim {measured["nim"].getStr} and on Nimony
{measured["nimony_version"].getStr} at the pinned commit, in the sandbox where this was written.
The earlier experiment used Nim 2.4.2; this stage uses 2.4.4, the version installed here. Not
checked: macOS and Windows, and Nim's own `devel` branch.
""", nkDone, "What was checked"

nbText: &"""
## The roadmap

The roadmap has {beads.len} steps in {roadmap.len} phases. Each bead is a step:
"""

nbPipeline beads

nbText: """
Phase 0 is this stage, the referee, a home on this site for [An array for scientific Nim](https://pietroppeter.github.io/claude-artifacts/nim-array-api/), the page
where the idea was first worked out, an article that iterates on the look, and three pieces of research
Pietro asked for: the state of arrays and tensors in Nim and the people behind them, the Array
API standard and its history, and how other languages do arrays. Phase 1 is the first part of the plan that Pietro brought from Nim Go Wild. It aims at the smallest array that a real
program of scikit-learn's can stand on, and the one chosen is the logistic regression, which learns from examples to tell two or more classes apart: concepts, a CPU backend, about thirty functions, NumPy's
random numbers bit for bit, and the backend as a static library (the default) or compiled
from source. A thread, one session of work with an agent, claims a step by
writing its name as the step's owner before it starts. The [roadmap](../../roadmap/) has the
detail.

Beside the phases there are [side quests](../../side-quests/): now and then a thread uses what
is built for something playful, or looks into the history of arrays. They have a page of their
own, with guidelines and the planned ones. Both will change as the work goes.

## Abaco, the look

Every project of Pietro's has a look of its own. This one is called **Abaco**, abacus in
Italian: beads on rods in a wooden frame, the oldest array there is. A rod is an axis and a bead
is an element.

- Paper is boxwood and ink is walnut.
- Peony pink is the reference: what the standard says and what NumPy does, and the step being
  built now.
- Indigo is narry: Nim, Nimony, links.
- Brass warns, and jade says done.

Three beads on a rod mark a heading, a rod with beads is a rule, and a step of the roadmap is a
bead. The button at the top switches between light and dark. The fonts are the ones nimaki
uses; only the colours and the marks are new.

The rest of this section shows every part a page can be made of, each with an example. The pages are written in Nim with nimib, a library that turns a program into a page, and names such as `nbSvg` and `nkInfo` below are what one types in such a program. Pietro asked for all these examples when he
reviewed this post, to see all of the look in one place.
"""

nbNote """
On 24 December 2026 Pietro chose another look, **Tessere**, among the four of the post
[The look, iterated](../the-look-iterated/). This page is drawn in it now: where this post
says beads, there are tiles; where it says peony pink, there is purple; where it says indigo,
there is blue. Abaco is still shown, as it was, in that post.
""", nkInfo, "Since then"

nbText: """
### The six colours

Every colour of the site is one of six values per mode, called *tokens*, or a mix of them made by the browser.
This table is built from the values of the look, so it shows what the pages really used:
"""

block:
  type Row = object
    token, light, dark, role: string
  # Abaco's own values, kept with the post that compared the looks (the theme has Tessere's now)
  let abaco = readLooks(readFile(currentSourcePath().parentDir / "data" / "the_look_iterated" / "looks.json"))[0]
  let (light, dark) = (abaco.light, abaco.dark)
  let rows = @[
    Row(token: "paper", light: light.paper, dark: dark.paper, role: "boxwood: the page"),
    Row(token: "ink", light: light.ink, dark: dark.ink, role: "walnut: text, and the frame of the mark"),
    Row(token: "primary", light: light.primary, dark: dark.primary, role: "peony pink: the reference, and the step being built"),
    Row(token: "secondary", light: light.secondary, dark: dark.secondary, role: "indigo: narry, Nim, links, headings"),
    Row(token: "warning", light: light.warning, dark: dark.warning, role: "brass: something to watch (never text)"),
    Row(token: "success", light: light.success, dark: dark.success, role: "jade: done"),
  ]
  let t = tabella(rows, rownameCol = "token"):
    tabHeader "Abaco's tokens", "six values per mode"
    colsLabel {"role": "what it is for"}
    fmtSwatch ["light", "dark"]
    optCssTheme()
  nbTable t

nbText: """
That table is itself a component: a table made with tabelline, for data. A few rows of text
are a Markdown table instead, as the one about nimaki's parts above.

### The mark, drawn by the page

A page can draw with code. This abacus is SVG text written by a few lines of Nim when the page
is built, and it takes its colours from the tokens, so it changes with the mode. Each rod shows
a digit of the year, as a soroban, the Japanese abacus, does: a bead above the bar counts five, each bead below counts
one, and a bead counts when it touches the bar.
"""

proc soroban(digits: openArray[int]): string =
  result = """<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 220 150" width="330" role="img" aria-label="A soroban showing 2026">"""
  result.add """<rect x="6" y="6" width="208" height="138" rx="6" fill="none" stroke="currentColor" stroke-width="5"/>"""
  result.add """<path d="M6 46h208" stroke="currentColor" stroke-width="5"/>"""
  for i, d in digits:
    let x = 38 + i * 48
    result.add &"""<path d="M{x} 8v134" stroke="currentColor" stroke-width="2"/>"""
    # the bead of five: against the bar when the digit is five or more
    let fiveY = if d >= 5: 34 else: 20
    result.add &"""<ellipse cx="{x}" cy="{fiveY}" rx="17" ry="9" fill="var(--primary)"/>"""
    # the four beads of one: the first `d mod 5` are pushed up against the bar
    for k in 0 ..< 4:
      let y = if k < d mod 5: 60 + k * 19 else: 79 + k * 19
      result.add &"""<ellipse cx="{x}" cy="{y}" rx="17" ry="9" fill="var(--secondary)"/>"""
  result.add "</svg>"

nbSvg soroban([2, 0, 2, 6]), "`nbSvg`: a soroban showing 2026. Pink beads count five and indigo beads count one: in this drawing the two colours mean nothing else."

nbHowMade """
A frame, a bar, and for each digit a rod with five beads. The upper bead moves down to the bar when the digit is five or more, and as many lower beads as are left over move up to it. Everything is SVG text, and the colours are names of the look, so the drawing changes with the mode:
""" & codeOf("", "soroban") & """

**References**

- How a soroban is read: [Soroban](https://en.wikipedia.org/wiki/Soroban).
- The shapes: [basic shapes in SVG](https://www.w3.org/TR/SVG2/shapes.html).
"""

nbText: """
### A diagram

A diagram is written as text in the language of [Mermaid](https://mermaid.js.org/), and drawn by [nimaki](https://github.com/pietroppeter/nimaki) when the
page is built, in the colours of the look. A table and a diagram often say what a paragraph
cannot.
"""

nbMermaid """flowchart LR
  S[one source] --> N2[Nim 2]
  S --> NY[Nimony]
  N2 --> C1[C]
  N2 --> JS[JavaScript, in the browser]
  NY --> C2[C]
""", "`nbMermaid`: where one source goes."

nbText: """
### Notes

A note is a sheet set apart. Its colour says what it is about. These are all seven kinds:
"""

nbNote "An aside, with no kind: `nkPlain`.", nkPlain, "Plain"
nbNote "Information, or a page to go to: `nkInfo`.", nkInfo, "Info"
nbNote "What the Array API standard says, or what NumPy does: `nkReference`, in peony pink.", nkReference, "The reference"
nbNote "How narry does it in Nim and Nimony, and why: `nkNim`, in indigo.", nkNim, "Nim"
nbNote "What is done, and what was checked: `nkDone`, in jade.", nkDone, "Done"
nbNote "Something to watch out for: `nkWarning`, in brass.", nkWarning, "Warning"
nbNote "What is still open, for Pietro or for a later step: `nkQuestion`.", nkQuestion, "Question"

nbText: """
### Cards

Cards are notes in a grid, each with a small line above its title and usually a link. The home
page and the devlog index are made of them.
"""

nbCards "examples of cards":
  nbCard("A card with a link", "../../roadmap/", "kept up to date", nkInfo):
    nbText "It goes to the roadmap."
  nbCard("A post about building", "", "23 Dec 2026 B · build", nkReference):
    nbText "How the devlog shows a post of kind `build`."
  nbCard("A post of research", "", "23 Dec 2026 C · research", nkNim):
    nbText "How it shows a post of kind `research`."

nbText: """
### Beads

A step is a bead, with one of four statuses. In a table the same statuses are words:
"""

nbPipeline [("planned", stPlanned), ("started", stStarted), ("done", stDone), ("blocked", stBlocked)]

nbText: "| Status | In a table |\n| --- | --- |\n" &
  "| planned | " & status(stPlanned) & " |\n| started | " & status(stStarted) & " |\n" &
  "| done | " & status(stDone) & " |\n| blocked | " & status(stBlocked) & " |\n"

nbText: """
### Code

Nim that can run, runs when the page is built, and its output is shown under it:
"""

nbCode:
  var total = 0
  for bead in [5, 1, 1]: total += bead
  echo "the rod shows ", total

nbText: """
Code in other languages is a fence, highlighted when the page is built. Python, as NumPy's
users write it:

```python
import numpy as np

a = np.arange(6).reshape(2, 3)   # [[0 1 2] [3 4 5]]
print(a.sum(axis=0))             # [3 5 7]
```

A shell command, and some JSON:

```sh
sh tools/nimonytest.sh
```

```json
{"id": "stage", "status": "started"}
```

Inside a sentence, code looks like `a.sum(axis = 0)`, and a colour written as code gets a
dot of itself, a swatch.

### Folds

Long listings and raw data are folded away under a line to press:
"""

nbFold "The pin, as the file had it that day":
  nbText: "```text\n" & pinThatDay.strip & "\n```"

nbText: """
### Text

The text is a serif, [a link is indigo](../../roadmap/), **strong text is heavier** and
*emphasis is italic*. Headings are a grotesque, with three beads before a section and none
before a subsection such as this one.

> A quotation is set apart like this.

1. A numbered list counts in indigo.
2. So does its second item.

- A plain list has beads of its own.
- Like this.

A rule is a rod with its beads:

---

### What every page has

- **The header**: a way back, the button for light and dark, the mark and the name, the part of
  the site, and whether the page is kept up to date or dated.
- **The title**: a small line above it (the date, the letter and the kind of a post), the
  title, and a lede in italic.
- **The review line**: the version of the page and the **✎ Review** button, to select text and
  comment on it.
- **The contents**, with a small arrow beside every heading that goes back to them.
- **The footer**: what built the page, the pin, and the page's own source, folded.
"""

nbNote """
The look was made in one sitting, without Pietro. Is Abaco the right name and the right
palette, or should narry look like something else? The step `look` of the roadmap is an
article that tries variations side by side, to choose from.

**Pietro's answer**, 23 December 2026, on the palette: the primary colour, then a red lacquer,
read as a warning or an error; "a pink or a purple?". It is now a peony pink (a purple would
sit too close to the indigo), in [the six colours](#the-six-colours) above. The name and the
rest of the look stay open for the article.

**Pietro's answer**, 24 December 2026, on the name and the rest: neither. Among the four looks
of [The look, iterated](../the-look-iterated/) he chose Tessere, the tiles of a mosaic
([decision 0010](../../decisions/#0010-the-look-is-tessere)).
""", nkQuestion, "For Pietro"

nbText: """
## What this changes for narry

- Every later step has a place: a branch, a post, a row of the roadmap, and tests on two
  compilers.
- The next step is the referee: NumPy's values in files, a tool that compares them on both
  compilers, and a coverage map of the standard's functions.
- One decision is still open. [Decision 0007](../../decisions/#0007-a-thread-merges-its-own-pull-request-when-ci-is-green-releases-wait-for-pietro)
  proposes that a thread merges its own pull request when CI is green; until Pietro accepts it,
  he merges.

## Sources

- [A month of building with Claude](https://pietroppeter.github.io/claude-artifacts/a-month-with-claude/),
  part two: Operetta, a first sketch.
- nimaki's first post, [A stage for a port](https://pietroppeter.github.io/nimaki/devlog/a-stage-for-a-port/),
  and its [repository](https://github.com/pietroppeter/nimaki), where the parts come from.
- The [Array API standard](https://data-apis.org/array-api/latest/) and [NumPy](https://numpy.org).
- [Nimony](https://github.com/nim-lang/nimony), whose README says how to build it.
- [An array for scientific Nim](https://pietroppeter.github.io/claude-artifacts/nim-array-api/),
  the page where the idea was first worked out.
"""

nbSave
