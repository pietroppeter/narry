#!/usr/bin/env python3
"""Fails when a file of the repository is over 1 MB and tools/bigfiles.txt does not name it.

    python3 tools/bigfiles.py

Everything in the repository is downloaded by whoever clones it and by whoever installs narry with nimble (the page *Weight*), and
git keeps it for good, also after the file is deleted. So a big file goes in on purpose: make it smaller (a film as an MP4 is a
fraction of the same film as a GIF), or add its line to tools/bigfiles.txt, with the reason. A line whose file is gone, or is
no longer big, fails too. It looks at the files git tracks, so `git add` a new one first.
"""
import pathlib, subprocess, sys

LIMIT = 1_000_000
root = pathlib.Path(__file__).resolve().parent.parent

allowed = {}
for line in (root / "tools/bigfiles.txt").read_text().splitlines():
    if line.strip() and not line.startswith("#"):
        path, _, why = line.partition("  ")
        allowed[path] = why.strip()

tracked = subprocess.run(["git", "-C", str(root), "ls-files", "-z"], check=True, capture_output=True, text=True).stdout.split("\0")
big = {path: (root / path).stat().st_size for path in tracked if path and (root / path).is_file() and (root / path).stat().st_size > LIMIT}

errors = [f"{path} is {size / 1e6:.1f} MB: make it smaller, or add it to tools/bigfiles.txt with the reason"
          for path, size in sorted(big.items()) if path not in allowed]
errors += [f"tools/bigfiles.txt gives no reason for {path}" for path, why in allowed.items() if not why]
errors += [f"tools/bigfiles.txt names {path}, which is not over 1 MB: remove the line" for path in allowed if path not in big]
for error in errors:
    print("ERROR", error)
print(f"{len(big)} files over 1 MB, {len(errors)} problems")
sys.exit(bool(errors))
