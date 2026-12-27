#!/bin/sh
# Compares the shader, in float32, with the loops in float64, on five pictures, and writes shader.txt. Each line: the place, the width of
# a pixel, the points, how many turns agree (within a hundredth of a turn), less than a turn away, farther, in the set for one and not for the other, ms.
#   sh docs/devlog/data/a_map_of_julia_sets/shader.sh [OUT]
set -eu
cd "$(dirname "$0")"
jobs=$(mktemp)
nim r -d:release --hints:off --warnings:off shader_check.nim > "$jobs"
node shader_check.js "$jobs" | tee "${1:-shader.txt}"
rm "$jobs"
