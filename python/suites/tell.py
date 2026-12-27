"""What run.sh found: how many tests of each suite passed, and each one that fails only with narry. Those make it fail."""
import json
import os
import platform
import subprocess
import sys

out = sys.argv[1]


def report(name):
    try:
        return json.load(open(f"{out}/{name}.json", encoding="utf-8"))
    except OSError:  # the run stopped before its first test
        sys.exit(open(f"{out}/{name}.txt", encoding="utf-8", errors="replace").read()[-3000:])


def failed(name):
    return {t["nodeid"].split("array_api_tests/")[-1] for t in report(name)["tests"] if t["outcome"] in ("failed", "error")}


def numpy_too(name):
    """Whether NumPy fails a test as well. The standard's tests draw their numbers, and one that only a -0.0 fails may not have met it: NumPy gets other draws."""
    ask = [sys.executable, "-m", "pytest", f"array_api_tests/{name}", "-q", "-p", "no:cacheprovider", "--disable-warnings"]
    return any(subprocess.run(ask + [f"--hypothesis-seed={seed}"], cwd=f"{out}/standard", env={**os.environ, "ARRAY_API_TESTS_MODULE": "numpy"},
                              stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL).returncode == 1 for seed in range(1, 41))


told, ours = {"system": f"{platform.system()} {platform.machine()}"}, []
for suite, too in (("standard", failed("numpy")), ("sklearn", set())):
    s, names = report(suite)["summary"], failed(suite)
    if suite == "standard":
        too |= {n for n in names - too if numpy_too(n)}
    told[suite] = {"passed": s.get("passed", 0), "skipped": s.get("skipped", 0), "with_numpy_too": len(names & too), "only_with_narry": sorted(names - too)}
    ours += names - too
    if s.get("passed", 0) < 700:
        ours.append(f"only {s.get('passed', 0)} tests of {suite} ran")
print(json.dumps(told, indent=1))
json.dump(told, open(f"{out}/told.json", "w"), indent=1)
sys.exit(1 if ours else 0)
