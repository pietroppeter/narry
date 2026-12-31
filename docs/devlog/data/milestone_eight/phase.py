# Copies what the post says about the phase from the roadmap and from git, on the day it closed: writes phase.json beside this file.
# Run from the repository's root, before the release: python3 docs/devlog/data/milestone_eight/phase.py
import json, os, subprocess
here = os.path.dirname(os.path.abspath(__file__))
def git(*a): return subprocess.run(["git", *a], capture_output=True, text=True, check=True).stdout.splitlines()
phases = {p["id"]: p for p in json.load(open("docs/data/roadmap.json"))["phases"]}
short = lambda s: {k: str(s.get(k, "")) for k in ("id", "kind", "title", "post", "pr", "status")}
json.dump({"about": "The phase A bit of polish on the day it closed: its steps as the roadmap had them, the ones that wait in the next phase, and the commits on main since 0.3.0. Written by phase.py.",
           "steps": [short(s) for s in phases["7"]["steps"] if s["id"] not in ("milestone-8", "release-0-3-1")],
           "next_phase": [short(s) for s in phases["8"]["steps"]],
           "commits": len(git("log", "--first-parent", "--format=%h", "v0.3.0..origin/main")),
           "library": len(git("log", "--first-parent", "--format=%h", "v0.3.0..origin/main", "--", "src"))},
          open(os.path.join(here, "phase.json"), "w"), indent=1)
