#!/usr/bin/env python3
"""Counts what each release of narry took, for the page *Effort*: the agents' part and Pietro's.

    python3 tools/effort.py [--private WHEN.json] [--cache FOLDER] [--no-github]

Run it after a release (AGENTS.md, Steps), from the root of a whole clone. It writes docs/data/effort/effort.json,
which the page reads. Before it, bring up to date the files of docs/data/effort/ that a script can't make:

sessions.tsv  a line for each session, a thread's or the coordinator's. Add the new ones; `kind` is set by hand.
readings.tsv  what each session had used when we looked. A session only gives a running total, so each count adds a
              line, with a new `count`, for every session that worked since the count before. An agent reads the
              total with its tool `get_session` (`external_metadata.usage`).
answers.json  what Pietro said when he was asked how many hours of attention narry took. Ask him again at each release.

WHEN.json is private and never goes in the repository: a list of [time, kind] in UTC, for each message, review and
tap of Pietro's since the last release that was counted, where kind is "message", "review" or "tap". Only totals are
written here. Without it, Pietro's part of a release that is in effort.json already stays as it is.

How a release gets its share. What a session used between two readings is split evenly among its commits on main in that
time, and each commit belongs to the first release published after it. If there is no commit, it is spread over the time
the session was open. What comes after the last release is under "since", and goes to the next one.

The machine time is that of every check on GitHub, by when its run started (needs `gh`; --no-github keeps the numbers
there are). FOLDER keeps GitHub's answers, so a second time is quick.
"""
import argparse, collections, datetime as dt, json, pathlib, re, subprocess
from concurrent.futures import ThreadPoolExecutor

REPO = "repos/pietroppeter/nimarray"  # the name the repository had first: GitHub leads it to narry, and the threads may only ask by it
FIRST = "2026-12-23T18:43"           # the first message of the project
PAUSES = {"likely": (15, 5), "least": (5, 1)}   # a pause up to so many minutes counts, and so many come before each first message
USED = ["cost_usd", "input", "cache_read", "cache_write", "output"]

options = argparse.ArgumentParser()
options.add_argument("--private")
options.add_argument("--cache", default="build/effort")
options.add_argument("--no-github", action="store_true")
options = options.parse_args()
root = pathlib.Path(__file__).resolve().parent.parent
data = root / "docs/data/effort"
cache = root / options.cache
before = json.loads((data / "effort.json").read_text()) if (data / "effort.json").exists() else {"releases": []}
known = {r["version"]: r for r in before["releases"]}


def stamp(text):
    return dt.datetime.fromisoformat(text[:16]).replace(tzinfo=dt.timezone.utc).timestamp()


def clock(t):
    return dt.datetime.fromtimestamp(t, dt.timezone.utc).strftime("%Y-%m-%dT%H:%M")


def run(*command):
    return subprocess.run(command, capture_output=True, text=True, check=True, cwd=root).stdout


def table(name):
    lines = [l.split("\t") for l in (data / name).read_text().splitlines() if not l.startswith("#")]
    return [dict(zip(lines[0], l)) for l in lines[1:]]


def ask(path):
    return json.loads(run("gh", "api", f"{REPO}/{path}"))


def pages(path, key=None):
    """All the items of a list of GitHub's, a hundred at a time."""
    page = 1
    while True:
        got = ask(f"{path}{'&' if '?' in path else '?'}per_page=100&page={page}")
        got = got[key] if key else got
        yield from got
        if len(got) < 100: return
        page += 1


# ---- the releases: 0.1.0, 0.2.0, ... A patch belongs to the release after it.

if options.no_github:
    published = [(r["version"], r["ends"]) for r in before["releases"] if r["version"] != "since"]
else:
    published = sorted(((r["tag_name"].lstrip("v"), r["published_at"][:16]) for r in pages("releases")
                        if re.fullmatch(r"v\d+\.\d+\.0", r["tag_name"])), key=lambda r: r[1])
sessions, readings = {s["session"]: s for s in table("sessions.tsv")}, collections.defaultdict(list)
for r in table("readings.tsv"):
    assert r["session"] in sessions, f"readings.tsv: {r['session']} is not in sessions.tsv"
    readings[r["session"]].append(r)
counts = sorted({r["count"] for rs in readings.values() for r in rs})
assert counts[-1] >= published[-1][1], f"the last count, {counts[-1]}, is before the release of {published[-1][1]}: add a count to readings.tsv"
spans = [(v, FIRST if i == 0 else published[i - 1][1], at) for i, (v, at) in enumerate(published)]
spans.append(("since", published[-1][1], counts[-1]))


def release_at(t):
    return next((v for v, _, end in spans if t < stamp(end)), "since")


# ---- the agents: tokens, and their cost at list price

commits = collections.defaultdict(list)
for record in run("git", "log", "--no-merges", "--format=%ct%x01%b%x02", "HEAD").split("\x02")[:-1]:
    t, body = record.strip("\n").split("\x01")
    if whose := re.findall(r"claude\.ai/code/session_(\w+)", body): commits[whose[-1]].append(int(t))

used = {v: collections.Counter() for v, _, _ in spans}
by_kind = {v: collections.Counter() for v, _, _ in spans}
threads = {v: set() for v, _, _ in spans}
for name, session in sessions.items():
    opened, was = stamp(session["start"]), dict.fromkeys(USED, 0.0)
    for r in sorted(readings[name], key=lambda r: r["count"]):
        until = stamp(r["last"]) + 60
        more = {k: float(r[k]) - was[k] for k in USED}
        assert more["cost_usd"] > -0.01, f"{session['title']}: its total went down at {r['count']}"
        times = [t for t in commits[name] if opened <= t < until] or \
                [opened + 60 * i for i in range(max(1, int((until - opened) / 60)))]
        for v, n in collections.Counter(map(release_at, times)).items():
            for k in USED: used[v][k] += more[k] * n / len(times)
            by_kind[v][session["kind"]] += more["cost_usd"] * n / len(times)
            if session["kind"] != "coordination": threads[v].add(name)
        opened, was = until, {k: float(r[k]) for k in USED}

# ---- the machines of GitHub, and the pull requests

merged, minutes = collections.Counter(), collections.Counter()
if not options.no_github:
    cache.mkdir(parents=True, exist_ok=True)
    end = stamp(counts[-1])
    for p in pages("pulls?state=closed"):
        if p["merged_at"] and stamp(p["merged_at"]) < end: merged[release_at(stamp(p["merged_at"]))] += 1

    def jobs(r):
        kept = cache / f"{r['id']}-{r['run_attempt']}.json"
        if not kept.exists():
            got = [[j["started_at"], j["completed_at"]] for j in pages(f"actions/runs/{r['id']}/jobs", "jobs")
                   if j["conclusion"] != "skipped"]
            if r["status"] != "completed": return got
            kept.write_text(json.dumps(got))
        return json.loads(kept.read_text())

    # GitHub gives at most 1,000 runs of a list, unless it is the list of one workflow
    runs = {r["id"]: r for w in pages("actions/workflows", "workflows") for r in pages(f"actions/workflows/{w['id']}/runs", "workflow_runs")
            if stamp(r["run_started_at"]) < end}
    seconds = lambda text: dt.datetime.fromisoformat(text.replace("Z", "+00:00")).timestamp()
    with ThreadPoolExecutor(12) as many:
        for r, done in zip(runs.values(), many.map(jobs, runs.values())):
            minutes[release_at(stamp(r["run_started_at"]))] += sum(max(0, seconds(b) - seconds(a)) for a, b in done if a and b) / 60

# ---- Pietro: how often he wrote, what he decided, and hours of attention

decided = collections.Counter()
for file in (root / "docs/data/human_decisions").glob("*.yaml"):
    if file.name != "classes.yaml":
        for at in re.findall(r"^- at: *\"?(\d{4}-\d\d-\d\d[T ]\d\d:\d\d)", file.read_text(), re.M):
            decided[release_at(stamp(at.replace(" ", "T")))] += 1


def attention(moments):
    """Hours at the project: each sitting is the time between its first message and its last, and a few minutes before."""
    times, told = sorted(stamp_of(at) for at, _ in moments), {}
    for name, (pause, lead) in PAUSES.items():
        gaps = [b - a for a, b in zip(times, times[1:])]
        sittings = 1 + sum(g > pause * 60 for g in gaps)
        told[name] = round((sum(g for g in gaps if g <= pause * 60) + sittings * lead * 60) / 3600, 1)
    return told


def stamp_of(at):
    return dt.datetime.fromisoformat(at[:19]).replace(tzinfo=dt.timezone.utc).timestamp()


moments = [m[:2] for m in json.loads(pathlib.Path(options.private).read_text())] if options.private else []
releases = []
for v, begins, ends in spans:
    mine = [m for m in moments if stamp(begins) <= stamp_of(m[0]) < stamp(ends)]
    old = known.get(v, {})
    if mine:
        n = collections.Counter(kind for _, kind in mine)
        his = {"messages": n["message"], "reviews": n["review"], "taps": n["tap"], "hours": attention(mine)}
    else:
        his = {k: old["pietro"][k] for k in ["messages", "reviews", "taps", "hours"]} if "pietro" in old else {}
    his["decisions"] = decided[v]
    releases.append({
        "version": v, "begins": begins, "ends": ends, "hours": round((stamp(ends) - stamp(begins)) / 3600, 1),
        "agents": {"threads": len(threads[v]), "cost_usd": round(used[v]["cost_usd"], 2),
                   "tokens": {k: round(used[v][k]) for k in USED[1:]},
                   "kinds": {k: round(c, 2) for k, c in by_kind[v].most_common()}},
        "pietro": his,
        "merged": old.get("merged") if options.no_github else merged[v],
        "machine_minutes": old.get("machine_minutes") if options.no_github else round(minutes[v])})
(data / "effort.json").write_text(json.dumps({
    "about": "What each release of narry took. Written by tools/effort.py, whose first comment says how. Times are UTC. Pietro's part has totals only.",
    "counted": counts[-1], "commit": run("git", "rev-parse", "--short", "HEAD").strip(), "releases": releases}, indent=1) + "\n")
for r in releases:
    print(f"{r['version']:6} {r['hours']:5} h, {r['agents']['threads']:3} threads, ${r['agents']['cost_usd']:8.2f}, "
          f"{sum(r['agents']['tokens'].values()) / 1e6:6.0f} M tokens, {r['merged']} merged, {r['machine_minutes']} machine minutes, his: {r['pietro']}")
