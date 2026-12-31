## devlog: 29 Dec 2026 23:15 tool.23 | Which tools should be in Nim | narry has 56 tools, and 18 of them are in Python. Ten have a reason to be, and eight were only convenient. A rule for the next one, and two tools tried in Nim.
## kind: tooling
import std/[json, sequtils, strformat, strutils]
import nimib
import ../blocks

nbInit
nb.usePost()

let folder = docsDir / "devlog" / "data" / "which_tools_should_be_in_nim"
let tools = parseFile(folder / "tools.json")["tools"].getElems
let trials = parseFile(folder / "trials.json")
proc has(t: JsonNode, key, value: string): bool = t[key].getStr == value
proc those(key, value: string): seq[JsonNode] = tools.filterIt(it.has(key, value))
proc lines(ts: seq[JsonNode]): int = ts.foldl(a + b["lines"].getInt, 0)
proc thousands(n: int): string = insertSep($n, ',')
proc seconds(trial, key: string): string = formatFloat(trials[trial][key].getFloat, ffDecimal, 1)
proc name(t: JsonNode): string = "`" & t["file"].getStr.replace("tools/", "") & "`"

let python = those("language", "Python")
let (needed, convenient) = (python.filterIt(it.has("why", "reason")), python.filterIt(it.has("why", "convenience")))
let javascript = those("language", "JavaScript")
let now = those("next", "now")
let later = those("next", "later")
doAssert (tools.len, python.len, needed.len, convenient.len, now.len, later.len) == (56, 18, 10, 8, 4, 4)   # the numbers written as words

nbText: &"""
narry is an array library for Nim, built by agents (conversations with Claude) and steered by Pietro, its author. He noticed that some of narry's tools are in Python, and asked whether there is a reason or it was only convenient. If Nim is as good for a small tool, he would rather have it in Nim. He also asked for a rule, so that the next tool does not raise the question again.

By a tool I mean a program in the folder `tools/`: it checks, measures or writes something for the people and agents who build narry, and a user of the library never runs it. There are {tools.len}, counted by a small program, `inventory.nim`, at the end of this page. I, the agent who writes this post, read all of them.

- **Ten of the {python.len} Python tools need Python.** Nine ask NumPy, SciPy or scikit-learn for the right answers, or time them beside narry. The tenth reads the Array API standard, the list of functions that array libraries agreed on and narry follows, which is published as Python files.
- **The other eight were only convenient.** They read files, start `git`, `gh` (GitHub's command line program) or `ffmpeg`, and write JSON. Nim's standard library does all of that.
- **I tried two of the eight in Nim.** Both gave the same output as in Python, in about as many lines. The compiler stopped me four times on the way.
- **I propose to move four now** and the other four when they next need a change. Pietro said yes to this after reading the page, and to the rule.

## What there is
"""
block:
  var rows = "| Language | Tools | Lines | Why that language |\n|---|--:|--:|---|\n"
  for (words, ts, why) in [("Nim", those("language", "Nim"), "the default until now, though no rule said so"),
      ("Python, needed", needed, "asks a Python library, or reads Python code"),
      ("Python, convenient", convenient, "nothing in it needs Python"),
      ("Shell", those("language", "shell"), "starts other programs, one after the other"),
      ("JavaScript", javascript, "opens a browser and presses things in it")]:
    rows.add &"| {words} | {ts.len} | {thousands(ts.lines)} | {why} |\n"
  nbText rows

nbText: """
The lines count comments and data too: `reference.py` alone, the largest, has two thousand, with all the cases that NumPy is asked.

Here is every tool, by when it runs.
"""
for (key, title) in {"checks": "On every change, by the automatic checks or by the tests", "release": "Around a release",
    "answers": "When the right answers change, or a pinned version moves", "benchmark": "For the benchmark, by hand",
    "pictures": "For the pictures and films of the home page, by hand", "setup": "Once, in a new checkout"}:
  let ts = those("runs", key)
  var rows = "| Tool | Lines | What it does |\n|---|--:|---|\n"
  for t in ts: rows.add &"""| {t.name} | {t["lines"].getInt} | {t["what"].getStr} |""" & "\n"
  nbFold &"{title}: {ts.len}":
    nbText rows

nbText: """
## Where Python has a reason

**The right answers come from Python.** narry's values are compared with NumPy's, and its regressions with scikit-learn's. The tools that ask for those answers (`reference.py`, `fits.py` and five others) have to call those libraries, and a person who knows NumPy can check a case by reading it. They write the answers down as Nim files, so the tests need no Python.

A Nim program can call Python, through the library [nimpy](https://github.com/yglukhov/nimpy), and some of our posts do. Writing these tools in Nim and calling NumPy that way would add a layer and take nothing away: the machine would still need Python and the same libraries, and the calls would be harder to read.

**The benchmark has a side in Python.** `bench.py` and `programs.py` are what NumPy's user would write, timed beside the same programs in Nim. Being in Python is their purpose.

**The standard is written in Python.** `coverage.py` fills the coverage map from the standard's own files, which are Python code without the bodies. Python can read its own code into a tree with one call. In Nim I would first have to write a reader for that language.

## Where it was only convenient
"""
block:
  var rows = "| Tool | Lines | What it does | Proposal |\n|---|--:|---|---|\n"
  for t in now & later:
    rows.add &"""| {t.name} | {t["lines"].getInt} | {t["what"].getStr} | {(if t.has("next", "now"): "now" else: "at its next change")} |""" & "\n"
  nbText rows

nbText: &"""
An agent wrote each of these, and an agent reaches for Python when it has to join a few commands and a JSON file. No rule told it otherwise. Four things speak for Nim here:

- **The site can use the same code.** The pages are Nim programs. `humandecisions.nim` is at once the check of Pietro's decisions and the module that the page *Human decisions* imports, so an entry has one definition. The page *Effort* cannot import `effort.py`: it reads the JSON that the tool wrote, and when a field is renamed in one of the two files, no compiler notices.
- **Nim is already there.** `setup.sh` installs it on every machine that works on narry. The Python is the one that the machine came with, so narry does not choose its version. `blink.py` also needs NumPy and `crop.py` needs Pillow, and neither says which version.
- **The next library gets them.** `stage.nim` starts the repository of another Nim library with a copy of some of narry's tools, and all the ones it copies are in Nim or in shell. A check such as `bigfiles.py` belongs in that set.
- **Whoever works on a Nim library reads Nim.** With the tools in it too, there is one language less to know.

And two against:

- **Python starts at once, and Nim compiles first.** The numbers are in the next section.
- **A tool that works can break when it is rewritten.** For a tool that runs only at a release, that risk can cost more than the move gives.

## Two tools tried in Nim

I wanted to see the cost before proposing anything. Both trials are at the end of this page, and neither has replaced yet the tool it was made from.

**`bigfiles`** is a typical small tool: it asks git for the list of files, compares sizes with a list of exceptions, and fails with a message. I ran both versions on the repository as it is, and on a copy with four mistakes in it. They printed the same lines.

**`blink`** measures how much a film of the home page flashes: how large a part of the picture goes from dark to light and back more than three times in a second, which the accessibility guidelines of the web call dangerous. It does so with array formulas in NumPy. narry is an array library for Nim, so the trial uses narry. On all {trials["blink"]["films"].getInt} films it printed what the Python tool prints, to the last digit shown.

I timed all of them on one machine in the cloud, with four cores. Fewer seconds are better:

| | Python | Nim, the first time | Nim, after that |
|---|--:|--:|--:|
| `bigfiles` | {seconds("bigfiles", "python")} s | {seconds("bigfiles", "nim_first")} s | {seconds("bigfiles", "nim_again")} s |
| `blink`, all the films | {seconds("blink", "python")} s | {wholeNumber(trials["blink"]["compile"].getFloat + trials["blink"]["nim"].getFloat)} s | {seconds("blink", "nim")} s |

The first time includes compiling. After that `blink` is still slower in Nim than in Python, and the trial does not say why. For the automatic checks, `bigfiles` in Nim would add about a second to a job of more than two minutes.

The compiler stopped me four times, always before anything ran:

- Twice on a loop over the parts of a text. `for x in line.split('\t')` compiles, but not when the loop also wants the parts sorted, as in `bigfiles`, or numbered, as in the script that counted the tools for this post. Nim has two procedures called `split`: one gives a list and one gives its parts to a loop, one at a time. In the head of a `for` it takes the second, so there is no list to sort or to number. Put the list in a variable first, or write `sorted(line.split('\t'))`.
- Twice in `blink`, on narry itself. `asarray` does not take a list of bytes, which is what a film is, so each byte became an `int` first. And `zerosLike(x, dtInt64)` does not exist, while NumPy has `zeros_like(x, dtype=int)`.

The last two are gaps in narry that a user would meet as well. They turned up because a tool of ours used the library on real work.

## The rule I propose

**A tool is written in Nim, unless it needs something that Nim cannot reach.** Then:

- **Python**, when it asks a Python library for something, or reads Python code.
- **JavaScript**, when it works inside a browser: it opens a page, presses its buttons, takes its picture.
- **Shell**, when it only starts other programs one after the other, or when it has to run before Nim is installed.

A tool that is not in Nim says why in its first comment. A tool in another language that the rule would put in Nim moves when it next needs a real change, and the old and the new version have to give the same output before the old one goes.

The rule is for `tools/`. A script in a post's own folder ran once to make that post's data, and stays as it is.

## What each of the eight would do

**Now, four:**

- `bigfiles.py`, `weigh.py` and `releases.py` were merged the same evening this post was written. They are new, so little depends on them. `bigfiles` is written already: the trial can be the tool.
- `effort.py` goes with `releases.py`. They ask GitHub the same way, and today each has its own copy of that code. The move can be checked without asking GitHub again: with `--no-github`, which keeps GitHub's numbers from the last time, it has to write the same `effort.json`, the file that the page *Effort* reads.
- `weigh.py` keeps one piece of JavaScript, the lines that open the home page in a browser and count what arrives.

**At their next change, four:**

- `run.py` and `whole.py` build and run the benchmark. `run.py` is the largest of the eight. They install Python and NumPy to time them in any case, so a move would save no installation, and a mistake in them would show as a wrong time that nobody notices. They share code too, so they should move together.
- `blink.py` is written in Nim already, as the other trial. It runs only when a film of the home page is made again, and today's version does that well.
- `crop.py` cuts a square out of a picture and saves it small. `films.sh` already does that for the films with `ffmpeg`, so it may become a few lines there.

I also looked at the shell scripts and at the JavaScript. Every shell script only starts other programs, and stays. Two small files in JavaScript, `visit.mjs` and `wrap.mjs`, could be in Nim. `visit.mjs` opens a browser without Playwright, the JavaScript library that the others need for it, and `wrap.mjs` only adds a few lines around a test before the browser runs it. The rule allows them where they are, and they work, so I would leave them.
"""

nbNote("""
This page asked him two things, each with the other way it could go:

1. **The rule**, as it is written above. Pietro asked for one; these words are ours. The other way is to allow Python for any small tool, since agents write it easily.
2. **The four tools to move now.** The other way is to leave them in Python until each needs a change, as the other four.

**Pietro's answer** (29 December 2026): yes to the rule, and the four move now. The rule is [decision 0133](../../decisions/#0133-a-tool-is-written-in-nim-unless-it-needs-something-that-nim-cannot-reach), and the four moves are the step *Four tools move to Nim* of the [Roadmap](../../roadmap/).
""", nkQuestion, "What Pietro decided")

nbNote("""
- **I did not try `weigh`, `releases`, `effort`, `run`, `whole` or `crop` in Nim.** I read them, and saw nothing that Nim's standard library lacks. `weigh` asks PyPI over HTTPS, which in Nim needs the option `-d:ssl`, as `links.nim` does.
- **The times are from that one machine.**
- **I did not measure what a rewrite costs in tokens.**
""", nkWarning, "What was not checked")

nbText: """
## What this changes for narry

- The rule is in the [working rules](../../agents/), the file of instructions for the agents that build narry, and in the copy that a new library starts from. Its record is [decision 0133](../../decisions/#0133-a-tool-is-written-in-nim-unless-it-needs-something-that-nim-cannot-reach).
- The four moves are a step of the [Roadmap](../../roadmap/), which says how the output of each is compared with the Python tool's before the Python file goes.
- The two gaps in narry, bytes in `asarray` and a dtype in `zerosLike`, are now in another step of the Roadmap, *Every form of a name in narry*, which adds the variants of functions that NumPy or SciPy have and narry lacks.

## Sources

- The [tools of narry](https://github.com/pietroppeter/narry/tree/main/tools), at commit `3b011a1`. `inventory.nim`, below, counts them and stops when it finds one that is not in the list.
- The [files of the Array API standard](https://github.com/data-apis/array-api/tree/main/src/array_api_stubs) that `coverage.py` reads.
"""

nbSave
