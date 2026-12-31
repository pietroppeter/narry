## devlog: 27 Dec 2026 19:50 research.27 | What narry took | Four days, seven phases and a hundred threads: the time and the tokens of each, beside what we had guessed on the first evening, and what we would do otherwise.
## kind: research
import std/[json, math, strformat, strutils]
import nimib
import tabelline, tabelline/nimib
import ../blocks
import data/what_does_a_plus_b_times_c_cost/chart

nbInit
nb.usePost()

const data = docsDir / "devlog" / "data" / "what_narry_took"
let usage = parseFile(data / "usage.json")
let repo = parseFile(data / "repo.json")
let prs = parseFile(data / "prs.json")
let said = parseFile(data / "said.json")
let counted = parseFile(data / "phases.json")
let estimate = parseFile(data / "estimate.json")
let attention = parseFile(data / "attention.json")
let hisLeast = attention["his_own"][0].getInt
let hisMost = attention["his_own"][1].getInt
let phases = counted["phases"].getElems

func th(n: int): string = insertSep($n, ',')
func usd(x: float): string = "$" & th(int(round(x)))
func usd(j: JsonNode): string = usd(j.getFloat)
func percent(part, whole: float): string = $int(round(100 * part / whole)) & "%"
func whole(j: JsonNode): string = $int(round(j.getFloat))
func one(x: float): string = formatFloat(x, ffDecimal, 1)
proc lines(p: JsonNode, part: string): int = p{"lines_" & part}.getInt
proc clock(s: string): string = s[8 .. 9] & " Dec, " & s[11 .. 15]
proc minutes(s: string): int = parseInt(s[8 .. 9]) * 1440 + parseInt(s[11 .. 12]) * 60 + parseInt(s[14 .. 15])
let begun = said["first"].getStr
let until = said["until"].getStr
proc hoursTo(s: string): int = int(round((minutes(s) - minutes(begun)) / 60))

var messages, reviews, taps: int
for _, d in said["by_day"]:
  messages += d["messages"].getInt
  reviews += d["reviews"].getInt
  taps += d["taps"].getInt
let cost = usage["cost_usd"].getFloat
let merged = prs["merged"].getInt
let threads = usage["threads"].getInt
let posts = repo["posts"]["total"].getInt
let human = repo["human_decisions"]
var split: float   # the cost worked out from the tokens
for _, x in usage["models"]: split += x.getFloat
var allTokens: float
for _, n in usage["tokens"]: allTokens += n.getFloat
proc part(name: string): string = percent(usage["parts"][name].getFloat, split)
proc kindCost(name: string): float = usage["kinds"][name]["cost_usd"].getFloat
let libraryCost = kindCost("build") + kindCost("the main line")
let src = repo["nim"]["src"]["lines"].getInt
let tests = repo["nim"]["tests"]["lines"].getInt
let docs = repo["nim"]["docs"]["lines"].getInt
let written = src + tests
let libraryDays = counted["thread_days"]["library"].getFloat
let pieces = estimate["pieces"].getElems
proc sumOf(which: Slice[int]; field: string; at: int): int =
  for i in which: result += pieces[i][field][at].getInt
proc between(which: Slice[int]; field: string): string =
  th(sumOf(which, field, 0)) & " to " & th(sumOf(which, field, 1))
let ahead = 2 .. pieces.high

nbText: &"""
narry is an array library for Nim, written by agents: many conversations with Claude, steered by Pietro, its author. On the first evening he asked us to keep track of the effort, because at the end there would be an article about it. This is the article. A shorter one,
[What two releases took](../what-two-releases-took/), stopped on the morning of 26 December. This one goes on to {clock(until)} UTC, tells the project phase by phase, and puts it beside the estimate made before the first line of code.

The tokens and their cost are the running total that Claude Code keeps for each session, read on 27 December 2026. The rest was counted in the history of the repository, in its pull requests and, for what Pietro wrote, in the chats. A script, `collect.py`, puts the counts together. No record says which phase a token belongs to: we worked that out from the commits.

## In short
"""

nbNote(&"""
- **Time:** {hoursTo(until)} hours, from the first message on 23 December to the last phase, which is still open.
- **Work:** {threads} threads, {merged} pull requests merged, {posts} posts, and {repo["coverage"]["done"].getInt} of the {repo["coverage"]["total"].getInt} names of the [Array API standard](https://data-apis.org/array-api/latest/), the names that array libraries for Python agreed on. The one left out, `__array_namespace__`, has a use only in Python.
- **Tokens:** worth about **{usd(cost)} at list price**, which is not what was paid.
- **Pietro:** at least {messages} messages and {human["total"].getInt} decisions on record, and between {hisLeast} and {hisMost} hours of attention, by his own estimate.
- **Beside the estimate:** about twice the lines we had guessed for an array library and its linear algebra, in fewer days of work. SciPy and scikit-learn, more than nine tenths of the estimate, are still ahead.
""", nkDone, "What it took")

nbText: """
## The phases

A thread is one conversation with Claude that has a goal, such as a step of the roadmap. Many run at the same time. The work was split into phases, each with a milestone, and this is what each of them took.
"""

block:
  type Row = object
    phase, hours, cost: string
    threads, lines: int
  const short = ["0 · research", "1 · the array", "2 · the standard", "3 · using it", "4 · linear algebra", "5 · the GPU", "6 · the last names"]
  doAssert short.len == phases.len
  var rows: seq[Row]
  for p in phases:
    rows.add Row(phase: short[p["id"].getInt], hours: one(p["hours"].getFloat), threads: p["threads"].getInt,
                 lines: p.lines("src"), cost: usd(p["cost_usd"]))
  let t = tabella(rows, rownameCol = "phase"):
    tabHeader "Seven phases", "cost at list price; the last phase is still open"
    fmtInteger cols("lines")
    colsLabel {"hours": "hours", "threads": "threads", "lines": "lines in src/", "cost": "cost"}
    tabSourceNote "phases.json. A thread that worked in two phases is counted in both. Lines are those added to src/, less those removed."
    optCssTheme()
  nbTable t

block:
  var bars: seq[Bar]
  for p in phases:
    let perHour = p["cost_usd"].getFloat / p["hours"].getFloat
    bars.add Bar(name: $p["id"].getInt & " · " & p["title"].getStr, value: perHour, colour: (if p["id"].getInt == 3: 1 else: 2))
  nbSvg(barChart(bars, "dollars an hour, at list price", "Bar chart: the tokens of each phase, for each hour it was open"),
    "How dense the work was: the tokens of each phase, for each hour it was open, nights included.")

nbText: &"""
What the table cannot say is what each phase was like.

- **Phase 0** wrote almost no library. It read: the arrays of Nim, the standard, thirteen other ecosystems. It also built the site, and the referee, the tool that asks NumPy for the right answers and compares ours with them. It cost {usd(phases[0]["cost_usd"])}, and every later phase used what it built.
- **Phase 1** made the array, and grew while it ran, from 5 steps to 19. It has the most lines, because an array needs its dtypes, its backends, its operators and its brackets before it does anything.
- **Phase 2** filled in the standard in one night: {phases[2]["merged"].getInt} pull requests in {one(phases[2]["hours"].getFloat)} hours. NumPy's answers were already in files, so nobody had to discuss what was right.
- **Phase 3** used the library to write pieces of scikit-learn and SciPy, and is the densest. {phases[3]["threads"].getInt} threads worked in {one(phases[3]["hours"].getFloat)} hours, on examples, on version 0.1 and on Christmas morning.
- **Phase 4** is the longest and the dearest. Linear algebra is part of it. The rest is what a library needs once it exists: a benchmark, a faster matrix product, a C interface, a new name (narry was called nimarray until then), and many side quests, small projects that use the library for something playful or tell a piece of its history.
- **Phase 5** put arrays on a GPU for {usd(phases[5]["cost_usd"])}, less than half of phase 4. Three steps of the same phase had prepared the interface before we wrote the first kernel, a program that runs on the GPU: a backend that records operations, one without `float64`, which most GPUs lack, and functions that are right in `float32`.
- **Phase 6** finishes the last names of the standard and brings the library to Python. It has few lines of Nim in `src/`, because most of its work is packages, guides, measurements and pages.

## What the work was made of

Each thread is counted under the one kind that describes it best. *The main line* is the thread that planned the phases and built many of the steps. *Coordination* is Pietro's conversation with the whole project. It took several sessions, one after the other; every thread is one session.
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
Building the library, the main line included, is {percent(libraryCost, cost)} of the whole. The rest is finding out, explaining and playing. The same can be read in the repository: there are {th(src)} lines of Nim in the library, {th(tests)} in its tests, and {th(docs)}
under `docs/`, where the posts keep their pages, their figures and their data. For each line of the library there are between three and four lines under `docs/`.

We think it is the right proportion for this project, for one reason: Pietro judges the work from the posts, with the code they show, and not from the pull requests. The posts are how he steers. Somebody who reviews every change would need fewer of them.

## Tokens

The sessions handled {th(int(allTokens / 1e6))} million tokens. {percent(usage["tokens"]["cache_read"].getFloat, allTokens)} of them are the same text read again, because a model reads the whole conversation at every step, and what it has already read is cheap. Two models did the work, Fable 5.2 and Opus 5.6. For Opus, a million tokens cost ${usage["prices"]["Opus 5.6"]["output"].getInt} to write, ${usage["prices"]["Opus 5.6"]["cache_write"].getInt} to read for the first time and keep, and $0.20 to read again. Fable costs twice as much, except for reading again.
"""

block:
  type Row = object
    part, tokens, share: string
  var rows: seq[Row]
  for (key, name) in {"cache_write": "text read for the first time, and kept", "cache_read": "the same text, read again",
                      "output": "text written", "input": "text read and not kept"}:
    rows.add Row(part: name, tokens: th(int(round(usage["tokens"][key].getFloat / 1e6))), share: part(key))
  let t = tabella(rows, rownameCol = "part"):
    tabHeader "What is paid for"
    colsLabel {"tokens": "million tokens", "share": "share of the cost"}
    optCssTheme()
  nbTable t

nbText: &"""
Writing is {part("output")} of the cost. Reading is nearly all the rest. So a thread is dear when it is long and when it reads a lot, and much less when it writes a lot: the main line alone, open for the whole project, is {percent(kindCost("the main line"), cost)}.

Part of what every thread reads is ours to choose. The working rules in `AGENTS.md` are read by each thread before it begins:
"""

block:
  type Row = object
    day: string
    lines, words: int
  var rows: seq[Row]
  for day, r in repo["rules_by_day"]:
    rows.add Row(day: day[8 .. 9] & " Dec", lines: r["lines"].getInt, words: r["words"].getInt)
  let t = tabella(rows, rownameCol = "day"):
    tabHeader "How long the working rules were", "at the end of each day"
    fmtInteger cols("lines", "words")
    tabSourceNote "repo.json, from the history of AGENTS.md."
    optCssTheme()
  nbTable t

let rulesFirst = repo["rules_by_day"]["2026-12-23"]["words"].getInt
let rulesLast = repo["rules_by_day"]["2026-12-27"]["words"].getInt

nbText: &"""
They are now about {rulesLast div rulesFirst} times as long as on the first evening. Many of the lines were earned by a mistake, and lines are added far more often than they are taken out.

## Pietro's share

He wrote at least {messages} messages. {reviews} of them are reviews of a page, with {said["review_comments"].getInt} comments in all; of the others, the middle one in length has {said["median_words"].getInt} words. He tapped {taps} times on a card that asked him to choose, and one conversation was a voice call.
"""

block:
  type Row = object
    day: string
    messages, decisions, merged, posts: int
  var rows: seq[Row]
  for day, d in said["by_day"]:
    rows.add Row(day: day[8 .. 9] & " Dec", messages: d["messages"].getInt, decisions: human["by_day"][day].getInt,
                 merged: prs["merged_by_day"][day].getInt, posts: repo["posts"]["by_day"][day].getInt)
  let t = tabella(rows, rownameCol = "day"):
    tabHeader "Day by day"
    colsLabel {"messages": "his messages", "decisions": "his decisions", "merged": "PRs merged", "posts": "posts"}
    tabSourceNote &"UTC. The first day starts at {begun[11 .. 15]}, the last stops at {until[11 .. 15]}."
    optCssTheme()
  nbTable t

nbText: &"""
Of the {human["total"].getInt} decisions on the page [Human decisions](../../human-decisions/), {human["weight"]["own"].getInt} are his own idea or his answer in his own words, and {human["weight"]["ok"].getInt} are a yes to what we recommended. {human["corrects"].getInt} corrected something we had done.

The numbers do not show how much one answer can change. We had proposed `@` for the matrix product, as in Python. He asked how other libraries write it, and after we had looked he chose `∙`. He said yes when we proposed to write programs with the library before doing linear algebra. Those programs showed which lines are awkward to type, and version 0.1 still
had them, but they were found while they could still change. He could not follow a post about eigenvalues, and he was right: it was written for people who know them.

### His attention, in hours

Nobody measured it. Pietro asked for an estimate, then for the least it could be, and for what it would have been if he had read everything. He expected us to be generous. Then he saw the three numbers, and gave his own.
"""

block:
  type Row = object
    name, hours, how: string
  let likely = attention["likely"]
  let least = attention["least"]
  let rows = @[
    Row(name: "the least", hours: whole(least["hours"]),
        how: &"only pauses of up to {least[\"pause\"].getInt} minutes between two messages, and {least[\"before\"].getInt} minute before each stretch"),
    Row(name: "our estimate", hours: whole(likely["hours"]),
        how: &"pauses of up to {likely[\"pause\"].getInt} minutes, and {likely[\"before\"].getInt} minutes of reading before each of {likely[\"sittings\"].getInt} sittings"),
    Row(name: "his own", hours: &"{hisLeast} to {hisMost}", how: "what he thinks it was, after he saw the other three"),
    Row(name: "the most", hours: whole(attention["most_hours"]),
        how: &"every post ({whole(attention[\"posts_hours\"])} hours), everything we wrote to him in the chats ({whole(attention[\"chat_hours\"])}), and writing his own messages ({whole(attention[\"writing_hours\"])})")]
  let t = tabella(rows, rownameCol = "name"):
    tabHeader "Hours of Pietro's attention", "three estimates of ours, and his"
    colsLabel {"hours": "hours", "how": "what is counted"}
    tabSourceNote "attention.json, written by attention.py. The times of his messages are private, and only the totals are here."
    optCssTheme()
  nbTable t

nbText: &"""
He was right about us: our {whole(attention["likely"]["hours"])} hours are just above the top of his range, and the least is at the bottom of it. His is the one to believe, because he was there.

The least and our estimate come from {attention["times_known"].getInt} messages, reviews and taps whose time we know. A pause between two of them is either attention or something else, and nobody can tell which. We count a pause as attention when it is short, and a longer one ends the sitting. So the answer depends on the longest pause we accept: with 10 minutes our estimate would be
{whole(attention["likely_if_pause_is_10"])} hours, and with 20 it would be {whole(attention["likely_if_pause_is_20"])}. Posts he read without writing to us are missed.

The most is a count of words. The {attention["posts"].getInt} posts on the site have about {th(int(round(attention["words_in_posts"].getInt / 1000)) * 1000)}, without the code and what is folded, and at [{attention["reading_speed"].getInt} words a minute](https://www.gwern.net/doc/psychology/linguistics/2019-brysbaert.pdf), the average for adults who read
in English, they take {whole(attention["posts_hours"])} hours. The words of the chats are partly a guess: we counted the project's chat and the two longest threads, {th(attention["words_in_chat_counted"].getInt)} words, and took about 1,000 for each of the other threads, from the nine we looked at. That he writes {attention["writing_speed"].getInt} words
a minute is an assumption. Reading code and playing with the figures would come on top.

## Beside the estimate

The project began with [an estimate](https://pietroppeter.github.io/claude-artifacts/scipy-sklearn-nim/) of what SciPy and scikit-learn in Nim would take. It counted in thread-days: one thread at work for a day, tests included, at {th(estimate["lines_a_day"].getInt)} lines a day, an assumption made after looking at how fast two earlier libraries of Pietro's, nanuq and tabelline, had been written.
It said of itself that it was very rough, 50% either way.
"""

block:
  type Row = object
    piece, lines, days, now: string
  const now = ["done, and more than was asked", "not needed: ours are in plain Nim", "a few examples", "three models, as examples", "ahead", "ahead", "ahead"]
  doAssert now.len == pieces.len
  var rows: seq[Row]
  for i, p in pieces:
    rows.add Row(piece: p["piece"].getStr, lines: between(i .. i, "lines"), days: between(i .. i, "days"), now: now[i])
  let t = tabella(rows, rownameCol = "piece"):
    tabHeader "The estimate of 23 December, and where each piece is"
    colsLabel {"lines": "lines, guessed", "days": "thread-days, guessed", "now": "today"}
    tabSourceNote "estimate.json, copied from the estimate's page."
    optCssTheme()
  nbTable t

nbText: &"""
Only the first two pieces can be compared with something that exists. BLAS and LAPACK are the libraries that NumPy uses for linear algebra. A binding to them is not needed yet: Pietro accepted that large decompositions, which few programs do, are three to five times slower than NumPy's ([decision 0093](../../decisions/#0093-nothing-is-borrowed-for-speed-yet)). What the binding would have given is written in Nim. So we compare them together.
"""

block:
  type Row = object
    what, guessed, happened: string
  let rows = @[
    Row(what: "lines, tests included", guessed: between(0 .. 1, "lines"), happened: th(written)),
    Row(what: "thread-days", guessed: between(0 .. 1, "days"), happened: one(libraryDays)),
    Row(what: "lines in a thread-day", guessed: th(estimate["lines_a_day"].getInt), happened: th(int(round(written.float / libraryDays / 100)) * 100)),
    Row(what: "a first array, on Nim 2 and Nimony", guessed: "a week", happened: $hoursTo(phases[1]["ends"].getStr) & " hours"),
    Row(what: "one model of scikit-learn, checked", guessed: "not said", happened: $hoursTo(phases[3]["ends"].getStr) & " hours")]
  let t = tabella(rows, rownameCol = "what"):
    tabHeader "The array library, guessed and done"
    colsLabel {"guessed": "guessed", "happened": "happened"}
    tabSourceNote "Nimony is a new compiler for Nim. Thread-days: the main line and the threads that built, each from its first sign to its last. Hours are from the first message."
    optCssTheme()
  nbTable t

nbText: &"""
**We guessed too few lines.** The estimate did not count a GPU, a library that C can call, or a backend that records the operations and computes them later. A backend is the part of narry that holds the numbers and computes with them, and there are several. Those beside the plain CPU one are {th(repo["other_backends"].getInt)} lines by themselves. The solvers of linear algebra are ours too, where a binding would have been short.

**We guessed too many days.** A thread at work writes faster than {th(estimate["lines_a_day"].getInt)} lines a day, when the right answers are in a file before it starts. The calendar was shorter still, because threads work side by side: up to {phases[4]["threads"].getInt} of them in the same phase.

**One guess was about Pietro.** The estimate said that his time to review would be the bottleneck. It mostly was not, because the work was arranged around it. A thread merges its own pull request when the tests pass, half of them within {prs["median_minutes_to_merge"].getInt} minutes; what can be undone is done
first and shown after; and there is always a side quest to take while a question waits for him. What did wait for him were names, such as those of the functions for random numbers, releases, the last run of the benchmark, which needed his Mac, and a step about dtypes. We asked him whether an array should be `float32` when a program names no dtype and the backend has no `float64`. The step was built and then waited for his answer. It took three hours in all, and the first GPU backend could not start before it was done.
"""

nbNote(&"""
What is still ahead was guessed at {between(ahead, "lines")} lines and {between(ahead, "days")} thread-days. It is tempting to divide by our speed. We would not trust the result. A function of the standard is a page long and NumPy has its answer. An optimiser, a sparse solver or a tree of scikit-learn
has many right answers, and in the linear algebra phase, the nearest thing we have done, the hard part was knowing which answers are right. The estimate stands until a second piece of SciPy has been built whole.
""", nkQuestion, "And the rest?")

nbText: &"""
## How the way of working changed

On the first evening there were {repo["rules_by_day"]["2026-12-23"]["lines"].getInt} lines of rules, taken from an earlier project. These are the changes that mattered, each with what led to it.

| What led to it | What we do since |
| --- | --- |
| Threads that ran together gave their posts the same letter (the posts of a day were told apart by a letter), and three took the same decision number within a minute | Numbers of posts and decisions are given with the task |
| In an earlier project nothing merged without Pietro, who reads hours later | A thread merges its own work when the tests are green ([0007](../../decisions/#0007-a-thread-merges-its-own-pull-request-when-ci-is-green-releases-wait-for-pietro)) |
| Two open questions to Pietro were too hard to answer as we had asked them, and he wanted more context | A hard decision is made with a [decision quiz](../../decisions/#0013-a-hard-decision-is-made-with-a-decision-quiz): we give him one fact with its context and ask what follows from it, at most three times, and recommend something only at the end |
| A post described a design without its code, and nobody could judge it | A post about code shows the code |
| We proposed an operator for the matrix product before anyone had read how others write it | Research comes before a choice that is hard to reverse |
| Phase 1 went from 5 steps to 19 | A phase opens with [a plan](../../decisions/#0050-a-phase-opens-with-a-step-for-its-plan-whose-article-discusses-what-the-phase-will-do) and closes with [a milestone and a look back](../../decisions/#0042-a-phase-ends-with-a-step-for-its-milestone-whose-post-looks-back-and-plans-ahead) |
| A design from research gave wrong numbers, with no error, in a case that the research had not tried | Research tries its proposal on the cases most likely to break it |
| `a + b` became six times slower in a browser, and every test passed | A change to a shared loop runs the whole benchmark |
| Ideas for side quests went from 28 to 81 in two days | A finished quest proposes at most one, and the list is cleaned at each phase |
| Old posts stopped building when the library moved | A dated post keeps its own copy of what it shows |

The table has a pattern. At first the rules were about **not colliding**: who owns a step, who merges, which number is free. Then they were about **not drifting** away from the goal of a phase, as phase 1 did: plans, milestones, a goal for each phase. The latest are about **not fooling ourselves**, that is, about mistakes that we would not notice: the program that judges our answers is itself tested with wrong ones, a benchmark finds the slow loops that tests cannot see, and posts are
written for readers who do not know the subject.

The looks back are where most of these came from. Each milestone post lists what went badly, and changes the rules in the same pull request. They are the posts of milestones [M2](../milestone-two/), [M3](../milestone-three/), [M4](../milestone-four/), [M5](../milestone-five/) and [M6](../milestone-six/), one for each phase from 1 to 5.

## What we would do otherwise

1. **Plan the phases on the first day.** In phase 1 no thread was responsible for reaching the milestone, and whatever we found to do became a step of that phase.
2. **Let a newcomer try it earlier.** Version 0.1 went out with six awkward lines that we already knew about, such as `asarray([1.0, 2.0])`, which did not compile without an `@` before the bracket. Until then only our own threads had used the library. They had helped to build it, or could open its source when something did not work. A newcomer has only the guide, and gets stuck where we do not.
3. **Have the benchmark earlier, and run all of it.** It came in phase 4, when most of the loops existed. Even then a loop became several times slower twice, and we saw it late, because nobody had run the part that would have told us.
4. **Claim a step without a pull request.** {repo["claims"].getInt} commits did nothing but write a thread's name beside a step of the roadmap, so that no other thread would start it. No step was done twice, so claiming works, but every claim waits for all the tests.
5. **Keep the rules short.** {th(rulesLast)} words are too many to read before a small task. Rules that concern one part of the library could live beside that part.
6. **Fewer side quests at once.** They found real problems and gave the project its charm. They also took {percent(kindCost("side quest"), cost)} of the tokens, more than the build threads, and Pietro is one reader for {posts} posts.

## What the numbers do not say

- **List prices are not a bill.** They are what the tokens would cost if each were bought one by one. What was paid is not in the record we read.
- **The phases are worked out, not read.** A session has one total. We split it evenly among its commits, and each commit belongs to a phase through its pull request. A conversation with no commit is spread over its hours.
- **A thread-day is generous or strict, as you like.** The main line and the threads that built, each from its first sign to its last, give {one(libraryDays)}, with their waiting included. All the threads together give {one(counted["thread_days"]["spans"].getFloat)}.
- **His messages are a minimum.** They were counted in the project's chat, whole, and in the threads where we knew he wrote. The counts are here and the messages are not, because they are private.
- **His hours are estimated, not measured.** A message says when he wrote, and not how long he read, so the least and the most in the table above are far apart.
- **Other repositories are left out**, though some threads worked there too, so their tokens are in the total.

## What this changes for narry

- **The next estimate counts differently**: the lines, the answers whose correctness has to be judged, and the calendar hours, each by itself. Here there were more lines than we had guessed, and less time.
- **The count can be made again.** `collect.py` now counts by phase too. It needs two small files brought up to date first, what each session used and how much Pietro wrote, and its first comment says how.
- **Two things to try in the next phase** come from the list above: a way to claim a step that does not run the tests, and rules that are split by the part of the library they are about.

## Sources

- The repository at commit `{repo["head"].getStr}` with this post added, and its [pull requests](https://github.com/pietroppeter/narry/pulls?q=is%3Apr).
- The usage that Claude Code records for each session, read on 27 December 2026.
- [The estimate](https://pietroppeter.github.io/claude-artifacts/scipy-sklearn-nim/) of 23 December 2026.
- [How many words do we read per minute?](https://www.gwern.net/doc/psychology/linguistics/2019-brysbaert.pdf), Marc Brysbaert, 2019, a review of 190 studies. We read its summary.
- The looks back of the five milestone posts, linked above.
- [What it took](https://pietroppeter.github.io/gleam-in-nim/devlog/what-it-took/), the same question asked of gleam-in-nim, whose way of counting we follow.
"""

nbSave
