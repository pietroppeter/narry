"""Times the programs of the post on one core (and once on four), every way in turn, and writes ways.json beside this file.

    python3 ways.py [--passes 3] [--ways a,b]     # after build.sh; three minutes a pass, nothing else running
    python3 ways.py --more product --passes 12    # more passes of one program, beside the ones there are

A way is a program that prints `name | best ms | middle ms | runs | answer`. The ways take turns and the whole is repeated, so that
a slow minute of the machine is nobody's. It stops when two ways give different answers."""
import argparse
import json
import os
import pathlib
import subprocess
import sys

here = pathlib.Path(__file__).resolve().parent
root = here.parents[3]
built = root / "build" / "am"
options = argparse.ArgumentParser()
options.add_argument("--passes", type=int, default=3)
options.add_argument("--ways", default="")
options.add_argument("--more", default="")
asked = options.parse_args()
one = {"OPENBLAS_NUM_THREADS": "1", "OMP_NUM_THREADS": "1"}
four = {"OPENBLAS_NUM_THREADS": "4", "OMP_NUM_THREADS": "4", "OMP_WAIT_POLICY": "passive"}
# (OpenBLAS and OpenMP have threads of their own each; "passive" makes those with nothing to do sleep, or they stand in each other's way)
awake = {"OMP_NUM_THREADS": "4"}      # narry's backend has no OpenBLAS beside it
# what NumPy is told to leave out: the loops with 512 bits, then all that a processor of 2009 lacks (tools/bench/run.py)
wide, wider = "X86_V4 AVX512_ICL AVX512_SPR", "X86_V3 X86_V4 AVX512_ICL AVX512_SPR"
python = str(built / "py" / "bin" / "python")
numpy = [python, "tools/bench/programs.py", "NAME", "numpy"]
ways = {
    "numpy": (numpy, one),
    "numpy four": (numpy, four),
    "numpy avx2": (numpy, one | {"NPY_DISABLE_CPU_FEATURES": wide, "OPENBLAS_CORETYPE": "Haswell"}),
    "numpy sse": (numpy, one | {"NPY_DISABLE_CPU_FEATURES": wider, "OPENBLAS_CORETYPE": "Nehalem"}),
    "narry": ([str(built / "narry"), "NAME"], one),
    "bridge": ([str(built / "bridge"), "NAME"], one),
    "bridge mended": ([str(built / "mended"), "NAME"], one),
    "bridge wide": ([str(built / "mended_wide"), "NAME"], one),      # with -d:avx512, only for processors that have it
    "bridge four": ([str(built / "bridgeopenmp"), "NAME"], awake),
    "bridge mended four": ([str(built / "mended_threads"), "NAME"], awake),
    "plain": ([str(built / "plain_native"), "NAME", "plain"], one),
    "plain fused": ([str(built / "plain_native"), "NAME", "fused"], one),
    "plain four": ([str(built / "cores_native"), "NAME", "plain"], four),
    "plain four fused": ([str(built / "cores_native"), "NAME", "fused"], four),
    "native": ([str(built / "native_native"), "NAME", "plain"], one),
    "native fused": ([str(built / "native_native"), "NAME", "fused"], one),
    "fast": ([str(built / "fast_native"), "NAME", "plain"], one),
    "fast fused": ([str(built / "fast_native"), "NAME", "fused"], one),
    "four": ([str(built / "threads_native"), "NAME", "plain"], four),
    "four fused": ([str(built / "threads_native"), "NAME", "fused"], four),
}
for version in ["1.17.3", "1.19.5", "1.21.6", "1.22.4", "1.25.2", "2.0.2"]:
    # the OpenBLAS inside an old NumPy has never heard of this processor, and falls back on code for one of 2004: it is told which to use
    ways["numpy " + version] = ([str(built / f"np{version}" / "bin" / "python"), str(here / "older.py"), "NAME"], one | {"OPENBLAS_CORETYPE": "SkylakeX"})
if asked.ways:
    ways = {name: way for name, way in ways.items() if name in asked.ways.split(",")}
programs = "planets bell standardize chances clusters over orders life learn product solve pca spectrogram fit".split()
ours = ["numpy", "numpy four", "narry", "bridge", "bridge mended", "bridge four", "bridge mended four"]
file = here / "ways.json"
times = json.loads(file.read_text())["times"] if file.exists() else {}
if asked.more:
    programs = asked.more.split(",")
else:
    for name in ways:
        times[name] = {}
answers = {}
for again in range(asked.passes):
    for program in programs:
        for name, (command, extra) in ways.items():
            if program == "pca" and name[6:7].isdigit():
                continue      # it needs a scikit-learn of the same year
            if program in ["spectrogram", "fit"] and name not in ours:
                continue      # not written with Arraymancer alone: it has no Fourier transform, and `fit` is an optimizer
            ran = subprocess.run([program if word == "NAME" else word for word in command], cwd=root, env=os.environ | extra, capture_output=True, text=True)
            if ran.returncode != 0:
                sys.exit(f"{name} {program}: {ran.stderr or ran.stdout}")
            _, best, _, _, answer = ran.stdout.strip().split("\n")[-1].split(" | ")
            right = answers.setdefault(program, float(answer))
            if abs(float(answer) - right) > 1e-9 * max(1, abs(right)):
                sys.exit(f"{name} {program}: {answer}, and the first way says {right}")
            times[name].setdefault(program, []).append(float(f"{float(best):.4g}"))
        print(again + 1, program, file=sys.stderr, flush=True)
about = "Written by ways.py: milliseconds, the best run of each pass, for each way to run and each program. The ways are explained in ways.py."
rows = ",\n".join(f"  {json.dumps(name)}: {json.dumps(its)}" for name, its in times.items())
file.write_text('{\n "about": ' + json.dumps(about) + ',\n "times": {\n' + rows + "\n }\n}\n")
