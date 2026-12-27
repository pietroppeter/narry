# What GitHub's machines said when the release was tried: reads the logs of the runs that installed narry on five systems, and
# writes rehearsal.json beside this file. A run is named by its number: nimble's, the Python wheels', the ready-made libraries'.
# Run: python3 docs/devlog/data/milestone_seven/rehearsal.py 52131356713 52129386737 [the libraries' run]
import json, os, re, subprocess, sys
from datetime import datetime

repo = f"repos/{os.environ.get('REPO', 'pietroppeter/narry')}/actions"
def api(path): return subprocess.run(["gh", "api", path], capture_output=True, text=True, check=True).stdout
def minutes(j):
    a, b = (datetime.fromisoformat(j[k].replace("Z", "+00:00")) for k in ("started_at", "completed_at"))
    return round((b - a).total_seconds() / 60, 1)
def found(pattern, log): return [int(x) for x in re.findall(pattern, log)]

systems, commits = {}, {}
for kind, run in zip(("nim", "python", "library"), sys.argv[1:]):
    commits[kind] = json.loads(api(f"{repo}/runs/{run}"))["head_sha"]
    for j in json.loads(api(f"{repo}/runs/{run}/jobs?per_page=50"))["jobs"]:
        name = next((s for s in ("linux-x86_64", "linux-aarch64", "macos-arm64", "macos-x86_64", "windows-x86_64") if s in j["name"]), None)
        if not name: continue
        log = re.sub(r"(?m)^\S+Z ", "", api(f"{repo}/jobs/{j['id']}/logs"))
        said = {"job": j["html_url"], "minutes": minutes(j), "ended": j["conclusion"]}
        if kind == "nim":
            said |= {"examples": found(r"guide: (\d+) examples in \d+ files print", log), "targets": found(r"installed by nimble, (\d+) of \d+ targets agree", log)}
        elif kind == "python":
            said |= {"pythons": [t for t in found(r"(\d+) passed, \d+ skipped", log) if t > 100],
                     "learn": found(r'"sklearn": \{\s+"passed": (\d+)', log), "standard": found(r'"standard": \{\s+"passed": (\d+)', log),
                     "only_with_narry": len(re.findall(r'"only_with_narry": \[\s*"', log))}
        systems.setdefault(name, {})[kind] = said
json.dump({"about": "The release, tried before it is made: what installing narry said on five systems. Written by rehearsal.py.",
           "commits": commits, "systems": systems}, open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "rehearsal.json"), "w"), indent=1)
for s, x in systems.items(): print(s, {k: {a: b for a, b in v.items() if a != "job"} for k, v in x.items()})
