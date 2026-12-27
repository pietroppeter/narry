#!/bin/sh
# Every timing of the post on one machine, one after the other: sh measure.sh LABEL [--gpu], from the root of the repository.
# LABEL is cloud or mac. Nothing else may run meanwhile. It leaves LABEL.json (the operations of the page Benchmark) and whole_LABEL.json (whole
# programs) in this folder, and in docs/data/ for the living page. About 40 minutes; history.py, the versions of the library, is another 40.
set -e
here=docs/devlog/data/how_fast_is_narry
label=$1
shift
python3 tools/bench/whole.py --label "$label" "$@"
python3 tools/bench/run.py --label "$label" --with arraymancer
cp "docs/data/bench/$label.json" "$here/$label.json"
cp "docs/data/whole/$label.json" "$here/whole_$label.json"
