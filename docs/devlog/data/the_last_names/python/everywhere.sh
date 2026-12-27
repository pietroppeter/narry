#!/bin/bash
# The Python try-out with every name of the standard, against two suites that are not ours, on the system it runs on: bash everywhere.sh OUT
# Works on Linux, on a Mac and in the bash of GitHub's Windows. Needs nim, uv and git. Writes OUT/<system>.json.
set -eu
here=$(cd "$(dirname "$0")" && pwd); data=$(cd "$here/../.." && pwd); src=$(cd "$data/../../../src" && pwd)
first="$data/narry_for_python"; second="$data/a_pca_and_a_line/python"; third="$data/the_plan_for_the_complete_library/python"
mkdir -p "$1/nim" "$1/pkg/narry"; out=$(cd "$1" && pwd); bin=bin/python; sep=:; library=libnarry.so; more=
case "$(uname -s)" in
  Darwin) library=libnarry.dylib ;;
  MINGW*|MSYS*) bin=Scripts/python.exe; sep=';'; library=narry.dll; more=--passL:-static   # else it looks for the C compiler's own libraries, and Python says only that it cannot load it
    for d in here data src first second third out; do printf -v $d %s "$(cygpath -m "${!d}")"; done ;;
esac
cat "$first/capi.nim" "$here/parcels.nim" > "$out/nim/capi.nim"; cp "$here/door.nim" "$out/nim"; cp "$third/door.nim" "$out/nim/third_door.nim"
cp "$second/door.nim" "$out/nim/second_door.nim"; cp "$first/door.nim" "$out/nim/first_door.nim"
cp "$first"/python/src/narry/*.py "$out/pkg/narry"; cat "$second/linalg.py" "$third/fourier.py" "$here/dlpack.py" >> "$out/pkg/narry/__init__.py"
began=$SECONDS
nim c --mm:arc -d:useMalloc -d:noSignalHandler -d:release --app:lib --hints:off --warnings:off --path:"$src" \
  $more --nimcache:"$out/cache" -o:"$out/pkg/narry/$library" "$out/nim/capi.nim"
built=$((SECONDS - began))
: > "$out/none.ini"
uv venv -q --clear --python 3.13 "$out/venv"; py="$out/venv/$bin"
uv pip install -q --python "$py" numpy==2.5.5 scipy==1.18.1 scikit-learn==1.10.0 pytest pytest-json-report "hypothesis>=6.151.0" "ndindex>=1.8"
if [ ! -d "$out/suite" ]; then
  git clone -q https://github.com/data-apis/array-api-tests "$out/suite"
  (cd "$out/suite" && git checkout -q a25c14f && git submodule update --init -q)
fi
export OMP_NUM_THREADS=1 OPENBLAS_NUM_THREADS=1
(cd "$out/suite" && PYTHONPATH="$out/pkg" ARRAY_API_TESTS_MODULE=narry "$py" -m pytest array_api_tests -q --tb=line --max-examples=20 --hypothesis-seed=0 \
  -p no:cacheprovider --disable-warnings --json-report --json-report-file="$out/standard.json" > "$out/standard.txt" 2>&1) || true
# NumPy gets more examples: with few, a case it fails only for -0.0 can look like one it passes
(cd "$out/suite" && ARRAY_API_TESTS_MODULE=numpy "$py" -m pytest array_api_tests/test_special_cases.py -q --tb=line --max-examples=500 --hypothesis-seed=0 \
  -p no:cacheprovider --disable-warnings --json-report --json-report-file="$out/numpy.json" > "$out/numpy.txt" 2>&1) || true
learn=$("$py" -c "import os, sklearn; print(os.path.dirname(sklearn.__file__))")
(cd "$learn" && SCIPY_ARRAY_API=1 PYTHONPATH="$out/pkg$sep$first/checks" "$py" -m pytest -p only_narry \
  $(grep -rl yield_namespace_device_dtype_combinations --include='test_*.py' .) -k narry -q --tb=short -c "$out/none.ini" --rootdir="$learn" \
  -p no:cacheprovider --disable-warnings --json-report --json-report-file="$out/sklearn.json" > "$out/sklearn.txt" 2>&1) || true
tail -1 "$out/standard.txt"; tail -1 "$out/sklearn.txt"
"$py" "$third/tell.py" "$out" "$built" "$(wc -c < "$out/pkg/narry/$library")"
