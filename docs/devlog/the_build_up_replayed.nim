## devlog: 27 Dec 2026 14:00 tool.15 | The build-up, replayed | Four days in half a minute: a slider that goes back to the first commit, and the parts of the library that light up on the way.
## kind: tooling
import std/[json, algorithm, strformat, strutils]
import nimib
import ../blocks
import data/the_build_up_replayed/[moment, tiles]

nbInit
nb.usePost()
const here = docsDir / "devlog" / "data" / "the_build_up_replayed"
let history = parseFile(here / "history.json")
let hour = history["start"].getStr[11 .. 12].parseInt * 60 + history["start"].getStr[14 .. 15].parseInt
proc day(minute: int): int = 23 + (minute + hour) div 1440

var steps, quests, functions, posts, waits: seq[int]
var written, firstEvening, ideas = 0
for phase in history["phases"]:
  let side = phase["id"].getStr == "side"
  for s in phase["steps"]:
    if side: inc ideas
    else:
      inc written
      if s["written"].getInt.day == 23: inc firstEvening
    if s["done"].kind != JNull:
      if side: quests.add s["done"].getInt
      else:
        steps.add s["done"].getInt
        waits.add s["done"].getInt - s["written"].getInt
for section in history["sections"]:
  for f in section["functions"]:
    if f["done"].kind != JNull: functions.add f["done"].getInt
for p in history["posts"]: posts.add p[0].getInt
sort functions
sort waits
proc on(list: seq[int]; d: int): int =
  for m in list:
    if m.day == d: inc result
proc linesAt(d: int): int =
  for pair in history["lines"]:
    if pair[0].getInt.day <= d: result = pair[1].getInt
let lastDay = history["end"].getInt.day
let halfHours = functions[functions.len div 2] div 60

nbText: """
A finished thing hides how it was made. The [roadmap](../../roadmap/) shows today's plan, with every phase in its place, and it is easy to believe that it was always so.

It was not, and nothing is lost: each version of the roadmap is in git, with its hour, and so is each version of the list of functions. Here they are again. Press *play*, or drag.
"""

nbInteractive("replay", still(history), """
**narry, from the first commit on.** A tile is a step of the roadmap. It appears when somebody wrote it down, is half full while a thread works on it, and full when it is done. The small ones are the functions of the Array API standard. Press a tile to read its name, or the number of a release to go there. The hours are UTC.
""")
nbAppScript "data/the_build_up_replayed/replay.nim"

nbHowMade &"""
`history.py` goes through every version of two files in git, the roadmap and the coverage map. For each step and each function it keeps the minute of the commit that wrote it down, of the one that started it and of the one that finished it. The posts, the releases and the length of the library come from git too.

The tiles are then drawn once, for the last moment, when this page is built. The script knows three numbers for each, and changes only which of four ways a tile is drawn, so it is quick on a phone and there is something to see without it. This is all it does at each moment:

{codeOf("replay.nim", "show")}

Both files are whole at the end of the page.
"""

var table = "| December | steps done | side quests | functions | posts | lines at the end |\n|---|---|---|---|---|---|\n"
for d in 23 .. lastDay:
  table.add &"| {d} | {steps.on(d)} | {quests.on(d)} | {functions.on(d)} | {posts.on(d)} | {linesAt(d)} |\n"

nbText: &"""
## What it shows

**The plan was mostly not there.** On the first evening the roadmap had {firstEvening} of its {written} steps. The others were written down while the work went on, and half of those that are done were done within {waits[waits.len div 2] div 60} hours of being written. Move slowly through the 24th and see phases 4 to 7: a few tiles, far apart, where there are rows today.

**The functions came all at once.** Half of the {functions.len} were done {halfHours} hours after the first commit, and {functions.on(24)} on the 24th alone. That is what a good foundation gives: once a backend answers a few requests, a function is a few lines. The days before and after look slower, and they are where the foundation, the speed and the wrong answers were.

**Most of the library's lines are from the first two days.** It had {linesAt(25)} at the end of the 25th and has {linesAt(lastDay)} now. The posts did not slow down: there are {posts.len}.

{table}
The last day stops at {clock(history["end"].getInt, hour)}. A thing counts as done when its pull request was merged, which is a little after the work itself.

## What it does not show

- **What was given up.** {history["left"].getInt} steps and side quests were written down once and are not there any more: merged into another, or dropped. They have no tile.
- **Where a step was before.** Some moved from one phase to another, and the phases themselves were numbered again on the third day. Each tile stands where it ended.
- **Who decided.** The page [Human decisions](../../human-decisions/) has that, hour by hour too.

## What this changes for narry

- When the library is released, the phases leave the home page, and this is where they go: the home page will link here.
- The history stops at the commit it was read from. `history.py` reads it again in half a minute, and the release of 0.3.0 will do that, so that the slider ends there.
- It asks for a roadmap that is data, in git, with a name for each step that never changes. The stage we hand to the next library should have that from its first day.

## Sources

- This repository's history: every version of [`docs/data/roadmap.json`](https://github.com/pietroppeter/narry/blob/main/docs/data/roadmap.json) and [`docs/data/coverage.json`](https://github.com/pietroppeter/narry/blob/main/docs/data/coverage.json) up to commit `{history["commit"].getStr[0 .. 7]}`.
- What the days cost in hours and tokens is another question, answered for the first two releases in [What two releases took](../what-two-releases-took/).
"""

nbSave
