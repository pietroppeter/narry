## devlog: 26 Dec 2026 09:20 tool.10 | What two releases took | Three days, 87 threads and 275 pull requests: the time, the tokens and Pietro's own share, up to the eve of narry 0.2.0.
## kind: tooling
import std/[json, math, strformat, strutils]
import nimib
import tabelline, tabelline/nimib
import ../blocks

nbInit
nb.usePost()

const data = docsDir / "devlog" / "data" / "what_two_releases_took"
let usage = parseFile(data / "usage.json")
let repo = parseFile(data / "repo.json")
let prs = parseFile(data / "prs.json")
let said = parseFile(data / "said.json")

func th(n: int): string = insertSep($n, ',')
func usd(x: float): string = "$" & th(int(round(x)))
func usd(j: JsonNode): string = usd(j.getFloat)
func percent(part, whole: float): string = $int(round(100 * part / whole)) & "%"

var messages, reviews, taps: int
for _, d in said["by_day"]:
  messages += d["messages"].getInt
  reviews += d["reviews"].getInt
  taps += d["taps"].getInt
let cost = usage["cost_usd"].getFloat
let merged = prs["merged"].getInt
let posts = repo["posts"]["total"].getInt
let human = repo["human_decisions"]
var hours: int
for _, h in repo["commits"]["hours_by_day"]: hours += h.getInt
var split: float   # the cost worked out from the tokens
for _, x in usage["models"]: split += x.getFloat
let tokens = usage["tokens"]
var allTokens: int
for _, n in tokens: allTokens += n.getInt
proc part(name: string): string = percent(usage["parts"][name].getFloat, split)
proc kind(name: string): string = usd(usage["kinds"][name]["cost_usd"])

nbText: &"""
narry is an array library for Nim, written by agents: many conversations with Claude, steered by Pietro, its author. Each conversation that has a goal is a *thread*. The two releases of the title are 0.1, which came out
on 25 December and got two small updates on the same day, and 0.2.0, which was in preparation when the count stopped.

Pietro asked for a recap of the effort at this release, before the long one that will close the project. This is the short one. It counts from the first message, on 23 December
2026 at 18:43 UTC, to 26 December at 09:05, when the project was near the end of phase 4, linear algebra and Fourier transforms. The [roadmap](../../roadmap/) has seven phases, numbered from 0 to 6.

The numbers come from three places: the repository and its pull requests on GitHub, the usage that Claude Code records for each conversation, and Pietro's messages. A Python script, `collect.py`, at the end of this page, counts the first two. An agent counted the messages apart, in the file `said.json`.

## In short
"""

nbNote(&"""
- **Time:** two days and fourteen hours. {hours} of those 62 hours have a commit in them.
- **Work:** {usage["threads"].getInt} threads, {merged} pull requests merged, {posts} posts, and {repo["coverage"]["done"].getInt} of the {repo["coverage"]["total"].getInt} names of the [Array API standard](https://data-apis.org/array-api/latest/), the list of functions and other names that narry follows. Three versions came out on the way: 0.1.0, 0.1.1 and 0.1.2, the two updates.
- **Tokens:** worth about **{usd(cost)} at list price**, which is not what was paid. Tokens are the pieces of text that a model reads and writes. Half of the cost is Fable 5.2 and half Opus 5.6, the two Claude models that did the work.
- **Pietro:** at least {messages} messages, most of them short, {reviews} of them reviews of a page, and {taps} taps on a decision card, a question in the chat with the possible answers to choose from. {human["total"].getInt} decisions of his are on record, and the times he left a choice to the agents are among them.
""", nkDone, "What it took")

nbText: """
## Day by day
"""

block:
  type Row = object
    day: string
    messages, merged, posts, decisions: int
  var rows: seq[Row]
  for day, d in said["by_day"]:
    rows.add Row(day: day[8 .. 9] & " Dec", messages: d["messages"].getInt, merged: prs["merged_by_day"][day].getInt,
                 posts: repo["posts"]["by_day"][day].getInt, decisions: human["by_day"][day].getInt)
  let t = tabella(rows, rownameCol = "day"):
    tabHeader "Four dates, two and a half days"
    colsLabel {"messages": "his messages", "merged": "PRs merged", "posts": "posts", "decisions": "his decisions"}
    tabSourceNote "UTC. The first day starts at 18:43, the last stops at 09:05."
    optCssTheme()
  nbTable t

nbText: &"""
Half of the pull requests merged within {prs["median_minutes_to_merge"].getInt} minutes of being opened. A thread merges its own work when the tests are green
([decision 0007](../../decisions/#0007-a-thread-merges-its-own-pull-request-when-ci-is-green-releases-wait-for-pietro)), so that is mostly the time the tests take. Some of the {merged} are small: before it starts, a thread puts its name on a step of the roadmap, so that no other thread does the same work, and that is a pull request of its own.

## What the work was made of

Each thread is counted under the one kind that describes it best, a choice made by hand. *The main line* is the thread that planned the phases and built many of the steps between them.
*Coordination* is the conversation that Pietro has with the whole project, which starts threads and passes messages between them. It took {usage["coordinators"].getInt} sessions, one after the other; every thread is one session.
"""

block:
  type Row = object
    kind: string
    sessions: int
    cost, share: string
  var rows: seq[Row]
  for name, k in usage["kinds"]:
    rows.add Row(kind: name, sessions: k["sessions"].getInt, cost: usd(k["cost_usd"]), share: percent(k["cost_usd"].getFloat, cost))
  let t = tabella(rows, rownameCol = "kind"):
    tabHeader "Where the tokens went", "at list price"
    colsLabel {"sessions": "sessions", "cost": "cost", "share": "share"}
    tabSourceNote "usage.json, from the running total of each session."
    optCssTheme()
  nbTable t

nbText: &"""
Building the library is the largest line, and still about a quarter of the whole. The side quests come close to it: {kind("side quest")} for {usage["kinds"]["side quest"]["sessions"].getInt} of them,
against {kind("build")} for the build steps outside the main line. They are play with a purpose: each uses the library for something or tells a piece of its history, and ends by saying what that taught us.

One thread stands out, the main line. *{usage["largest"][0]["title"].getStr}* took {usd(usage["largest"][0]["cost_usd"])}, more than three times the next one.
It was open from the first evening to the last morning.

## Tokens and prices

The sessions handled {th(allTokens div 1_000_000)} million tokens, and {percent(tokens["cache_read"].getFloat, allTokens.float)} of them are the same text read again. A model reads the whole conversation at every
step, and what it has read before is kept in a cache, at a much lower price.
"""

block:
  type Row = object
    part, tokens, share: string
  var rows: seq[Row]
  for (key, name) in {"cache_write": "text read for the first time, and kept", "cache_read": "the same text, read again",
                      "output": "text written", "input": "text read and not kept"}:
    rows.add Row(part: name, tokens: formatFloat(tokens[key].getFloat / 1e6, ffDecimal, 1) & " M", share: part(key))
  let t = tabella(rows, rownameCol = "part"):
    tabHeader "What is paid for"
    colsLabel {"tokens": "tokens", "share": "share of the cost"}
    optCssTheme()
  nbTable t

nbText: &"""
What the models wrote, code and posts and messages and thinking, is {part("output")} of the cost. The largest part is taking things in: files, web pages, the output of a test.
So to make a thread cheaper, reading less helps more than writing less.

Fable 5.2 costs twice as much as Opus 5.6 for each token, except for text read again from the cache, which costs the same for both. By our estimate Fable accounts for {usd(usage["models"]["Fable 5.2"])}, and Opus for {usd(usage["models"]["Opus 5.6"])}.

## Pietro's share

He wrote at least {messages} messages. {reviews} are reviews, and of the others the middle one in length has {said["median_words"].getInt} words. In a review he reads a page, mostly on his phone, comments on what he selects, and sends the comments all at once,
{said["review_comments"].getInt} of them in all. One conversation was a voice call of about {said["voice_minutes"].getInt} minutes, about the post for the first release. It is not in the count of messages.

What those messages decided is public, on the page [Human decisions](../../human-decisions/):
"""

block:
  type Row = object
    weight, meaning: string
    n: int
  var rows: seq[Row]
  for (key, meaning) in {"own": "his idea, or his answer in his own words", "ok": "yes to what the agents recommended",
                         "handed": "left to the agents, on purpose", "chose": "one of the options they gave him, and not one they recommended"}:
    rows.add Row(weight: key, n: human["weight"][key].getInt, meaning: meaning)
  let t = tabella(rows, rownameCol = "weight"):
    tabHeader $human["total"].getInt & " decisions, by how much of each was his"
    colsLabel {"n": "decisions", "meaning": "what it means"}
    tabSourceNote "The files of docs/data/human_decisions, written by the threads that heard each decision."
    optCssTheme()
  nbTable t

nbText: &"""
More than half are his own, and {human["corrects"].getInt} of the {human["total"].getInt} sent back or overruled something the agents had done. For every message he wrote, about one pull request was merged.
No pull request has a review or a comment of his on its code: he steers by reading the posts and by using what they describe.

## What this does not say

- **List prices are not a bill.** They are what the same tokens would cost if each were bought one by one. What was really paid is not in the record we read.
- **One thread is missing**, the one that wrote this post: Claude Code gives the total of a session only when the first answer in it is complete, and this post was written during that answer. The threads that were still at work at 09:05 are counted up to about then.
- **The split between the two models is an estimate.** The total, {usd(cost)}, is in the record. How much of it each model cost is not, and we worked it out. Some of the {usage["kinds"]["coordination"]["sessions"].getInt} sessions of coordination and some threads used both models. The record gives the tokens and the total cost of a session, and since one model costs twice as much as the other,
  the cost tells how much of the session each did. The two estimates add up to {usd(split)}, {percent(split - cost, cost)} more than the recorded total.
- **His messages are counted in the project's chat, whole, and in {said["threads_read"].getInt} threads**, chosen because we knew he wrote there. There may be a few more in the others. The counts are here and the messages are not, because they are private.
- **His hours are not measured.** Messages say when he wrote, not how long he read.
- **The other repositories are left out**: a few changes to yammy (his YAML library for Nim), to his skills (instructions for Claude) and to the [snowflake for the Playdate](../a-snowflake-with-a-crank/), a small game console, were made by the same threads, so their tokens are in the total and their pull requests are not.

## Names of threads

Pietro also asked whether threads should be renamed from time to time. Collecting these numbers gave an answer from experience. A title is how a person finds a thread in a long list, so it should follow
the goal: the title *Iterate on the Abaco look* had become wrong once this site, whose first look was called Abaco, had [another look](../the-look-iterated/). But the roadmap names the owner of a step by the title of its thread, and there a new title breaks the link: the main line, for
example, still owns {repo["steps"]["owned_by_an_old_title"]["Build narry, phase by phase"].getInt} steps under its earlier names, such as *Set up the narry stage*, and nobody finds a thread of that name in the list. So a thread takes a new title when its goal changes, and the list of sessions keeps the titles it had before.

## What this changes for narry

- **The recap can be made again.** `collect.py` counts the repository and GitHub by itself. What a program can't ask for is in two small files: `sessions.tsv`, what each session used, which the script adds up, and `said.json`, how much Pietro wrote.
  For the long article of phase 6, the last one, those two are brought up to date, and the rest follows.
- **Nobody has to keep a diary of the effort.** A log written by hand was detailed for a day and a half, and then thin. What was done is in the roadmap, the pull requests and the posts already,
  and what it used is in the record of each session.
- **Two rules are in the [working rules](../../agents/)**, the file of instructions that the agents of narry follow: when a thread takes a new title, and where the effort is counted.

## Sources

- The repository at commit `{repo["head"].getStr}`, and its [pull requests](https://github.com/pietroppeter/narry/pulls?q=is%3Apr).
- The usage that Claude Code records for each session, read on 26 December 2026.
- [What it took](https://pietroppeter.github.io/gleam-in-nim/devlog/what-it-took/), the same question asked of gleam-in-nim, Pietro's port of the Gleam compiler to Nim, whose way of counting this post follows.
"""

nbSave
