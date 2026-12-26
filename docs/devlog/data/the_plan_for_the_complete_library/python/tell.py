# What everywhere.sh found, in one small file: how many tests of each suite passed, and the name of each one that did not.
import json
import platform
import sys

out, seconds, size = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
system = f"{platform.system()} {platform.machine()}"


def failed(report):
    return sorted(t["nodeid"].removeprefix("array_api_tests/") for t in report["tests"] if t["outcome"] in ("failed", "error"))


told = {"system": system, "seconds_to_build": seconds, "kilobytes": size // 1000}
numpy_too = set(failed(json.load(open(f"{out}/numpy.json"))))
for suite in ("standard", "sklearn"):
    report = json.load(open(f"{out}/{suite}.json"))
    s, names = report["summary"], failed(report)
    told[suite] = {k: s.get(k, 0) for k in ("passed", "failed", "skipped", "error")}
    told[suite]["numpy_too"] = sum(n in numpy_too for n in names)
    told[suite]["ours"] = [n for n in names if n not in numpy_too]
text = json.dumps(told, indent=1, ensure_ascii=True)
open(f"{out}/{system.replace(' ', '-')}.json", "w").write(text)
print("===== told\n" + text + "\n===== end")
