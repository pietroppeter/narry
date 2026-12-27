#!/bin/sh
# Puts scikit-learn for Pyodide, and what it needs, beside Python itself in docs/assets/pyodide/: from the root of the repository,
#   sh docs/devlog/data/guess_the_digit_you_draw/fetch.sh
# The page's own site serves the files. They are not committed (22 MB); the build of the pages runs this, and does nothing when they are there. Each is
# checked against the checksum in Pyodide's own list. They come from Pyodide's usual address, or, where that is closed, out of the one file of its release.
set -e
root=docs/devlog/data
sh "$root/narry_in_pyscript/fetch.sh"
to=docs/assets/pyodide
version=$(cat "$to/VERSION")
cp "$root/guess_the_digit_you_draw/drawings.txt" "$to/digits.txt"

list() {
  python3 - "$to/pyodide-lock.json" <<'P'
import json, sys
known = json.load(open(sys.argv[1]))["packages"]
for name in ["numpy", "scipy", "scikit-learn", "joblib", "threadpoolctl"]:
    print(known[name]["sha256"] + "  " + known[name]["file_name"])
P
}
list > "$to/packages.sha256"
(cd "$to" && shasum -a 256 -c --status packages.sha256 2>/dev/null) && exit 0
work=$(mktemp -d)
trap 'rm -r "$work"' EXIT
if ! (while read -r sum name; do curl -fsSL --retry 2 -o "$work/$name" "https://cdn.jsdelivr.net/pyodide/v$version/full/$name" || exit 1; done < "$to/packages.sha256") 2>/dev/null; then
  curl -fsSL --retry 4 -o "$work/all.tar.bz2" "https://github.com/pyodide/pyodide/releases/download/$version/pyodide-$version.tar.bz2"
  tar -xjf "$work/all.tar.bz2" -C "$work" --strip-components=1 $(cut -c67- "$to/packages.sha256" | sed 's|^|pyodide/|')
fi
(cd "$work" && shasum -a 256 -c --quiet "$OLDPWD/$to/packages.sha256")
while read -r sum name; do mv "$work/$name" "$to/"; done < "$to/packages.sha256"
