#!/bin/bash
# Weighs narry's repository as it is on GitHub now, in bytes: bash measure.sh. It needs git, and downloads three clones into a folder that it removes.
# all: a clone with every branch. main: a clone of main alone, with its history. files: main without its history, which is what `git clone --depth 1` gives.
# nimble: the same with the tags of all releases, as `nimble install` does (git clone --depth 1, then git fetch --tags).
set -eu
W=$(mktemp -d); trap 'rm -rf "$W"' EXIT; address=https://github.com/pietroppeter/narry
packs() { find "$1" -name '*.pack' -printf '%s\n' | awk '{s+=$1}END{print s}'; }
git clone -q --bare "$address" "$W/all"
git clone -q --bare --single-branch --no-tags -b main "$address" "$W/main"
git clone -q --depth 1 -b main "$address" "$W/shallow"
echo "commit $(git -C "$W/shallow" rev-parse --short HEAD)"
echo "all $(packs "$W/all")"; echo "main $(packs "$W/main")"; echo "files $(packs "$W/shallow")"
git -C "$W/shallow" fetch -q --tags --force
echo "nimble $(packs "$W/shallow")"
