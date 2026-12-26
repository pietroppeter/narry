#!/bin/sh
# Compiles the programs of this folder and narry's tests for a browser, from the repository's root: sh build.sh FOLDER
set -e
here=docs/devlog/data/a_gpu_in_a_page
out=$1
mkdir -p "$out"
page() { nim js -d:release --hints:off --warnings:off "$@"; }
page -o:"$out/app.js" $here/app.nim
page -o:"$out/loop.js" $here/loop.nim
sh $here/waits.sh "$out/waits.wasm"
{ cat src/narry/backends/gpu/page.js $here/waits.js; echo "const narryWasm = '$(base64 -w0 "$out/waits.wasm")';"; cat $here/waits_page.js; } > "$out/waits.js"
for f in $(grep -o "^import test_[a-z0-9_]*" tests/all.nim | cut -d' ' -f2); do
  page -d:narryBackends=gpu --path:src --path:tests/gpu --nimcache:"$out/cache" -o:"$out/plain.js" tests/$f.nim
  node tools/page/wrap.mjs "$out/plain.js" "$out/$f.js"
done
rm "$out/plain.js"
