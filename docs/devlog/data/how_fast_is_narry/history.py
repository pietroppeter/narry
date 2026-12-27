"""The programs of tools/bench/programs.nim on the library as it was: at each release, and after each step that changed its speed.

    python3 docs/devlog/data/how_fast_is_narry/history.py [--passes 3] [--check]      # writes history.json beside it

Each version of src/ and examples/ is taken out of git into build/history, the programs of today are put beside it, and both are built
for C and for a browser. The versions take turns, a program at a time. A program that a version could not run yet is left out."""
import json
import os
import pathlib
import re
import subprocess
import sys

here = pathlib.Path(__file__).resolve().parent
root = here.parents[3]
work = root / "build" / "history"
passes = 1 if "--check" in sys.argv else int(sys.argv[sys.argv.index("--passes") + 1]) if "--passes" in sys.argv else 3
versions = [("9bbabaec", "before"), ("1bd9e4bd", "No temporaries"), ("7466b1f8", "Every loop over plain rows"), ("v0.1.0", "0.1.0"),
            ("29b75264", "Where a fit spends its time"), ("v0.1.2", "0.1.2"), ("e9e7a6cd", "One copy less in a browser"), ("def43df3", "A table times a vector"), ("5ae00e7f", "The wide matrix product"),
            ("v0.2.0", "0.2.0"), ("v0.2.1", "0.2.1"), ("HEAD", "now")]
programs = ["planets", "bell", "standardise", "chances", "clusters", "over", "orders", "life", "learn", "product", "solve", "spectrogram", "fit", "pca"]


def git(*command): return subprocess.run(["git", *command], cwd=root, check=True, capture_output=True).stdout


def build(commit):
    """Gives how to start it on each target, for the targets that compile."""
    folder = work / commit
    if not (folder / "src").exists():
        folder.mkdir(parents=True, exist_ok=True)
        has = [f for f in ("src", "examples") if git("ls-tree", commit, f)]
        subprocess.run(["tar", "-x", "-C", str(folder)], input=git("archive", commit, *has), check=True)
    old = (folder / "src" / "nimarray.nim").exists()
    text = (root / "tools/bench/programs.nim").read_text()
    if old:
        text = text.replace("narry", "nimarray")
    (folder / "tools/bench").mkdir(parents=True, exist_ok=True)
    (folder / "tools/bench/programs.nim").write_text(text)
    more = [] if (folder / "examples/scikit_learn/logistic_regression.nim").exists() else ["-d:noExamples"]
    if not (folder / "examples/scikit_learn/pca.nim").exists():
        more.append("-d:noPca")
    return [(target, subprocess.Popen(["nim", target, "-d:release", *(["-d:nodejs"] if target == "js" else []), "--skipParentCfg:on", "--hints:off", "--warnings:off", *more,
                                       f"--path:{folder}/src", f"--nimcache:{folder}/{target}_cache", f"-o:{folder}/programs{'.js' if target == 'js' else ''}",
                                       "tools/bench/programs.nim"], cwd=folder, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)) for target in ("c", "js")]


for commit, _ in versions:
    for target, process in build(commit):
        said, _ = process.communicate()
        if process.returncode:
            sys.exit(f"{commit} {target}:\n{said[-1500:]}")
    print("built", commit, file=sys.stderr, flush=True)
if "--build" in sys.argv:
    sys.exit()
ways = [("c", "float64"), ("c", "float32"), ("js", "float64")]
times = {commit: {f"{t} {d}": {} for t, d in ways} for commit, _ in versions}
for again in range(passes):
    for program in programs:
        for target, dtype in ways:
            answers = set()
            for commit, _ in versions:
                start = [str(work / commit / "programs")] if target == "c" else ["node", str(work / commit / "programs.js")]
                ran = subprocess.run([*start, program, dtype], capture_output=True, text=True)
                if ran.returncode:
                    sys.exit(f"{commit} {target} {program} {dtype}: {ran.stderr or ran.stdout}")
                if ran.stdout.count(" | ") != 4:
                    continue           # it had not this function yet
                _, best, middle, _, answer = ran.stdout.strip().split(" | ")
                answers.add(float(answer))
                times[commit][f"{target} {dtype}"].setdefault(program, []).append([float(f"{float(best):.4g}"), float(f"{float(middle):.4g}")])
            if answers and max(answers) - min(answers) > (1e-9 if dtype == "float64" else 1e-3) * abs(max(answers)) and program != "fit":
                sys.exit(f"{program} {target} {dtype}: the versions do not agree, {answers}")
        print(f"pass {again + 1}: {program}", file=sys.stderr, flush=True)
cpu = next((line.split(":")[1].strip() for line in open("/proc/cpuinfo") if line.startswith("model name")), "") if os.path.exists("/proc/cpuinfo") else ""
found = {"about": "Written by history.py: milliseconds of whole programs on the library as it was. times: the version, the target and the dtype, the program, and for each pass the best run and the middle one.",
         "cpu": cpu, "passes": passes, "versions": [{"commit": git("rev-parse", "--short=8", c + "^{commit}").decode().strip(), "at": git("log", "-1", "--format=%cI", c).decode().strip(), "name": n} for c, n in versions],
         "times": {git("rev-parse", "--short=8", c + "^{commit}").decode().strip(): by for c, by in times.items()}}
if "--check" in sys.argv:
    for program in programs:
        for t, d in ways:
            print(f"{program:12} {t:2} {d}", *(f"{times[c][f'{t} {d}'][program][0][0]:.3g}" if program in times[c][f"{t} {d}"] else "-" for c, _ in versions))
    sys.exit()
(here / "history.json").write_text(re.sub(r'\], "', '],\n   "', json.dumps(found, indent=None).replace('"versions"', '\n "versions"').replace('"times"', '\n "times"').replace('{"commit"', '\n  {"commit"')) + "\n")
