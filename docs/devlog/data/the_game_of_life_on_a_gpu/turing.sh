#!/bin/sh
# Runs Paul Rendell's Turing machine, a pattern of the game of life, every way of the post. The pattern is one of those that come with
# Golly (the package of Ubuntu), so it is fetched and not kept here. On a Mac it also runs in Chrome.
#   sh docs/devlog/data/the_game_of_life_on_a_gpu/turing.sh > turing_cloud.txt
# Prints: who | milliseconds for 11,040 generations, one step of the machine | cells alive after them.
set -eu
cd "$(dirname "$0")"
root=$(cd ../../../.. && pwd)
work=$(mktemp -d)
(cd "$work" && curl -sSfL --retry 3 -o golly.deb http://archive.ubuntu.com/ubuntu/pool/universe/g/golly/golly_3.3-1.1build3_amd64.deb &&
  if command -v dpkg-deb > /dev/null; then dpkg-deb -x golly.deb .; else ar x golly.deb; tar -xf data.tar.*; fi)
machine=$work/usr/share/golly/Patterns/Life/Signal-Circuitry/Turing-Machine-3-state.rle
flags="-d:danger --hints:off --warnings:off"
cp ways.nim pattern.nim turing.nim "$work/"           # outside this folder, whose nim.cfg puts the GPU backend in every program
nim c $flags --path:"$root/src" --nimcache:"$work/c" -o:"$work/processor" "$work/turing.nim"
"$work/processor" "$machine"
if [ "$(uname)" = Linux ]; then
  "$work/usr/bin/bgolly" -a HashLife -m 11040 "$machine" | tail -1 | sed 's/^/# Golly itself: /'
else
  nim c $flags $(sh "$root/tools/gpu.sh" --flags) --nimcache:"$work/g" -o:"$work/gpu" "$work/turing.nim"
  "$work/gpu" "$machine"
  nim js -d:release --hints:off --warnings:off -d:machine="$machine" --nimcache:"$work/js" -o:"$work/page.js" turing_page.nim
  node mac.mjs "$work/page.js"
fi
rm -rf "$work"
