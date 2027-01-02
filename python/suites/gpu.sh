#!/usr/bin/env bash
# A wheel of narry on this machine's GPU: bash python/suites/gpu.sh WHEEL OUT
# Its own tests of the GPU, then scikit-learn's tests of the array API with every array on the GPU. Needs uv; about a minute.
# A GPU has no numbers of 64 bits, and scikit-learn asks for them in a few places without looking at the device: those failures,
# are allowed. So are a few where its optimizer says ABNORMAL: it cannot see the loss go down any more in the last digits of float32,
# which are a GPU's own. scikit-learn's test says of itself that it is very sensitive there (test_logistic.py, "TODO").
set -eu
here=$(cd "$(dirname "$0")" && pwd); wheel=$1; mkdir -p "$2"; out=$(cd "$2" && pwd); py="$out/venv/bin/python"
pin() { sed -n "s/^$1=//p" "$here/../../reference/PIN" | tr -d '\r"'; }
uv venv -q --clear --python 3.13 "$out/venv"
uv pip install -q --python "$py" "$wheel[gpu]" "numpy==$(pin NUMPY)" "scipy==$(pin SCIPY)" "scikit-learn==$(pin SCIKIT_LEARN)" pytest pytest-json-report
NARRY_WANTS_GPU=1 "$py" -m pytest -q -p no:cacheprovider "$here/../tests/test_gpu.py"
: > "$out/none.ini"; export OMP_NUM_THREADS=1 OPENBLAS_NUM_THREADS=1 NARRY_DEVICE=gpu SCIPY_ARRAY_API=1 PYTHONPATH="$here"
cd "$("$py" -c "import os, sklearn; print(os.path.dirname(sklearn.__file__))")"
files=$(grep -rl yield_namespace_device_dtype_combinations --include='test_*.py' . | sort)
for part in 0 1 2; do  # side by side: most of the time is the processor's
  "$py" -m pytest -p only_narry $(echo "$files" | awk "NR % 3 == $part") -k narry -q -p no:cacheprovider --disable-warnings --tb=short \
    -c "$out/none.ini" --rootdir="$PWD" --json-report --json-report-file="$out/gpu$part.json" > "$out/gpu$part.txt" 2>&1 &
done
wait
"$py" - "$out" <<'P'
import json, sys
tests = [t for k in range(3) for t in json.load(open(f"{sys.argv[1]}/gpu{k}.json"))["tests"]]
passed = sum(t["outcome"] == "passed" for t in tests)
failed = [t for t in tests if t["outcome"] in ("failed", "error")]
says = lambda t: next((t[k]["crash"]["message"] for k in ("setup", "call", "teardown") if "crash" in t.get(k, {})), "no message")
wide = [t for t in failed if "the backend gpu has no float64" in says(t) or "the backend gpu has no complex64" in says(t)]
last = [t for t in failed if "lbfgs failed to converge" in says(t) and "ABNORMAL" in says(t)]
others = [t for t in failed if t not in wide and t not in last]
for t in others: print("ERROR", t["nodeid"], says(t)[:300])
print(f"scikit-learn on a GPU: {passed} passed, {len(wide)} ask for numbers of 64 bits, {len(last)} stopped in the last digits, {len(others)} failed otherwise")
for t in last: print("  last digits:", t["nodeid"])
sys.exit(len(others) > 0 or len(wide) > 15 or len(last) > 4 or passed < 700)
P
