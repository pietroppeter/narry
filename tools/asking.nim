## What the tools that count and weigh share: starting a program, asking GitHub, and moments in UTC.
##
## Not a tool of its own: tools/effort.nim, tools/releases.nim and tools/weigh.nim import it.
import std/[json, os, osproc, streams, strutils, times]

const
  root* = currentSourcePath.parentDir.parentDir
  repo = "repos/pietroppeter/nimarray"
    ## the name the repository had first: GitHub leads it to narry, and the threads may only ask by it

proc run*(command: varargs[string]): string =
  ## What a program prints, started from the root of the repository. The tool stops when the program fails, with what it said.
  let going = startProcess(command[0], root, command[1 .. ^1], options = {poUsePath})
  result = going.outputStream.readAll
  let said = going.errorStream.readAll
  let code = going.waitForExit
  going.close
  if code != 0: quit "ERROR " & command.join(" ") & ": " & said

proc runAll*(commands: seq[string], atOnce: int) =
  ## Runs lines of shell, some at the same time, and stops the tool when one fails.
  if execProcesses(commands, {poUsePath, poEvalCommand, poParentStreams}, atOnce) != 0:
    quit "ERROR one of " & $commands.len & " commands failed, such as " & commands[0]

# ---- GitHub

proc ask*(path: string): JsonNode =
  parseJson(run("gh", "api", repo & "/" & path))

proc askAll*(paths: seq[string]): seq[JsonNode] =
  ## The same for many paths, twelve at a time.
  if paths.len == 0: return
  let folder = getTempDir() / "narry_asking_" & $getCurrentProcessId()
  createDir folder
  defer: removeDir folder
  var commands: seq[string]
  for i, path in paths:
    commands.add "gh api " & quoteShell(repo & "/" & path) & " > " & quoteShell(folder / $i)
  runAll(commands, 12)
  for i in 0 .. paths.high: result.add parseFile(folder / $i)

proc pages*(path: string, key = ""): seq[JsonNode] =
  ## All the items of a list of GitHub's, a hundred at a time.
  var page = 1
  while true:
    let answer = ask(path & (if '?' in path: "&" else: "?") & "per_page=100&page=" & $page)
    let got = (if key == "": answer else: answer[key]).getElems
    result.add got
    if got.len < 100: return
    inc page

proc jobsOf*(runs: seq[JsonNode]): seq[seq[JsonNode]] =
  ## The jobs of each run of the checks that did run.
  var paths: seq[string]
  for r in runs: paths.add "actions/runs/" & $r["id"].getBiggestInt & "/jobs?per_page=100"
  for answer in askAll(paths):
    doAssert answer["total_count"].getInt <= 100, "a run with more than 100 jobs: read its next page too"
    result.add @[]
    for job in answer["jobs"]:
      if job["conclusion"].getStr != "skipped": result[^1].add job

# ---- moments, in seconds, and numbers

proc seconds*(text: string): int64 =
  ## "2026-12-29T23:18:41Z", with the seconds or without, and with a space for the T.
  let moment = text.replace(' ', 'T')
  if moment.len >= 19: parse(moment[0 ..< 19], "yyyy-MM-dd'T'HH:mm:ss", utc()).toTime.toUnix
  else: parse(moment[0 ..< 16], "yyyy-MM-dd'T'HH:mm", utc()).toTime.toUnix

proc stamp*(text: string): int64 =
  ## The same, without its seconds.
  seconds(text[0 ..< 16])

proc rounded*(x: float, digits: int): float =
  parseFloat(formatFloat(x, ffDecimal, digits))

proc save*(file: string, node: JsonNode) =
  writeFile(file, node.pretty(1) & "\n")
