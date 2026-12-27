#!/usr/bin/env bash
# Two suites that are not ours, on a wheel of narry, on the system this runs on: bash python/suites/run.sh WHEEL OUT
# scikit-learn's tests of the array API, and the tests of the standard itself. Works on Linux, on a Mac and in the bash of
# GitHub's Windows; needs uv and git, takes about a minute. Fails when a test fails with narry and passes with NumPy.
set -eu
here=$(cd "$(dirname "$0")" && pwd); wheel=$1; mkdir -p "$2"; out=$(cd "$2" && pwd); bin=bin/python
case "$(uname -s)" in MINGW*|MSYS*) bin=Scripts/python.exe; here=$(cygpath -m "$here"); out=$(cygpath -m "$out") ;; esac
# the versions of reference/PIN, and the commit of the standard's tests
pin() { sed -n "s/^$1=//p" "$here/../../reference/PIN" | tr -d '\r"'; }
uv venv -q --clear --python 3.13 "$out/venv"; py="$out/venv/$bin"
uv pip install -q --python "$py" "$wheel[gpu]" "numpy==$(pin NUMPY)" "scipy==$(pin SCIPY)" "scikit-learn==$(pin SCIKIT_LEARN)" \
  pytest pytest-json-report "hypothesis>=6.151.0" "ndindex>=1.8"
if [ ! -d "$out/standard" ]; then
  git clone -q https://github.com/data-apis/array-api-tests "$out/standard"
  (cd "$out/standard" && git checkout -q a25c14f && git submodule update --init -q)
fi
: > "$out/none.ini"
# the GPU, where there is one: the runners have none, but Windows can play one with the processor
"$py" -m pytest -q -rs -p no:cacheprovider "$here/../tests/test_gpu.py"
quiet="-q -p no:cacheprovider --disable-warnings --json-report"
export OMP_NUM_THREADS=1 OPENBLAS_NUM_THREADS=1
cd "$out/standard"
ARRAY_API_TESTS_MODULE=narry "$py" -m pytest array_api_tests $quiet --tb=line --max-examples=20 --hypothesis-seed=0 \
  --json-report-file="$out/standard.json" > "$out/standard.txt" 2>&1 || true
# NumPy gets more examples: with few, a case it fails only for -0.0 can look like one it passes
ARRAY_API_TESTS_MODULE=numpy "$py" -m pytest array_api_tests/test_special_cases.py $quiet --tb=line --max-examples=500 --hypothesis-seed=0 \
  --json-report-file="$out/numpy.json" > "$out/numpy.txt" 2>&1 || true
learn=$("$py" -c "import os, sklearn; print(os.path.dirname(sklearn.__file__))"); cd "$learn"
SCIPY_ARRAY_API=1 PYTHONPATH="$here" "$py" -m pytest -p only_narry $(grep -rl yield_namespace_device_dtype_combinations --include='test_*.py' .) \
  -k narry $quiet --tb=short -c "$out/none.ini" --rootdir="$learn" --json-report-file="$out/sklearn.json" > "$out/sklearn.txt" 2>&1 || true
"$py" "$here/tell.py" "$out"
