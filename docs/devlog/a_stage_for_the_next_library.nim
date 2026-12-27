## devlog: 27 Dec 2026 14:40 tool.16 | A stage for the next library | One command writes a new repository with the site, the rules and the checks of this one, and without what is narry's own.
## kind: tooling
import std/[json, strformat, strutils]
import nimib
import ../blocks

nbInit
nb.usePost()
for file in ["tools/stage.nim", "tools/stagetest.sh", "stage"]: nb.builtWith(file)

let counts = parseFile(docsDir / "devlog" / "data" / "a_stage_for_the_next_library" / "counts.json")
proc total(part: string, key = "lines"): int =
  for f in counts[part]: result += f[key].getInt
proc thousands(n: int): string = insertSep($n, ',')
proc linesOf(part, file, key: string): int =
  for f in counts[part]:
    if f["file"].getStr == file: return f[key].getInt
proc inTheme(key: string): int = linesOf("framework", "docs/theme.nim", key)
let newRules = linesOf("start", "AGENTS.md", "lines")
proc handedOn(file: string): JsonNode =
  for f in counts["chain"]:
    if f["file"].getStr == file: return f

proc handedDown(): string =
  ## Each file as it is in narry: how many of its lines came from nimaki, and how many were written since.
  const (width, row, left) = (360, 34, 8)
  let files = counts["chain"]
  var most = 0
  for f in files: most = max(most, f["lines"][2].getInt)
  result = &"""<svg viewBox="0 0 {width} {files.len * row + 8}" role="img" aria-label="For ten files, the lines that came from nimaki and the lines written since">"""
  for i in 0 ..< files.len:
    let f = files[i]
    let (all, old) = (f["lines"][2].getInt, f["kept"][1].getInt)
    let y = i * row
    proc wide(n: int): float = float(n) / float(most) * float(width - 2 * left)
    result.add &"""<text x="{left}" y="{y + 14}" font-size="11.5" fill="currentColor">{f["file"].getStr}</text>""" &
      &"""<text x="{width - left}" y="{y + 14}" font-size="11.5" text-anchor="end" fill="currentColor">{old} of {all}</text>""" &
      &"""<rect x="{left}" y="{y + 19}" width="{wide(all):.1f}" height="8" fill="var(--secondary)" opacity=".28"/>""" &
      &"""<rect x="{left}" y="{y + 19}" width="{wide(old):.1f}" height="8" fill="var(--secondary)"/>"""
  result.add "</svg>"

proc phones(): string =
  ## The first page of the new repository, in the two modes.
  result = """<svg viewBox="0 0 800 1010" role="img" aria-label="The home page of the new repository on a phone, light and dark">"""
  for i, mode in ["light", "dark"]:
    result.add &"""<image href="../data/a_stage_for_the_next_library/{mode}.jpg" x="{i * 410}" y="0" width="390" height="1010"/>"""
  result.add "</svg>"

nbText: &"""
narry began as a copy. Its site, its working rules and its checks were taken [from nimaki, part by part](../a-stage-for-an-array/), and nimaki had taken them from *gleam in nim*. The next library, whatever it will be, should start with what was learnt here, and without narry's snow.

Now that takes one command. This one makes *twig*, a library that does nothing:

```sh
nim r tools/stage.nim ../twig twig "A small library that shows what a new repository starts with."
```

It writes a folder ready for its first commit: {thousands(total("framework"))} lines that come from here as they are, and {thousands(total("start"))} for the new library to make its own. The pages build, the tests pass on Nim, on Nimony and on JavaScript, and nothing in them talks about arrays.
"""

nbSvg(phones(), "The first page of *twig*, as the command leaves it, light and dark: the phases of its roadmap, the first one opened. Its first step, the plan, is under way.")
nbHowMade """
`tools/stagetest.sh` wrote the repository and built its pages. A script opened the home page in Chromium at the width of a phone, pressed the first phase, and took a picture in each mode (`shot.js`, whole at the end of this page).
"""

nbText: """
## What is the framework, and what is narry's

*Framework* here means what a library needs to be built this way, whatever it is about.

**Copied as it is**, because it names no library:

- *How we work*: the review of a page on a phone, and the skill that reads its comments.
- *The site*: the blocks, the look, the devlog, the roadmap that draws *what waits for what*, the decisions and the human decisions.
- *The checks*: the links, no HTML in a page, the files for agents, the human decisions.
- *The setup*: Nim, Nimony and the pages' packages, pinned, and the script that installs them.

**A start, for the new library to change**:

- *How we work*: the working rules (`AGENTS.md`), decision 0001 and the first plan.
- *The site*: its name, the home page, the side quests, `llms.txt` and the list of the pages.
- *The checks*: CI in four jobs, and one test.
- *The library*: an entry point, a version, and `reference/PIN`.

**Stays here**, because it is about arrays:

- *How we work*: the rules on arrays, dtypes and backends, the referee and the benchmark.
- *The site*: the guide, the Reference, the coverage map, the benchmark, *Nim 2 and Nimony* and the upstream debt.
- *The checks*: the tests against NumPy, in browsers and on GPUs, and the wheels.
- *The library*: `src/`, `examples/` and `python/`.

So that the first group can be copied, it must not know whose site it is. It did: narry's name, address, icon and the versions in the footer were spread over eight files. They are now in one, `docs/library.nim`, and the list of the pages in another, `docs/pages.nim`. That was most of the work, and it is good for narry too: its pages are the same as before.

What could not move has a mark around it, and the command leaves those lines out:

```sh
# >>> only narry
# NumPy, for the pages that run Python
...
# <<< only narry
```

## Why a command, and not a template to copy

GitHub can mark a repository as a *template*, and a new one starts as a copy of it. We looked first at what copying had done so far. These are ten files that went from *gleam in nim* to nimaki to narry by hand.
"""

nbSvg(handedDown(), "Ten files as they are in narry today. The full bar is the lines that were already in nimaki, the pale one all the lines there are.")

let (blockFile, rules, driftTool) = (handedOn("docs/blocks.nim"), handedOn("AGENTS.md"), handedOn("tools/drift.nim"))
nbHowMade &"""
`count.py` reads each file in the three repositories, leaves out the empty lines, and counts the lines that two versions have in the same order (`difflib`, from Python's library). The numbers are in `counts.json`, and this draws them:

{codeOf("", "handedDown")}
"""

nbText: &"""
Two kinds of files are in there. The small checks never changed: `tools/drift.nim` has the same {driftTool["lines"][2].getInt} lines in all three. The parts a reader sees kept growing: `docs/blocks.nim` went from {blockFile["lines"][0].getInt} lines to {blockFile["lines"][1].getInt} to {thousands(blockFile["lines"][2].getInt)}, and of nimaki's {rules["lines"][1].getInt} lines of rules only {rules["kept"][1].getInt} are still here word for word.

So a template would have been old in a week. It would also need somebody to carry each improvement over, and nobody did that for the three projects we have. A command that reads the living repository has nothing to carry: it copies what is there today.

The price is that narry has to stay ready to be copied, and it is easy to write *narry* again in a shared page without noticing. So CI now writes *twig* in every pull request and does with it what a first push would do.

## How it works

The command has a list of files to copy, and a folder, [`stage/`](https://github.com/pietroppeter/narry/tree/main/stage), with what a new library starts from, where words such as `@NAME@` are filled in. Two small functions clean what is copied. The first leaves out what is between the marks:

{codeOf("tools/stage.nim", "withoutNarry")}

The second is for the look. Many posts here have a figure with rules of its own, for a drum or a telephone's keys. Each group of rules starts with a comment that names its post, a habit we had for another reason, and that is enough to leave them out:

{codeOf("tools/stage.nim", "withoutPosts")}

It is how `docs/theme.nim` goes from {thousands(inTheme("narry"))} lines to {thousands(inTheme("lines"))}.

One thing comes along that a new library may not expect: narry itself. The blocks draw arrays with it, so it is one of the packages the pages are built with, at the commit the stage was written from. The library does not need it.

## What a new repository has to do by hand

1. Make the repository on GitHub, and choose *GitHub Actions* as the source of its pages (Settings, then Pages).
2. Read its `AGENTS.md`. It has {newRules} lines where narry's has {thousands(rules["lines"][2].getInt)}: the rules that hold for any library, and a line where its goal goes.
3. Write its first post. The plan is there with three questions to answer: which program should be possible at the end of the first phase, what says that an answer is right, and where it must run.
4. Choose its look. It starts with narry's tiles and colours and a 🌱, and a step of its roadmap is there to change them.

The roadmap has a first phase of five steps, in the order that worked here: the plan, research on who does the same elsewhere, a *referee* that knows the right answers, the look, and a milestone.
"""

nbNote("""
- `sh tools/stagetest.sh --nimony` on a clean folder: the setup, the tests three ways, eight pages, no broken link, no HTML in a page. About half a minute, when the packages are already there.
- narry's own pages, before and after its name moved to one file: the same, but for where two lines of the footer break.
""", nkDone, "Checked")

nbNote("""
- **A real first push.** Nobody made a repository on GitHub with it yet. Its CI is a shorter copy of ours, and the commands in it were run here one by one, but GitHub has not run that file.
- **The pages that a library gets later**: a guide whose examples run, a Reference made from the source, a benchmark. They still know that they are about narry. The library that needs one first can take ours as an example, and that is the moment to clean it.
- **The upkeep.** This is the start of a project. How it goes on once there are users is what narry's next phase will find out.
""", nkWarning, "Not checked, or not there")

nbNote("""
Should the framework become a package of its own, that narry and the next library both depend on? A fix would then reach every project at once, and it could be the first home of [Operetta](../../upstream/), Pietro's name for the parts his projects share. We would wait: with one more library we will know which parts two libraries really share. Until then an improvement goes back by hand.
""", nkQuestion, "For Pietro, and not now")

nbText: """
## What this changes for narry

- `docs/library.nim` and `docs/pages.nim` are where the site says whose it is. A shared page or block does not name narry: it reads the name from there. The section *The stage* of the [working rules](../../agents/) says so.
- CI writes a new repository in each pull request, beside the other jobs, so nobody waits for it.
- The post on [what the whole experiment took](../../roadmap/) will say what we would do otherwise. What it finds about the rules goes into `stage/AGENTS.md`.

## Sources

- [A stage for an array](../a-stage-for-an-array/), what narry took from nimaki on its first day, and [decision 0005](../../decisions/#0005-the-setup-is-nimaki-s-taken-part-by-part).
- The repositories [gleam-in-nim](https://github.com/pietroppeter/gleam-in-nim) (at `3668a3b`) and [nimaki](https://github.com/pietroppeter/nimaki) (at `a5e6ce6`), for the counts.
- [A month of building with Claude](https://pietroppeter.github.io/claude-artifacts/a-month-with-claude/), where Operetta is sketched.
"""

nbSave
