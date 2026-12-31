## Ideas, docs/ideas/index.html: what could be done and is not started. Every idea is written once, in docs/data/roadmap.json
## (`ideas`, the steps that wait in a phase, and the planned side quests of `along`), so it leaves this page when its work starts.
import std/[strformat, strutils, tables, algorithm]
import nimib
import blocks, site

let all = loadIdeas()
let phases = loadRoadmap()

nbInit
nb.doc.filename = docsDir / "ideas" / "index.html"
nb.usePage(section = "Ideas", title = "Ideas · narry", homeHref = "../",
           description = "What narry could do and has not started: where each idea comes from, why it came up, and what speaks for it and against it.")

nbTitle "", "Ideas", """
What we could do and have not started. For each idea: where it comes from, why it came up, why it could be a good idea, and why it could be a bad one.
None of them is promised. What we did decide to do, and when, is on the [Roadmap](../roadmap/).
"""

nbToc

func day(iso: string): string =
  ## 2026-12-29 as 29 December 2026.
  const months = ["January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"]
  let parts = iso.split('-')
  &"{parseInt(parts[2])} {months[parseInt(parts[1]) - 1]} {parts[0]}"

proc story(idea: Idea): string =
  ## Where the idea comes from, why, and what speaks for it and against it.
  let why = if idea.why.len > 0: idea.why else: "Not written down."
  &"""
- **Where it comes from.** {idea.origin}, {day(idea.on)}.
- **Why it came up.** {why}
- **Why it could be good.** {idea.good}
- **Why it could be bad.** {idea.bad}
"""

proc inPart(part: string) =
  ## The ideas of a part of the page, each under its own heading, so that each has an address.
  for (step, phase) in all:
    if step.idea.part != part: continue
    var place = ""
    for p in phases:
      if p.id == phase:
        place = &"\n\nIt is a step that waits in [phase {p.id} of the roadmap](../roadmap/#{slugify(\"Phase \" & p.id & \": \" & p.title)}), `{step.id}`."
    nbText: &"### {step.title}\n\n" & (if step.gives.len > 0: step.gives else: step.what) & place & "\n\n" & story(step.idea)

nbText: """
## The library

What narry could gain, or what could be built on it. The newest first.
"""
inPart "library"

# the status of every step of the phases, to say what a quest still waits for
var stepStatus: Table[string, Status]
for phase in phases:
  for s in phase.steps: stepStatus[s.id] = s.status

proc waits(s: Step): string =
  ## What the quest still waits for, or nothing when it can start.
  var open: seq[string]
  for n in s.needs:
    doAssert n in stepStatus, "roadmap.json: " & s.id & " needs " & n & ", which is not a step of a phase"
    if stepStatus[n] != stDone: open.add "`" & n & "`"
  if open.len > 0: "\n\nIt waits for the step " & open.join(", ") & "."
  else: ""

var nextUp, pool: seq[Step]
for (s, _) in all:
  if s.idea.part != "side": continue
  if s.next > 0: nextUp.add s
  else: pool.add s
nextUp.sort(proc (a, b: Step): int = cmp(a.next, b.next))

proc quests(steps: seq[Step]) =
  for s in steps:
    nbFold(s.title):
      nbText: s.what & waits(s) & "\n\n" & story(s.idea)

nbText: &"""
## Side quests

A side quest is a post that plays with narry, or tells a piece of the history of arrays: [how side quests work](../about-side-quests/), and [the ones that are done](../side-quests/).
{nextUp.len + pool.len} wait here. Press one to read it.
"""

if nextUp.len > 0:
  nbText: """
### Next up

The short list, in the order they will be taken.
"""
  quests nextUp

nbText: """
### The pool

Proposed and not chosen yet, the newest first. Most will not be done.
"""
quests pool

nbText: """
## This site, and how we work

What would make these pages better, or the work of the agents that build narry.
"""
inPart "site"

nbText: &"""
## How an idea gets in, and out

- **In.** Say it, in [an issue]({repoUrl}/issues) or to the agent you work with. It is written in `docs/data/roadmap.json`: under `ideas` when it has no place on the roadmap,
  or as a planned step or side quest. Its `idea` says where it comes from (`from`), when (`on`), why it came up (`why`), and what speaks for it and against it (`good` and `bad`).
  This page is made from that file, and it does not build when an idea has nothing against it. When nobody wrote down why an idea came up, the page says so.
- **Out, because it starts.** The idea moves into a phase of the roadmap as a step, with its text. It leaves this page when somebody starts it.
- **Out, because we drop it.** The ideas are read again when a phase opens and when it ends. A side quest that leaves is kept [with the reason](../about-side-quests/#merged-or-dropped).
"""

nbSave
