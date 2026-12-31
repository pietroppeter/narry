## devlog: 24 Dec 2026 S build.7 | A guide that runs | narry, an array library for Nim, has a user guide: a page to start from, whose 48 examples are run on Nim 2, on JavaScript and on Nimony on every push, and 47 of them again in the reader's browser at the press of a button.
## kind: build
import std/[strutils, strformat, os, tables]
import nimib
import ../blocks

nbInit
nb.usePost()
nb.builtWith("tools/guide.nim", "The tool that runs the guide's examples on the three targets, and writes the program for a browser.")
nb.builtWith("docs/guide.nim", "The page User guide.")
nb.builtWith("guide", "The examples of the guide, and what each prints.")

let here = docsDir / "devlog" / "data" / "a_guide_that_runs"

proc table(file: string): OrderedTable[string, string] =
  ## A file of `what | value` lines.
  for line in readFile(here / file).splitLines:
    if line.startsWith("#") or "|" notin line: continue
    let parts = line.split("|", maxsplit = 1)
    result[parts[0].strip] = parts[1].strip

let counts = table("counts.txt")
let timings = table("timings.txt")
let floats = table("floats.txt")
func kb(bytes: string): string = $(bytes.parseInt div 1000)

nbText: &"""
## The finding

narry has a place to start: the [User guide](../../guide/). It goes from `import narry`
to a logistic regression, and then gives the reason for each choice of syntax, in about
fifteen minutes of reading.

- **Its examples cannot go stale.** There are {counts["examples"]}, kept as
  {counts["files of guide/"]} small programs in `guide/`. On every push CI runs each on
  Nim 2, on JavaScript and on Nimony, the new implementation of Nim, and fails when one
  prints something else than the page shows.
- **A reader can run them too.** The page carries the library and
  {counts["examples run in the browser"]} of the examples compiled to JavaScript,
  {kb(counts["the same, gzipped, bytes"])} kB on the wire. A button runs them on the reader's
  device and says, for each, whether it printed there what the page shows.
- **Writing the guide found three things** a user would have met on the first day: `echo a`
  did not compile on Nimony (fixed here), a program on Nimony cannot compute with arrays
  at its top level, outside a `try` (now said in the guide, with the program that works),
  and a very small float is written differently in a browser (not fixed: it is on the
  roadmap).

## Why the examples are files

A page of this site is a notebook: its code runs when the page is built, on Nim 2. That
proves an example once, on one of three targets. The guide promises that each example
prints the same on all three, so its examples live outside the page, as programs a user
could have typed. This is the start of `guide/views.nim`:
"""

nbText "```nim\n" & readFile(here / "views_that_day.nim").split("# ---- assign")[0].strip & "\n```\n"

nbText: """
A line `# ---- name` starts an example. What comes before the first is shared by the
examples of the file. Beside it, `views.txt` holds what each example prints, under the
same lines:
"""

nbText "```text\n" & readFile(here / "views_that_day.txt").split("# ---- assign")[0].strip & "\n```\n"

nbText: """
The page shows the code from the first file and the text from the second. It runs nothing
itself, and it does not build if an example of `guide/` is not shown on it.

## The check

`nim r tools/guide.nim` puts every file in one program, each file a procedure, with a line
that announces each example before it runs. This is the start of what it writes. The mark
`{.canFail.}` says on Nimony that a procedure can fail, and says nothing on Nim 2. The examples here are those on
indexing: `^1` is the last item, `_` a whole axis, `| 2` a step of two, and `fails(...)` is true when its argument fails:
"""

nbText "```nim\n" & readFile(here / "check_program_that_day.nim").split("\n", maxsplit = 1)[1].strip & "\n```\n"

nbText: &"""
It compiles that program three times, runs it, cuts what it printed at the announcements
and compares each piece with the `.txt`, as text: one different character is an error. One program and not {counts["examples"]}, because
a compiler's start is what costs.

The procedure around each file is there for Nimony, which does not let a program call
something that can fail from its top level, unless the call is inside a `try`. So the
program ends with one `try` for each procedure, which calls it. One example is the exception: `guide/nimony.nim` starts with `## whole program` and is compiled exactly
as it is, on the three targets, because it is the program the guide shows a Nimony user.

With `--update` the tool does not compare: it rewrites the `.txt` files from what the
examples print on Nim. Whoever reviews the commit reads the diff of those files: a change
of the library that changes what a user sees shows up there, line by line. The check does not know whether a
number is right, only that it is the one we wrote down. That narry's numbers are NumPy's is
checked by another tool, `tools/difftest.nim`, which CI runs too.

## What writing it found

### `echo a` on Nimony

The first example has the line `echo prices * bought`, the product of two arrays, and
Nimony refused it. Nim 2's `echo` turns each argument into text with `$`. Nimony's writes
each with `write(stdout, x)`, and its standard library has a `write` for strings, numbers,
bools and enums, but not for an array. So narry now has a `write` for an array and for the
other things its functions give back. It is in a compatibility module, which is what we call
a module that holds what only one of the two compilers needs: this one is empty on Nim 2. Its
first line, `## upstream:`, says where the code should go one day, Nimony's `std/syncio`:
"""

nbText "```nim\n" & readFile(here / "printing_that_day.nim").strip & "\n```\n"

nbNote("""
Each `write` writes what `$` gives. The lists are written out one by one (`seq[int]`,
`seq[float]`, `seq[bool]`, rows of floats) because a generic `write[T](f, s: seq[T])` does
not compile on Nimony: it checks the body of a generic when it is declared, and no `$` is
known there for every `T`. When Nimony's own `echo` learns to print these, the module goes.
""", nkNim, "Why it is written so")

nbText: &"""
### The top of a program

On Nim 2 a program can be a few lines in a file, outside any procedure. Nimony refuses the
same lines when they compute with arrays: *cannot call a routine marked as `.raises` outside
of a `try`..`except` block*. `.raises` marks a procedure that can fail, and nearly every
array function can. The guide says so in its section on the three targets and shows the
shape that works: the lines in a procedure marked `{{.raises: ArrayError.}}`, called inside
a `try`. (`{{.canFail.}}`, in the check's program, is narry's own name for that mark.) A program built with `-d:narryStop` needs neither, because there a failure stops
the program and raises nothing.

### A float as text

Here is what one `echo` of the floats `1e-7`, `0.00001`, `0.0001`, `0.1 + 0.2`, `1e15`,
`1e16` and `1e20` prints on the three targets:

| | prints |
|---|---|
| Nim 2, C | `{floats["nim (C)"]}` |
| Nim 2, JavaScript | `{floats["nim js"]}` |
| Nimony | `{floats["nimony"]}` |

The first and the last numbers differ on JavaScript. `$a` of an array uses Nim's `$` for
each float, so an array with very small or very large floats prints differently in a
browser. The numbers are the same; their text is not. The drawings of arrays do not have the
problem, because the module that makes them, `narry/draw`, writes its own digits. Not fixed
here: the roadmap has a step called *Faster loops, and what is left*, and this is now on its
list. The guide's examples stay away from such numbers.

## The button

The guide has a button that runs its examples in the reader's browser, all but
`guide/nimony.nim`, which is a whole program. In a browser Nim's `echo` is `console.log`.
The program for the page is the check's program with two changes: the announcements go to a
list instead of being printed, and while the examples run `console.log` is replaced by a
function that adds to the same list.
Then the list is cut and compared exactly as the check does, against the texts of the
`.txt` files, which the program carries as a constant.

The script is {kb(counts["JavaScript of the examples and the library, bytes"])} kB,
{kb(counts["the same, gzipped, bytes"])} kB gzipped, most of it the library: every loop of
the CPU backend, the part of narry that computes, is compiled once for each dtype. In a
headless Chromium the {counts["examples run in the browser"]} examples took
{counts["milliseconds to run the 47 in headless Chromium"]} milliseconds, all the same as
on the page.

## A twin for agents

The page writes itself a second time, as Markdown: `guide/index.md`,
{counts["characters of the guide in Markdown (guide/index.md)"]} characters, the same text
and the same examples with what they print. It is now the first link of `llms.txt`, the
site's map for agents, ahead of the Reference, which lists every name of the library: a
coding agent that is asked to use narry needs the way in before the index. We write our
design choices down as numbered decisions. Decision 0031 gave the Reference a copy in Markdown
and left the other pages as HTML only. The guide is the one page that now has a copy too,
because it is the one written for a user.

## What it costs in CI

These are the times of `nim r tools/guide.nim`, the check of all the examples:

| | seconds |
|---|---|
| Nim and JavaScript, nothing compiled before | {timings["Nim and JavaScript, nothing compiled before"]} |
| Nimony, nothing compiled before (its standard library already built) | {timings["Nimony, nothing compiled before (its standard library already built)"]} |
| Nim and JavaScript, again | {timings["Nim and JavaScript, again"]} |
| Nimony, again | {timings["Nimony, again"]} |

Measured once, on the sandbox that built this step. CI has a job for Nim 2, *nim*, which
also runs JavaScript, and one for Nimony, *nimony*. Each gains one step, of about ten
seconds, since CI compiles from nothing. The pages job compiles the
examples once more for the browser. What the check catches: a change to the library that
changes what a user's first programs print, or stops them from compiling, on any of the
three targets.

## What was checked and what was not

- The {counts["examples"]} examples print the same text on Nim 2.4.4 (C), with `nim js` on
  Node, and on Nimony at the pin, the commit of it that narry is tested with. In a headless
  Chromium, through the page's button, {counts["examples run in the browser"]} of them do.
- The page was read at 390 pixels wide in the light and the dark mode.
- Not checked: a browser other than Chromium; installing narry with Nim's package manager,
  `nimble install` (the guide tells a user to clone the repository and pass `--path`, and
  the check passes `--path` too); whether a
  newcomer finds the order of the sections right. That last one is for Pietro's review.

## What this changes for narry

- **A pull request that changes the public interface changes the guide**, its examples and,
  when a spelling changes, the section on the syntax (AGENTS.md, *The user guide*).
- `echo a` works on Nimony: `src/narry/compat/printing.nim`, exported by the entry point.
- The page *Nim 2 and Nimony*, a table of what differs between the two compilers, has two new
  rows (the top of a program, a float as text) and a changed one (`echo` of an object, which
  an array is).
- The roadmap's *Faster loops, and what is left* gains one item: `$` of an array should
  write a float the same way on the three targets.
- `llms.txt` starts with the guide.

## Sources

- The decision records the section on the syntax quotes: [0026](../../decisions/#0026-indexing-with-brackets-is-nim-s-in-syntax-and-in-meaning),
  [0027](../../decisions/#0027-a-whole-axis-is-written-with-an-underscore),
  [0029](../../decisions/#0029-the-matrix-product-is-and-are-python-s-and-one-element-is-a-view).
- The posts the guide leans on: [Why arrays?](../why-arrays/) for the four reasons to use
  an array, [Why so many dimensions?](../why-many-dimensions/) for the pixel of three
  bytes with which the guide explains dtypes, [The first arrays](../the-first-arrays/) for
  what Fortran and APL called the same things,
  [How array formulas are written](../how-array-formulas-are-written/) for the formulas,
  [A standard way to draw an array](../a-standard-way-to-draw-an-array/) for the figures.
- Nimony's `echo`: `lib/std/syncio.nim` in [nim-lang/nimony](https://github.com/nim-lang/nimony), at the pin.
"""

nbSave
