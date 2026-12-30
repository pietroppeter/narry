## Fails when a file of the repository is over 1 MB and tools/bigfiles.txt does not name it, and when there is a film or a GIF of any size.
##
##   nim r tools/bigfiles.nim
##
## Everything in the repository is downloaded by whoever clones it and by whoever installs narry with nimble (the page *Weight*), and
## git keeps it for good, also after the file is deleted. So a big file goes in on purpose: make it smaller, or add its line to tools/bigfiles.txt, with the reason. A line whose file is gone, or is
## no longer big, fails too. Films and GIFs go to narry-media (tools/media.nim; decision 0135). It looks at the files git tracks, so `git add` a new one first.
import std/[algorithm, os, osproc, strformat, strutils, tables]

const
  limit = 1_000_000
  films = [".mp4", ".gif", ".webm", ".mov"]
let root = currentSourcePath.parentDir.parentDir

var allowed: OrderedTable[string, string]
for line in lines(root / "tools/bigfiles.txt"):
  if line.strip.len > 0 and not line.startsWith("#"):
    let parts = line.split("  ", maxsplit = 1)
    allowed[parts[0]] = if parts.len > 1: parts[1].strip else: ""

let (tracked, code) = execCmdEx("git -C " & quoteShell(root) & " ls-files -z", options = {poUsePath})
if code != 0: quit "ERROR git ls-files: " & tracked
var big: OrderedTable[string, int]
var errors: seq[string]
for path in sorted(tracked.split('\0')):
  if path.len > 0 and fileExists(root / path):
    if path.splitFile.ext.toLowerAscii in films:
      errors.add &"{path} is a film or a GIF: put it in narry-media, and run nim r tools/media.nim"
      continue
    let size = getFileSize(root / path).int
    if size > limit: big[path] = size

for path, size in big:
  if path notin allowed:
    errors.add &"{path} is {size.float / 1e6:.1f} MB: make it smaller, or add it to tools/bigfiles.txt with the reason"
for path, why in allowed:
  if why.len == 0: errors.add &"tools/bigfiles.txt gives no reason for {path}"
for path in allowed.keys:
  if path notin big: errors.add &"tools/bigfiles.txt names {path}, which is not over 1 MB: remove the line"
for error in errors: echo "ERROR ", error
echo &"{big.len} files over 1 MB, {errors.len} problems"
quit ord(errors.len > 0)
