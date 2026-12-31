#!/bin/sh
# Compiles and runs every test file of narry with Nimony to WebAssembly and to JavaScript, in a copy of the repository
# where the text that the macro of src/narry/compat/backends.nim writes stands in the place of its call: `import
# std/macros` does not compile for these two targets in Nimony 6.0.0. Prints a line for each file.
#
#   NIMONY_HOME=... sh docs/devlog/data/narry_on_nimony_6/web.sh
set -eu
here=$(cd "$(dirname "$0")/../../../.." && pwd)
nimony="${NIMONY_HOME:-$HOME/.local/nimony}/bin/nimony"
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
cd "$here" && git ls-files src tests tools formulas reference examples docs/data | tar c -T - | tar x -C "$work"
cd "$work/src/narry"
# Nim 2 prints what the macro writes
cp compat/backendsbody.nim whole.nim
sed 's/parseStmt(code)/(echo code; parseStmt(code))/' whole.nim > compat/backendsbody.nim
echo 'import narry' > "$work/asks.nim"
nim c --hints:off --warnings:off --skipParentCfg --path:"$work/src" --nimcache:"$work/cache" -o:"$work/asks" "$work/asks.nim" > "$work/written.txt" 2>&1
mv whole.nim compat/backendsbody.nim
awk -v written="$work/written.txt" '/^declareBackends\(\)/ { while ((getline line < written) > 0) print line; next }
  { sub(/failing, backends, owners/, "failing, owners"); print }' dispatch.nim > new.nim && mv new.nim dispatch.nim
cd "$work/tests"
for target in w j; do
  for file in test_*.nim; do
    said=$("$nimony" $target -r --nimcache:"$work/$target/$file" -o:"$work/$target-out" --path:"$work/src" "$file" 2>&1) && echo "$target $file passes" ||
      echo "$target $file: $(echo "$said" | grep -v '^\[[0-9]\] ' | grep -m1 -i 'error\|internal' | cut -c1-110)"
  done
done
