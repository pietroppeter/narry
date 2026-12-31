## devlog: 31 Dec 2026 06:00 research.28 | Does C4 fit a library? | We looked for a way to show all the parts of narry in one place. C4 suits the project that builds narry, and not the library itself. For the library, we listed its parts and let a program compare the list with the code: it found three working rules that the code does not follow.
## kind: research
import std/[json, os, sequtils, strformat, strutils, tables]
import nimib
import tabelline, tabelline/nimib
import yammy
import ../blocks

nbInit
nb.usePost()

let here = docsDir / "devlog" / "data" / "does_c4_fit_a_library"
let model = parseFile(here / "parts.json")["parts"].getElems
let measured = parseFile(here / "measured.json")
let shared = parseFile(here / "shared.json")
let projects = parseFile(here / "projects.json")

type
  Did = object
    kind, part, what: string
  Tried = object
    post: string
    did: seq[Did]
let trial = readFile(here / "trial.yaml").fromYaml(seq[Tried], strict = true)

let library = model.filterIt(it["group"].getStr in ["library", "backend", "base"] and it["id"].getStr != "entry")
const order = ["solvers", "typed", "beyond", "functions", "requests", "tape", "gpu", "arraymancer", "library-c", "cpu", "kernels", "words", "tools"]
doAssert library.len == order.len and library.allIt(it["id"].getStr in order)
proc part(id: string): JsonNode = model.filterIt(it["id"].getStr == id)[0]
proc needs(id: string): seq[string] = part(id)["needs"].getElems.mapIt(it.getStr)
proc imports(a, b: string): int = measured["imports"]{a, b}.getElems.len     ## how many times a module of `a` imports one of `b`

var extra: seq[(string, string)]            # imports that the list does not allow
for a in order:
  for b in order:
    if a != b and imports(a, b) > 0 and b notin needs(a): extra.add (a, b)
doAssert extra == @[("typed", "library-c"), ("gpu", "cpu"), ("arraymancer", "cpu"), ("words", "kernels")]

proc reaches(a, b: string; without = ""): bool =
  ## Whether `b` is under `a` by a way that is not the direct arrow to `without`.
  for n in needs(a):
    if n == without: continue
    if n == b or reaches(n, b): return true

proc layers(): string =
  ## The parts as Mermaid text, with only the arrows that no longer way replaces.
  result = "flowchart TB\n"
  for id in order:
    result.add "  " & id & "[\"" & part(id)["name"].getStr & "<br/>" & part(id)["what"].getStr & "\"]\n"
  for a in order:
    for b in needs(a):
      if not reaches(a, b, without = b): result.add &"  {a} --> {b}\n"

proc matrix(): string =
  ## Who imports whom: a row imports the columns.
  const (cell, left, top) = (24, 158, 26)
  let n = order.len
  result = &"""<svg viewBox="0 0 {left + n * cell + 4} {top + n * cell + 4}" role="img" aria-label="A table of the thirteen parts of the library against themselves: nearly every import is right of the diagonal">"""
  for i, a in order:
    let y = top + i * cell
    result.add &"""<text x="0" y="{y + 16}" font-size="11.5" fill="currentColor">{i + 1} {part(a)["name"].getStr.replace("Which CPU backend, and the library for C", "CPU backend chosen, C")}</text>"""
    result.add &"""<text x="{left + i * cell + cell div 2}" y="{top - 9}" font-size="11" text-anchor="middle" fill="currentColor">{i + 1}</text>"""
    for j, b in order:
      let x = left + j * cell
      let many = if i == j: 0 else: imports(a, b)
      let fill = if i == j: "currentColor" elif many == 0: "none" elif (a, b) in extra: "var(--primary)" else: "var(--secondary)"
      let strength = if i == j: ".25" elif (a, b) in extra: "1" else: ".3"
      result.add &"""<rect x="{x + 1}" y="{y + 1}" width="{cell - 2}" height="{cell - 2}" fill="{fill}" fill-opacity="{strength}" stroke="currentColor" stroke-opacity=".2"/>"""
      if many > 0:
        let ink = if (a, b) in extra: "var(--paper)" else: "currentColor"
        result.add &"""<text x="{x + cell div 2}" y="{y + 16}" font-size="10.5" text-anchor="middle" fill="{ink}">{many}</text>"""
  result.add "</svg>"

let names = projects["projects"].getElems.mapIt(it.getStr)
proc whoHasWhat(): string =
  ## The parts of Operetta against the projects.
  const (row, left, col) = (21, 186, 33)
  var y = 74
  var body = ""
  for group in projects["groups"]:
    body.add &"""<text x="0" y="{y + 14}" font-size="11.5" font-weight="700" fill="currentColor">{group["name"].getStr}</text>"""
    y += row
    for p in group["parts"]:
      body.add &"""<text x="8" y="{y + 14}" font-size="11.5" fill="currentColor">{p["name"].getStr}</text>"""
      let has = shared["has"][p["name"].getStr].getElems.mapIt(it.getStr)
      for j, name in names:
        let full = name in has
        body.add &"""<rect x="{left + j * col + 5}" y="{y + 2}" width="15" height="15" fill="{(if full: "var(--secondary)" else: "none")}" stroke="currentColor" stroke-opacity=".3"/>"""
      y += row
    y += 6
  result = &"""<svg viewBox="0 0 {left + names.len * col + 34} {y}" role="img" aria-label="Twenty parts of Operetta against six projects">"""
  for j, name in names:
    let x = left + j * col + 14
    result.add &"""<text x="{x}" y="68" font-size="11.5" transform="rotate(-50 {x} 68)" fill="currentColor">{name}</text>"""
  result.add body & "</svg>"

let rules = measured["rules"].getElems
let broken = rules.filterIt(it["broken"].len > 0)
doAssert broken.len == 3 and rules.len == 6
proc modulesOf(r: JsonNode): string = r["broken"].getElems.mapIt("`" & it.getStr.replace("backends/", "") & "`").join(", ")

# the trial: what git can say by itself about the parts a post is about
let touched = block:
  var t: Table[string, seq[string]]
  for p in measured["posts"]: t[p["post"].getStr] = p["parts"].getElems.mapIt(it.getStr)
  t
var entries, changes, changesSeen, looked, lookedSeen = 0
for t in trial:
  for d in t.did:
    doAssert model.anyIt(it["id"].getStr == d.part), d.part
    inc entries
    let seen = d.part in touched[t.post]
    if d.kind in ["found", "open"]:
      inc looked
      if seen: inc lookedSeen
    else:
      inc changes
      if seen: inc changesSeen
let partsPerPost = measured["posts"].getElems.mapIt(it["parts"].getElems.filterIt(it.getStr notin ["posts", "records"]).len)

nbNote(&"""
- **C4 is a way to draw software that runs, such as an application, and its author suggests another notation for a library.** It does suit the project around the library: Pietro (narry's author), the coding agents, the repository, the tests and the site. That is most of what he calls *Operetta*: the way of working that his projects with agents share.
- **For the library, the older methods fit better**: a drawing of the modules in layers, a short text that says where things are, and a table of who imports whom.
- **We tried them.** Each of narry's {measured["files"].getInt} files now has a place in one of {model.len} parts. A program of about a hundred lines reads the imports and compares them with our list.
- **The comparison found {broken.len} of {rules.len} working rules that the code does not follow.** One of them hides a real fault: a program that asks for arrays on a GPU, and also links the part of narry that we offer already compiled, does not compile. The page about our compile switches did not say so.
- **The view we lack is mostly a list of names.** The roadmap, the decisions, the changelog and the posts each sort the work under names of their own, so nothing connects them. We propose one list of parts that all of them can point to.
""", nkDone, "In short")

nbText: """
## The question

Pietro noticed that we have no single view of all the components of narry, and asked for a study of C4 *or alternative methods*. He also had two thoughts of his own: C4 may be made for applications more than for libraries, and the short summary that we now write beside each post could say what kind of change each piece of it describes (a fix, a feature), and which other parts or other work that piece depends on.

He asked for it for narry and for *Operetta*. That is his name for what his projects with coding agents share: the working rules, the devlog, the roadmap, the pages that a reader can comment on.

## What C4 is

C4 is a way to draw software, by Simon Brown. The name counts four levels, and each one is a closer look at a box of the level above:

1. **Context**: the system as one box, with the people and the other systems around it.
2. **Containers**: what runs or stores data inside the system, such as a web site, a server or a database. This has nothing to do with Docker.
3. **Components**: the main pieces inside one container.
4. **Code**: the classes or modules inside one component.

The first two levels need something that runs. A library does not run by itself: it is inside somebody else's program. The [questions and answers](https://c4model.com/faq) of C4's own site treat a library as a special case too. For a library, a framework or an SDK (a kit for writing programs for one system) they suggest another notation, such as UML, an older standard for drawing software, or a C4 drawing of a program that *uses* the library. So Pietro's doubt was right.

## C4 drawn for the project

The project that builds narry does have people, things that run and things that store. This is the drawing of its second level, the containers:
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
""", "The second level of C4, for the project and not for the library. CI is the tests and builds that GitHub runs on each change. Not drawn, to keep it readable: a release goes from CI to nimble and PyPI, and the answers of NumPy are stored in the repository.")

nbText: """
Little in this drawing is about narry. Put another name in place of narry's, and another reference in place of NumPy, and the drawing still holds for [nimaki](https://github.com/pietroppeter/nimaki), Pietro's port of a diagram renderer, or for the next library. So this is a drawing of Operetta. It is worth having once, at the top of a page: it would rarely change. But it says nothing about how the array library is built.

## What fits a library

C4's drawing left the library out, so we read about five other methods. Each answers a different question:

| Method | The question it answers | For narry |
| --- | --- | --- |
| **4+1 views** (Philippe Kruchten, 1995) | Which drawing is for whom? | Its *development view*, modules in layers, is the drawing a library needs |
| **arc42** | Which chapters does a full description have? | It is a template for a document. We have most of its subjects already, as pages |
| **ARCHITECTURE.md** (Alex Kladov, 2021) | Where is the thing that does X? | Made for open source projects of our size |
| **Dependency matrix** (Sangal and others, 2005) | Who imports whom, and is there a loop? | A program can compute it from the code |
| **Reflexion model** (Murphy, Notkin and Sullivan, 1995) | Does the code follow the drawing? | A program can check it too, and this check is what keeps a drawing true |

**Kruchten's paper starts with our problem**: one drawing that should show everything. He looks at drawings of boxes and arrows and asks: "Are the boxes representing running programs? Or chunks of source code? Or physical computers? Or merely logical groupings of functionality?" Usually, he says, it is a bit of everything. His remedy is several drawings, each for one concern, and he adds that a view that is not useful can be left out. Of his four views, the *development view* shows modules, what they import, and layers. The fifth view, the *+1* of the name, is a few examples of use, followed through the other four.

**Kladov wrote rust-analyzer**, the program that lets an editor understand Rust. He [recommends](https://matklad.github.io/2021/02/06/ARCHITECTURE.md.html) a short file called ARCHITECTURE for open source projects of 10,000 to 200,000 lines, because a newcomer needs, by his rough estimate, twice the time to write a change and ten times the time to find where it goes. The file is a map of the modules, with the rules that cannot be seen in the code, often because they are about something that is *absent*. An example from [rust-analyzer's own file](https://github.com/rust-lang/rust-analyzer/blob/master/docs/book/src/contributing/architecture.md): the crate `syntax` knows nothing about the rest of the program.

**A reflexion model** compares a drawing with the code, in three steps. You draw the parts and the arrows you believe in. You say which files belong to which part. A program then reads the real dependencies, and tells you where the two agree and where they do not.
"""

nbText: &"""
## The parts of narry

We did the three steps of the reflexion model for the whole repository. Our list of parts is a small file, `parts.json`: for each part a name, what it is, the files it holds, and for the parts of the library the other parts it may import. We took these allowed imports from `AGENTS.md`, the file with the working rules that our coding agents follow. The agent who wrote the list had already seen the real imports, so the list is not independent of the code, and somebody else might have drawn other lines. This is one entry, for the part called *Requests*:

```json
{{"id": "requests", "name": "Requests", "what": "what a backend is asked, and the branch to each backend",
 "files": ["src/narry/backend.nim", "src/narry/dispatch.nim", ...],
 "needs": ["words", "tools", "tape", "library-c"]}}
```

A *backend* is the part of narry that holds an array's numbers and computes with them: on the processor, on a GPU, or through another library. Everything that a function wants from a backend is one of a few dozen *requests*, such as "add these two arrays" or "sum over this axis".

{library.len} of the {model.len} parts are the library. The others are what stands around it, such as the Python package, the tests against NumPy and the benchmark, and the way we work, such as the devlog and the site.
"""

nbMermaid(layers(), "The development view of the library: an arrow goes from a part to one it may import. Arrows that follow from others are left out: nearly every part uses *Words* and *Small tools*. The two boxes *Tape* and *Arraymancer* are backends too: *Tape* records the operations and runs them later, and *Arraymancer* uses the tensors of another Nim library. A program drew this from `parts.json`.")

nbText: """
Start from *What a user types*. An operator becomes a function of the Array API standard, the list of functions that narry follows. A function becomes a few requests, and a request goes to one backend. The CPU backend and the Arraymancer backend share *Kernels*, the arithmetic on one number. The *Solvers* (decompositions, systems of equations, Fourier transforms) stand above the operators because one of them, the module of the Fourier transforms, uses the operators.

## The parts compared with the code

The drawing shows what we allow. The next table shows what the code does, and it has room for every import, where a drawing would have too many arrows. It is a *dependency matrix*: the same parts are the rows and the columns, from the top layer to the bottom one. A coloured square says that the part of the row imports the part of the column, and the number in it says how many imports there are:
"""

nbSvg(matrix(), "Who imports whom, in the library. Columns have the numbers of the rows. Purple is an import that our list did not allow. A square to the right of the grey diagonal is an import from a higher layer to a lower one.")
nbHowMade &"""
`parts.nim` (whole at the end of this page) finds the part of each file, reads the imports of the {measured["modules"].getInt} modules under `src/`, on every branch of a `when` (Nim's choice made at compile time), and writes what it found to `measured.json`. This code draws the table from that file:

{codeOf("", "matrix")}
"""

nbText: &"""
When the parts import each other in no loop, their rows can be put in an order where every import is to the right of the diagonal. Here one square is to the left of it. The {extra.len} purple squares, that one included, are not in our list, and we looked at each:

- **The GPU backend and the Arraymancer backend import the CPU backend.** One of our working rules says that they should not. The next section shows what goes wrong.
- ***What a user types* imports the module that chooses the CPU backend.** The import comes from the experimental `oneLoop()`, which computes a whole formula in one loop and so needs to reach the numbers in memory. We forgot it when we wrote the list.
- **The only import to the left of the diagonal** goes from *Words*, the types and names that all parts share, to *Kernels*: a complex number typed in a program uses the same arithmetic as an array of complex numbers. *Kernels* imports *Words* too, so the two parts form a loop. No two modules do.

The table also showed a mistake in our first list. We had put `concepts.nim`, which says what a backend must be able to do, with the requests, and then every backend had to import a part above it. The module belongs in *Words*, which all of them share, and we moved it there. So the table can also show that a file is in the wrong part.

## Three rules that the code does not follow

`AGENTS.md` has rules about which module may use what. We took {rules.len} that a program can check by reading the imports and looking for a few words in the code. The code breaks {broken.len} of them. One shows a fault in the code, and in the other two we think that the rule is wrong. In the table, `cpubackend` is the module that chooses which CPU backend a program gets, and `when defined(...)` is how Nim code asks for a compile switch or for the target:
"""

block:
  type Row = object
    rule, found: string
  var rows: seq[Row]
  for r in rules:
    rows.add Row(rule: r["rule"].getStr, found: (if r["broken"].len == 0: "holds" else: $r["broken"].len & (if r["broken"].len == 1: " module does not" else: " modules do not")))
  let t = tabella(rows):
    colsLabel {"rule": "The rule, in short", "found": "In the code"}
    fmtMarkdown ["rule"]
    optCssTheme()
  nbTable t

nbFold "Which modules do not follow the three rules":
  nbText broken.mapIt("- " & it["rule"].getStr & ": " & modulesOf(it) & ".").join("\n")

nbText: &"""
**The second rule in the table shows a fault that a user can meet.** A program can compile narry's CPU backend from its source, `cpu.nim`, or link a library where we have already compiled it. The switch `-d:narryLibrary` asks for the library, which saves compile time. With this switch `cpu.nim` refuses to be compiled, and our modules must import `cpubackend` instead. The GPU backend imports `cpu.nim` directly. So a program that asks for the GPU backend and for the library does not compile:

```text
{readFile(here / "gpu_and_library.txt").splitLines.filterIt("Error" in it)[0]}
```

The message tells the user to change an import, but the import is in our code, so the advice is of no use. Nobody had tried the two together. The Arraymancer backend has the same import; we did not try to compile it with the library. The fix may be only a clear message: the GPU backend uses inner parts of the CPU backend, which the library does not offer.

**The other two rules became too strict.** The first says who may name a backend. `everynumber.nim`, which applies a function of one number to a whole array, puts a plain number on the CPU backend. `dlpack.nim`, which shares an array's memory with other libraries, can do so only for the processor's memory. Both have a reason to name a backend. The third rule keeps `when defined(...)` out of most modules. But narry compiles with two compilers, Nim 2 and Nimony, and sometimes a function has to handle a difference between them. For these two rules we should change the text, and not the code.

A rule that is wrong costs more with agents than it did before, because an agent takes the text as true. A [study of November 2026](https://arxiv.org/abs/2611.29916) checked files of instructions for agents, such as `AGENTS.md`, in 3,346 open source projects. Of 184 rules about what may import what, 18% were already broken on the day they were written, usually by older code, and nearly all stayed broken. The authors call these files good maps and less reliable rulebooks. Our `AGENTS.md` is no exception.

## Does such a map help an agent?

We read two studies on whether a description of a project helps an agent to work on it. They do not agree, so we do not count on it:

- [A study at ETH Zurich](https://arxiv.org/abs/2602.11988) gave agents files like our `AGENTS.md`. They did not solve more tasks in general, and cost rose by over 20%. The agents followed instructions well, but overviews of the repository did not help them.
- [An experiment with 24 tasks](https://arxiv.org/abs/2604.13108), by one researcher, asked an agent to find the place in the code to change. With a description of the architecture the agent took 33 to 44% fewer steps. It found the right place in 14 or 15 of the 24 tasks, against 13 without the description.

So we have two reasons to make a map of the parts: a person can see the whole, and the check finds what we did not know. If agents get faster too, good. The map should not go into `AGENTS.md`, which every agent reads in full and which is too long already.

## The lists we already have

It surprised us how much of a view of narry exists already. It is in six lists, and no two of them sort by the same names:

| Where | What it sorts | By |
| --- | --- | --- |
| Roadmap | steps, and what waits for what | phase, kind of step |
| Decisions | {4} domains | *The design of the library*, *The reference*, ... |
| Human decisions | what Pietro decided | 23 subjects: *arrays*, *backends*, *look*, ... |
| Changelog | merged pull requests | 6 kinds, from the files they changed |
| Devlog | posts | 7 kinds |
| Upstream debt | code and ideas that could move to another project | the project |

One cannot ask *what happened to the GPU backend?* and get the post, the decisions and the pull requests, because no two of these lists use the same names. The lists do not need to be merged. They need the same name for the same part of narry, and the id of a part in `parts.json` can be that name.

## A kind and a part for each piece of content

Beside a post there is now a file `content.md`, which says in a few hundred words what the post says. Pietro's idea was to give each piece of that content a kind, and to track what it depends on. {trial.len} of these files exist so far, so we tried the idea on all of them. For [the post on a memory checker](../a-memory-checker/), a tool that looks for errors in how a program uses memory, the entries look like this. `did` is what the post brought, and `part` is an id from our list:

```yaml
did:
  - {{kind: fixed, part: requests, what: "A refused operation gives its memory back on Nim 2"}}
  - {{kind: added, part: tests, what: "tools/lengi.sh runs the tests under a memory checker"}}
  - {{kind: rule, part: rules, what: "A call that can fail has a line of its own, never inside a constructor"}}
```

Six kinds were enough for the {entries} entries: `added`, `fixed`, `faster`, `found`, `rule` and `open`. *Added* is what Pietro called a feature. *Found* is for what we learnt without changing anything, and *open* for what is known and not done.

Nobody should type what a program can find out. Git knows which files were changed in the pull request that brought each post, and so which parts. We compared the parts that git gives with the ones typed in the entries, to see whether git is enough:

- Of the {changes} entries that changed something, git names the part in {changesSeen}. In the others, the part was changed in an earlier pull request, as with the memory leak, or the post announces a release and tells of work already merged.
- Of the {looked} entries of kind `found` or `open`, git names the part in {lookedSeen}. These entries tell of no change, so git has nothing to go by.
- Git also names parts that the post is not about. A pull request touches {partsPerPost.foldl(a + b, 0) / partsPerPost.len:.1f} parts on average beside the posts and the records, often only for a line in a list.

So git is not enough, and whoever writes the summary has to write the part. The dependencies on other work do not have to be written again: the roadmap has them, in the field `needs` of a step, and a post links the posts that it builds on.
"""

block:
  type Row = object
    part, kinds: string
  var rows: seq[Row]
  for p in model:
    var says: seq[string]
    for t in trial:
      for d in t.did:
        if d.part == p["id"].getStr: says.add &"**{d.kind}** {d.what} ([post](../{t.post.replace('_', '-')}/))"
    if p["id"].getStr in ["cpu", "gpu", "python"]: rows.add Row(part: p["name"].getStr, kinds: says.join("<br>"))
  nbText "With such entries, a program can list what happened to one part over all the posts. This table does it for three parts, from the fourteen summaries:"
  let t = tabella(rows):
    colsLabel {"part": "Part", "kinds": "What the posts say about it"}
    fmtMarkdown ["kinds"]
    optCssTheme()
  nbTable t

nbNote("""
One agent wrote all these entries, in one go, and the same agent chose the six kinds. Two agents may choose different parts for the same sentence. We did not test that.
""", nkWarning, "How far to trust this trial")

nbText: """
## The parts of Operetta

Operetta, the way of working that Pietro's projects share, is a list of parts too. Pietro's [first sketch](https://pietroppeter.github.io/claude-artifacts/a-month-with-claude/#part-two), of 7 November, sorts them in five groups with names from the theatre. A project takes the parts it needs. So a list of parts and a program work for Operetta as well, with one difference: the question is not what a part imports, but which project has it. For each part we named the files that show it, and a program looked for them in six of Pietro's projects:
"""

nbSvg(whoHasWhat(), "Which project has which part: a full square means that the project has it. The first five groups are the sketch's; the last holds parts that narry's work added or that came after the sketch. Parts that leave no file, such as showing a first draft on the phone, are not here.")
nbHowMade """
`projects.json` names, for each part, the files that show it. `projects.nim` looks for them in the checkouts of the six repositories and writes `shared.json`, with the commit of each. yammy, which reads YAML, is the smallest of the six and began before the others, in 2023. The table says that a part is there, and not how good or how fresh it is.
"""

let common = toSeq(shared["has"].pairs).countIt(it.val.len >= names.len - 1)
nbText: &"""
{common} of the {shared["has"].len} parts are in all six projects or in five. The four bottom rows are in narry alone: the record of what Pietro decided, the count of what the work took, the list of what could move to other projects (*Upstream debt*), and the command that [starts the next library](../a-stage-for-the-next-library/). They are what the next project could take first.

## What we propose
"""

nbNote("""
1. **A page *Architecture*, made from one list of parts**, with the drawing of the layers, the table of who imports whom and, on top, the C4 drawing of the project. CI compares the list with the imports, and fails on one that the list does not allow, so the list cannot fall behind the code. *The other way:* a text written by hand and read again twice a year, as Kladov advises, which is less work but does not notice when the code changes. We recommend the page.
2. **Each summary `content.md` starts with `did`**: a kind, a part and a line for each thing the post brought. The page *Architecture* then shows, for each part, what happened to it. *The other way:* only what git knows, which costs no work but misses what was learnt without a change. We recommend `did`, in the next posts, and in the old ones while they are being rewritten.
3. **Operetta waits until the page works for narry.** Then the stage, our command that starts a new repository from this one, carries the page to the next library, with the C4 drawing and the table of which project has what. *The other way:* give Operetta a repository now, with the table as its first page. We recommend waiting.
""", nkQuestion, "For Pietro: three questions")

nbText: """
## What this changes for narry

- [Decision 0138](../../decisions/#0138-narry-s-parts-are-one-list-that-a-program-compares-with-the-code), proposed, has the first two points above.
- Two new steps are on the [roadmap](../../roadmap/): the page *Architecture*, with the three rules corrected, and the fault with the library that is already compiled. The page [Switches](../../switches/), our list of the compile switches, now warns about the fault.
- Nothing else changes until Pietro answers. The programs in this post's data folder are a trial.

## Sources

- C4: the [questions and answers](https://c4model.com/faq) of its site, by Simon Brown. The passage on libraries was read in the excerpts that a search engine shows, and not on the page.
- Philippe Kruchten, [*Architectural Blueprints: The "4+1" View Model of Software Architecture*](https://arxiv.org/abs/2006.04975), IEEE Software, 1995.
- Alex Kladov, [*ARCHITECTURE.md*](https://matklad.github.io/2021/02/06/ARCHITECTURE.md.html), 2021, read in the repository of his site, and the [architecture of rust-analyzer](https://github.com/rust-lang/rust-analyzer/blob/master/docs/book/src/contributing/architecture.md).
- Neeraj Sangal, Ev Jordan, Vineet Sinha and Daniel Jackson, [*Using Dependency Models to Manage Complex Software Architecture*](https://groups.csail.mit.edu/sdg/pubs/2005/oopsla05-dsm.pdf), OOPSLA 2005: only its summary. Wikipedia on the [design structure matrix](https://en.wikipedia.org/wiki/Design_structure_matrix).
- Gail Murphy, David Notkin and Kevin Sullivan, [*Software Reflexion Models*](https://www.cs.ubc.ca/~murphy/papers/rm/fse95.html), 1995: only its summary.
- arc42: the [README of its template](https://github.com/arc42/arc42-template). [Import Linter](https://github.com/seddonym/import-linter) checks such rules for Python, and its *layers* are the same idea as our list. [LikeC4](https://github.com/likec4/likec4) is C4 with levels and names of one's own; we did not try it, because Mermaid text and nimaki were enough.
- On agents: Gloaguen and others, [*Evaluating AGENTS.md*](https://arxiv.org/abs/2602.11988); Jin, [*Formal Architecture Descriptors as Navigation Primitives*](https://arxiv.org/abs/2604.13108); Ghimire and Damian, [*Does the Agent's Map Match the Territory?*](https://arxiv.org/abs/2611.29916). All three are preprints of 2026.
- The repositories of the six projects, at the commits in `shared.json`.
"""

nbSave
