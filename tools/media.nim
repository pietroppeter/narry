## The films, GIFs and heavy pictures of the site, which are in a repository of their own, narry-media (decision 0135).
##
##   nim r tools/media.nim [FOLDER]    writes docs/data/media.json, the list of its files that the pages read. FOLDER is a
##                                     checkout of narry-media, `../narry-media` when it is not given
##   nim r tools/media.nim --check     asks the site of narry-media for each file of the list. A file that is not there, or
##                                     has another size, fails. It needs curl
##
## To add a film: commit it to narry-media and push, run the first, then commit the list. The check runs in CI, because a page
## whose film is missing builds without an error.
import std/[json, os, osproc, strformat, strutils]
import ../docs/library

const
  root = currentSourcePath.parentDir.parentDir
  list = root / "docs/data/media.json"

proc run(command: openArray[string]): string =
  let (said, code) = execCmdEx(quoteShellCommand(command), options = {poUsePath})
  if code != 0: quit "ERROR " & command[0] & ": " & said
  said

proc write(folder: string) =
  if not dirExists(folder / ".git"): quit "ERROR no checkout of narry-media in " & folder
  let files = newJObject()
  for line in run(["git", "-C", folder, "ls-tree", "-r", "-l", "HEAD"]).splitLines:
    let parts = line.split('\t')
    # the pictures of pull requests are shown on GitHub, on no page
    if parts.len == 2 and '/' in parts[1] and not parts[1].startsWith("pull_requests/"): files[parts[1]] = %parseInt(parts[0].splitWhitespace[3])
  writeFile list, (%*{"about": "Written by tools/media.nim: the files of narry-media, in bytes.", "files": files}).pretty(1) & "\n"
  echo files.len, " files in docs/data/media.json"

proc check() =
  let files = parseFile(list)["files"]
  var asked = @["curl", "-sSI", "--retry", "3", "--parallel", "-w", "%{url} %{http_code} %header{content-length}\n"]
  for name, _ in files: asked.add ["-o", "/dev/null", mediaUrl & name]
  var answers = newJObject()
  for line in run(asked).splitLines:
    let parts = line.splitWhitespace
    if parts.len >= 2 and parts[0].startsWith(mediaUrl):
      answers[parts[0][mediaUrl.len .. ^1]] = %(if parts[1] == "200": parts[^1] else: "answers " & parts[1])
  var problems = 0
  for name, size in files:
    let got = answers{name}.getStr("no answer")
    if got != $size.getInt:
      inc problems
      echo &"ERROR {mediaUrl}{name}: {got}, and the list says {size.getInt} bytes"
  echo &"{files.len} files of narry-media, {problems} problems"
  quit ord(problems > 0)

let given = commandLineParams()
if given == @["--check"]: check()
elif given.len <= 1 and not given.join.startsWith("-"): write(if given.len == 1: given[0] else: root / ".." / "narry-media")
else: quit "nim r tools/media.nim [FOLDER | --check]"
