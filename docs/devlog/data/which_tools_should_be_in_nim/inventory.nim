## Counts the lines of every tool, and stops when a file of tools/ is not in tools.tsv. It writes tools.json, which the post reads:
##
##   nim r docs/devlog/data/which_tools_should_be_in_nim/inventory.nim
##
## It counts main at the last commit of that day which changed a tool.
import std/[json, os, osproc, strutils]

const main = "3b011a1"
let here = currentSourcePath.parentDir

proc git(args: string): string =
  let (text, code) = execCmdEx("git -C " & quoteShell(here) & " " & args, options = {poUsePath})
  if code != 0: quit "ERROR git " & args & ": " & text
  text

let lines = readFile(here / "tools.tsv").strip.splitLines
let names = lines[1].split('\t')
var tools = newJArray()
var listed: seq[string]
for line in lines[2 .. ^1]:
  var tool = newJObject()
  let fields = line.split('\t')
  for i, field in fields: tool[names[i]] = %field
  let file = tool["file"].getStr
  tool["lines"] = %git("show " & main & ":" & file).countLines.pred
  tool["language"] = %(case file.splitFile.ext
    of ".nim": "Nim"
    of ".py": "Python"
    of ".sh": "shell"
    else: "JavaScript")
  tools.add tool
  listed.add file
for file in git("ls-tree -r --name-only --full-tree " & main & " tools").strip.splitLines:
  if not file.endsWith(".txt") and file notin listed: quit "ERROR tools.tsv lacks " & file
writeFile(here / "tools.json", $ %*{"about": "Every tool of narry on 29 December 2026, written by inventory.nim from tools.tsv.", "commit": main, "tools": tools})
echo tools.len, " tools"
