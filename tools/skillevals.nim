## Grades a program an agent wrote for a case of `skills/narry/evals/`: it is compiled and run on Nim and on Nimony, and the numbers it prints must be
## the ones NumPy's program printed (`expected.txt`), in the same order. How they are laid out does not matter.
##
##   nim r tools/skillevals.nim <case> <folder with program.nim>
import std/[os, osproc, strutils]

const root = currentSourcePath().parentDir.parentDir

proc numbers(text: string): seq[float] =
  ## The numbers of a text, in order. A digit inside a word is not one.
  var i = 0
  while i < text.len:
    if text[i] in Digits + {'-', '.'} and (i == 0 or text[i - 1] notin Letters + Digits):
      var j = i + 1
      while j < text.len and (text[j] in Digits + {'.', 'e'} or (text[j] in {'-', '+'} and text[j - 1] == 'e')): inc j
      try: result.add parseFloat(text[i ..< j].strip(leading = false, chars = {'.'}))
      except ValueError: discard
      i = j
    else: inc i

proc same(got, want: seq[float]): bool =
  result = got.len == want.len
  for i in 0 ..< min(got.len, want.len):
    if abs(got[i] - want[i]) > 1e-9: result = false

let args = commandLineParams()
if args.len != 2: quit "nim r tools/skillevals.nim <case> <folder with program.nim>"
let wanted = numbers(readFile(root / "skills" / "narry" / "evals" / args[0] / "expected.txt"))
let program = absolutePath(args[1]) / "program.nim"
doAssert wanted.len > 0 and fileExists(program), "no numbers to compare, or no " & program
let src = quoteShell(root / "src")
let home = getEnv("NIMONY_HOME", getHomeDir() / ".local" / "nimony") / "bin" / "nimony"
let nimony = if fileExists(home): home else: findExe("nimony", extensions = [""])
# a folder of its own: what the agent compiled there, with another path to narry, stops Nimony
let work = root / "nimcache" / "skillevals" / args[0]
removeDir work
createDir work
copyFile(program, work / "program.nim")
var wrong = 0
for (on, command) in {"Nim": "nim r --hints:off --warnings:off --path:" & src & " --nimcache:nc program.nim",
                      "Nimony": quoteShell(nimony) & " c -r --path:" & src & " program.nim"}:
  let (told, code) = execCmdEx(command, workingDir = work)
  let right = code == 0 and same(numbers(told), wanted)
  echo args[0], " on ", on, ": ", (if right: "right" elif code != 0: "did not run" else: "other numbers")
  if not right:
    inc wrong
    echo told.strip.indent(4)
quit(if wrong > 0: 1 else: 0)
