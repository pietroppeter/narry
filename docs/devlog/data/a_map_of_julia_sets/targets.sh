#!/bin/sh
# Runs check.nim on the three targets and writes what each printed to targets.txt.
#   sh docs/devlog/data/a_map_of_julia_sets/targets.sh
set -eu
cd "$(dirname "$0")"
export PATH="${NIMONY_HOME:-$HOME/.local/nimony}/bin:$PATH"
src=../../../../src
work=/tmp/julia_targets
# Nimony writes its nimcache beside the source: compile copies, outside the repository.
rm -rf $work && mkdir -p $work && cp digits.nim deep.nim spots.nim arrays.nim check.nim $work/
nimName="Nim $(nim --version | head -1 | cut -d' ' -f4)"
# the three side by side
echo "$nimName, C | $(nim r -d:release --hints:off --path:$src check.nim 2>&1 | tail -1)" > $work/1 &
echo "$nimName, JavaScript on Node | $(nim js -d:release --hints:off -d:nodejs --path:$src -o:$work/check.js -r check.nim 2>&1 | tail -1)" > $work/2 &
echo "Nimony $(grep '^NIMONY=' ../../../../reference/PIN | cut -c8-14) | $(cd $work && nimony c -r --path:"$OLDPWD/$src" check.nim 2>&1 | tail -1)" > $work/3 &
wait
cat $work/1 $work/2 $work/3 > targets.txt
rm -rf $work
cat targets.txt
