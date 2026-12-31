## devlog: 27 Dec 2026 14:00 tool.15 | The build-up, replayed | Four days in half a minute: a slider that goes back to the first commit, and the parts of narry, an array library for Nim, that light up on the way.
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

It was not, and nothing is lost: each version of the roadmap is in git, with its hour, and so is each version of the list of functions, those of the Array API standard for Python's array libraries. Here they are again. A Python script read them just after the release of 0.3.0, and a small Nim program, compiled to JavaScript, fills the tiles in your browser. narry computes nothing on this page: it is what the replay is about. Press *play*, or drag.
"""

nbInteractive("replay", still(history), """
**narry, from the first commit on.** A tile is a step of the roadmap, one well defined piece of work. It appears when somebody wrote it down, is half full while an agent, a conversation with Claude, works on it, and full when it is done. Its colour is the kind of step, such as purple for building, green for tools, blue for research and gold for a side quest, a playful project beside the plan. The small ones are the functions of the Array API standard, full once narry has them. Press a tile to read its name, or the number of a release to go there. The hours are UTC.
""")
nbAppScript "data/the_build_up_replayed/replay.nim"

nbHowMade &"""
`history.py` goes through every version of two files in git, the roadmap and the coverage map (the list of functions). For each step and each function it keeps the minute of the commit that wrote it down, of the one that started it and of the one that finished it. The posts, the releases and the length of the library come from git too.

The tiles are then drawn once, for the last moment, when this page is built. The script, `replay.nim`, knows three numbers for each tile: the minutes at which it was written down, started and done. It changes only which of four ways a tile is drawn (hidden, empty, half full or full), so it is quick on a phone. Without the script, the page still shows the tiles of the last moment. The procedure `show` is all that runs at each moment. It chooses the look of every tile, then writes the date and the counts above them:

{codeOf("replay.nim", "show")}

Both files are whole at the end of the page.
"""

var table = "| December | steps done | side quests | functions | posts | lines at the end |\n|---|---|---|---|---|---|\n"
for d in 23 .. lastDay:
  table.add &"| {d} | {steps.on(d)} | {quests.on(d)} | {functions.on(d)} | {posts.on(d)} | {linesAt(d)} |\n"

nbText: &"""
## What it shows

**The plan was mostly not there** at the start. On the first evening the roadmap had {firstEvening} of its {written} steps, not counting the side quests. The others were written down while the work went on, and half of those that are done were done within about {waits[waits.len div 2] div 60} hours of being written down. Move slowly through the 24th and see phases 4 to 7: a few tiles, far apart, where there are rows today, and none yet in phase 5, about arrays on a GPU.

**The functions came all at once.** Half of the {functions.len} were done {halfHours} hours after the first commit, and {functions.on(24)} on the 24th alone. That is what a good foundation gives: once a backend, the part of narry that stores the arrays and computes with them, answers a few requests, such as a sum along an axis, a function is a few lines: `mean` is a sum and a division.

The days before and after look slower, and they are where the foundation, the speed and the wrong answers were. The first research, the tests that take NumPy's answers as the right ones and the first backend came before nearly all the functions. Faster loops came after, and corrections, as when narry [lost eigenvalues](../eigenvalues-that-were-lost/) of a matrix.

**Most of the library's lines are from the first two days.** It had {linesAt(25)} at the end of the 25th and has {linesAt(lastDay)} where the slider ends. The posts slowed down less: {posts.on(26)} on the 26th, the most of any day, and {posts.on(27)} on the 27th. There are {posts.len} in all.

The table counts what was finished on each day. The lines are all those of the library's Nim files, comments and empty lines included, without the tests and the site.

{table}
The last day stops at {clock(history["end"].getInt, hour)}. A thing counts as done when its pull request was merged, which is a little after the work itself.

## What it does not show

- **What was given up.** {history["left"].getInt} steps and side quests were written down once and are not there any more: merged into another, or dropped. They have no tile.
- **Where a step was before.** Some moved from one phase to another, and phases 3 and 4 swapped their numbers on the third day. Each tile stands in the phase where it ended.
- **Who decided.** The page [Human decisions](../../human-decisions/) has what Pietro, narry's author, decided, hour by hour too.

## What this changes for narry

- The home page shows the phases while the library is being built. The plan is that the phases leave it when 0.3.0, the complete library, is released, and that the home page links to this post instead.
- The history stops at the commit it was read from. `history.py` reads the history again in half a minute, and the release of 0.3.0 will do that, so that the slider ends there. (It did, on 28 December.)
- A replay like this one needs a roadmap that is data, in git, with a name for each step that never changes. Our template for the next library, made of this repository's rules, tools and site, should have that from its first day.

## Sources

- This repository's history: every version of [`docs/data/roadmap.json`](https://github.com/pietroppeter/narry/blob/main/docs/data/roadmap.json) and [`docs/data/coverage.json`](https://github.com/pietroppeter/narry/blob/main/docs/data/coverage.json) up to commit `{history["commit"].getStr[0 .. 7]}`.
- What the days cost in hours and tokens is another question, answered for the first two releases in [What two releases took](../what-two-releases-took/).
"""

nbSave
