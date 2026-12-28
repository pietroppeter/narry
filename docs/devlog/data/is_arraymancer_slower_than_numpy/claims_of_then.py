"""Times the examples of Arraymancer's page on speed, and single operations, with Arraymancer alone and with the NumPy of three years, and
writes claims.json beside this file:

    python3 claims_of_then.py     # after build.sh and integers.sh; a minute and a half, nothing else running

A million numbers, or two tables of 1500 by 1500 integers. Milliseconds, the best of two passes."""
import json
import os
import pathlib
import subprocess
import sys

here = pathlib.Path(__file__).resolve().parent
root = here.parents[3]
built = root / "build" / "am"
one = {"OPENBLAS_NUM_THREADS": "1", "OMP_NUM_THREADS": "1"}
four = {"OPENBLAS_NUM_THREADS": "4", "OMP_NUM_THREADS": "4"}
numpy = {"numpy 1.17.3": "np1.17.3", "numpy 1.22.4": "np1.22.4", "numpy": "py"}
alone = {"plain": ("plain", one), "fast": ("fast", one), "four": ("threads", four)}
names = ["sigmoid", "a + b", "exp(a)", "tanh(a)", "sin(a)", "sum(a)", "max(a)", "a < b", "sort(a)"]
times, answers = {}, {}


def run(way, name, command, extra):
    ran = subprocess.run(command, cwd=root, env=os.environ | extra, capture_output=True, text=True)
    if ran.returncode != 0:
        sys.exit(f"{way} {name}: {ran.stderr or ran.stdout}")
    _, best, _, _, answer = ran.stdout.strip().split(" | ")
    right = answers.setdefault(name.replace(" in one loop", ""), float(answer.replace("True", "1").replace("False", "0")))
    if abs(float(answer) - right) > 1e-9 * max(1, abs(right)):
        sys.exit(f"{way} {name}: {answer}, and the first way says {right}")
    row = times.setdefault(name, {})
    row[way] = min(row.get(way, 1e9), float(f"{float(best):.4g}"))


for again in range(2):
    for name in names:
        for way, folder in numpy.items():
            run(way, name, [str(built / folder / "bin" / "python"), str(here / "claims.py"), name], one)
        for way, (program, extra) in alone.items():
            run(way, name, [str(built / f"{program}_claims"), name], extra)
            if name == "sigmoid":
                run(way, "sigmoid in one loop", [str(built / f"{program}_claims"), "sigmoid in one loop"], extra)
for way, folder in numpy.items():
    run(way, "integers", [str(built / folder / "bin" / "python"), str(here / "claims.py"), "integers"], one)
run("plain", "integers", [str(built / "integers")], one)
run("four", "integers", [str(built / "integersopenmp")], four)
about = "Written by claims_of_then.py: milliseconds, the best run of two passes, for each operation and each way to run it. The ways are explained there."
rows = ",\n".join(f"  {json.dumps(name)}: {json.dumps(its)}" for name, its in times.items())
(here / "claims.json").write_text('{\n "about": ' + json.dumps(about) + ',\n "times": {\n' + rows + "\n }\n}\n")
