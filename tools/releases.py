#!/usr/bin/env python3
"""Reads from GitHub what each release of narry took, patches too, for the page *Effort* (the section *What a release takes*).

    python3 tools/releases.py

Run it once the workflows of a new release have ended, from the root of a whole clone; it needs `gh` and takes a minute or two. It
writes docs/data/effort/releases.json, which the page reads. There is nothing to type for a new release: the pull request that raised the
version is found in git's history, and its times, its checks and what ran at the tag are GitHub's.

The one thing GitHub does not know is what the agents used. To measure it, read the running total of the thread that makes the
release (`get_session`, `external_metadata.usage`) when it starts and when it ends, and write the difference in
docs/data/effort/release_usage.json, with what else is in it.
"""
import datetime as dt, functools, json, pathlib, re, statistics, subprocess
from concurrent.futures import ThreadPoolExecutor

REPO = "repos/pietroppeter/nimarray"  # as in tools/effort.py
root = pathlib.Path(__file__).resolve().parent.parent
data = root / "docs/data/effort"


def run(*command):
    return subprocess.run(command, capture_output=True, text=True, check=True, cwd=root).stdout


def ask(path):
    return json.loads(run("gh", "api", f"{REPO}/{path}"))


def seconds(text):
    return dt.datetime.fromisoformat(text.replace("Z", "+00:00")).timestamp()


@functools.cache
def jobs_in(run_id):
    return [j for j in ask(f"actions/runs/{run_id}/jobs?per_page=100")["jobs"] if j["conclusion"] != "skipped" and j["completed_at"]]


def jobs_of(r):
    return jobs_in(r["id"])


def took(runs):
    """How long somebody waits for these runs, which start together, and how long the machines worked, in minutes."""
    jobs = [j for r in runs for j in jobs_of(r)]
    if not jobs: return {"wait": 0, "machines": 0, "jobs": 0}
    return {"wait": round((max(seconds(j["completed_at"]) for j in jobs) - min(seconds(r["run_started_at"]) for r in runs)) / 60, 1),
            "machines": round(sum(max(0, seconds(j["completed_at"]) - seconds(j["started_at"])) for j in jobs) / 60, 1), "jobs": len(jobs)}


raised = {}  # the pull request that raised the version to each release: the package had another name first
for line in run("git", "log", "--reverse", "-G^version", "--format=%H %s", "--", "narry.nimble", "nimarray.nimble").splitlines():
    sha, title = line.split(" ", 1)
    if number := re.search(r"\(#(\d+)\)$", title):
        text = "".join(run("git", "show", "--format=", sha, "--", "narry.nimble", "nimarray.nimble"))
        if version := re.search(r'^\+version *= "(.*)"', text, re.M): raised.setdefault(version[1], int(number[1]))

releases = []
for r in sorted(ask("releases?per_page=100"), key=lambda r: r["published_at"]):
    version = r["tag_name"].lstrip("v")
    pull = ask(f"pulls/{raised[version]}")
    commits = [c["sha"] for c in ask(f"pulls/{raised[version]}/commits?per_page=100")]
    checks = [x for sha in commits for x in ask(f"actions/runs?head_sha={sha}&event=pull_request&per_page=50")["workflow_runs"]]
    last = [x for x in checks if x["head_sha"] == pull["head"]["sha"]]
    built = [x for x in ask(f"actions/runs?event=release&branch={r['tag_name']}&per_page=50")["workflow_runs"]]
    assert all(x["status"] == "completed" for x in built), f"{version}: a workflow of the release is still running"
    files = [a["name"] for a in r["assets"]]
    releases.append({
        "version": version, "pull": raised[version], "files": pull["changed_files"], "opened": pull["created_at"], "merged": pull["merged_at"],
        "published": r["published_at"], "checks": took(last), "all_checks_machines": took(checks)["machines"],
        "tag": took(built) | {"workflows": sorted(x["name"] for x in built), "failed": [x["name"] for x in built if x["conclusion"] != "success"],
                              "wheels": sum(f.endswith(".whl") for f in files), "libraries": sum(f.endswith(".tar.gz") for f in files)}})

# the usual checks: the last pull requests' runs that passed, apart by whether the library's jobs ran
usual = {"site": [], "library": []}
passed = [r for r in ask("actions/workflows/ci.yml/runs?event=pull_request&status=success&per_page=30")["workflow_runs"]]
with ThreadPoolExecutor(8) as many: list(many.map(jobs_of, passed))
for r in passed:
    usual["library" if any(j["name"].startswith("nim (") for j in jobs_of(r)) else "site"].append(took([r]))
told = {k: {"runs": len(v), "wait": round(statistics.median(x["wait"] for x in v), 1), "machines": round(statistics.median(x["machines"] for x in v), 1)}
        for k, v in usual.items() if v}

(data / "releases.json").write_text(json.dumps({
    "about": "What each release of narry took on GitHub, in minutes. Written by tools/releases.py, whose first comment says how. Times are UTC.",
    "read": dt.datetime.now(dt.timezone.utc).strftime("%Y-%m-%dT%H:%M"),
    "usual": told | {"runs": len(passed), "from": passed[-1]["run_started_at"], "to": passed[0]["run_started_at"]}, "releases": releases}, indent=1) + "\n")
for r in releases: print(r["version"], r["pull"], r["checks"], r["all_checks_machines"], r["tag"])
print(told)
