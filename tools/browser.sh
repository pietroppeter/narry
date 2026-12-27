#!/bin/sh
# Runs narry's tests in browsers, on the CPU backend, compiled with nim js, from the repository's root:
#   sh tools/browser.sh chrome firefox safari                       # tests/all.nim in each, side by side
#   TEST=tests/test_views.nim sh tools/browser.sh chrome
#   ONE_BY_ONE=1 TEST=... sh tools/browser.sh chrome firefox      # for a program that measures time
# A page is opened as a reader would open it, and says what the tests say (`tools/page/visit.mjs`). $CHROME and $FIREFOX name the programs,
# or the ones that are installed are taken; Safari wants `sudo safaridriver --enable` once.
# Node runs the same tests with every check of Nim's; here they are built as a page would be, with -d:release. With the GPU backend: `tools/page.sh`. Needs Node, which serves the page.
set -e
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
if [ -z "$CHROME" ]; then CHROME=$(command -v google-chrome || command -v chromium || echo "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"); fi
if [ -z "$FIREFOX" ]; then FIREFOX=$(command -v firefox || echo "/Applications/Firefox.app/Contents/MacOS/firefox"); fi
export CHROME FIREFOX CHROME_FLAGS="--headless --no-sandbox $CHROME_FLAGS"
nim js -d:release --hints:off --warnings:off --path:src --nimcache:"$work/cache" -o:"$work/plain.js" "${TEST:-tests/all.nim}"
node tools/page/wrap.mjs "$work/plain.js" "$work/page.js"
for browser in "$@"; do
  node tools/page/visit.mjs "$browser" "$work/page.js" "" "${SECONDS_TO_WAIT:-300}" > "$work/$browser.txt" 2>&1 &
  if [ -n "$ONE_BY_ONE" ]; then wait; fi
done
wait
bad=0
for browser in "$@"; do
  echo "== $browser"
  tail -n "${LINES_TO_SHOW:-12}" "$work/$browser.txt"
  grep -q "^passes" "$work/$browser.txt" || { echo "ERROR the tests do not pass in $browser"; bad=1; }
done
exit $bad
