#!/bin/sh
# The timings of the post *Type a formula, see its landscape*, on C and in Node, one after the other: sh measure.sh, from this folder.
# Each is run twice; the page takes the better time of the two.
set -eu
src=$(cd ../../../../src && pwd)
nim c -d:release --hints:off --warnings:off --path:"$src" -o:/tmp/formula_bench bench.nim
nim js -d:nodejs -d:release --hints:off --warnings:off --path:"$src" -o:/tmp/formula_bench.js bench.nim
{ echo "machine | $(grep -m1 'model name' /proc/cpuinfo | cut -d: -f2 | xargs) | Nim $(nim --version | head -1 | cut -d' ' -f4) | $(gcc --version | head -1) | Node $(node --version)"
  for round in 1 2; do
    /tmp/formula_bench | sed 's/^/C | /'
    node /tmp/formula_bench.js | sed 's/^/Node | /'
  done; } > times.txt
