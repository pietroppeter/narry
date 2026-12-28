#!/usr/bin/env python3
"""Asks GitHub for every run of narry's checks and counts them: python3 measure.py FOLDER, from the root of a whole clone.

The answers are kept in FOLDER, so a second time asks only for what is missing. It writes history.json beside this file: how
long each pull request waited, the machine time of each day, and how much of it tested the same files again. A run that was
started again by hand is counted once, with its last attempt. It needs `gh`, and the branches of the pull requests:
    git fetch origin '+refs/pull/*/head:refs/prs/*'
"""
import collections, datetime, hashlib, json, math, pathlib, re, statistics, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

REPO = "repos/pietroppeter/narry"
UNREAD = re.compile(r"^(docs/|stage/|tools/clips/|\.claude/|(AGENTS|CLAUDE|README|CHANGELOG)\.md$|\.gitignore$)")  # as in ci.yml, 28 December
LIBRARY = ("nim", "gpu", "browsers")                                                          # `nim` is also the start of nimony
kept = pathlib.Path(sys.argv[1]); kept.mkdir(exist_ok=True)
seconds = lambda text: datetime.datetime.fromisoformat(text.replace("Z", "+00:00")).timestamp()


def ask(path, name):
    file = kept / f"{name}.json"
    if not file.exists():
        told = subprocess.run(["gh", "api", f"{REPO}/{path}"], capture_output=True, text=True, check=True).stdout
        file.write_text(told)
    return json.loads(file.read_text())


def tested(sha):
    """The hash of the files that the library's jobs read, at a commit; None when the commit is gone."""
    told = subprocess.run(["git", "ls-tree", "-r", sha], capture_output=True, text=True)
    if told.returncode: return None
    lines = [l for l in told.stdout.splitlines() if l.split("\t")[1] == "docs/data/coverage.json" or not UNREAD.match(l.split("\t")[1])]
    return hashlib.sha256("\n".join(lines).encode()).hexdigest()


runs = []
for w in ask("actions/workflows?per_page=100", "workflows")["workflows"]:
    page = 1
    while True:                      # GitHub gives at most 1,000 runs of a list, unless it is the list of one workflow
        got = ask(f"actions/workflows/{w['id']}/runs?per_page=100&page={page}", f"w{w['id']}-{page}")["workflow_runs"]
        runs += got; page += 1
        if len(got) < 100: break
runs = sorted((r for r in {r["id"]: r for r in runs}.values() if r["run_started_at"] < "2026-12-28T05:00"), key=lambda r: r["run_started_at"])
with ThreadPoolExecutor(12) as many:
    jobs = dict(zip([r["id"] for r in runs], many.map(lambda r: ask(f"actions/runs/{r['id']}/jobs?per_page=100", r["id"])["jobs"], runs)))
    commits = sorted({r["head_sha"] for r in runs if r["name"] == "CI"})
    files = dict(zip(commits, many.map(tested, commits)))

days = collections.defaultdict(collections.Counter); waits = []; machines = collections.Counter(); price = collections.Counter()
total = collections.Counter(); events = []; green = {}; count = 0
for r in runs:
    checks, day, ends, library = r["name"] == "CI", r["run_started_at"][:10], [], []
    if checks: days[day]["runs"] += 1
    for j in jobs[r["id"]]:
        if j["conclusion"] == "skipped" or not j["started_at"] or not j["completed_at"]: continue
        a, b = seconds(j["started_at"]), seconds(j["completed_at"])
        if b <= a: continue
        minutes, name, count = (b - a) / 60, j["name"], count + 1
        machine = next((m for m in ("macos", "windows") if any(m in l for l in j["labels"])), "linux")
        part = next((p for p in ("nimony", "nim", "gpu", "browsers", "pages", "deploy") if name.startswith(p)), "other") if checks else "other"
        part = {"pages": "site", "deploy": "site", "gpu": "gpu and browsers", "browsers": "gpu and browsers"}.get(part, part)
        days[day][part] += minutes; machines[machine] += minutes; price[machine] += math.ceil(minutes)
        total["minutes"] += minutes; total[j["conclusion"]] += minutes
        events += [(a, 1), (b, -1)]
        if name != "deploy": ends.append(b)
        if checks and name.startswith(LIBRARY): library.append((minutes, j["conclusion"], b))
    start = seconds(r["run_started_at"])
    if checks and ends and r["event"] == "pull_request" and r["conclusion"] == "success" and r["run_attempt"] == 1:
        waits.append([r["run_started_at"][:16], round((max(ends) - start) / 60, 2)])
    if library:                      # was there an earlier run, already over, where all of these jobs passed on the same files?
        same, spent = files[r["head_sha"]], sum(x[0] for x in library)
        total["library " + r["event"]] += spent; total["library runs " + r["event"]] += 1
        if same and green.get(same, start) < start:
            total["again " + r["event"]] += spent; total["again runs " + r["event"]] += 1
        if same and all(x[1] == "success" for x in library): green[same] = min(green.get(same, 1e12), max(x[2] for x in library))
now = most = 0
for _, step in sorted(events): now += step; most = max(most, now)
rounded = lambda c: {k: round(v, 1) for k, v in c.items()}
told = {"about": "Every run of narry's checks on GitHub from 23 December 2026 to 28 December, 05:00 UTC. Written by measure.py. Times are in minutes.",
        "runs": len(runs), "jobs": count, "most_at_once": most, "total": rounded(total), "machines": rounded(machines), "billed": dict(price),
        "known_commits": [sum(v is not None for v in files.values()), len(files)],
        "days": {d: rounded(c) for d, c in days.items()}, "waits": waits}
pathlib.Path(__file__).with_name("history.json").write_text(json.dumps(told, indent=1).replace("\n   ", " ").replace("\n  ]", "]") + "\n")
print({k: v for k, v in told.items() if k not in ("waits",)})
for d in days: print(d, statistics.median([w for at, w in waits if at[:10] == d]))
