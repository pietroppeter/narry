#!/bin/bash
# What `nimble install` would download if COMMIT were released, in bytes: bash as_nimble.sh COMMIT, from a clone of narry with its tags.
# "files" is the commit without its history; "nimble" adds the tags of the releases, which nimble asks for too.
set -eu; R=$(git rev-parse "$1"); from=$(git rev-parse --show-toplevel); T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
packs() { find "$T/copy" -name '*.pack' -printf '%s\n' | awk '{s+=$1}END{print s}'; }
git init -q --bare "$T/shop"; git -C "$T/shop" fetch -q --no-tags "$from" "$R:refs/heads/x" 'refs/tags/v*:refs/tags/v*'
git clone -q --depth 1 -b x "file://$T/shop" "$T/copy"; echo "files $(packs)"
git -C "$T/copy" fetch -q --tags --force; echo "nimble $(packs)"
