# Copies what the post says about the phase from the roadmap and the list of side quests, on the day it closed: writes phase.json beside this file.
# Run from the repository's root: python3 docs/devlog/data/milestone_six/phase.py
import json, os, subprocess
here, opened = os.path.dirname(os.path.abspath(__file__)), "a6f44cdb"      # the milestone that closed the phase before
def quests(r): return r["along"] if isinstance(r["along"], list) else r["along"]["steps"]
now = json.load(open("docs/data/roadmap.json"))
then = json.loads(subprocess.run(["git", "show", f"{opened}:docs/data/roadmap.json"], capture_output=True, text=True, check=True).stdout)
gone = json.load(open("docs/data/side_quests_gone.json"))["steps"]
phases = {p["id"]: p for p in now["phases"]}
titles = {q["id"]: q["title"] for q in quests(now) + gone}
waiting = [q for q in quests(now) if q["status"] == "planned"]
before = {q["id"] for q in quests(then) if q["status"] == "planned"}
merged = ["side-circles-that-draw", "side-mountains"]
short = lambda s: {k: str(s.get(k, "")) for k in ("id", "kind", "title", "post", "pr")}
json.dump({"about": "The phase about a GPU on the day it closed: its steps and side quests as the roadmap had them. Written by phase.py.",
           "steps": [short(s) for s in phases["5"]["steps"] if s["id"] != "milestone-6"],
           "quests": [short(q) for q in quests(now) if q.get("beside") == "5" and q["status"] == "done"],
           "next_phase": [short(s) for s in phases["6"]["steps"] if s["status"] == "planned" and s["id"] != "plan-6"],
           "waiting": len(waiting) + len(merged), "waiting_now": len(waiting),
           "merged": [[titles[q["id"]], titles[q["into"]]] for q in gone if q["id"] in merged],
           "by_the_rule": [q["title"] for q in waiting if q["id"] in before and not q.get("next") and "Pietro" not in q["what"]]},
          open(os.path.join(here, "phase.json"), "w"), indent=1, ensure_ascii=False)
