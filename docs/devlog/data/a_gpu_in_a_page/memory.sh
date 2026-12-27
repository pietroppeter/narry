#!/bin/sh
# What a long loop leaves in the GPU's memory, by three ways to run it in a page, from the repository's root:
#   sh docs/devlog/data/a_gpu_in_a_page/memory.sh        # a minute; writes memory.txt
set -e
here=docs/devlog/data/a_gpu_in_a_page
work=${WORK:-/tmp/narry-page}
mkdir -p "$work"
nim js -d:release --hints:off --warnings:off -o:"$work/loop.js" $here/loop.nim
sh $here/waits.sh "$work/waits.wasm"
{ cat src/narry/backends/gpu/page.js $here/waits.js; echo "const narryWasm = '$(base64 -w0 "$work/waits.wasm")';"; cat $here/waits_page.js; } > "$work/waits.js"
{
  echo "# how | items | turns | rooms made | MB of them | ms | what else"
  for line in "1000 2000" "1000000 1000"; do
    for how in once later; do node $here/chrome.js "$work/loop.js" "$how $line"; done
    for how in now sleeps; do node $here/chrome.js "$work/waits.js" "$how $line"; done
  done
  node $here/chrome.js "$work/waits.js" "sleeps bell"
} > $here/memory.txt
