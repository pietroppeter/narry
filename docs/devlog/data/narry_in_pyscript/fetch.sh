#!/bin/sh
# Puts Pyodide, the Python of the figure, into docs/assets/pyodide/, with the wheel of this folder: from the root of the repository,
#   sh docs/devlog/data/narry_in_pyscript/fetch.sh
# The page's own site serves it, so nothing comes from another one. The files are Pyodide's package on npm, at one version and one checksum. They are not
# committed (14 MB); the build of the pages runs this, and does nothing when they are there.
set -e
version=314.0.8
sha=9a52704e0ae5b07aaacb8e4fed9f1658e8024694a078695ea45ac79dee4cefcb
here=$(dirname "$0")
to=docs/assets/pyodide
mkdir -p "$to"
rm -f "$to"/narry-*.whl     # the one of the release before
cp "$here"/*.whl "$to/"
[ "$(cat "$to/VERSION" 2>/dev/null)" = "$version" ] && exit 0
work=$(mktemp -d)
trap 'rm -r "$work"' EXIT
curl -fsSL --retry 4 -o "$work/pyodide.tgz" "https://registry.npmjs.org/pyodide/-/pyodide-$version.tgz"
echo "$sha  $work/pyodide.tgz" | shasum -a 256 -c --quiet
tar -xzf "$work/pyodide.tgz" -C "$work"
for f in pyodide.mjs pyodide.asm.mjs pyodide.asm.wasm python_stdlib.zip pyodide-lock.json; do cp "$work/package/$f" "$to/"; done
echo "$version" > "$to/VERSION"
