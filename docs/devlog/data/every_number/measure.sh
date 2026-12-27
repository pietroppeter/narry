#!/bin/bash
# Every time in the post, in about five minutes on a machine that does nothing else: bash measure.sh OUT
# Writes OUT/measured.json. Needs nim, nimony, node and uv.
set -eu
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../../../.." && pwd)
mkdir -p "$1"; out=$(realpath "$1"); cd "$here"
export PATH="${NIMONY_HOME:-$HOME/.local/nimony}/bin:$PATH"
nim c -d:release --hints:off --warnings:off --path:"$root/src" --nimcache:"$out/c" -o:"$out/c.exe" bench.nim
nim js -d:nodejs -d:release --hints:off --warnings:off --path:"$root/src" --nimcache:"$out/js" -o:"$out/bench.js" bench.nim
nimony c -d:release --path:"$root/src" --nimcache:"$out/ny" -o:"$out/ny.exe" bench.nim
for pass in 1 2 3; do
  "$out/c.exe" | sed "s/^/Nim 2 | /"
  "$out/ny.exe" | sed "s/^/Nimony | /"
  node "$out/bench.js" | sed "s/^/JavaScript | /"
  uv run -q --with numpy==2.5.5 --with scipy==1.18.1 --with "$root/python" python bench.py | sed "s/^/Python | /"
done > "$out/passes.txt"
python3 - "$out" <<'PY'
import json, sys
best = {}
for line in open(sys.argv[1] + "/passes.txt"):
    target, name, n, ns = [p.strip() for p in line.split("|")]
    row = best.setdefault(target, {}).setdefault(name, {})
    row[n] = min(row.get(n, 1e9), float(ns))
about = "Nanoseconds a number, by target, function and size, the best of three passes. Written by measure.sh."
json.dump({"about": about, "cpu": next(l for l in open("/proc/cpuinfo") if "model name" in l).split(":")[1].strip(), **best}, open(sys.argv[1] + "/measured.json", "w"), indent=1)
PY
