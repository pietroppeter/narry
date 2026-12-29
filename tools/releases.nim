## Reads from GitHub what each release of narry took, patches too, for the page *Effort* (the section *What a release takes*).
##
##   nim r tools/releases.nim
##
## Run it once the workflows of a new release have ended, from the root of a whole clone; it needs `gh` and takes less than a minute. It
## writes docs/data/effort/releases.json, which the page reads. There is nothing to type for a new release: the pull request that raised the
## version is found in git's history, and its times, its checks and what ran at the tag are GitHub's.
##
## The one thing GitHub does not know is what the agents used. To measure it, read the running total of the thread that makes the
## release (`get_session`, `external_metadata.usage`) when it starts and when it ends, and write the difference in
## docs/data/effort/release_usage.json, with what else is in it.
import std/[algorithm, json, sequtils, strformat, strutils, tables, times]
import asking

var known: Table[int64, seq[JsonNode]]   # the jobs of a run that ended

proc learn(runs: seq[JsonNode]) =
  let missing = runs.filterIt(it["id"].getBiggestInt notin known)
  for i, jobs in jobsOf(missing):
    known[missing[i]["id"].getBiggestInt] = jobs.filterIt(it["completed_at"].kind != JNull)

proc took(runs: seq[JsonNode]): JsonNode =
  ## How long somebody waits for these runs, which start together, and how long the machines worked, in minutes.
  learn runs
  var jobs: seq[JsonNode]
  for r in runs: jobs.add known[r["id"].getBiggestInt]
  if jobs.len == 0: return %*{"wait": 0, "machines": 0, "jobs": 0}
  var worked = 0'i64
  for j in jobs: worked += max(0, seconds(j["completed_at"].getStr) - seconds(j["started_at"].getStr))
  let wait = jobs.mapIt(seconds(it["completed_at"].getStr)).max - runs.mapIt(seconds(it["run_started_at"].getStr)).min
  %*{"wait": rounded(wait / 60, 1), "machines": rounded(worked / 60, 1), "jobs": jobs.len}

proc median(numbers: seq[float]): float =
  let s = sorted(numbers)
  if s.len mod 2 == 1: s[s.len div 2] else: (s[s.len div 2 - 1] + s[s.len div 2]) / 2

# the pull request that raised the version to each release: the package had another name first
var raised: Table[string, int]
for line in run("git", "log", "--reverse", "-G^version", "--format=%H %s", "--", "narry.nimble", "nimarray.nimble").splitLines:
  let at = line.rfind("(#")
  if at < 0 or not line.endsWith(")"): continue
  for change in run("git", "show", "--format=", line.split(' ')[0], "--", "narry.nimble", "nimarray.nimble").splitLines:
    if change.startsWith("+version") and '"' in change:
      let version = change.split('"')[1]
      if version notin raised: raised[version] = parseInt(line[at + 2 .. ^2])
      break

var releases = newJArray()
for r in ask("releases?per_page=100").getElems.sortedByIt(it["published_at"].getStr):
  let tag = r["tag_name"].getStr
  let version = tag.strip(trailing = false, chars = {'v'})
  let number = raised[version]
  let pull = ask(&"pulls/{number}")
  var asked: seq[string]
  for c in ask(&"pulls/{number}/commits?per_page=100"):
    asked.add "actions/runs?head_sha=" & c["sha"].getStr & "&event=pull_request&per_page=50"
  var checks: seq[JsonNode]
  for answer in askAll(asked): checks.add answer["workflow_runs"].getElems
  let last = checks.filterIt(it["head_sha"] == pull["head"]["sha"])
  let built = ask(&"actions/runs?event=release&branch={tag}&per_page=50")["workflow_runs"].getElems
  doAssert built.allIt(it["status"].getStr == "completed"), version & ": a workflow of the release is still running"
  let files = r["assets"].getElems.mapIt(it["name"].getStr)
  let atTag = took(built)
  atTag["workflows"] = %sorted(built.mapIt(it["name"].getStr))
  atTag["failed"] = %built.filterIt(it["conclusion"].getStr != "success").mapIt(it["name"].getStr)
  atTag["wheels"] = %files.countIt(it.endsWith(".whl"))
  atTag["libraries"] = %files.countIt(it.endsWith(".tar.gz"))
  releases.add %*{
    "version": version, "pull": number, "files": pull["changed_files"], "opened": pull["created_at"], "merged": pull["merged_at"],
    "published": r["published_at"], "checks": took(last), "all_checks_machines": took(checks)["machines"], "tag": atTag}

# the usual checks: the last pull requests' runs that passed, apart by whether the library's jobs ran
let passed = ask("actions/workflows/ci.yml/runs?event=pull_request&status=success&per_page=30")["workflow_runs"].getElems
learn passed
var usual = newJObject()
for (kind, ofLibrary) in {"site": false, "library": true}:
  var waits, machines: seq[float]
  for r in passed:
    if known[r["id"].getBiggestInt].anyIt(it["name"].getStr.startsWith("nim (")) == ofLibrary:
      let it = took(@[r])
      waits.add it["wait"].getFloat
      machines.add it["machines"].getFloat
  if waits.len > 0:
    usual[kind] = %*{"runs": waits.len, "wait": rounded(median(waits), 1), "machines": rounded(median(machines), 1)}
for r in releases: echo r["version"].getStr, " ", r["pull"], " ", r["checks"], " ", r["all_checks_machines"], " ", r["tag"]
echo usual
usual["runs"] = %passed.len
usual["from"] = passed[^1]["run_started_at"]
usual["to"] = passed[0]["run_started_at"]

save root & "/docs/data/effort/releases.json", %*{
  "about": "What each release of narry took on GitHub, in minutes. Written by tools/releases.nim, whose first comment says how. Times are UTC.",
  "read": now().utc.format("yyyy-MM-dd'T'HH:mm"), "usual": usual, "releases": releases}
