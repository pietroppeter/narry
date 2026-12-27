#!/bin/sh
# Runs check.nim on the three targets, and on C with the GPU backend, and writes what each printed to targets.txt.
#   sh docs/devlog/data/the_game_of_life_on_a_gpu/targets.sh
set -eu
cd "$(dirname "$0")"
export PATH="${NIMONY_HOME:-$HOME/.local/nimony}/bin:$PATH"
root=$(cd ../../../.. && pwd)
pin=$(grep '^NIMONY=' "$root/reference/PIN" | cut -c8-14)
work=$(mktemp -d)
cp ways.nim loops.nim check.nim "$work/"
cd "$work"
name="Nim $(nim --version | head -1 | cut -d' ' -f4)"
flags="--hints:off --warnings:off"
echo "$name, C | $(nim r $flags --path:"$root/src" --nimcache:"$work/c" check.nim 2>&1 | tail -1)" > 1 &
echo "$name, JavaScript on Node | $(nim js $flags -d:nodejs --path:"$root/src" --nimcache:"$work/js" -o:"$work/check.js" -r check.nim 2>&1 | tail -1)" > 2 &
echo "Nimony $pin | $(nimony c -r --path:"$root/src" check.nim 2>&1 | tail -1)" > 3 &
echo "$name, C, with the GPU backend | $(nim c $flags $(sh "$root/tools/gpu.sh" --flags) --nimcache:"$work/g" -o:"$work/check" -r check.nim 2>&1 | tail -1)" > 4 &
wait
cat 1 2 3 4 > "$OLDPWD/targets.txt"
cat 1 2 3 4
rm -rf "$work"
