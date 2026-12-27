"""The history of narry's build-up, read from git: when each step of the roadmap was written down, started and done, when each function of the
standard was done, when each post and each release came, and how many lines the library had.

    python3 docs/devlog/data/the_build_up_replayed/history.py [COMMIT]      # writes history.json beside it, in about half a minute

Every time is in minutes from the first commit. A step or a function keeps its name while the roadmap changes around it, so it is followed by its
`id`, in the place it has in the last version: a step that moved to another phase is drawn where it ended.
"""
import json, pathlib, subprocess, sys
from datetime import datetime, timezone

HERE = pathlib.Path(__file__).parent
ROADMAP, COVERAGE = "docs/data/roadmap.json", "docs/data/coverage.json"


def git(*args):
    return subprocess.run(["git", *args], cwd=HERE, capture_output=True, text=True, check=True).stdout


def versions(path):
    """Every version of a JSON file on the way to `last`, oldest first: (minutes, content)."""
    for line in git("log", "--first-parent", "--reverse", "--format=%H %ct", last, "--", f":/{path}").splitlines():
        commit, when = line.split()
        yield minutes(int(when)), json.loads(git("show", f"{commit}:{path}"))


def minutes(seconds):
    return (seconds - start) // 60


def steps_of(roadmap):
    """(phase id, step) of a version of the roadmap: the side quests are in `along`."""
    for phase in roadmap["phases"]:
        for step in phase.get("steps", []):
            yield phase["id"], step
    for step in roadmap.get("along", {}).get("steps", []):
        yield "side", step


last = git("rev-parse", sys.argv[1] if len(sys.argv) > 1 else "HEAD").strip()
start = int(git("log", "--first-parent", "--reverse", "--format=%ct", last).split()[0])
seen = {}                                          # step id -> [written, started, done], in minutes, or None
planned = []                                       # [minutes, how many steps the roadmap had]
for when, roadmap in versions(ROADMAP):
    count = 0
    for phase, step in steps_of(roadmap):
        times = seen.setdefault(step["id"], [when, None, None])
        count += phase != "side"
        if step.get("status") in ("started", "done") and times[1] is None:
            times[1] = when
        if step.get("status") == "done" and times[2] is None:
            times[2] = when
    if not planned or planned[-1][1] != count:
        planned.append([when, count])

phases = {p["id"]: {"id": p["id"], "title": p["title"], "steps": []} for p in roadmap["phases"]}
phases["side"] = {"id": "side", "title": "Side quests", "steps": []}
for phase, step in steps_of(roadmap):
    written, started, done = seen[step["id"]]
    now = step.get("status")
    if now != "done": done = None                  # reopened, or never done: the last version is right
    if now == "planned": started = None
    phases[phase]["steps"].append({"title": step["title"], "kind": step.get("kind", "side"), "written": written, "started": started, "done": done,
                                   "post": step.get("post", "")})

kept = {step["id"] for _, step in steps_of(roadmap)}
left = sum(name not in kept for name in seen)      # written down once, and not in the last version: merged into another, or dropped

lit, mapped = {}, None                             # mapped: when the map of the functions was drawn
for when, coverage in versions(COVERAGE):
    mapped = when if mapped is None else mapped
    for f in coverage["functions"]:
        if f["status"] == "done":
            lit.setdefault((f["section"], f["name"]), when)
sections = {}
for f in coverage["functions"]:
    done = lit.get((f["section"], f["name"])) if f["status"] == "done" else None
    sections.setdefault(f["section"], []).append({"name": f["nim"] or f["name"], "done": done, "out": f["status"] not in ("done", "planned", "started")})

posts = []
for line in git("log", "--first-parent", "--reverse", "--diff-filter=A", "--name-only", "--format=@%ct", last, "--", ":/docs/devlog/*.nim").splitlines():
    if line.startswith("@"):
        when = minutes(int(line[1:]))
    elif line.count("/") == 2 and git("show", f"{last}:docs/devlog/", ).find(line.split("/")[-1]) >= 0:
        title = git("show", f"{last}:{line}").split("\n", 1)[0].split(" | ")
        if len(title) == 3:
            posts.append([when, title[1]])

releases = [[minutes(int(git("log", "-1", "--format=%ct", tag))), tag] for tag in git("tag", "--merged", last, "--sort=creatordate").split()]
lines = []
for line in git("log", "--first-parent", "--reverse", "--format=%H %ct", last, "--", ":/src").splitlines():
    commit, when = line.split()
    total = sum(int(x.rsplit(":", 1)[1]) for x in git("grep", "-c", "", commit, "--", ":/src/*.nim").splitlines())
    lines.append([minutes(int(when)), total])

end = minutes(int(git("log", "-1", "--format=%ct", last)))
history = {"about": "Written by history.py beside it, from this repository's git history. Times are minutes from `start`.", "commit": last,
           "start": datetime.fromtimestamp(start, timezone.utc).strftime("%Y-%m-%dT%H:%M"), "end": end, "mapped": mapped, "left": left, "phases": list(phases.values()),
           "sections": [{"title": k, "functions": v} for k, v in sections.items()], "planned": planned, "posts": posts, "releases": releases, "lines": lines}

# the last moment of the figure is the roadmap and the coverage map of the last commit
done = sum(s["done"] is not None for p in history["phases"] for s in p["steps"])
assert done == sum(s.get("status") == "done" for _, s in steps_of(roadmap)), done
assert sum(f["done"] is not None for s in sections.values() for f in s) == sum(f["status"] == "done" for f in coverage["functions"])
(HERE / "history.json").write_text(json.dumps(history, ensure_ascii=False, separators=(",", ":")) + "\n")
print(f"{last[:8]}: {end / 1440:.1f} days, {done} steps done, {len(posts)} posts, {len(releases)} releases, {lines[-1][1]} lines in src/")
