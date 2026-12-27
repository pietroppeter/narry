"""Counts what narry took, for the post *What narry took*: the same count as for *What two releases took*, and by phase.

    python3 docs/devlog/data/what_narry_took/collect.py [--until 2026-12-27T19:40] [--no-github]

It writes, beside itself:
  usage.json   what the sessions used, by kind of work, by model and by part, from sessions.tsv
  repo.json    what is in the repository: commits, lines, posts, decisions, roadmap, coverage
  prs.json     the pull requests, from GitHub (needs `gh`; --no-github keeps the file there is)
  phases.json  each phase: when it began and ended, its threads, tokens, pull requests and lines

A script can't ask for two things, so they are files, written first:

sessions.tsv, a line for each session, a thread's or the coordinator's. Claude reads it with its
tool `get_session`: `external_metadata.usage` is the running total of a session, with its cost at
list price. To bring the file up to date, read again the sessions that worked since `last`, and add
the new ones. `was` holds the titles a thread had before; `first` is the thread's first commit on
main, whose last line says which session wrote it, and so which other commits are the thread's.
`kind` is set by hand.

said.json, how much Pietro wrote. It has counts only: his messages are private.

How a session is shared out among the phases: each of its commits on main has a phase, and the
session's tokens are split evenly among its commits. The phase of a commit is that of the step or
side quest whose pull request it is; a commit that is not a step's counts for the next step the same
thread delivered within six hours, and else for the phase that was open. A session with no commit
(the coordinator's) is spread over the hours between its first and its last sign, by the phase that
was open. The main line is in four phases or more, so its running total was read at MAIN_LINE's
times, and each stretch is shared out among the commits of that stretch.
"""
import collections, datetime as dt, json, os, re, statistics, subprocess, sys

here = os.path.dirname(os.path.abspath(__file__))
os.chdir(os.path.join(here, "..", "..", "..", ".."))
until = sys.argv[sys.argv.index("--until") + 1] if "--until" in sys.argv else "9999"

# Dollars for a million tokens, at list price in December 2026; every cache write here lasts an hour.
PRICES = {"Fable 5.2": {"input": 8, "output": 40, "cache_read": 0.2, "cache_write": 16},
          "Opus 5.6": {"input": 4, "output": 20, "cache_read": 0.2, "cache_write": 8}}

def git(*args):
    return subprocess.run(["git", *args], capture_output=True, text=True, check=True).stdout

def save(name, data):
    with open(os.path.join(here, name), "w", encoding="utf8") as f:
        f.write(json.dumps(data, indent=1, ensure_ascii=False) + "\n")

def count_lines(path):
    with open(path, encoding="utf8") as f: return len(f.read().splitlines())

def rules_at_the_end_of(day):
    """How long AGENTS.md, the rules every thread reads, was when the day ended."""
    commit = git("rev-list", "-1", f"--before={day}T23:59:59Z", "HEAD").strip()
    text = git("show", commit + ":AGENTS.md")
    return {"lines": len(text.splitlines()), "words": len(text.split())}

# ---- usage

def fable_share(s):
    """How much of a session Fable did, from its cost. Fable costs twice what Opus does, for all but
    a cache read, so the cost of a session that used both lies between the two: 0 is all Opus."""
    opus = (s["input"] * 4 + s["cache_write"] * 8 + s["output"] * 20) / 1e6
    if opus == 0: return 0.0
    share = (s["cost_usd"] - s["cache_read"] * 0.2 / 1e6) / opus - 1
    return min(1.0, max(0.0, share))

lines = [l.rstrip("\n").split("\t") for l in open(os.path.join(here, "sessions.tsv"), encoding="utf8")
         if not l.startswith("#")]
sessions = []
for l in lines[1:]:
    s = dict(zip(lines[0], l))
    for key in ["input", "cache_read", "cache_write", "output"]: s[key] = int(s[key])
    s["cost_usd"] = float(s["cost_usd"])
    sessions.append(s)

kinds, models, parts = {}, collections.defaultdict(float), collections.defaultdict(float)
for s in sessions:
    k = kinds.setdefault(s["kind"], {"sessions": 0, "cost_usd": 0.0})
    k["sessions"] += 1
    k["cost_usd"] += s["cost_usd"]
    f = fable_share(s)
    for model, share in [("Fable 5.2", f), ("Opus 5.6", 1 - f)]:
        p = PRICES[model]
        for part in ["input", "cache_read", "cache_write", "output"]:
            usd = share * s[part] * p[part] / 1e6
            models[model] += usd
            parts[part] += usd
save("usage.json", {
    "about": "What the sessions used, from sessions.tsv. Written by collect.py. The cost is each session's own; the split by model and by part is worked out from it.",
    "prices": PRICES, "threads": sum(s["kind"] != "coordination" for s in sessions),
    "coordinators": sum(s["kind"] == "coordination" for s in sessions),
    "cost_usd": round(sum(s["cost_usd"] for s in sessions), 2),
    "tokens": {k: sum(s[k] for s in sessions) for k in ["input", "cache_read", "cache_write", "output"]},
    "kinds": {k: {"sessions": v["sessions"], "cost_usd": round(v["cost_usd"], 2)}
              for k, v in sorted(kinds.items(), key=lambda kv: -kv[1]["cost_usd"])},
    "models": {k: round(v, 2) for k, v in models.items()},
    "parts": {k: round(v, 2) for k, v in parts.items()},
    "largest": [{"title": s["title"], "cost_usd": round(s["cost_usd"], 2)}
                for s in sorted(sessions, key=lambda s: -s["cost_usd"])[:5]]})

# ---- the repository

def count(*paths, exts=(".nim", ".nims")):
    files = [f for f in git("ls-files", *paths).split("\n") if f.endswith(exts)]
    total = 0
    for f in files:
        with open(f, encoding="utf8", errors="replace") as h: total += sum(1 for _ in h)
    return {"files": len(files), "lines": total}

days, hours = collections.Counter(), collections.defaultdict(set)
for l in git("log", "--no-merges", "--format=%ct", "HEAD").split():
    t = dt.datetime.fromtimestamp(int(l), dt.timezone.utc)
    days[t.strftime("%Y-%m-%d")] += 1
    hours[t.strftime("%Y-%m-%d")].add(t.hour)

posts, posts_by_day = collections.Counter(), collections.Counter()
for f in sorted(os.listdir("docs/devlog")):
    if not f.endswith(".nim"): continue
    with open("docs/devlog/" + f, encoding="utf8") as h: first, second = h.readline(), h.readline()
    # the post that shows these numbers is not one of them
    if not first.startswith("## devlog:") or f == os.path.basename(here) + ".nim": continue
    posts[second.replace("## kind:", "").strip()] += 1
    day = dt.datetime.strptime(" ".join(first.split()[2:5]), "%d %b %Y")
    posts_by_day[day.strftime("%Y-%m-%d")] += 1

statuses = collections.Counter()
for f in os.listdir("docs/decisions"):
    if re.match(r"\d{4}-.*\.md$", f):
        with open("docs/decisions/" + f, encoding="utf8") as h:
            statuses[re.search(r"^status: *(\w+)", h.read(), re.M).group(1)] += 1

human = {k: collections.Counter() for k in ["kind", "weight", "about"]}
human_days, human_total, corrects, reverses = collections.Counter(), 0, 0, 0
for f in os.listdir("docs/data/human_decisions"):
    if not f.endswith(".yaml") or f == "classes.yaml": continue
    with open("docs/data/human_decisions/" + f, encoding="utf8") as h: text = h.read()
    for entry in re.split(r"^- ", text, flags=re.M)[1:]:
        at = re.match(r"at: *\"?([\d-]+)", entry)
        human_total += 1
        human_days[at.group(1)] += 1
        for k in human: human[k][re.search(rf"^  {k}: *\"?([\w ]+)", entry, re.M).group(1).strip()] += 1
        corrects += bool(re.search(r"^  corrects:", entry, re.M))
        reverses += bool(re.search(r"^  reverses:", entry, re.M))

road = json.load(open("docs/data/roadmap.json", encoding="utf8"))
steps = [s for p in road["phases"] for s in p["steps"]]
along = road["along"]["steps"]
by_old_title = collections.Counter(now["title"] for s in steps + along for now in sessions
                                   if s.get("owner") and s["owner"] in now["was"].split("; "))
coverage = json.load(open("docs/data/coverage.json", encoding="utf8"))["functions"]
save("repo.json", {
    "about": "What is in the repository at `head`. Written by collect.py.",
    "head": git("rev-parse", "--short", "HEAD").strip(),
    "commits": {"total": sum(days.values()), "by_day": dict(sorted(days.items())),
                "hours_by_day": {k: len(v) for k, v in sorted(hours.items())}},
    "nim": {d: count(d) for d in ["src", "tests", "tools", "docs", "examples", "guide", "formulas"]},
    "posts": {"total": sum(posts.values()), "kinds": dict(posts.most_common()),
              "by_day": dict(sorted(posts_by_day.items()))},
    "decisions": dict(statuses.most_common()),
    "human_decisions": {"total": human_total, "corrects": corrects, "reverses": reverses,
                        "by_day": dict(sorted(human_days.items())),
                        **{k: dict(v.most_common()) for k, v in human.items()}},
    "steps": {"done": sum(s["status"] == "done" for s in steps), "total": len(steps),
              "along_done": sum(s["status"] == "done" for s in along),
              "owned_by_an_old_title": dict(by_old_title.most_common())},
    "claims": sum(l.lower().startswith("claim") for l in git("log", "--no-merges", "--format=%s", "HEAD").split("\n")),
    "rules_by_day": {day: rules_at_the_end_of(day) for day in ["2026-12-23", "2026-12-24", "2026-12-25", "2026-12-26", "2026-12-27"]},
    "other_backends": sum(count_lines(f) for f in git("ls-files", "src/narry/backends").split() if "backends/cpu" not in f),
    "coverage": {"done": sum(f["status"] == "done" for f in coverage), "total": len(coverage)}})

# ---- the pull requests

if "--no-github" not in sys.argv:
    prs, page = [], 1
    while True:
        got = json.loads(subprocess.run(
            ["gh", "api", f"repos/pietroppeter/nimarray/pulls?state=all&per_page=100&page={page}"],
            capture_output=True, text=True, check=True).stdout)
        prs += [{"number": p["number"], "created": p["created_at"], "merged": p["merged_at"],
                 "closed": p["closed_at"]} for p in got if p["created_at"] < until]
        if len(got) < 100: break
        page += 1
    for p in prs:   # what happened after `until` is not in this count
        for key in ["merged", "closed"]:
            if p[key] and p[key] >= until: p[key] = None
    when = lambda s: dt.datetime.strptime(s, "%Y-%m-%dT%H:%M:%SZ")
    waits = [(when(p["merged"]) - when(p["created"])).total_seconds() / 60 for p in prs if p["merged"]]
    save("prs.json", {
        "about": "The pull requests of the repository. Written by collect.py.",
        "until": until, "total": len(prs), "merged": len(waits),
        "open": sorted(p["number"] for p in prs if not p["closed"]),
        "closed": sorted(p["number"] for p in prs if p["closed"] and not p["merged"]),
        "list": prs, "median_minutes_to_merge": round(statistics.median(waits)),
        "merged_by_day": dict(sorted(collections.Counter(p["merged"][:10] for p in prs if p["merged"]).items()))})

# ---- the phases

PRS = {p["number"]: p for p in json.load(open(os.path.join(here, "prs.json"), encoding="utf8"))["list"]}
stamp = lambda s: dt.datetime.strptime(s[:16], "%Y-%m-%dT%H:%M").replace(tzinfo=dt.timezone.utc).timestamp()
# A phase is open until the last pull request of its milestone is merged; the first until phase 1's first claim is.
CLOSED_BY = {0: [19], 1: [102], 2: [136], 3: [184], 4: [281, 278], 5: [335]}
ends = {n: max(stamp(PRS[k]["merged"]) for k in ks) for n, ks in CLOSED_BY.items()}
first = stamp(json.load(open(os.path.join(here, "said.json"), encoding="utf8"))["first"])
last = stamp(until) if until != "9999" else dt.datetime.now(dt.timezone.utc).timestamp()
phases = list(range(len(ends) + 1))
begins = {n: first if n == 0 else ends[n - 1] for n in phases}
ends[phases[-1]] = last
def open_at(t): return next((n for n in phases if t < ends[n]), phases[-1])

step_phase = {int(s["pr"]): n for p in road["phases"] for s in p["steps"] if s.get("pr") for n in [int(p["id"])]}
step_phase |= {int(s["pr"]): int(s["beside"]) for s in along if s.get("pr") and s.get("beside") is not None}

pr_of = {}   # commit -> pull request, from the squashed subject, or from the merge that brought it
for l in git("log", "--format=%h\t%p\t%s", "HEAD").split("\n")[:-1]:
    h, parents, subject = l.split("\t", 2)
    if m := re.search(r"\(#(\d+)\)$", subject): pr_of[h] = int(m[1])
    if m := re.match(r"Merge pull request #(\d+)", subject):
        a, b = parents.split()
        for c in git("log", "--format=%h", f"{a}..{b}").split(): pr_of.setdefault(c, int(m[1]))

commits, whose = collections.defaultdict(list), {}
for rec in git("log", "--no-merges", "--reverse", "--format=%h%x01%ct%x01%b%x02", "HEAD").split("\x02")[:-1]:
    h, t, body = rec.strip("\n").split("\x01")
    found = re.findall(r"claude.ai/code/(session_\w+)", body)
    if found:
        commits[found[-1]].append((int(t), h))
        whose[h] = found[-1]

def phase_of(all_, i):
    t, h = all_[i]
    if (n := step_phase.get(pr_of.get(h))) is not None: return n
    for t2, h2 in all_[i + 1:]:
        if t2 - t > 6 * 3600: break
        if (n := step_phase.get(pr_of.get(h2))) is not None: return n
    return open_at(t)

# The main line's running total, read on the way: time, dollars, tokens of all kinds.
MAIN_LINE = [("2026-12-23T21:41", 24.87, 41_740_625), ("2026-12-26T09:04", 191.4284, 282_669_950)]
def allTokens(s): return s["input"] + s["cache_read"] + s["cache_write"] + s["output"]

rows = {n: collections.Counter() for n in phases}
kinds_in = {n: collections.Counter() for n in phases}
threads = {n: set() for n in phases}
thread_days = collections.Counter()
for s in sessions:
    mine = commits.get(whose.get(s["first"]), [])
    share = lambda some: collections.Counter(phase_of(mine, i) for i, c in enumerate(mine) if some(c[0]))
    stretches = [(share(lambda t: True), s["cost_usd"], allTokens(s))]
    if s["kind"] == "the main line":
        stretches, t0, usd0, tok0 = [], 0, 0, 0
        for at, usd, tok in MAIN_LINE + [(s["last"], s["cost_usd"], allTokens(s))]:
            t1 = stamp(at)
            stretches.append((share(lambda t: t0 <= t < t1 + 60), usd - usd0, tok - tok0))
            t0, usd0, tok0 = t1 + 60, usd, tok
    if not mine:
        hours = collections.Counter()
        t, end = stamp(s["start"]), stamp(s["last"])
        while t <= end:
            hours[open_at(t)] += 1
            t += 600
        stretches = [(hours, s["cost_usd"], allTokens(s))]
    for among, usd, tok in stretches:
        whole = sum(among.values())
        for n, k in among.items():
            rows[n]["cost_usd"] += usd * k / whole
            rows[n]["tokens"] += tok * k / whole
            kinds_in[n][s["kind"]] += usd * k / whole
            if s["kind"] != "coordination": threads[n].add(s["title"])
    if s["kind"] != "coordination":
        thread_days["spans"] += (stamp(s["last"]) - stamp(s["start"])) / 86400
        if s["kind"] in ["build", "the main line"]:
            thread_days["library"] += (stamp(s["last"]) - stamp(s["start"])) / 86400
        thread_days["dates"] += len({dt.datetime.fromtimestamp(t, dt.timezone.utc).date() for t, _ in mine}) or 1

LINES = ["src", "tests", "examples", "tools", "python", "docs"]
hours_with = {n: set() for n in phases}
for sid, all_ in commits.items():
    for i, (t, h) in enumerate(all_):
        n = phase_of(all_, i)
        rows[n]["commits"] += 1
        for l in git("show", "--numstat", "--format=", h).split("\n"):
            p = l.split("\t")
            if len(p) == 3 and p[0] != "-" and p[2].endswith(".nim") and "=>" not in p[2]:
                top = p[2].split("/")[0]
                if top in LINES: rows[n]["lines_" + top] += int(p[0]) - int(p[1])
for t in map(int, git("log", "--no-merges", "--format=%ct", "HEAD").split()):
    if t < last: hours_with[open_at(t)].add(t // 3600)
for p in PRS.values():
    if p["merged"]:
        n = step_phase.get(p["number"])
        rows[open_at(stamp(p["merged"])) if n is None else n]["merged"] += 1
decided = collections.Counter()
for f in os.listdir("docs/data/human_decisions"):
    if f.endswith(".yaml") and f != "classes.yaml":
        decided.update(int(x) for x in re.findall(r"^  phase: *(\d+)", open("docs/data/human_decisions/" + f, encoding="utf8").read(), re.M))
clock = lambda t: dt.datetime.fromtimestamp(t, dt.timezone.utc).strftime("%Y-%m-%dT%H:%M")
save("phases.json", {
    "about": "The phases of the project, one by one. Written by collect.py, whose first comment says how a session is shared out.",
    "thread_days": {k: round(v, 1) for k, v in thread_days.items()},
    "phases": [{"id": n, "title": road["phases"][n]["title"], "begins": clock(begins[n]), "ends": clock(ends[n]),
                "hours": round((ends[n] - begins[n]) / 3600, 1), "hours_with_a_commit": len(hours_with[n]),
                "threads": len(threads[n]), "decisions": decided[n],
                "steps": sum(s["status"] == "done" for s in road["phases"][n]["steps"]),
                "side_quests": sum(s["status"] == "done" and s.get("beside") is not None and int(s["beside"]) == n for s in along),
                "kinds": {k: round(v, 2) for k, v in kinds_in[n].most_common()},
                **{k: round(v, 2) for k, v in rows[n].items()}} for n in phases]})
