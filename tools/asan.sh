#!/bin/sh
# Runs the tests on Nim 2 with AddressSanitizer: sh tools/asan.sh [test file ...], the whole suite without one.
# The C compiler adds a check to each access of memory, and at the end the program looks for pieces nobody gave back.
# It fails on an access outside a piece, on a piece used after it was given back, and on a leak (Linux only). It does not
# see numbers nobody wrote: tools/lengi.sh does. On Nimony it sees nothing, because Nimony has an allocator of its own.
set -eu
cd "$(dirname "$0")/.."
[ $# -gt 0 ] || set -- tests/all.nim
for file in "$@"; do
  # useMalloc: Nim asks the system for each piece, so that each is seen
  nim r --hints:off --warnings:off --nimcache:nimcache/asan-"$(basename "$file" .nim)" -d:useMalloc --debugger:native \
    --passC:"-fsanitize=address -fno-omit-frame-pointer" --passL:-fsanitize=address "$file"
done
