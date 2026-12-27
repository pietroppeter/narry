#!/bin/sh
# Builds measure.nim for C and for JavaScript, runs them one after the other on a quiet machine, and writes times.txt.
#   sh docs/devlog/data/drawing_with_distances/measure.sh
set -eu
cd "$(dirname "$0")"
src=$(cd ../../../../src && pwd)
nim c --hints:off --warnings:off -d:release -o:/tmp/distances_c --path:"$src" measure.nim &
nim js --hints:off --warnings:off -d:release -d:nodejs -o:/tmp/distances.js --path:"$src" measure.nim & wait
{ echo "built | C"; /tmp/distances_c; echo "built | JavaScript"; node /tmp/distances.js; } > times.txt
cat times.txt
