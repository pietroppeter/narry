## devlog: 25 Dec 2026 AI tool.8 | A fresh Nimony, and fifty questions for two compilers | The pin moves to a Nimony of today and nothing breaks. What differs between Nim 2 and Nimony is now a folder of small programs, so that next time it takes a minute to ask again.
## kind: tooling
import std/[algorithm, json, os, strformat, strutils]
import nimib
import tabelline, tabelline/nimib
import ../blocks

nbInit
nb.usePost()
nb.builtWith("tools/differences.nim", "The tool that asks both compilers.")

let here = docsDir / "devlog" / "data" / "a_fresh_nimony"     # with the programs and the rows as they were on the day of the post
type Asked = object
  name, nim2, nimony, code: string
var programs: seq[Asked]
for path in walkFiles(here / "differences" / "*.nim"):
  let lines = readFile(path).splitLines
  programs.add Asked(name: path.splitFile.name, nim2: lines[0].split(": ", 1)[1], nimony: lines[1].split(": ", 1)[1],
                     code: lines[2 .. ^1].join("\n"))
programs.sort(proc(a, b: Asked): int = cmp(a.name, b.name))
proc runs(answer: string): bool = answer.startsWith("prints ")
proc count(keep: proc(p: Asked): bool): int =
  for p in programs:
    if keep(p): inc result
let
  silent = count(proc(p: Asked): bool = p.nim2.runs and p.nimony.runs and p.nim2 != p.nimony)
  alike = count(proc(p: Asked): bool = p.nim2.runs and p.nimony.runs and p.nim2 == p.nimony)
  onlyNim = count(proc(p: Asked): bool = p.nim2.runs and not p.nimony.runs)
  onlyNimony = count(proc(p: Asked): bool = p.nimony.runs and not p.nim2.runs)
  neither = count(proc(p: Asked): bool = not p.nimony.runs and not p.nim2.runs)
doAssert silent + alike + onlyNim + onlyNimony + neither == programs.len
let rowsThatDay = parseFile(here / "rows.json")["rows"].getElems
var withProgram = 0
for row in rowsThatDay:
  if row["programs"].len > 0: inc withProgram

let speed = parseFile(here / "speed.json")
proc ratios(size: int): seq[float] =
  for r in speed["rows"]:
    if r[0].getInt == size: result.add r[3].getFloat / r[2].getFloat
  result.sort
proc middle(size: int): string =
  let r = ratios(size)
  formatFloat(r[r.len div 2], ffDecimal, 2)
proc ratio(size: int; name: string): string =
  for r in speed["rows"]:
    if r[0].getInt == size and r[1].getStr == name: return formatFloat(r[3].getFloat / r[2].getFloat, ffDecimal, 1)
  doAssert false, name

nbText: &"""
narry, an array library, is one source for two compilers, Nim 2 and [Nimony](https://github.com/nim-lang/nimony), the new Nim compiler, made by the people who make Nim, and
Nimony changes every day. We build with one commit of it, the pin, which was two days old. Pietro, narry's author,
asked us, the coding agents that build narry with him, for a fresh one, and for the habit of keeping it so. A new Nimony can break the library. It can also remove a difference from Nim 2,
and then the code that works around the difference can go.

To move it, we built the newest commit of Nimony in a folder beside the pinned one. With it we ran the small programs described below, all the tests of narry, and a benchmark on both commits. Then we changed two lines in `reference/PIN`, the file that says which versions narry is built with and compared with.

- **Nothing broke.** The pin moved over 27 commits, from `26f2211` to `c50870a`, and no line of the library changed.
- **No difference is gone yet.** {programs.len} small programs give the same answers on the old commit and on the new one.
- **{silent} differences are silent**: both compilers run the program and print different things. They are the
  ones to look at first, by a user and by a compiler.
- **Next time it takes minutes.** The programs stay in the repository, with a tool that asks both compilers again.

## A list that could not be checked

The page [Nim 2 and Nimony](../../two-compilers/) had {rowsThatDay.len} differences, each with a sentence on how
it was checked. That sentence was about the past. To know whether a difference is still there, someone
had to write the program again.

Now {withProgram} of the {rowsThatDay.len} rows name a program in `reference/differences/`: a few lines that show one thing. Many of the other rows are about JavaScript, which we ask of Nim 2 only. A program's first two lines are what the
compilers answered. This one is whole:
"""

for p in programs:
  if p.name == "fraction_of_integers":
    nbText: "```nim\n## nim 2: " & p.nim2 & "\n## nimony: " & p.nimony & "\n" & p.code.strip & "\n```"

nbText: """
`nim r tools/differences.nim` compiles and runs each program with both, and prints the answers that are
no longer the ones written. To try a Nimony that is not the pin, `NIMONY_HOME` says where it is:

```sh
NIMONY_HOME=/tmp/nimony nim r tools/differences.nim
```

It takes a minute for all of them. The tool is written in Nim. Neither it nor the programs use narry.

## What the two compilers answer
"""

block:
  type Row = object
    answer: string
    programs: int
  let t = tabella(@[
    Row(answer: "Only Nim 2 accepts it", programs: onlyNim),
    Row(answer: "Only Nimony accepts it", programs: onlyNimony),
    Row(answer: "Both run it, and print different things", programs: silent),
    Row(answer: "Both run it, and print the same", programs: alike),
    Row(answer: "Neither accepts it", programs: neither)]):
    colsLabel {"answer": "what happens", "programs": "programs"}
    optCssTheme()
  nbTable t

nbText: """
Most of the first group is Nimony being strict on purpose: a failure must be declared, a procedure that reads a global variable
needs a mark that says the access is synchronized (`.sync`), a `ref` (a reference to an object) is not `nil` by surprise. Others are things it does not have yet, such as
`insert` on a seq. A refusal costs a minute, because the compiler says where.

The two programs that print the same show what is not a difference: both compilers compare two seqs of complex numbers, and both write a float as the same text.

The silent ones cost more. These are all of them:
"""

block:
  type Row = object
    program, nim2, nimony: string
  var rows: seq[Row]
  for p in programs:
    if p.nim2.runs and p.nimony.runs and p.nim2 != p.nimony:
      rows.add Row(program: p.name.replace("_", " "), nim2: p.nim2[7 .. ^1], nimony: p.nimony[7 .. ^1])
  let t = tabella(rows):
    colsLabel {"program": "program", "nim2": "Nim 2 prints", "nimony": "Nimony prints"}
    optCssTheme()
  nbTable t

nbText: """
- **backwards end**: `"abcd"[0 ..< ^1]` should leave the last letter out. On Nimony it does not.
- **cast that widens**: `cast[int16](-1'i8)` keeps the sign on Nim 2 and fills with zeros on Nimony.
- **fraction of integers**: `1/3` has 32 bits on Nimony, also in a variable of 64.
- **sine**: each has a sine of its own, and the last digit differs. Both are good answers.
- **sink while lent**: here it is Nim 2 that is wrong, and `5 and 6` is right. A value is lent and handed over in the same call, and is written over while it is still being read. In `both(t, t + one)`, `t` is 5 and `one` is 1. `both` is lent `t`, to read it, and `+` may write its answer over the `t` it is handed (a `sink` parameter). So on Nim 2 `t` is already 6 when `both` reads it.
"""

nbNote("""
On Nimony a module that says `oneLoop()` gets one loop for each long formula, in place of one for each operation. A plugin does it, a program that rewrites the module while it is compiled. Two faults of Nimony
stand between `oneLoop()` and being on for everybody ([decision 0062](../../decisions/)): after a plugin has read a module, an empty procedure stops the compiler, and `let v = e` in a template is refused. Both
are still there, so only a module that says `oneLoop()` gets one loop.
""", nkNim, "One loop for a whole formula")

nbText: """
## Rows that were wrong

Writing programs for the rows of the page *Nim 2 and Nimony* found one that was wrong and one that was not finished. The page said that two seqs of
`Complex[float]` cannot be compared on Nimony: they can, on the old commit too. It said *not tried* for a
constant that holds an empty seq of references: Nimony accepts it. Both rows are corrected. Three
more rows, such as the one on `x += x`, had been checked only in an experiment before this repository. They are right, and now have a program each.

## Is it as fast?
"""

nbText: &"""
A new compiler could also make narry slower. So we built narry with each of the two commits of Nimony and timed the same operations on arrays with both, such as `a + b`, `sum` and `sort`: {ratios(1000).len} cases at a thousand items (four of them on tables of 1,000 by 1,000), {ratios(1_000_000).len} at a million and {ratios(10).len} at ten, five passes, keeping the fastest. In the
middle case narry built by the new commit takes {middle(1000)} times as long as by the old one at a thousand items, {middle(1_000_000)} at a million, and {middle(10)} at ten, where 1 is the same time and more is slower.
The machine, a virtual one with four cores of an Intel Xeon, was noisy, and single cases moved both ways.

Two were slower by a lot at every size from ten items up: the remainder of two floats ({ratio(1000, "a % b")} times at a thousand items) and their floor
division ({ratio(1000, "a // b")} times). Both use Nim's `mod`. The C that the two commits write for `mod` is the same, letter for letter, and a loop
with nothing but `mod` in it takes about the same time with both. So we do not know the cause. The benchmark against NumPy,
which is being built now, will look at them again.

## What this changes for narry

- `reference/PIN` names `c50870a`, of 25 December 2026. narry 0.1.1 is released with it.
- The pin is refreshed with every release and when a new phase of the work on narry opens. [Decision 0081](../../decisions/) records this, and the steps are in [For agents building narry](../../agents/).
- Whoever meets a new difference adds a program, not only a row.
- The programs are not run in CI. With both compilers pinned the answers cannot change.

What the makers of a compiler do with the list is for them to say, not for the library. narry opens no issue elsewhere: the list is
there, and each line of it can be run.

## Sources

- [Nimony](https://github.com/nim-lang/nimony), read and built at `26f2211` and `c50870a`:
  [the commits between them](https://github.com/nim-lang/nimony/compare/26f2211...c50870a).
- The tests of narry on Nimony, on the new commit: as it is, with `-d:narryStop` (a failure stops the program and raises no error), with a backend from outside (the part that computes, written outside the library), with one loop per
  formula, the examples of the user guide, and the comparison with NumPy's values. All pass.
"""

nbSave
