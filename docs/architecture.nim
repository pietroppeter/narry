## Architecture, docs/architecture/index.html: how narry is built up, in the order of arc42's template (decision 0138). The parts come from
## docs/data/parts.json, which tools/parts.nim compares with the code; the calls from docs/data/calls.json (tools/calls.nim); our own words
## from docs/data/words.json. Who imports whom, and how long each part is, are read from the source when the page is built. Kept up to date.
import std/[json, os, sequtils, strformat, strutils, tables]
import nimib
import tabelline, tabelline/nimib
import blocks
import ../tools/parts

let
  files = repoFiles()
  between = importsBetween(files)
  root = docsDir.parentDir
  calls = parseFile(docsDir / "data" / "calls.json")["calls"]
  ours = parseFile(docsDir / "data" / "words.json")["groups"]

const order = ["solvers", "typed", "beyond", "functions", "requests", "tape", "gpu", "arraymancer", "library-c", "cpu", "kernels", "words", "tools"]
  ## The parts of the library, each before what it imports: the order of the table.
let library = allParts.filterIt(it.hasKey("needs") and it["id"].getStr != "entry")
doAssert library.len == order.len and library.allIt(it["id"].getStr in order), "docs/architecture.nim: `order` must name every part of the library"

proc part(id: string): JsonNode =
  for p in allParts:
    if p["id"].getStr == id: return p
  doAssert false, "no part " & id
proc name(id: string): string = part(id)["name"].getStr
proc needs(id: string): seq[string] = part(id)["needs"].getElems.mapIt(it.getStr)
proc imports(a, b: string): int = between.getOrDefault((a, b)).len
let exceptions = list["exceptions"].getElems.mapIt((it["from"].getStr, it["to"].getStr))

var fileCount, lineCount: CountTable[string]
for f in files:
  fileCount.inc partOf(f)
  if f.startsWith("src/"): lineCount.inc partOf(f), readFile(root / f).countLines

proc reaches(a, b: string; without = ""): bool =
  ## Whether `b` is under `a` by a way that is not the direct arrow to `without`.
  for n in needs(a):
    if n == without: continue
    if n == b or reaches(n, b): return true

proc layers(): string =
  ## The parts as Mermaid text, with only the arrows that no longer way replaces.
  result = "flowchart TB\n"
  for id in order: result.add "  " & id & "[\"" & name(id) & "<br/>" & part(id)["what"].getStr & "\"]\n"
  for a in order:
    for b in needs(a):
      if not reaches(a, b, without = b): result.add &"  {a} --> {b}\n"

proc matrix(): string =
  ## Who imports whom: a row imports the columns.
  const (cell, left, top) = (24, 158, 26)
  let n = order.len
  result = &"""<svg viewBox="0 0 {left + n * cell + 4} {top + n * cell + 4}" role="img" aria-label="A table of the parts of the library against themselves: nearly every import is right of the diagonal">"""
  for i, a in order:
    let y = top + i * cell
    result.add &"""<text x="0" y="{y + 16}" font-size="11.5" fill="currentColor">{i + 1} {name(a).replace("Which CPU backend, and the library for C", "CPU backend chosen, C")}</text>"""
    result.add &"""<text x="{left + i * cell + cell div 2}" y="{top - 9}" font-size="11" text-anchor="middle" fill="currentColor">{i + 1}</text>"""
    for j, b in order:
      let x = left + j * cell
      let many = if i == j: 0 else: imports(a, b)
      let odd = (a, b) in exceptions
      let fill = if i == j: "currentColor" elif many == 0: "none" elif odd: "var(--primary)" else: "var(--secondary)"
      let strength = if i == j: ".25" elif odd: "1" else: ".3"
      result.add &"""<rect x="{x + 1}" y="{y + 1}" width="{cell - 2}" height="{cell - 2}" rx="2" fill="{fill}" fill-opacity="{strength}" stroke="currentColor" stroke-opacity=".2"/>"""
      if many > 0:
        result.add &"""<text x="{x + cell div 2}" y="{y + 16}" font-size="10.5" text-anchor="middle" fill="{(if odd: "var(--paper)" else: "currentColor")}">{many}</text>"""
  result.add "</svg>"

# what the posts say happened to each part, from the `did` of their summaries
type Brought = object
  did: Did
  slug, title: string
var brought: seq[Brought]
var saying = 0
let posts = devlogPosts()
for p in posts:
  let content = docsDir / "devlog" / "data" / p.slug.replace('-', '_') / "content.md"
  if not fileExists(content): continue
  let did = didOf(readFile(content))
  if did.len > 0: inc saying
  for d in did: brought.add Brought(did: d, slug: p.slug, title: p.title)

nbInit
nb.doc.filename = docsDir / "architecture" / "index.html"
nb.usePage(section = "Architecture", title = "Architecture · narry", homeHref = "../",
           description = "How narry is built up: its goals in order, its parts and what each may use, a few calls followed through them, and our own words explained.")

nbTitle "", "Architecture", """
How narry is built up: what it is for, its parts and what each may use, and the way a call takes through them. For who wants to change narry, or to know why it is made this way.
"""

nbToc

nbText: &"""
## What narry is for

These are the goals, and the order matters: when two of them pull apart, the one above wins, unless a decision says why not in that case ([decision 0147](../decisions/#0147-what-narry-is-for-in-order)).

| | Goal | How we know |
| --- | --- | --- |
| 1 | The numbers are right: the same as NumPy's | NumPy's answers are stored, and compared on every change to the library: the [Coverage map](../coverage/) |
| 2 | One source runs on Nim 2, on Nimony and in a web page | The tests run on all three: [Nim 2 and Nimony](../two-compilers/) |
| 3 | An array can move to another backend, and the formulas stay as they are | The same cases run on every backend: [Backends](../backends/) |
| 4 | Our own backends are small and need no package | A program checks that the library imports none; the download is on the page [Weight](../weight/) |
| 5 | It is fast enough, not necessarily the fastest | The [Benchmark](../benchmark/), beside NumPy |

## How narry is made

Pietro asks and decides, and coding agents write. This drawing has the people, the things that run and the things that store:
"""

nbMermaid("""
C4Container
  title How narry is built
  Person(pietro, "Pietro", "asks, decides, reviews on his phone")
  Person(reader, "A user", "reads the site, installs the package")
  System_Boundary(op, "How narry is built") {
    Container(agents, "Coding agents", "Claude, a thread for each step", "write code, tests and posts")
    ContainerDb(repo, "The repository", "git, on GitHub", "code, records and rules")
    Container(ci, "CI", "GitHub Actions", "tests, builds the pages")
    Container(site, "The site", "GitHub Pages", "guide, devlog, records")
  }
  System_Ext(reg, "nimble and PyPI", "where packages are")
  System_Ext(ref, "NumPy and the standard", "what is right")
  Rel(pietro, agents, "asks, decides")
  Rel(agents, repo, "pull requests")
  Rel(repo, ci, "starts")
  Rel(ci, site, "publishes")
  Rel(reader, site, "reads")
  UpdateLayoutConfig($c4ShapeInRow="2", $c4BoundaryInRow="1")
""", "The project around the library. CI is what GitHub runs on each change. Not drawn: a release goes from CI to PyPI, nimble takes the package from the repository, and NumPy's answers are stored in the repository.")

nbText: &"""
The page [How agents build narry](../how-agents-build-narry/) follows one change through this drawing.

## The strategy, in six lines

- **An array is one type.** What its numbers are (the dtype) and where they live (the backend) are values that a program reads and changes while it runs ([0011](../decisions/#0011-the-element-type-of-an-array-is-a-value-its-dtype-not-a-part-of-its-type), [0015](../decisions/#0015-the-backend-is-chosen-at-run-time-from-a-closed-set-reached-directly)).
- **A function is written once**, from a few requests that every backend can answer. A new backend answers the requests and gets all the functions.
- **Decompositions and Fourier transforms are plain Nim outside the backends.** They take the numbers out, compute, and give an array back ([0097](../decisions/#0097-the-decompositions-keep-the-standard-s-names-and-are-plain-nim-on-every-backend)).
- **The standard says which functions exist, and NumPy says the values** ([0004](../decisions/#0004-the-array-api-standard-says-what-exists-numpy-says-the-values-no-openspec-for-now)).
- **What differs between compilers is in one folder**, `compat/`, as far as it can be ([0006](../decisions/#0006-a-core-for-both-compilers-what-is-missing-or-borrowed-lives-here-first-behind-switches)).
- **Nothing is borrowed for speed**: our loops are plain Nim. One has an exception, the large matrix product, which uses C for the processor's wide registers ([0093](../decisions/#0093-nothing-is-borrowed-for-speed-yet), [0096](../decisions/#0096-the-matrix-product-may-be-as-wide-as-the-processor)).

## The parts of the library

The library has {library.len} parts, in {files.modules.len} modules, and its entry point, `import narry`. In the drawing an arrow means *imports*. An arrow is left out where a longer way leads to the same part.
"""

nbMermaid(layers(), "The parts of the library. What a program types is at the top, and what everything stands on is at the bottom. Two imports that should not be there are left out, and are in the next figure.")

block:
  type Row = object
    part, what: string
  var rows: seq[Row]
  for id in order: rows.add Row(part: "**" & name(id) & "**<br>" & insertSep($lineCount[id], ',') & " lines", what: part(id)["what"].getStr)
  let t = tabella(rows):
    colsLabel {"part": "Part", "what": "What is in it"}
    fmtMarkdown ["part"]
    optCssTheme()
  nbTable t

nbFold "The files of each part":
  nbText:
    var text = ""
    for id in order: text.add "- **" & name(id) & "**: " & part(id)["files"].getElems.mapIt("`" & it.getStr.replace("src/narry/", "") & "`").join(", ") & "\n"
    text & "\nWhere a folder or the start of a name stands for several files, a file with its whole name in another part belongs to that one.\n"

nbText: """
## Who imports whom

The same parts as a table, with every import. A row imports the columns, and a number says how many times. The rows are in the order of the drawing, from top to bottom, so an import to the right of the diagonal goes down, as it should.
"""

nbSvg(matrix(), "Who imports whom, counted from the source when this page was built. Purple: an import that should not be there, explained below.")

block:
  doAssert exceptions.len == 2, "the title of this note says two"
  var text = "These two are allowed for now, and are a debt:\n\n"
  for e in list["exceptions"]:
    text.add "- **" & name(e["from"].getStr) & "** imports **" & name(e["to"].getStr) & "**. " & e["why"].getStr & "\n"
  text.add "\nThe step *The GPU backend with the ready-made library* of the [roadmap](../roadmap/) is about both.\n"
  nbNote(text, nkWarning, "Two arrows that should not be there")

nbText: """
## What a program checks

The list of parts is a file, `docs/data/parts.json`. On every change, `tools/parts.nim` compares it with the code. The change cannot be merged when a file is in no part, or when a part imports another that its line in the list does not name. The program also checks these rules:
"""

for r in list["rules"]:
  nbText "- **" & r["rule"].getStr & ".** " & r["why"].getStr
  let excused = r["except"]
  if excused.len > 0:
    nbFold $excused.len & " modules are excused, each with a reason":
      nbText:
        var text = ""
        for m, why in excused.getFields.pairs: text.add "- `" & m & "`: " & why.getStr & "\n"
        text

nbText: """
## Three calls, followed

The drawings above stand still. A call shows the parts at work. To see the way it takes, we make it fail: each call here has a mistake on purpose, and Nim then lists the procedures that were at work. The lists are checked on every change too.
"""

proc way(id: string) =
  ## The procedures of a call, one row for each.
  type Row = object
    procedure, part: string
  for c in calls:
    if c["id"].getStr != id: continue
    nbText "```nim\n" & c["program"].getStr & "\n```\n\nIt fails because " & c["fails"].getStr & "."
    var rows: seq[Row]
    for s in c["steps"]:
      rows.add Row(procedure: "`" & s["procedure"].getStr & "`<br>in `" & s["module"].getStr & "`", part: name(s["part"].getStr))
    let t = tabella(rows):
      colsLabel {"procedure": "Procedure", "part": "Part"}
      fmtMarkdown ["procedure"]
      optCssTheme()
    nbTable t
    return
  doAssert false, "calls.json has no call " & id

nbText "### A sum of two arrays"
way "sum"
nbText: """
The operator goes straight to a request, `binaryOver`, and not through the function `add`. It has a reason: in `a * b + c` nobody can name the product `a * b`, so its memory can be written over, and `add` never does that. The request finds the backend of the array, and the CPU backend looks at the shapes before its loop starts. Here they do not fit.

### A change to the items that a mask picks
"""
way "mask"
nbText: """
This one does go through *Functions*. The items that the mask picks are copied out, added to, and written back. The addition of the copy is an ordinary one, and it is where the shapes do not fit.

### A system of equations
"""
way "solve"
nbText: """
The list is short, because no backend is at work. `solve` has taken the numbers out of the two arrays and works on them in plain Nim. So it does the same work whatever the backend of the arrays, a GPU included.
"""

nbText: &"""
## What happened to each part

Each post of the devlog says what it brought in a few lines. Here are the {brought.len} lines of {saying} posts, part by part, the newest first. A line tells what was true on the day of its post: what was *found* or left *open* then may have been done since.
"""

const headings = [(dAdded, "Added"), (dFaster, "Made faster"), (dFixed, "Fixed"), (dFound, "Found out"), (dRule, "Rules"), (dOpen, "Left open that day")]

for group in ["library", "backend", "base", "around", "way"]:
  for p in allParts:
    if p["group"].getStr != group: continue
    let id = p["id"].getStr
    let mine = brought.filterIt(it.did.part == id)
    if mine.len == 0: continue
    nbFold p["name"].getStr & " (" & $mine.len & ")":
      for (kind, heading) in headings:
        let those = mine.filterIt(it.did.kind == kind)
        if those.len == 0: continue
        nbText "**" & heading & "**\n\n" & those.mapIt("- " & it.did.what & " ([" & it.title & "](../devlog/" & it.slug & "/))").join("\n")

nbText: """
## Where the rest is

This page follows the order of [arc42](https://arc42.org/overview), a template for describing software. What it asks for and another page already has is only linked:

| Question | Page |
| --- | --- |
| What may we not change? | The versions at the foot of every page, and [Decisions](../decisions/) |
| How does it run on each system? | [Switches](../switches/), [Nim 2 and Nimony](../two-compilers/) |
| Why is it made this way? | [Decisions](../decisions/), one record for each choice |
| What is weak or missing? | [Roadmap](../roadmap/), [Upstream debt](../upstream/) |
| Why this page, and not another method? | The post [How to describe the architecture of narry](../devlog/does-c4-fit-a-library/) |

## Our own words

Words that this project uses in its own sense. The words that all array libraries share, such as *broadcasting* and *stride*, are in the [user guide](../guide/#the-words-and-their-older-names).
"""
for g in ours:
  nbText "### " & g["name"].getStr & "\n\n" &
    g["words"].getElems.mapIt("- **" & it["word"].getStr & "**: " & it["what"].getStr & ". *See [" & it["title"].getStr & "](../" & it["where"].getStr & ").*").join("\n")

nbSave
