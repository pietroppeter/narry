"""What run.sh found: how many tests of each suite passed, and each one that fails only with narry. Those make it fail."""
import json
import platform
import sys

out = sys.argv[1]


def report(name):
    try:
        return json.load(open(f"{out}/{name}.json", encoding="utf-8"))
    except OSError:  # the run stopped before its first test
        sys.exit(open(f"{out}/{name}.txt", encoding="utf-8", errors="replace").read()[-3000:])


def failed(name):
    return {t["nodeid"].split("array_api_tests/")[-1] for t in report(name)["tests"] if t["outcome"] in ("failed", "error")}


told, ours = {"system": f"{platform.system()} {platform.machine()}"}, []
for suite, too in (("standard", failed("numpy")), ("sklearn", set())):
    s, names = report(suite)["summary"], failed(suite)
    told[suite] = {"passed": s.get("passed", 0), "skipped": s.get("skipped", 0), "with_numpy_too": len(names & too), "only_with_narry": sorted(names - too)}
    ours += names - too
    if s.get("passed", 0) < 700:
        ours.append(f"only {s.get('passed', 0)} tests of {suite} ran")
print(json.dumps(told, indent=1))
json.dump(told, open(f"{out}/told.json", "w"), indent=1)
sys.exit(1 if ours else 0)
