## devlog: 24 Dec 2026 X tool.6 | The human decisions | Agents write narry and one person decides: a short record of what he decided, in YAML, and a look back at every decision of phases 0 and 1.
## kind: tooling
import std/[algorithm, os, strformat, strutils]
import nimib
import tabelline, tabelline/nimib
import yammy
import ../blocks
import ../../tools/humandecisions

nbInit
nb.usePost()
nb.builtWith("tools/humandecisions.nim", "The reader of the record and its check, which runs in CI.")
nb.builtWith("docs/data/human_decisions/classes.yaml", "What each class means.")
nb.builtWith("docs/data/human_decisions/2026-12-23-phases-0-1.yaml", "Every decision this post counts.")

let here = docsDir / "devlog" / "data" / "the_human_decisions"
let classes = readClasses()
# this file only, not the whole folder: the post is about phases 0 and 1
let all = readFile(decisionsDir / "2026-12-23-phases-0-1.yaml").fromYaml(seq[HumanDecision], strict = true)

func pct(part, whole: int): string = $((part * 100 + whole div 2) div whole) & "%"
func own(ds: seq[HumanDecision], kind = dkNone): int = ds.count(kind = kind, weight = dwOwn)

var asked, sentBack, reversed: seq[HumanDecision]
for d in all:
  if d.asked.len > 0: asked.add d
  if d.corrects.len > 0: sentBack.add d
  if d.reverses.len > 0: reversed.add d

var onPages, askedOk: int
for d in sentBack:
  if d.about in [dsLook, dsFigures, dsPosts]: inc onPages
for d in asked:
  if d.weight == dwOk: inc askedOk

proc pick(at: string, about: Subject): HumanDecision =
  for d in all:
    if d.at == at and d.about == about: return d
  doAssert false, "no entry at " & at & " about " & $about

func whatAbout(text: string): string =
  ## What a short field of an entry points to, from the entry's own context, for a reader of the two lists.
  case text
  of "the agent's fact": "that Nimony, the new Nim compiler, has no package manager: it has one"
  of "Node presented as a target": "he wants JavaScript for the browser; Node only runs the tests"
  of "the agent's post": "it had results and timings, and not the code"
  of "the agent's dated note": "a remark in a post that a claim had been corrected later"
  of "the recommended option": "ranges that leave out their end, as in Python"
  of "the default of the drawing": "it showed the memory of the array, and not only the numbers"
  of "a proposal made without a survey": "he asked for the survey, which is new work, so a `start`"
  of "Did not understand the rule: explain it better, with context.": "the rule that borrowed code always has a plain Nim version beside it"
  of "Is this only about the reference implementation?": "whether `b = a` shares the numbers; the reference implementation is narry's own backend for the processor"
  of "Not sure I understand the last one.": "a proposal to measure once what it costs to choose the backend at run time"
  of "Is Values, slow and big by design, a design taken from somewhere?": "`Values` is the plain type in which numbers enter and leave a backend"
  of "Why is it not done yet, what is missing?": "a step of the plan that nobody had started"
  else: ""

func explained(text: string): string =
  if whatAbout(text).len > 0: text & " [" & whatAbout(text) & "]" else: text

let nOk = all.count(weight = dwOk)
let design = all.count(kind = dkDesign)
let designOk = all.count(kind = dkDesign, weight = dwOk)
let rules = all.count(kind = dkRule)
let starts = all.count(kind = dkStart)

nbText: &"""
## The findings

narry, an array library for Nim, is written by coding agents, and one person, Pietro, decides.
Each agent works in a *thread*, a conversation of its own. He asked for a record of
what he decides: very short, with a little context, apart from the
[decision records](../../decisions/), which the agents mostly write. This step made it, and
went back over phases 0 and 1 of the plan (the preparation, and the first array) to fill it: an agent, the one that wrote this post, read the project's chat and notes, wrote an entry for each decision and gave it its classes. narry computes nothing on this page: every count is made
from those entries when the page is built. In about 22 hours there are **{all.len} decisions**.

- **{all.own} of {all.len} were his own** ({pct(all.own, all.len)}): decided in his words, with no
  option offered or against the ones offered. {nOk} were an ok to what an agent recommended or
  had built.
- **He leads on the work and is asked about the library.** Of the {rules} rules about how the
  work is done, {all.own(dkRule)} are his own, and so are {all.own(dkStart)} of the {starts}
  requests for something new. Of the {design} decisions about the design of the library,
  {all.own(dkDesign)} are; the other {design - all.own(dkDesign)} were a choice among options an agent gave him, or an ok.
- **He sent something back {sentBack.len} times**, and {onPages} of them were about something he could
  see: a figure, a colour, a post without its code.
- **He reversed himself {reversed.len} times**, always on the same day, a few minutes to about two
  hours later.
- **{asked.len} times he asked a question first.** {askedOk} of these ended in an ok: there the
  judgment is in the question, not in the answer.

The whole record is a page, [Human decisions](../../human-decisions/). Each entry has classes, words from
a fixed list that say what sort of decision it was and how much of it was his. The point of this post
is to try the classes on real decisions and see where they fail.
"""

nbText: """
## Two records, not one

A decision record answers *why is the library like this?* It has a context, a decision and
consequences, it is about a page long, and an agent of a later session reads it before choosing
the same thing in another way. The new record answers *what did the person decide, and where is he pushing?* In an entry,
the situation and the decision take a few short sentences at most, and single words classify it.
"""

nbMermaid """flowchart TD
  P[Pietro decides something] --> H[an entry in the human decisions]
  P --> Q{could a later session choose it differently?}
  Q -->|yes| R[a decision record, written by an agent]
  Q -->|no| N[nothing more]
  H -.->|record: 0026| R
""", "An entry for every decision; a decision record only for some. The entry names its record."

block:
  var withRecord = 0
  for d in all:
    if d.record.len > 0: inc withRecord
  nbText: &"""
Of the {all.len} decisions, {withRecord} ended in a decision record. The others would have left no trace
in the repository except the work that followed: *do side quests when you are blocked on me*,
*the figure does not explain itself*.

## An entry

The record is a folder of [YAML](https://yaml.org) files, a format for data that is easy to
read and to write by hand. This is the entry on the brackets that select
a part of an array, with its long lines folded and without the id of his message. A *card* is a
question with a few options, which he answers with a tap:

```yaml
- at: 2026-12-24 11:27
  phase: 1
  about: brackets
  context: "A card on how a range between brackets reads; the recommended option was Nim's
    spelling with Python's meaning (the end left out)."
  decision: "None of the options: brackets as in Nim, in syntax and in meaning. 1 .. 2 includes
    its end and is preferred over 1 ..< 3, both work, and ^1 is the last instead of -1."
  kind: design
  weight: own
  toward: nim
  corrects: "the recommended option"
  record: "0026"
```

What each line is for:

| | |
| --- | --- |
| `context` | what he was looking at or answering |
| `decision` | what he decided, in a summary: not his words |
| `kind` | what sort of decision |
| `weight` | how much of it was his |
| `toward` | the direction in which it pushes the project, if any, as whoever records it reads it |
| `asked` | what he wanted explained first |
| `reverses` | what of his own it undoes |
| `corrects` | what of the agents' it sends back |
| `record` | the decision records that carry it |

From `toward` down, a line is there only when it has something to say.

### Read with yammy

[yammy](https://github.com/pietroppeter/yammy) is Pietro's YAML library for Nim, and this is its first
use in narry. You describe an entry as a Nim object, and yammy fills it:
"""

nbCode:
  type Entry = object
    at, about, decision, kind, weight, asked: string

  let entries = fromYaml("""
- at: 2026-12-24 11:33
  about: brackets
  decision: "A whole axis is an underscore, as in Arraymancer."
  kind: design
  weight: chose
  asked: "How does Arraymancer do it?"
- at: 2026-12-24 12:02
  about: docs
  decision: "The user guide is kept up to date."
  kind: rule
  weight: own
""", seq[Entry], strict = true)

  for e in entries:
    echo e.kind, ", ", e.weight, ": ", e.decision
    if e.asked.len > 0: echo "  asked first: ", e.asked

nbText: """
A field that is missing stays empty. With `strict = true` a field that the object does not
have is an error, so a typing mistake such as `wieght` is caught. The rest is checked by
`tools/humandecisions.nim`, in CI. It reads each entry into an object, `HumanDecision`, whose classes
are enums. So a word that is not one of them stops the reading, and the message lists the words there are.
Here `here` is the folder of this post's files, and the file has a kind that does not exist:
"""

nbCode:
  try:
    discard readYaml(here / "broken_kind.yaml", seq[HumanDecision])
  except YamlError as e:
    echo e.msg

nbText: """
Then the check asks of each entry whether the decision records it names exist, whether its date is well written, and
whether its text is still short. This is what it says of an entry that is wrong on purpose (`readClasses` reads the file that explains each class):
"""

nbCode:
  let broken = readYaml(here / "broken.yaml", seq[HumanDecision])
  for problem in problems(broken, readClasses()):
    echo problem

nbText: """
There is one file per step that records something, not one long file: two threads that work at
the same time then never write the same file.

## The classes, tried

Pietro named four sorts of decision: creating stuff, pointing stuff, API decisions, and
clarifications, with the last one kept in the context. Tried on the real decisions, the first
three became `start`, `steer` and `design`. Three more were needed for what was left over:
`rule`, `review` and `grant`. This is where the decisions fell, with how much was his own:
"""

block:
  type Row = object
    kind: string
    own, chose, ok, handed, total: int
  var rows: seq[Row]
  for c in classes.kinds:
    rows.add Row(kind: "**" & $c.name & "**", own: all.count(kind = c.name, weight = dwOwn),
      chose: all.count(kind = c.name, weight = dwChose), ok: all.count(kind = c.name, weight = dwOk),
      handed: all.count(kind = c.name, weight = dwHanded), total: all.count(kind = c.name))
  rows.sort(proc (a, b: Row): int = cmp(b.total, a.total))
  let t = tabella(rows):
    fmtMarkdown "kind"
    optCssTheme()
  nbTable t

block:
  var list = "What each means, with one of them:\n\n"
  for c in classes.kinds: list.add "- **" & $c.name & "**. " & c.what & " *" & c.example & "*\n"
  list.add "\nAnd the weights:\n\n"
  for c in classes.weights: list.add "- **" & $c.name & "**. " & c.what & " *" & c.example & "*\n"
  nbText: list

nbText: """
The weight comes from a remark of his: when he only picks the recommended option, "it's not a
real decision by me", it is a light ok. Without the weight, a tap on *Accept all three* and
*brackets as in Nim* would count the same. (*Tessere*, in the list above, is the visual style of this site.)

### Where the classes creak

Five decisions were hard to place. They are the best test of the classes.
"""

nbText: &"""
1. **The dot.** {pick("2026-12-24 15:12", dsOperators).decision} The dot is `∙`, and `@` is Python's operator for the
   same product. The decision is an `ok`, because the card recommended it. But seven minutes earlier he had rejected `@` and proposed a Unicode
   operator with an ASCII way beside it: the card only filled in which one. *The weight of one entry
   misses a decision made over several messages*; the entry before it, his own, has to be
   read with it.
2. **A question that starts work.** He asked whether the roadmap was complete: a clarification, and
   the outlines of the later phases came out of it. Recorded as a `start`. The rule used here: a question goes in `asked` when
   a decision follows it, and is an entry when work follows it.
3. **A leaning.** {pick("2026-12-24 12:58", dsOperators).decision} It is not a decision. It is
   recorded because it leads to the one that came two hours later, which reversed it: the star, `*`, stayed
   the product item by item.
4. **A goal said in passing.** "{pick("2026-12-24 06:23", dsGoal).decision}" It was said while
   deciding what an array operation that fails should do, and it matters more than the decision it came with, because it holds for the whole library. It is a `steer`, and
   it reads like a `rule`.
5. **Grants.** The {all.count(kind = dkGrant)} entries of kind `grant` say little about his judgment. They could be left
   out, and the kind with them. (Most of his approvals of hosts, the sites that the agents may reach, already are left out: only
   the first round is here.)
"""

nbNote("""
Which set of classes to keep:

- **Six kinds and a weight**, as in this post. *Recommended.*
- **His four words only**: creating, pointing, API, with clarifications in the context. Rules and
  reviews go under *pointing*, grants are left out.
- **Six kinds, only the real decisions**: every `ok` is left out of the record, and the weight
  goes with it.

**Pietro's answer**, 24 December 2026: six kinds and a weight. It is itself an `ok`, the first
entry recorded after this post: see [Human decisions](../../human-decisions/).
""", nkQuestion, "For Pietro: the classes")

nbText: """
## Where his judgment pushes

The entries can also say where a decision pushes. This is the reading of the thread that wrote
this post: Pietro did not say it, and may read it another way. The number after each direction is how many entries
have it; some entries have none.
"""

block:
  var towards = classes.towards
  towards.sort(proc (a, b: Class[Toward]): int = cmp(all.count(toward = b.name), all.count(toward = a.name)))
  var list = ""
  for c in towards:
    list.add "- **" & $c.name & "** (" & $all.count(toward = c.name) & "). " & c.what & "\n"
  nbText: list

nbText: &"""
**Show me.** After `factory`, how the work itself is run, this is where he pushes most often: he judges from what he can see. A post without its code
is hard to judge, a figure that needs its caption does not work, the default drawing should
serve someone looking at data. The post
on one `Array` type was accepted after a section showed him where the list of an array's operations was. The first
design had it in one place, the *concepts*, which are Nim's lists of what a type must be able to do, and the new design seemed to have lost it.

**Familiar to Python, until Nim has its own way.** These two pull against each other, and
together they draw a line. Errors are raised, `b = a` shares the numbers and does not copy them, `//` and `%` are
Python's. But ranges and `^1` are Nim's, against the recommendation. The line seems to be this: where Nim
already has a syntax for something, Nim wins; where it does not, NumPy does.

**The specific case first.** The set of backends, the parts of the library that store the numbers and compute, was
closed first: only the library could add one, since generality can wait. Six
steps were moved out of phase 1 when it grew too large. xarray, Python's library for arrays whose axes have names, stayed out
of the array.

**Look at how others did it.** Research came before building, on the first evening. The
proposal for the operators had been made from NumPy, the standard and Nim's manual only, without a look at Arraymancer, the other libraries in Nim and other languages. He stopped it and asked for a survey, and the matrix product
ended with `∙` in place of `@`.

**The factory.** {all.count(toward = dtFactory)} entries are about how the work is run, more than about any other
direction: merging, planning, pauses, a look back at the end of each phase, this record, and the quizzes, in which an agent gives him a fact and asks
what follows from it before he decides.

## The reversals

Only {reversed.len}, all in phase 1:
"""

block:
  var list = ""
  for d in reversed:
    list.add "- **" & $d.about & "**, " & d.time & ". " & d.decision & " It reverses " & d.reverses & ".\n"
  nbText: list

nbText: &"""
In the first two he changed after seeing the thing built or explained. The backends are the
clearest: closed at 05:11, on a question about principles; asked to be open at 06:34, when he
saw the backends' names written in the code. Until then he had been offered two ways: a closed set, which the library calls directly,
or a table of functions, which is cheap to open to others later, but where every call costs a little more. For the operators, he changed after an agent had listed what
the star as matrix product would cost. The third loosens a rule he had just accepted with
a tap. An `ok` is light in this way too: he took part of it back within a quarter of an hour.

## What was sent back

{sentBack.len} times he returned or overrode something the agents had made, or had proposed. In the order they came, each with
its subject and its kind. The words in square brackets, here and in the next list, are added in this post, from the context of the entry:
"""

block:
  var list = ""
  for d in sentBack:
    list.add "- " & explained(d.corrects) & " (" & $d.about & ", `" & $d.kind & "`)\n"
  nbText: list

nbText: """
Several became rules: show the code in a post, survey before proposing an interface, rewrite
instead of adding notes. That is the use of the record for the agents: when the same thing is
sent back twice, it should be a rule in AGENTS.md, the file of rules that every agent reads.

## The questions

What he asked before deciding, in the order he asked, each with its subject:
"""

block:
  var list = ""
  for d in asked: list.add "- " & explained(d.asked) & " *(" & $d.about & ")*\n"
  nbText: list

nbText: """
Many ask for context that the agent had and did not give. One asks whether he had decided
that a program chooses the backend when it runs. He had, an hour and a half earlier: a page of his decisions would have answered it.

## Who records, and when

A record that depends on someone remembering it stops after a week. This is the rule proposed
in decision 0044 and in AGENTS.md:

- **The thread that hears a decision records it**, in its next pull request, in a file of its
  own in `docs/data/human_decisions/`.
- **A decision taken in the project's chat** goes to the thread it affects, which records it.
  When it affects none, the thread that keeps the roadmap does.
- **An entry is written on the day**, in a summary, with the classes. Nothing personal goes in
  it: only what bears on the project.
- **The post that ends a phase reads the record**: what was sent back twice, what was reversed,
  and whether he pushes in other directions than before.
"""

nbNote("""
Is this rule right: each thread records what it hears? The other way is that one thread
collects everything once per phase, as this post did. That costs less while working, but
it loses more: see the next section.

**Pietro's answer**, 25 December 2026: each thread records what it hears. And the post that ends a
phase has a short section that lists and reviews the decisions of that phase
([decision 0044](../../decisions/)).
""", nkQuestion, "For Pietro: who records")

nbText: """
## What was read, and what was not

The entries come from the project's chat, which was read from the first message to the last; from
his answers in the decision records; and from the notes the threads leave for each other. The threads' own conversations
were **not** read one by one. A remark he made only inside a thread, and that no record or
note mentions, is missing. The reviews of pages are the likeliest gap.

Whether an option had been recommended was checked in the records, the notes and some
of the cards, not on every card. The times of decisions made in a thread are those of the notes. The classes were given by one reader, the agent that wrote this post, once. A second reader
might give others.

## What this changes for narry

- A living page, [Human decisions](../../human-decisions/), built from the YAML files.
- `tools/humandecisions.nim` reads and checks them, and CI runs the check.
- yammy joins the dependencies of the pages. The library itself still depends on nothing.
- Decision 0044 and a rule in AGENTS.md, both accepted.

## Sources

- The record: [docs/data/human_decisions](https://github.com/pietroppeter/narry/tree/main/docs/data/human_decisions).
- The [decision records](../../decisions/) of narry, 0001 to 0043.
- [yammy](https://github.com/pietroppeter/yammy), version 0.1.1.
- The project's chat and the threads' notes, which are private: an entry's `source` is the end
  of a message's id, for those who can open it.
"""

nbSave
