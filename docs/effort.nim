## Effort, docs/effort/index.html: what narry takes, from the agents and from Pietro, release by release. Its numbers are in
## docs/data/effort/, written by tools/effort.nim, which runs after a release (AGENTS.md, Steps).
import std/[algorithm, json, math, os, sequtils, strformat, strutils, times]
import nimib
import tabelline, tabelline/nimib
import blocks
import devlog/data/what_does_a_plus_b_times_c_cost/chart

const data = docsDir / "data" / "effort"
let
  told = parseFile(data / "effort.json")
  made = parseFile(data / "releases.json")
  usage = parseFile(data / "release_usage.json")["releases"]
  answer = parseFile(data / "answers.json")["answers"].getElems[^1]
  guess = parseFile(data / "estimates.json")
  releases = told["releases"].getElems.filterIt(it["version"].getStr != "since")
  since = told["releases"].getElems[^1]
  newest = releases[^1]["version"].getStr

func th(x: float): string = insertSep($int(round(x)), ',')
func usd(x: float): string = "$" & th(x)
func one(x: float): string = formatFloat(x, ffDecimal, 1)
proc day(at: string): string = parse(at[0 .. 9], "yyyy-MM-dd").format("d MMMM")
proc tokens(r: JsonNode): float =
  for _, n in r["agents"]["tokens"]: result += n.getFloat
proc cost(r: JsonNode): float = r["agents"]["cost_usd"].getFloat
proc attention(r: JsonNode; which: string): float = r["pietro"]["hours"][which].getFloat
proc total(of1: proc (r: JsonNode): float): float =
  for r in releases: result += of1(r)

let
  allTokens = total(tokens)
  allCost = total(cost)
  likely = total(proc (r: JsonNode): float = attention(r, "likely"))
  least = total(proc (r: JsonNode): float = attention(r, "least"))
  machines = total(proc (r: JsonNode): float = r["machine_minutes"].getFloat / 60)
  hours = total(proc (r: JsonNode): float = r["hours"].getFloat)
  billion = one(allTokens / 1e9) & " billion"
let
  eachRelease = made["releases"].getElems      # patches too
  lastMade = eachRelease[^1]
  usualSite = made["usual"]["site"]
  usualLibrary = made["usual"]{"library"}
proc minutes(x: JsonNode): string = th(x.getFloat)
proc between(r: JsonNode; a, b: string): float =
  proc at(s: string): DateTime = parse(s, "yyyy-MM-dd'T'HH:mm:ss'Z'", utc())
  float((at(r[b].getStr) - at(r[a].getStr)).inMinutes)
proc span(minutes: float): string =
  if minutes < 100: th(minutes) & " min" else: one(minutes / 60) & " h"
proc saidTotal(what: string): float = total(proc (r: JsonNode): float = r["pietro"][what].getFloat)
proc tokenTotal(what: string): float = total(proc (r: JsonNode): float = r["agents"]["tokens"][what].getFloat)

proc usualText(): string =
  result = &"For comparison, the usual checks take {minutes(usualSite[\"wait\"])} minutes for a pull request that changes only this site"
  if usualLibrary != nil: result.add &", and {minutes(usualLibrary[\"wait\"])} for one that changes the library"
  result.add &". These are the middle values of the last {made[\"usual\"][\"runs\"].getInt} pull requests checked before {day(made[\"read\"].getStr)}."
proc libraryWait(): string =
  if usualLibrary != nil: &", and {minutes(usualLibrary[\"wait\"])} for the library" else: ""
proc check(what: string): float = releases[^1]["checks"][what].getFloat       # one test of a pull request, in the newest release
proc perChange(what: string): float =
  ## In the newest release, for each pull request that was merged.
  let r = releases[^1]
  (if what in r: r[what] else: r["checks"][what]).getFloat / r["merged"].getFloat
proc usageText(): string =
  var parts: seq[string]
  for version, u in usage: parts.add &"at most {usd(u[\"at_most_usd\"].getFloat)} at list price for {version}, with {u[\"with\"].getStr}"
  parts.join("; ")

nbInit
nb.doc.filename = docsDir / "effort" / "index.html"
nb.usePage(section = "Effort", title = "Effort · narry", homeHref = "../",
           description = "What narry takes, release by release: the tokens its coding agents use, and the hours of attention Pietro gives.")

nbTitle "", "Effort", &"""
Coding agents write narry, and Pietro directs them. This page counts what each side has put in: the agents'
tokens and Pietro's hours of attention. We count again after each release. The last count is of
{day(told["counted"].getStr)} and goes up to narry {newest}.
"""

nbToc

nbText: &"""
## Up to narry {newest}

- **The agents** used {billion} tokens in {th(hours)} hours, from the first message of the project to the release. At
  list price they cost {usd(allCost)}.
- **Pietro** gave between {answer["from"].getInt} and {answer["to"].getInt} hours of attention, by his own estimate of
  {day(answer["on"].getStr)}. Ours, for the same time, is about {th(likely)} hours, and at least {th(least)}. Up to narry {guess["release"].getStr} we have
  [three estimates](#three-estimates): {th(guess["least"].getFloat)}, {th(guess["average"].getFloat)} and {th(guess["most"].getFloat)} hours.
- **GitHub's computers** ran our tests and built this site for {th(machines)} hours.

## Release by release

Each row begins when the release before it was published. The first begins with the first message of the project, on
{day(releases[0]["begins"].getStr)} 2026. A patch, such as 0.1.1, counts in the row after it.
"""

block:
  type Row = object
    release, published, tokens, cost, attention: string
  var rows: seq[Row]
  for r in releases:
    rows.add Row(release: r["version"].getStr, published: parse(r["ends"].getStr[0 .. 9], "yyyy-MM-dd").format("d MMM"), tokens: th(tokens(r) / 1e6),
                 cost: usd(cost(r)), attention: one(attention(r, "likely")))
  rows.add Row(release: "all", published: "", tokens: th(allTokens / 1e6), cost: usd(allCost),
               attention: one(likely))
  let t = tabella(rows, rownameCol = "release"):
    colsLabel {"tokens": "million tokens", "cost": "at list price", "attention": "Pietro's hours"}
    colsAlign alRight, cols("tokens", "cost", "attention")
    tabSourceNote "Pietro's hours are our estimate."
    optCssTheme()
  nbTable t

nbSvg(barChart(releases.mapIt(Bar(name: "narry " & it["version"].getStr, value: tokens(it) / 1e6, colour: 1)),
               "million tokens", "The tokens the agents used for each release"),
      "The agents' effort: tokens used for each release.")
nbSvg(barChart(releases.mapIt(Bar(name: "narry " & it["version"].getStr, value: attention(it, "likely"), colour: 0)),
               "hours", "Pietro's hours of attention for each release"),
      "Pietro's effort: hours of attention for each release, by our estimate.")

nbText: &"""
Since narry {newest} the agents have used {th(tokens(since) / 1e6)} million tokens more, up to the count. They will be in
the row of the next release.

## What a release takes

The rows above count all the work between two releases. This section is about the release itself: raising the version, checking
that it installs, and publishing it. Patches have a row here too.

**What we do.** An agent opens a pull request that raises the version and completes the list of changes. Since 0.3.0 its
checks also rehearse the release: they install narry on five systems, and build and try every file that the
release will have. The agent then writes the notes, and Pietro gets a link and the notes to paste. After the release an agent installs it from
where a user would.

**What Pietro does.** He says when, and publishes the release on GitHub, which makes the tag. A release such as 0.3.0 also has a post, which he reads
before it goes online; a patch only adds to the post there is. Two things were needed once and are done: narry's entry in the list
of Nim packages, and the permission to publish on PyPI, where Python packages are.

**What GitHub's computers do.** When the release is published they build its files, try each on its own system, attach them to the release and
send the Python package to PyPI. For {lastMade["version"].getStr} they made {lastMade["tag"]["wheels"].getInt} files
for Python and {lastMade["tag"]["libraries"].getInt} compiled libraries for C, and everything was ready
{minutes(lastMade["tag"]["wait"])} minutes after the tag.
"""

block:
  type Row = object
    release, checks, open, wait, tag: string
  var rows: seq[Row]
  for r in eachRelease:
    let built = r["tag"]["jobs"].getInt > 0
    rows.add Row(release: r["version"].getStr, open: span(between(r, "opened", "merged")), checks: minutes(r["checks"]["wait"]) & " min",
                 wait: span(between(r, "merged", "published")), tag: if built: minutes(r["tag"]["wait"]) & " min" else: "–")
  let t = tabella(rows, rownameCol = "release"):
    colsMove cols("open", "checks", "wait", "tag"), after = "release"
    colsLabel {"open": "pull request open", "checks": "its checks", "wait": "merged to published", "tag": "build at the tag"}
    colsAlign alRight, cols("open", "checks", "wait", "tag")
    tabSourceNote "Read from GitHub. The checks are those of the last version of the pull request. Up to 0.2.0 nothing was built at the tag."
    optCssTheme()
  nbTable t

nbText: &"""
*Pull request open* and *merged to published* are mostly time spent waiting: for the checks, for other work to be merged, for the post, or for
Pietro's yes. They don't say how long anybody worked.

{usualText()}

The build at a tag takes longer because it covers five systems, and the slowest is the Mac with an Intel processor. The computers work on
all of them at once, so for {lastMade["version"].getStr} those {minutes(lastMade["tag"]["wait"])} minutes were
{minutes(lastMade["tag"]["machines"])} minutes of machine time, and all the checks of its pull request took {minutes(lastMade["all_checks_machines"])} more.

**What we can't tell.** We don't know how much of Pietro's time a release takes: his messages about it are mixed with those
about everything else. We know what the agents used for {usage.len} releases only, and only as a highest figure, because the same threads did other
work: {usageText()}.

## The agents

A token is a piece of a word: what a model reads and writes is counted in tokens. Nearly all of these were read, not written. At
each step an agent reads its whole conversation again, and that is {th(100 * tokenTotal("cache_read") / allTokens)}% of the
tokens. They cost little each, because the model has kept them from the step before. The agents wrote
{one(tokenTotal("output") / 1e6)} million tokens, which is {one(100 * tokenTotal("output") / allTokens)}% of all.

The cost is what the tokens would cost at the public price of the models. It is not a bill.

This is what the agents worked on:
"""

block:
  const named = {"the main line": "the thread that leads the work, from the first day", "build": "building the library",
                 "side quest": "side quests", "research": "research", "tools and site": "tools and this site",
                 "coordination": "coordination between the threads", "release": "the releases and their posts"}
  type Row = object
    work, cost, share: string
    sort: float
  var rows: seq[Row]
  var seen: float
  for (kind, name) in named:
    let c = total(proc (r: JsonNode): float = r["agents"]["kinds"]{kind}.getFloat)
    seen += c
    rows.add Row(work: name, cost: usd(c), share: th(100 * c / allCost) & "%", sort: c)
  doAssert abs(seen - allCost) < 1, "effort.json has a kind of work that this page does not name"
  rows = rows.sortedByIt(-it.sort)
  let t = tabella(rows, rownameCol = "work"):
    colsHide "sort"
    colsLabel {"cost": "at list price", "share": "share"}
    colsAlign alRight, cols("cost", "share")
    optCssTheme()
  nbTable t

nbText: &"""
## Pietro

Pietro decides what is built, answers questions, and reviews the pages, mostly on his phone. Up to narry {newest} we have the time of
{th(saidTotal("messages"))} messages, {th(saidTotal("reviews"))} reviews of a page and {th(saidTotal("taps"))} taps on a question.
{th(saidTotal("decisions"))} of his decisions are on the page [Human decisions](../human-decisions/).
"""

block:
  type Row = object
    release: string
    messages, reviews, decisions: int
    attention: string
  var rows: seq[Row]
  for r in releases:
    let p = r["pietro"]
    rows.add Row(release: r["version"].getStr, messages: p["messages"].getInt, reviews: p["reviews"].getInt,
                 decisions: p["decisions"].getInt, attention: one(attention(r, "least")) & " to " & one(attention(r, "likely")))
  let t = tabella(rows, rownameCol = "release"):
    colsLabel {"attention": "hours"}
    colsAlign alRight, "attention"
    tabSourceNote "Hours: the lowest figure, and our estimate. Totals only: the messages and their times are private."
    optCssTheme()
  nbTable t

nbText: &"""
We estimate the hours from the times of his messages. If he writes twice within 15 minutes, we count the time between as
attention, and we add 5 minutes before the first message of each sitting. For the lowest figure these are 5 minutes and 1
minute. Some hours are missing: the posts he read without writing to us, and some messages whose time we don't have.

### Three estimates

We make three estimates, up to narry {guess["release"].getStr} ({day(guess["until"].getStr)}). The first two are the ones above. The third is what it
would have taken to read everything:
"""

block:
  type Row = object
    name, hours, since, how: string
  proc row(name, which, how: string): Row =
    Row(name: name, hours: th(guess[which].getFloat), since: th(guess["since"][which].getFloat), how: how)
  let rows = @[
    row("the least", "least", "only pauses of up to 5 minutes between two messages count"),
    row("the average", "average", "pauses of up to 15 minutes count"),
    row("the most", "most", "every post and every reply was read once, and each message written at 40 words a minute")]
  let t = tabella(rows, rownameCol = "name"):
    colsLabel:
      hours: "hours in all"
      since: "since " & parse(guess["since"]["from"].getStr[0 .. 9], "yyyy-MM-dd").format("d MMM")
      how: "what it assumes"
    colsAlign alRight, cols("hours", "since")
    optCssTheme()
  nbTable t

nbText: &"""
The most is the roughest. It takes 238 words a minute for reading, the average speed of adults who read English in silence, and
[What narry took](../devlog/what-narry-took/) says where that comes from. None of the three counts the time spent watching a film or trying a page.

His own answer is the best we have, because he was there: between {answer["from"].getInt} and {answer["to"].getInt} hours, up to
{day(answer["until"].getStr)}. We ask him again at each release.

## GitHub's computers

A change is a pull request that was merged. Before the merge GitHub's computers test it, and after the merge they test it once more and build
this site. Many of them work at the same time, so there are two ways to count. For the checks of one pull request of narry {newest}:

- **We waited** about {th(check("wait"))} minutes, until the last computer was done.
- **The computers worked** about {th(check("minutes"))} minutes in all, because there were {th(check("computers"))} of them, each with its own part.

This section counts the second. A change of narry {newest} took {th(perChange("machine_minutes"))} minutes of it on average:

- about {th(perChange("pull_minutes"))} minutes before the merge, because a pull request was tested {one(perChange("pull_runs"))} times on average: once when it was opened, and
  again after each correction;
- about {th(perChange("merge_minutes"))} minutes for the run after the merge;
- about {th(perChange("machine_minutes") - perChange("pull_minutes") - perChange("merge_minutes"))} minutes for work that only some changes need, such as building the Python package on five systems.

In the first release a change took {th(releases[0]["machine_minutes"].getFloat / releases[0]["merged"].getFloat)} minutes. Since then we have tested each change about as often, but each test became larger, because we kept adding
checks, on more computers:
"""

block:
  type Row = object
    release, wait, computers, times, each: string
  var rows: seq[Row]
  for r in releases:
    let (c, merged) = (r["checks"], r["merged"].getFloat)
    rows.add Row(release: r["version"].getStr, wait: th(c["wait"].getFloat) & " min", computers: $c["computers"].getInt,
                 times: one((c["pull_runs"].getFloat + c["merge_runs"].getFloat) / merged), each: th(r["machine_minutes"].getFloat / merged) & " min")
  let t = tabella(rows, rownameCol = "release"):
    colsLabel {"wait": "we waited", "computers": "computers", "times": "times tested", "each": "their work for a change"}
    colsAlign alRight, cols("wait", "computers", "times", "each")
    tabSourceNote "The wait and the computers are the middle values for one test of a pull request. The times tested include the one after the merge."
    optCssTheme()
  nbTable t

nbText: &"""
After 0.3.0 we made the checks lighter: a change that touches only this site is no longer tested as if it changed the library. The usual wait is now
{minutes(usualSite["wait"])} minutes for the site{libraryWait()}.

The computers cost nothing, because narry is public. [Why the checks took ten minutes](../devlog/why-the-checks-took-ten-minutes/)
tells how.

## How we count

An agent's session only tells how much it has used so far. So we read every session after a release, and take away what it had used
at the count before. A thread that worked on two releases is split between them by its commits, evenly, so its share in each is an
approximation. The rows of 0.1.0 and 0.2.0 depend on this more, because no count was made just after those
releases.

What a release takes is read from GitHub by [tools/releases.nim](https://github.com/pietroppeter/narry/blob/main/tools/releases.nim),
also after a patch. For the rest, who counts next brings the readings up to date and runs
[tools/effort.nim](https://github.com/pietroppeter/narry/blob/main/tools/effort.nim), whose first comment says how. This page
then changes by itself.

## Read more

- [Weight](../weight/): what narry and this site weigh for who downloads them.
- [What two releases took](../devlog/what-two-releases-took/): the first count, up to 0.2.0.
- [What narry took](../devlog/what-narry-took/): the seven phases up to 0.3.0, what we had guessed on the first evening, and
  what we would do otherwise.
- [Why the checks took ten minutes](../devlog/why-the-checks-took-ten-minutes/): the machine time, day by day.
"""

nbSave
