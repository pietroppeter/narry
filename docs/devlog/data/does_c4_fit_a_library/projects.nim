## Looks in the checkouts of Pietro's projects for the files that show each part of Operetta (projects.json), and writes shared.json: which project
## has which part, and at which commit we looked. Run from the root of narry, with the other repositories in folders beside it.
import std/[json, os, osproc, strutils]

const here = currentSourcePath().parentDir
let model = parseFile(here / "projects.json")
var found = %*{"about": "Which project has which part of Operetta: what projects.nim found.", "commits": {}, "has": {}}

for project in model["projects"]:
  let folder = if project.getStr == "narry": "." else: ".." / project.getStr
  # origin/main for narry, so that this post's own files do not count
  let at = if folder == ".": "origin/main" else: "HEAD"
  let (names, code) = execCmdEx("git -C " & folder & " ls-tree -r --name-only " & at)
  doAssert code == 0, names
  let files = names.splitLines
  found["commits"][project.getStr] = %execCmdEx("git -C " & folder & " log -1 --format=%h " & at).output.strip
  for group in model["groups"]:
    for part in group["parts"]:
      var has = false
      for wanted in part["files"]:
        for f in files:
          if f == wanted.getStr or (wanted.getStr.endsWith("/") and f.startsWith(wanted.getStr)):
            has = has or not part.hasKey("says") or part["says"].getStr in execCmdEx("git -C " & folder & " show " & at & ":" & f).output
      if not found["has"].hasKey(part["name"].getStr): found["has"][part["name"].getStr] = newJArray()
      if has: found["has"][part["name"].getStr].add project
writeFile(here / "shared.json", found.pretty)
