## devlog: 25 Dec 2026 Q plan.3 | Milestone M3, and a look back at phase 2 | The core of the standard is here. What works now, compared with NumPy on the page; what a night of many steps at once did well and badly; and which choices deserve a real look.
## kind: plan
import std/[strutils, strformat, json, os, sequtils]
import nimib
import ../blocks
import ../site
import narry
import ../../tools/referee
import ../../tools/conformance
import ../../reference/formulas as formulaValues
import ../../formulas/formulas
from ../../tools/humandecisions import readDecisions, count, dwHanded

include narry/compat/canfail

nbInit
nb.usePost()
nb.builtWith("tools/conformance.nim", "The test the page runs: every case of NumPy's, on one backend.")
nb.builtWith("tests/test_attributes.nim", "What an array says of itself, on every array of NumPy's files. Written for this post.")
nb.builtWith(".github/workflows/ci.yml", "The checks that run on every push, with the changes of this post.")

let here = docsDir / "devlog" / "data" / "milestone_three"
let history = parseFile(here / "history.json")
let ci = parseFile(here / "ci.json")
let speed = parseFile(docsDir / "devlog" / "data" / "every_loop_over_plain_rows" / "measured.json")
let that = history["that_day"]
let phases = loadRoadmap()
let milestones = loadMilestones()

proc phase(id: string): Phase =
  for p in phases:
    if p.id == id: return p

proc milestone(id: string): Milestone =
  for m in milestones:
    if m.id == id: return m

let two = phase("2")
let merges = history["merges"].getElems
let claims = merges.countIt(it["claim"].getBool)
let handed = readDecisions().count(phase = 2, weight = dwHanded)   # the count the list below gives

nbText: &"""
## The milestone

**M3 · {milestone("M3").title}.** {milestone("M3").proof}

narry is an array library for Nim. It follows the [Array API standard](https://data-apis.org/array-api/latest/), which says what the functions of an array library are called and what they do, and NumPy, for the values. M3 ends phase 2. Phase 0 was research and tools, and phase 1 a first, small array, enough for a logistic regression. The *core* is the standard without its two extensions, linear algebra and Fourier transforms, and the [coverage map](../../coverage/) is our page with a row for each name.

- **Reached.** Of the {that["core"].getInt} names of the
  core, {that["core_done"].getInt} are done, and three are for DLPack, the standard's way to hand an array to another library without a copy, which the milestone leaves for later. The
  last one, `__array_namespace__`, is left out: it answers a question that only a Python program has.
- **The phase itself went as planned.** Its {history["at_the_start"].len} steps are the ones it opened with: none was added,
  none was moved. {history["core_done_before"].getInt} names were done when it opened.
- **In this phase the agents**, each a conversation with Claude, **made {handed} choices for Pietro**, narry's author, and {that["proposed"].getInt} decision records waited for him. Four
  deserved a real look: he has answered them all, and they are below.
- **What comes next: the library is used**, on a piece of scikit-learn and a piece of SciPy, and linear algebra comes after. Pietro chose
  this order ([decision 0066](../../decisions/)), and the plan is in [Two ways from here](../two-ways-from-here/).

## What is missing

The coverage map was counted before this post was written, and seven rows outside the extensions
were not done, besides DLPack's three. No step of the phase had been given them.

| Name | What was wrong | Now |
| --- | --- | --- |
| `dtype`, `shape`, `ndim`, `size` | In the library since phase 1, and marked as started. No test compared them with NumPy. | Done: a new test asks them of all the arrays in NumPy's files |
| `device`, `to_device` | Here under other names, `backend(a)` and `to(a, backend)`, since [decision 0015](../../decisions/) | Done, in the same test |
| `__array_namespace__` | Not here | Left out, by a decision |

In Python a function can receive an array without knowing which library made it. It asks the array:
`xp = x.__array_namespace__()`, and then calls `xp.sum(x)`. In Nim the compiler finds the `sum` that
belongs to an `Array` from its type, so nobody has to ask. We proposed to leave the name out, and Pietro accepted it on 25 December
([decision 0063](../../decisions/#0063-three-names-of-the-standard-that-have-another-name-here-or-none)).
"""

nbText: """
## The proof, run on this page

A Python script asked NumPy for its answers, and they are kept in files, bit for bit. The code below, in Nim, reads all of them, makes the same
calls with narry on each backend, and compares every number. A backend is the part of narry that stores the arrays and computes with them. There are two: `bkCpu` computes at once, and `bkTape` records the operations and computes when a number is read.
`conformance` does the work: for each stored case it makes narry's arrays from NumPy's arguments, and compares the dtype and the shape of the answer too.
"""

nbCode:
  for backend in Backend:
    let t = conformance(backend, quiet = true)
    echo backend, ": ", t.casesCompared, " calls to ", t.compared, " functions, ", t.values, " numbers, ", t.errors, " wrong"
    if t.lacking > 0:
      echo "  ", t.lacking, " calls write into an array, which this backend cannot do"
    doAssert t.errors == 0

nbNote("""
Some functions may differ from NumPy in the last digit or two: where NumPy's own answer changes
from one machine to another, a case carries a tolerance
([decision 0009](../../decisions/)). On the day of this post that was so for 290 of the 14,228 stored cases, and the tolerance was two or four units in the last place. Another 96, of complex numbers, had one measured on the size of the whole number. (There are more cases today, and the page runs them all. Its 182 functions are not the 183 names of the core: the files also have the brackets and random numbers, for example, and the attributes of an array, such as `shape`, have a test of their own.) This page is built by Nim 2 and compiled to C. The same comparison runs on
Nimony, the new Nim compiler, and on JavaScript, on every push (`tests/test_referee.nim`).
""", nkDone, "What was checked, and where")

nbText: """
The second proof is the collection of real formulas from scikit-learn, SciPy and textbooks, typed as a user
types them.
"""

nbCode:
  proc toRef(v: Values): RefArray =
    RefArray(dtype: name(v.dtype), shape: v.shape, f: v.f, i: v.i, u: v.u)

  proc everyFormula() {.canFail.} =
    var right = 0
    for c in parseReference(formulaCases).cases:
      var ok = true
      var arguments: seq[Array] = @[]
      for a in c.args: arguments.add asarray(toValues(a.arr, ok), bkCpu)
      var known = false
      let got = compute(c.label, arguments, known)
      if not known: continue
      doAssert compare(c, toRef(values(got))).ok, c.label
      inc right
    echo right, " formulas give NumPy's values"
    for (name, waitsFor) in notYet: echo "not yet: ", name, ", which waits for ", waitsFor

  everyFormula()

nbText: """
## What works now

Six lines that did not work when the phase opened:
"""

nbCode:
  proc sixLines() {.canFail.} =
    var x = asarray(@[3.0, -1.0, 4.0, -1.0, 5.0])
    x[x < 0.0] = 0                              # write where a condition holds
    echo x
    echo x[x > 3.0]                             # read there
    echo x[argsort(x)]                          # items in the order another array gives
    echo variance(x), " ", uniqueValues(x)
    let z = asarray(@[1 + 1'j, 2 - 1'j])
    echo z * conj(z)                            # complex numbers
    echo astype(x ^ 2, dtInt32)                 # a power, and a cast

  sixLines()

proc ns(table, what: string): string =
  let v = speed[table]["1000000"][what].getFloat
  if v < 10: &"{v:.1f}" else: $int(v + 0.5)

block:
  var table = "| A million numbers | Before | Now | NumPy |\n| --- | --- | --- | --- |\n"
  for (what, title) in {"a + b": "`a + b`", "a < b": "`a < b`", "a[mask]": "`a[mask]`", "argmax": "`argmax(a)`",
                        "sort": "`sort(a)`", "exp": "`exp(a)`", "nonzero": "`nonzero(a)`", "uniqueValues": "`uniqueValues(a)`"}:
    table.add &"| {title} | {ns(\"c_before\", what)} | {ns(\"c_after\", what)} | {ns(\"numpy\", what)} |\n"
  nbText: &"""
And it is faster. Nanoseconds for each number, compiled to C, before and after
[the last build step](../every-loop-over-plain-rows/) of the phase, which rewrote the library's loops. All three columns were timed on one machine, a virtual one with an Intel Xeon processor at 2.1 GHz:

{table}
The plain loops of `a + b` and `a < b` now take NumPy's time, and `a[mask]` takes half of it. The other rows are still slower than NumPy's, and the last three by five times or more. For `exp`, and for the sort with which it finds the different values of floats (`uniqueValues`), NumPy has vector code, which computes several numbers at once.
That code is better borrowed than written again. Picking at pairs of positions, `a[rows, cols]`, was found slow after that step: it takes three times as long as
`take`, which picks at one list of positions, on C, and nearly four times in a browser ([Healing a picture](../heal-a-picture/)). In a browser a few things became slower
than before, `nonzero` among them; that post has the list.

## What the phase built

"""
  var steps = "| Step | Kind | Time |\n| --- | --- | --- |\n"
  proc minutes(s: string): int = parseInt(s[8 .. 9]) * 1440 + parseInt(s[11 .. 12]) * 60 + parseInt(s[14 .. 15])
  for s in two.steps:
    if s.id == "milestone-3" or s.post.len == 0: continue
    var took = ""
    for h in history["steps"]:
      if h["id"].getStr == s.id and h["started"].getStr.len > 0:
        let m = minutes(h["done"].getStr) - minutes(h["started"].getStr)
        took = &"{m div 60}:{m mod 60:02}"
    steps.add &"| [{s.title}](../{s.post}/) | {s.kind} | {took} |\n"
  nbText: steps & &"""

Before an agent starts a step it claims it: it writes on the roadmap that the step is its own, so that no other agent takes it. The time, in hours and minutes, runs from the merge of that claim to the merge that finished the step. The whole phase,
from the plan to the last build step, is {merges.len} merges in three hours and a quarter, on the night
between 24 and 25 December, with up to four steps under way at once and a side quest beside them.

## The side quests

A side quest is a post that uses the library for something playful, or tells a piece of the history of arrays. Eight ran beside the steps. None of them changes the library: each uses it for something, and files what it learned.

| Side quest | What it found |
| --- | --- |
| [The Mandelbrot set without a loop](../a-mandelbrot-set-broadcast/) | A row, a column and two lines draw it. The picture showed how much a chain of operations pays for its temporaries, the new array that each operation makes, and that `nonzero` was slow. |
| [The price of a small array](../the-price-of-a-small-array/) | Adding ten numbers took seventy times what a loop takes. A change of twenty lines made it five times faster in a browser, and the last build step started from it. |
| [Three ways to say that a value is missing](../a-number-that-is-not-there/) | Missing values stay out of the array: a masked array is a separate type of under forty lines (decision 0057). |
| [Iverson's examples, run again](../iversons-examples-run-again/) | Twenty-four programs that Kenneth Iverson, who made the array language APL, printed in 1979, checked against his answers. Factorials and binomials are missing: in Python they are SciPy's. |
| [A sound as a picture](../a-sound-as-a-picture/) | The first Fourier transform on narry, written in the page, with tests that the real one will use. |
| [A Nimony plugin that knows arrays](../a-plugin-that-knows-arrays/) | A plugin is a program that Nimony runs while it compiles. One that joins twelve operations into one loop makes them six times faster, but few formulas are that long. The library carries no plugin (decision 0062, proposed). |
| [Healing a picture](../heal-a-picture/) | Nine pixels in ten can go and most of the picture comes back. Reading at pairs of positions was found slow, and `-x ^ 2`, which Nim reads as `(-x) ^ 2`, drew a wall instead of a bell curve. |
| [Fortran 90, the array language in plain sight](../fortran-90-in-plain-sight/) | One of the programs printed in its standard does the opposite of what it says. A diagonal should be a view, and the step that builds it now says so. |

## Looking back

### What went well

- **The plan held.** Phase 1 grew from 5 steps to 19 while it ran. This one kept its {history["at_the_start"].len}. The later phases have steps
  of their own now, so what was found on the way was written there, and did not make this phase longer.
- **Research before the hard choices.** What NumPy does with two arrays of positions, why its complex
  product changes with the processor, and where a loop loses its time were known before anyone built on them.
- **Cases before code.** Every function was written against NumPy's answers, which were already in a file. Nobody had to argue
  about what was right.
- **The side quests paid for themselves.** The price of a small array told the last build step what to do for
  small arrays, and the spectrogram wrote the first Fourier transform, which a later step starts from.

### What went badly

- **A design from research was wrong, and quietly.** The research on speed proposed that an operator
  write its answer over an operand nobody needs any more. On Nim 2 that made `maximum(t, t + a)` compare the sum with
  itself: a wrong number and no error. The step that built it
  [found it](../an-array-nobody-can-name/) by trying the design on hard cases first. The research had tried it on thirteen cases, but in none of them was an array used twice in one line.
- **Two changes that were right alone broke the pages together.** One step added a way to index
  with an array of one number, and another a page with a helper of the same name. Each passed the checks alone. CI, the checks that GitHub runs on every push, caught it when the second was brought up to date with the first.
- **Seven names belonged to nobody.** The milestone counts rows, the plan listed steps, and no one checked that
  each row had a step. That is why seven rows were still open when the last build step was done.
- **Claiming a step costs a merge.** {claims} of the {merges.len} merges only wrote a name beside a step. It
  works, no step was done twice, and it is more than a third of the traffic.

### The human decisions

On the evening of 24 December Pietro wrote: "Keep working and take decision yourself. I will review tomorrow". From then on the agents
chose, and logged each choice. What the record says, taken together:

- **His own are about how we work**: a phase opens with an article that plans it, mixes research and side quests with the building, and ends
  with this section. None is about the array. The night's design was left to the agents.
- **He had sent back none of the agents' choices when this was written.** He had looked at two, and kept both: a cast to the nearest integer, as recommended, and `-x ^ 2` as Nim
  reads it, where the agents had come to suggest refusing it.
- **The agents changed two earlier decisions.** The plan of the next phase moved out of this post and into an article of its own, and
  an operator writes over fewer operands than the research had proposed, after the wrong numbers told above.
- **The rest still waits for him**, and later steps are built on it. That is the cost of a night that kept moving. The
  [Decisions](../../decisions/#waiting-for-pietro) page lists the records, each with the one thing to look at and the other way it could have gone.

Four of the choices left to the agents were worth a real look, because a program would come to rely on them. Pietro
answered them on 25 December:

| Record | The choice | Why look | Pietro's answer |
| --- | --- | --- | --- |
| 0047 | 300.0 as an `int8` becomes 127, and a NaN becomes 0 | A mistake passes without an error | "Ok nearest integer": it stays |
| 0046 | `-x ^ 2` means `(-x) ^ 2` | It is Nim's rule, and the opposite of Python's. The author of [Healing a picture](../heal-a-picture/) typed it right after reading the rule, and got a wrong picture without an error. Refuse it when the program is compiled? | "No refusal": the reading and the parentheses are normal to him |
| 0061 | `pick`, which takes one item along an axis, and `takeWhere`, which takes the items where a mask is true, are public | Two names the standard and NumPy do not have | Both stay public: "they do seem nice" |
| 0051 | `meshgrid([x, y])` takes a list | It is typed often, and Python has no brackets there | It stays: he reads it better with the brackets |

None of the four changed. The names `pick` and `takeWhere` can still change before the first release.

The whole list has only what was decided. The page [Human decisions](../../human-decisions/) has the question behind each line, and these lines need it here:

- *Built as proposed: pairs, as in NumPy* (0048): `a[rows, cols]` takes one item for each row and the column beside it. A mask between the brackets makes the recording backend compute, and then it records again.
- *The patch* is the change of twenty lines from *The price of a small array*.
- *They fail too* (0056): the functions that find unique values, given complex numbers, which have no order here.
- *Loops over plain rows first* (0054) is the order of the work on speed. A plain row is a stretch of numbers that a loop reads straight from memory. The *tape* is the recording backend's list of operations, and it runs them a block of items at a time.
- *On Nim 2 only an operand written as a call* (0058): in `f(x) + b` the program has no name for the answer of `f(x)`, so the sum can be written over it. Decision 0054 let an operator do that with any operand that nobody needs any more.
- *An array is one step of a shared tape* (0058): a tape of a thousand steps runs by itself, or a loop that never reads its numbers would make it grow without end.
- *It stays a toy in the post's folder*: the Fourier transform of *A sound as a picture*.
- *The library carries no plugin* (0062): if one ever joins the library, the two conditions hold for it.
- *Propose to leave it out* (0063): `__array_namespace__`, until Pietro answered.
"""

nbHumanDecisions 2

nbText: &"""
## The checks

CI was looked at again: {ci["runs"].getInt} runs since the last time. {ci["cancelled"].getInt} were cancelled by a newer push, and
{ci["failed"].len} failed, both for a real reason. None was run again to make it pass, so there is no sign of a test that fails by chance.

It has become slower, because there is more to check. The median time of the first twenty runs and of the last twenty, in seconds:

"""

block:
  var table = "| Job | At the start | At the end |\n| --- | --- | --- |\n"
  for (id, title) in {"nim": "Tests on Nim and JavaScript", "nimony": "Tests on Nimony", "pages": "Building the pages"}:
    table.add &"| {title} | {int(ci[\"first_twenty\"][id][\"median\"].getFloat)} | {int(ci[\"last_twenty\"][id][\"median\"].getFloat)} |\n"
  nbText: table & """

The three run side by side, so a push waits about two minutes. Two cheap changes come with this post: the
tests for C and for JavaScript now run at the same time, and what the compiler says about each module, from which the Reference
is made, is kept until the library changes.

## What changes in the rules

| What went badly | The rule |
| --- | --- |
| Names that belonged to nobody | The plan of a phase checks that everything its milestone counts belongs to a step. |
| A design that was wrong | Research that proposes how to build something tries it on the cases most likely to break it, on each compiler, and not only on the ones that show its speed. |
| Choices that pile up | A proposed record carries the one thing to look at and the other way, and the Decisions page lists them. |

Claims stay as they are: that is a fair price for never doing a step twice.

## The split into phases

At the end of a phase we look at the later ones, and ask of each whether it is still right:

"""

block:
  var table = "| Phase | What it proves | Still right? |\n| --- | --- | --- |\n"
  for (id, verdict) in {
      "3": "Yes, and **it comes next**: the formulas above need nothing from linear algebra but one `solve`. It has its [plan](../two-ways-from-here/).",
      "4": "Yes, after phase 3, and planned again then: from what scikit-learn and SciPy called, and from where a fit spent its time.",
      "5": "Yes. DLPack waits there with the C ABI, the way for other languages to call the library. The recording backend is a toy that runs its operations on `bkCpu`. In this phase it learned to keep what it has computed and to work in blocks, and it could be the start of a real one.",
      "6": "Yes. It waits for all the others."}:
    let p = phase(id)
    let before = outlineOf24December(id)
    var proof = ""
    for m in milestones:
      if m.after == id: proof = &"**{m.id}.** " & (if before.milestone.len > 0: before.milestone else: m.title)
    table.add &"| **{id}.** {(if before.title.len > 0: before.title else: p.title)} | {proof} | {verdict} |\n"
  nbText: table

nbText: """

Two phases changed places, and their numbers with them: using the library is now phase 3, with milestone M4, and linear algebra is
phase 4, with M5. The [roadmap](../../roadmap/) and the older posts have the new numbers. What each phase proves stays as it is.

## What this changes for narry

- Six more rows of the [coverage map](../../coverage/) are done, with a test that runs on C, on JavaScript and on Nimony.
- Decision 0063 leaves `__array_namespace__` out, and the coverage map says so.
- The [Decisions](../../decisions/#waiting-for-pietro) page opens with the records that wait for Pietro.
- Using the library comes before linear algebra, and has its steps and its side quests on the [roadmap](../../roadmap/).
- Three rules are new in the page for agents, and CI does two of its builds at once.

## Sources

- The history of the roadmap and the merges of the night, read from git by `history.py`, and the runs of CI, read by `ci.py` (both in
  the fold below).
- The times are from [Every loop over plain rows](../every-loop-over-plain-rows/), which says how they were taken.
- What went well and badly is read from the posts of the phase, linked above, and from the
  [human decisions](../../human-decisions/).
- The [Array API standard](https://data-apis.org/array-api/latest/) says what each name of the core is.
"""

nbSave
