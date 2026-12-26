#!/bin/sh
# Runs programs with narry's GPU backend in a browser, compiled with nim js, from the repository's root:
#   sh tools/page.sh tests/test_half_the_digits.nim tests/gpu/test_page.nim
# The browser is Chrome, which opens a page and says what the page says (`tools/page/visit.mjs`): $CHROME, or the one that is installed. Without a GPU
# (NO_GPU=1, as in CI) SwiftShader plays one: right, slow, and it needs gigabytes for the longest formulas.
set -e
work=$(mktemp -d)
trap 'rm -r "$work"' EXIT
if [ -z "$CHROME" ]; then CHROME=$(command -v google-chrome || command -v chromium || echo "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"); fi
if [ -n "$NO_GPU" ]; then
  CHROME_FLAGS="--headless --no-sandbox --enable-unsafe-webgpu --use-webgpu-adapter=swiftshader --enable-features=Vulkan --use-vulkan=swiftshader --use-angle=vulkan $CHROME_FLAGS"
fi
export CHROME CHROME_FLAGS
bad=0
for f in "$@"; do
  nim js -d:release --hints:off --warnings:off -d:narryBackends=gpu --path:src --path:tests/gpu --nimcache:"$work/cache" -o:"$work/plain.js" "$f"
  node tools/page/wrap.mjs "$work/plain.js" "$work/page.js"
  echo "== $f"
  node tools/page/visit.mjs chrome "$work/page.js" "" 300 | tee "$work/said"
  grep -q "^passes" "$work/said" || bad=1
done
exit $bad
