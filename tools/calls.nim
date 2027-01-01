## A few calls followed through the parts of narry, for the page *Architecture*. Each call fails on purpose, deep enough to show the way, and Nim
## lists the procedures that were at work. `docs/data/calls.json` keeps them, because the site is built without such lists.
##
##   nim r --path:src tools/calls.nim --update     # writes docs/data/calls.json
##   nim r --path:src tools/calls.nim              # fails when a call takes another way than the file says (in CI)
import std/[json, os, strutils]
import narry
import parts

const file = currentSourcePath().parentDir.parentDir / "docs" / "data" / "calls.json"

var calls = newJArray()

proc follow(name, program, why: string; run: proc ()) =
  ## Runs a call that fails, and writes down the procedures between it and the failure, with the part of each.
  var steps = newJArray()
  try: run()
  except ArrayError as e:
    for s in getStackTraceEntries(e):
      var path = ($s.filename).replace('\\', '/')
      let at = path.find("src/narry")
      # a procedure written by a template has the template's file, or none: those of the requests are in dispatch.nim
      if at < 0:
        if ($s.procname).endsWith("At") or ($s.procname).endsWith("On"): path = "src/narry/dispatch.nim"
        else: continue
      else: path = path[at .. ^1]
      if $s.procname in ["fail", "failNoAnswer"]: continue
      steps.add %*{"procedure": $s.procname, "module": path.replace("src/narry/", ""), "part": partOf(path)}
  doAssert steps.len > 0, name & " did not fail"
  calls.add %*{"id": name, "program": program, "fails": why, "steps": steps}

follow("sum", "let a = asarray([1, 2, 3], dtInt8)\nlet b = asarray([0.5, 0.25])\na + b", "the two shapes do not fit", proc () =
  discard asarray([1, 2, 3], dtInt8) + asarray([0.5, 0.25]))
follow("mask", "let a = asarray([1.0, 2.0, 3.0])\na[a > 1.5] += a", "the mask picks two numbers, and three are added", proc () =
  let a = asarray([1.0, 2.0, 3.0])
  a[a > 1.5] += a)
follow("solve", "let a = asarray([[1.0, 2.0], [2.0, 4.0]])\nsolve(a, asarray([1.0, 2.0]))", "the second row is twice the first, so there is no one answer", proc () =
  discard solve(asarray([[1.0, 2.0], [2.0, 4.0]]), asarray([1.0, 2.0])))

let data = pretty(%*{"about": "Three calls that fail on purpose, and the procedures at work when each failed, from the outside in. Written by tools/calls.nim --update.",
                     "calls": calls}) & "\n"
if paramStr(paramCount()) == "--update": writeFile(file, data)
elif not fileExists(file) or readFile(file) != data:
  echo "ERROR a call takes another way than docs/data/calls.json says: run `nim r --path:src tools/calls.nim --update`, and read the section on calls of docs/architecture.nim again"
  quit 1
echo calls.len, " calls followed"
