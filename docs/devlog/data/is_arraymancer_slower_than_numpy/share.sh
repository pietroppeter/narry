#!/bin/sh
# How much of each program's time the Arraymancer backend spends in Arraymancer's own loops and product, and how much in narry's:
# sh .../share.sh [FILE]. It puts two stopwatches (share.patch) into a copy of the library in a folder of its own, builds the fourteen programs with it,
# and writes share.json beside this file. What neither watch sees is the calls between them, and code of the programs that works on plain numbers.
cd "$(dirname "$0")/../../../.."
here=$PWD/docs/devlog/data/is_arraymancer_slower_than_numpy
copy=$(mktemp -d)
cp -r src tools tests examples "$copy"
mkdir -p "$copy/deps" && ln -s "$PWD/deps/arraymancer" "$copy/deps/arraymancer"
cd "$copy"
patch -s -p1 < "$here/share.patch"
sh tools/arraymancer.sh c --hints:off --warnings:off -d:danger -d:onArraymancer --nimcache:"$copy/cache" -o:"$copy/program" tools/bench/programs.nim
echo '{
 "about": "Written by share.sh: for each program on the Arraymancer backend, the part of its time in Arraymancer'"'"'s own code, and the part in the code of narry that the backend calls.",
 "share": {' > "$here/share.json"
comma=""
for name in planets bell standardize chances clusters over orders life learn product solve spectrogram fit pca; do
  "$copy/program" $name float64 | sed -n "s/^\([a-z]*\) share \([^ ]*\) \([^ ]*\)$/$comma  \"\1\": {\"arraymancer\": \2, \"narry\": \3}/p" >> "$here/share.json"
  comma=","
done
echo ' }
}' >> "$here/share.json"
