## Counts what each release of narry took, for the page *Effort*: the agents' part and Pietro's.
##
##   nim r tools/effort.nim [--private WHEN.json] [--cache FOLDER] [--no-github]
##
## Run it after a release (AGENTS.md, Steps), from the root of a whole clone. It writes docs/data/effort/effort.json,
## which the page reads. Before it, bring up to date the files of docs/data/effort/ that a script can't make:
##
## sessions.tsv  a line for each session, a thread's or the coordinator's. Add the new ones; `kind` is set by hand.
## readings.tsv  what each session had used when we looked. A session only gives a running total, so each count adds a
##               line, with a new `count`, for every session that worked since the count before. An agent reads the
##               total with its tool `get_session` (`external_metadata.usage`).
## answers.json  what Pietro said when he was asked how many hours of attention narry took. Ask him again at each release.
##
## WHEN.json is private and never goes in the repository: a list of [time, kind] in UTC, for each message, review and
## tap of Pietro's since the last release that was counted, where kind is "message", "review" or "tap". Only totals are
## written here. Without it, Pietro's part of a release that is in effort.json already stays as it is.
##
## How a release gets its share. What a session used between two readings is split evenly among its commits on main in that
## time, and each commit belongs to the first release published after it. If there is no commit, it is spread over the time
## the session was open. What comes after the last release is under "since", and goes to the next one.
##
## The machine time is that of every check on GitHub, by when its run started (needs `gh`; --no-github keeps the numbers
## there are). FOLDER (build/effort) keeps GitHub's answers, so a second time is quick.
import std/[algorithm, json, os, parseopt, sequtils, sets, strformat, strutils, tables]
import asking

const
  first = "2026-12-23T18:43"    # the first message of the project
  # a pause up to so many minutes counts, and so many come before each first message
  pauses = {"likely": (pause: 15, lead: 5), "least": (pause: 5, lead: 1)}
  used = ["cost_usd", "input", "cache_read", "cache_write", "output"]

type
  Row = Table[string, string]
  Use = array[used.len, float]    ## what `used` names, in its order
  Span = tuple[version, begins, ends: string]

var private = ""
var cache = root / "build/effort"
var github = true
for kind, key, value in getopt(longNoVal = @["no-github"]):
  if kind == cmdLongOption and key == "private" and value.len > 0: private = value
  elif kind == cmdLongOption and key == "cache" and value.len > 0: cache = root / value
  elif kind == cmdLongOption and key == "no-github": github = false
  else: quit "nim r tools/effort.nim [--private WHEN.json] [--cache FOLDER] [--no-github]"

let data = root / "docs/data/effort"
let before = if fileExists(data / "effort.json"): parseFile(data / "effort.json") else: %*{"releases": []}
var known: Table[string, JsonNode]
for r in before["releases"]: known[r["version"].getStr] = r

proc table(name: string): seq[Row] =
  let lines = readFile(data / name).strip(leading = false).splitLines.filterIt(not it.startsWith("#"))
  let names = lines[0].split('\t')
  for line in lines[1 .. ^1]:
    var row: Row
    let fields = line.split('\t')
    for i, name in names: row[name] = fields[i]
    result.add row

# ---- the releases: 0.1.0, 0.2.0, ... A patch belongs to the release after it.

var published: seq[tuple[version, at: string]]
if github:
  for r in pages("releases"):
    let tag = r["tag_name"].getStr
    if tag.startsWith("v") and tag.endsWith(".0") and tag.count('.') == 2 and tag[1 .. ^1].allCharsInSet(Digits + {'.'}):
      published.add (tag[1 .. ^1], r["published_at"].getStr[0 ..< 16])
  published = published.sortedByIt(it.at)
else:
  for r in before["releases"]:
    if r["version"].getStr != "since": published.add (r["version"].getStr, r["ends"].getStr)

let sessions = table("sessions.tsv")
var readings: Table[string, seq[Row]]
for session in sessions: readings[session["session"]] = @[]
var lastCount = ""
for r in table("readings.tsv"):
  if r["session"] notin readings: quit "ERROR readings.tsv: " & r["session"] & " is not in sessions.tsv"
  readings[r["session"]].add r
  lastCount = max(lastCount, r["count"])
if lastCount < published[^1].at:
  quit &"ERROR the last count, {lastCount}, is before the release of {published[^1].at}: add a count to readings.tsv"
var spans: seq[Span]
for i, p in published: spans.add (p.version, (if i == 0: first else: published[i - 1].at), p.at)
spans.add ("since", published[^1].at, lastCount)

proc releaseAt(t: int64): int =
  ## Its place in `spans`.
  for i, span in spans:
    if t < stamp(span.ends): return i
  spans.high

# ---- the agents: tokens, and their cost at list price

var commits: Table[string, seq[int64]]
for entry in run("git", "log", "--no-merges", "--format=%ct%x01%b%x02", "HEAD").split('\x02'):
  const mark = "claude.ai/code/session_"
  let at = entry.rfind(mark)
  if at < 0: continue
  let name = entry[at + mark.len .. ^1]
  var stop = 0
  while stop < name.len and name[stop] in IdentChars: inc stop
  commits.mgetOrPut(name[0 ..< stop], @[]).add parseBiggestInt(entry.strip.split('\x01')[0])

var uses = newSeq[Use](spans.len)
var byKind = newSeq[OrderedTable[string, float]](spans.len)
var threads = newSeq[HashSet[string]](spans.len)
for session in sessions:
  let name = session["session"]
  var opened = stamp(session["start"])
  var was: Use
  for r in readings[name].sortedByIt(it["count"]):
    let until = stamp(r["last"]) + 60
    var total, more: Use
    for k, what in used:
      total[k] = parseFloat(r[what])
      more[k] = total[k] - was[k]
    if more[0] <= -0.01: quit "ERROR " & session["title"] & ": its total went down at " & r["count"]
    var moments = commits.getOrDefault(name).filterIt(it >= opened and it < until)
    if moments.len == 0:
      for i in 0 ..< max(1, (until - opened) div 60): moments.add opened + 60 * i
    var share = newSeq[int](spans.len)
    for t in moments: inc share[releaseAt(t)]
    for v, n in share:
      if n == 0: continue
      for k in 0 .. used.high: uses[v][k] += more[k] * n.float / moments.len.float
      byKind[v].mgetOrPut(session["kind"], 0.0) += more[0] * n.float / moments.len.float
      if session["kind"] != "coordination": threads[v].incl name
    opened = until
    was = total

# ---- the machines of GitHub, and the pull requests

var merged = newSeq[int](spans.len)
var minutes = newSeq[float](spans.len)
var checks = newSeq[JsonNode](spans.len)    # the workflow CI alone: what one run of it takes, and how often it ran
if github:
  createDir cache
  let stop = stamp(lastCount)
  for p in pages("pulls?state=closed"):
    if p["merged_at"].kind != JNull and stamp(p["merged_at"].getStr) < stop: inc merged[releaseAt(stamp(p["merged_at"].getStr))]

  # GitHub gives at most 1,000 runs of a list, unless it is the list of one workflow
  var runs: OrderedTable[int64, JsonNode]
  for w in pages("actions/workflows", "workflows"):
    for r in pages("actions/workflows/" & $w["id"].getBiggestInt & "/runs", "workflow_runs"):
      if stamp(r["run_started_at"].getStr) < stop: runs[r["id"].getBiggestInt] = r

  proc kept(r: JsonNode): string = cache / $r["id"].getBiggestInt & "-" & $r["run_attempt"].getInt & ".json"
  var done: Table[int64, JsonNode]    # when each job of a run started and ended
  var asked: seq[JsonNode]
  for id, r in runs:
    if fileExists(kept(r)): done[id] = parseFile(kept(r))
    else: asked.add r
  for i, jobs in jobsOf(asked):
    let times = %jobs.mapIt(%[it["started_at"], it["completed_at"]])
    done[asked[i]["id"].getBiggestInt] = times
    if asked[i]["status"].getStr == "completed": writeFile(kept(asked[i]), $times)
  type Ran = tuple[pulls, merges: int, pullMinutes, mergeMinutes: float, waits, computers, each: seq[float]]
  var ran = newSeq[Ran](spans.len)
  for id, r in runs:
    var (worked, computers) = (0'i64, 0)
    var (starts, ends) = (high(int64), 0'i64)
    for job in done[id]:
      if job[0].kind == JNull or job[1].kind == JNull: continue
      let (a, b) = (seconds(job[0].getStr), seconds(job[1].getStr))
      worked += max(0, b - a)
      if b - a > 2: inc computers       # a job that was skipped lasts no time
      starts = min(starts, a)
      ends = max(ends, b)
    let v = releaseAt(stamp(r["run_started_at"].getStr))
    minutes[v] += worked / 60
    if r["name"].getStr != "CI": continue
    if r["event"].getStr == "pull_request":
      inc ran[v].pulls
      ran[v].pullMinutes += worked / 60
      if r["conclusion"].getStr == "success":
        ran[v].waits.add (ends - starts) / 60
        ran[v].computers.add computers.float
        ran[v].each.add worked / 60
    else:
      inc ran[v].merges
      ran[v].mergeMinutes += worked / 60
  proc middle(x: seq[float]): float = (if x.len == 0: 0.0 else: x.sorted[x.len div 2])
  for v, c in ran:
    # `wait`, `computers` and `minutes` are the middle values of the runs that passed on a pull request
    checks[v] = %*{"wait": rounded(middle(c.waits), 1), "computers": middle(c.computers).int, "minutes": rounded(middle(c.each), 1),
                   "pull_runs": c.pulls, "pull_minutes": c.pullMinutes.toBiggestInt, "merge_runs": c.merges, "merge_minutes": c.mergeMinutes.toBiggestInt}

# ---- Pietro: how often he wrote, what he decided, and hours of attention

var decided = newSeq[int](spans.len)
for file in walkFiles(root / "docs/data/human_decisions/*.yaml"):
  if file.extractFilename == "classes.yaml": continue
  for line in lines(file):
    if line.startsWith("- at:"): inc decided[releaseAt(stamp(line[5 .. ^1].strip(chars = {' ', '"'})))]

proc attention(moments: seq[int64]): JsonNode =
  ## Hours at the project: each sitting is the time between its first message and its last, and a few minutes before.
  let times = sorted(moments)
  result = newJObject()
  for (name, limit) in pauses:
    var sittings = 1
    var sum = 0'i64
    for i in 1 .. times.high:
      let gap = times[i] - times[i - 1]
      if gap > limit.pause * 60: inc sittings
      else: sum += gap
    result[name] = %rounded((sum + sittings * limit.lead * 60) / 3600, 1)

var told: seq[tuple[at: int64, kind: string]]
if private != "":
  for m in parseFile(private): told.add (seconds(m[0].getStr), m[1].getStr)

var releases = newJArray()
for v, span in spans:
  let mine = told.filterIt(it.at >= stamp(span.begins) and it.at < stamp(span.ends))
  let old = known.getOrDefault(span.version, newJObject())
  let his = newJObject()
  if mine.len > 0:
    for (name, kind) in {"messages": "message", "reviews": "review", "taps": "tap"}: his[name] = %mine.countIt(it.kind == kind)
    his["hours"] = attention(mine.mapIt(it.at))
  elif "pietro" in old:
    for name in ["messages", "reviews", "taps", "hours"]:
      if name in old["pietro"]: his[name] = old["pietro"][name]
  his["decisions"] = %decided[v]
  let tokens = newJObject()
  for k in 1 .. used.high: tokens[used[k]] = %uses[v][k].toBiggestInt
  let kinds = newJObject()
  for (kind, cost) in toSeq(byKind[v].pairs).sortedByIt(-it[1]): kinds[kind] = %rounded(cost, 2)
  releases.add %*{
    "version": span.version, "begins": span.begins, "ends": span.ends,
    "hours": rounded((stamp(span.ends) - stamp(span.begins)) / 3600, 1),
    "agents": {"threads": threads[v].len, "cost_usd": rounded(uses[v][0], 2), "tokens": tokens, "kinds": kinds},
    "pietro": his,
    "merged": if github: %merged[v] else: old{"merged"},
    "machine_minutes": if github: %minutes[v].toBiggestInt else: old{"machine_minutes"},
    "checks": if github: checks[v] else: old{"checks"}}
save data / "effort.json", %*{
  "about": "What each release of narry took. Written by tools/effort.nim, whose first comment says how. Times are UTC. Pietro's part has totals only.",
  "counted": lastCount, "commit": run("git", "rev-parse", "--short", "HEAD").strip, "releases": releases}
for r in releases:
  let agents = r["agents"]
  var tokens = 0'i64
  for _, n in agents["tokens"]: tokens += n.getBiggestInt
  echo &"""{r["version"].getStr:6} {r["hours"].getFloat:5} h, {agents["threads"].getInt:3} threads, ${agents["cost_usd"].getFloat:8.2f}, """,
    &"""{tokens.float / 1e6:6.1f} M tokens, {r["merged"]} merged, {r["machine_minutes"]} machine minutes, his: {r["pietro"]}"""
