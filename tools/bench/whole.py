"""Times whole programs (programs.nim, programs.py) on every way to run narry there is here, and writes docs/data/whole/<label>.json.

    python3 tools/bench/whole.py --check             # one pass, nothing written: does it all run, with the same answers?
    python3 tools/bench/whole.py --label mac --gpu   # the whole run, a quarter of an hour
    ... [--passes 5] [--ways nim,numpy] [--programs bell,fit] [--without nimony,js,arraymancer,python] [--no-build] [--out FILE]

Run it on a quiet machine, a laptop on its charger, and never beside something else. One program runs at a time, each in a process of its
own; the ways take turns, and the whole is repeated, so that a slow minute of the machine is nobody's. `--gpu` adds the GPU backend, for a
machine that has a GPU. It stops when two ways give different answers. Needs Nim, and for the other ways Nimony, Node and uv."""
import argparse
import datetime
import json
import os
import pathlib
import platform
import shutil
import subprocess
import sys

root = pathlib.Path(__file__).resolve().parents[2]
work = root / "build" / "whole"
options = argparse.ArgumentParser()
options.add_argument("--label", default="")
options.add_argument("--passes", type=int, default=5)
options.add_argument("--programs", default="planets,bell,standardize,chances,clusters,over,orders,life,learn,product,solve,spectrogram,fit,pca")
options.add_argument("--ways", default="")
options.add_argument("--without", default="")
options.add_argument("--gpu", action="store_true")
options.add_argument("--check", action="store_true")
options.add_argument("--no-build", action="store_true")
options.add_argument("--out", default="")
asked = options.parse_args()
if asked.check:
    asked.passes = 1
elif not asked.label:
    options.error("name the machine with --label (cloud, mac), or try it first with --check")
out = pathlib.Path(asked.out) if asked.out else root / "docs" / "data" / "whole" / f"{asked.label}.json"
mac = platform.system() == "Darwin"
nimony_home = os.environ.get("NIMONY_HOME", os.path.expanduser("~/.local/nimony"))
os.environ["PATH"] = ":".join([nimony_home + "/bin", os.environ["PATH"], os.path.expanduser("~/.local/nim/bin")])
work.mkdir(parents=True, exist_ok=True)


def text(*command):
    return subprocess.run(command, check=True, capture_output=True, text=True, cwd=root).stdout.strip()


openmp = subprocess.run(["clang" if mac else "gcc", "-fopenmp", "-x", "c", "-", "-o", str(work / "openmp")],
                        input="int main(void) { return 0; }\n", capture_output=True, text=True).returncode == 0
source = "tools/bench/programs.nim"
quiet = ["--hints:off", "--warnings:off"]
python = str(work / "python" / "bin" / "python")
one = {"OPENBLAS_NUM_THREADS": "1", "VECLIB_MAXIMUM_THREADS": "1", "OMP_NUM_THREADS": "1"}
# a way to run: how it is built, how it is started, what it is told, and the dtypes it is timed in
c = ["c", "-d:release", *quiet]
fast = ["c", "-d:danger", *quiet, "-d:onArraymancer"]     # Arraymancer's threads need -d:danger (tools/arraymancer.sh)
both, narrow, wide = ["float64", "float32"], ["float32"], ["float64"]
ways = {
    "nim": (["nim", *c], [str(work / "nim")], {}, both),
    "nimony": (["nimony", "c", "-d:release", "--path:src"], [str(work / "nimony")], {}, wide),
    "js": (["nim", "js", "-d:release", "-d:nodejs", *quiet], ["node", str(work / "js.js")], {}, wide),
    "arraymancer": (["sh", "tools/arraymancer.sh", *fast], [str(work / "arraymancer")], {}, wide),
    "arraymancer threads": (["sh", "tools/arraymancer.sh", *fast, "-d:openmp"], [str(work / "arraymancer_threads")], {}, wide),
    "gpu": (["sh", "tools/gpu.sh", *c, "-d:onGpu"], [str(work / "gpu")], {}, narrow),
    "python": (None, [python, "tools/bench/programs.py", "narry"], one, both),
    "python gpu": (None, [python, "tools/bench/programs.py", "gpu"], one, narrow),
    "numpy": (None, [python, "tools/bench/programs.py", "numpy"], one, both),
    "numpy threads": (None, [python, "tools/bench/programs.py", "numpy"], {}, both),
}
left_out = asked.without.split(",") + ([] if asked.gpu else ["gpu", "python gpu"]) + ([] if openmp else ["arraymancer threads"])
if "arraymancer" in left_out:
    left_out.append("arraymancer threads")
if "python" in left_out:
    left_out.append("python gpu")
# a program that a way cannot run: a GPU has no complex numbers, and a spectrogram needs them
cannot = {("gpu", "spectrogram"), ("python gpu", "spectrogram")}
ways = {name: way for name, way in ways.items() if name not in left_out and (not asked.ways or name in asked.ways.split(","))}
pin = dict(line.strip().split("=", 1) for line in open(root / "reference" / "PIN") if "=" in line and line[0] != "#")
if mac:
    subprocess.Popen(["caffeinate", "-i", "-w", str(os.getpid())])  # a Mac left alone goes to sleep
    if "Battery Power" in text("pmset", "-g", "batt"):
        print("on battery, where a Mac may run slower: plug it in for a run to keep", file=sys.stderr)

if not asked.no_build:
    if "arraymancer" in ways:
        subprocess.run(["sh", "tools/arraymancer.sh", "--version"], check=True, cwd=root, stdout=subprocess.DEVNULL)  # fetches it, before two builds want it at once
    running = []
    for name, (build, start, _, _) in ways.items():
        if build:
            cache = [] if build[0] == "nimony" else [f"--nimcache:{work}/{name.replace(' ', '_')}_c"]
            running.append(subprocess.Popen([*build, *cache, f"-o:{start[-1]}", source], cwd=root, stdout=subprocess.DEVNULL))
    for one_build in running:
        if one_build.wait() != 0:
            sys.exit("a build failed: " + " ".join(one_build.args))
    text("uv", "venv", "--quiet", "--clear", "--python", "3.13", str(work / "python"))
    packages = ["numpy==" + pin["NUMPY"], "scipy==" + pin["SCIPY"], "scikit-learn==" + pin["SCIKIT_LEARN"]]
    if "python" in ways or "python gpu" in ways:
        shutil.rmtree(root / "build" / "python-nimcache", ignore_errors=True)
        packages.append("./python[gpu]" if asked.gpu else "./python")
    text("uv", "pip", "install", "--quiet", "--python", python, "--reinstall-package", "narry", *packages)

programs = asked.programs.split(",")
times = {name: {} for name in ways}
for again in range(asked.passes):
    for program in programs:
        answers = {}
        for name, (_, start, extra, dtypes) in ways.items():
            if (name, program) in cannot:
                continue
            for dtype in dtypes:
                place = start[2:]      # programs.py takes the library after the program
                ran = subprocess.run([*start[:2 if len(start) > 2 else len(start)], program, dtype, *place], cwd=root, env=os.environ | extra, capture_output=True, text=True)
                if ran.returncode != 0 or ran.stdout.count(" | ") != 4:
                    sys.exit(f"{name} {program} {dtype} failed: {ran.stderr or ran.stdout}")
                _, best, middle, _, answer = ran.stdout.strip().split(" | ")
                answers[name, dtype] = float(answer)
                times[name].setdefault(dtype, {}).setdefault(program, []).append([float(best), float(middle)])
        # a fit stops near the lowest point, not at it, and half the digits stop it elsewhere; a k-means step in float32 may put a point on the other side of a border
        right = next(iter(answers.values()))
        for (name, dtype), answer in answers.items():
            near = {"float64": 1e-9, "float32": 1e-4}[dtype] if program != "fit" else 1e-2
            if abs(answer - right) > near * max(1, abs(right)):
                sys.exit(f"{name} {program} {dtype}: {answer}, and the first way says {right}")
        print(f"pass {again + 1}: {program}", file=sys.stderr, flush=True)

if asked.check:
    for program in programs:
        print(f"{program:12}", "  ".join(f"{n} {d[5:]}: {its[program][0][0]:.3g}" for n, by in times.items() for d, its in by.items() if program in its))
    sys.exit()


def cpu():
    if mac:
        return text("sysctl", "-n", "machdep.cpu.brand_string")
    return next((line.split(":")[1].strip() for line in open("/proc/cpuinfo") if line.startswith("model name")), "")


found = {
    "about": "Written by tools/bench/whole.py: whole programs, milliseconds. times: the way to run, the dtype, the program, and for each pass the best run and the middle one.",
    "label": asked.label, "date": datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%d"),
    "commit": text("git", "log", "-1", "--format=%h", "--", "src"), "cpu": cpu(), "cores": os.cpu_count(),
    "system": f"{platform.system()} {platform.machine()}", "numpy": pin["NUMPY"], "sklearn": pin["SCIKIT_LEARN"], "passes": asked.passes,
}
out.parent.mkdir(parents=True, exist_ok=True)
with open(out, "w") as file:
    lines = [f" {json.dumps(k)}: {json.dumps(v)}" for k, v in found.items()]
    rows = [f"  {json.dumps(n)}: {{\n" + ",\n".join(f"   {json.dumps(d)}: {json.dumps({p: [[float(f'{x:.4g}') for x in t] for t in ts] for p, ts in its.items()}, separators=(',', ':'))}" for d, its in by.items()) + "}" for n, by in times.items()]
    file.write("{\n" + ",\n".join(lines) + ',\n "times": {\n' + ",\n".join(rows) + "}\n}\n")
print(out)
