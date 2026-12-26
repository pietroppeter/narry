#!/bin/sh
# Every timing of the post, about four minutes, printed: `sh measure.sh > cloud.txt` on a quiet machine. The parts:
# C on the processor, C on the GPU, and the figure of the page in Chrome (its first line names the GPU).
#   sh docs/devlog/data/the_game_of_life_on_a_gpu/measure.sh
set -eu
cd "$(dirname "$0")"
root=$(cd ../../../.. && pwd)
work=$(mktemp -d)
flags="-d:danger --hints:off --warnings:off"
# outside this folder, whose nim.cfg puts the GPU backend in every program
cp ways.nim loops.nim bench.nim "$work/"
sed "s|../what_does|$root/docs/devlog/data/what_does|" bench.nim > "$work/bench.nim"
nim c $flags --path:"$root/src" --nimcache:"$work/c" -o:"$work/processor" "$work/bench.nim"
nim c $flags $(sh "$root/tools/gpu.sh" --flags) --nimcache:"$work/g" -o:"$work/gpu" "$work/bench.nim"
nim js -d:release --hints:off --warnings:off --nimcache:"$work/js" -o:"$work/app.js" app.nim
nim js -d:release --hints:off --warnings:off --nimcache:"$work/probe" -o:"$work/probe.js" probe.nim
echo "##### C"
"$work/processor"
"$work/gpu"
echo "##### Chrome"
node mac.mjs "$work/app.js"
echo "##### Chrome, one generation of 1024 by 1024: who | generations before a pause | ms a generation | pieces of memory made"
node mac.mjs "$work/probe.js"
rm -rf "$work"
