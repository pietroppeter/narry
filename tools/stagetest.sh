#!/bin/sh
# Writes a repository from the stage (tools/stage.nim) into a new folder and does there what its first CI run would do: the setup, the
# tests, every page, and the checks of the site. The pages draw their arrays with the narry of this checkout.
#
#   sh tools/stagetest.sh [--nimony]     --nimony runs its tests on Nimony too (at the pin, in $NIMONY_HOME or ~/.local/nimony)
set -e
root=$(cd "$(dirname "$0")/.." && pwd)
folder=$(mktemp -d)/twig
cd "$root"
nim r --hints:off tools/stage.nim "$folder" twig "A small library that shows what a new repository starts with."
cd "$folder"
git init -q -b main
git add -A
git -c user.name=stage -c user.email=stage@localhost commit -q -m "The stage"
[ ! -d "$root/deps" ] || cp -rL "$root/deps" deps    # the setup asks GitHub only for what is missing
sh tools/setup.sh --no-nimony
rm -rf deps/narry && mkdir deps/narry && cp -r "$root/src" deps/narry/src
nim r --hints:off --warnings:off tests/all.nim
nim js --hints:off --warnings:off -d:nodejs -r tests/all.nim
[ "$1" != "--nimony" ] || sh tools/nimonytest.sh
nim r -d:nimibQuiet --hints:off --warnings:off --stackTrace:off --lineTrace:off docs/all.nim
nim r --hints:off -d:ssl tools/links.nim
nim r --hints:off tools/agentfiles.nim
nim r --hints:off tools/humandecisions.nim --check | tail -1
nim r --hints:off tools/drift.nim --fail --allow:docs/theme.nim --allow:docs/blocks.nim --allow:docs/review.nim docs/ | tail -1
left=$(git status --short)
[ -z "$left" ] || { echo "ERROR files the new repository does not ignore: $left"; exit 1; }
echo "the stage works: $folder"
