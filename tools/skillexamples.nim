## The Nim examples of the skill, run, so that it cannot teach what narry does not do. Every ```nim block of `skills/**/*.md` that
## imports narry is a whole program: it is compiled and run as it is written, on Nim, and on Nimony when it says `nimony`
## in it. The ```text block after it is what it must print.
##
##   nim r tools/skillexamples.nim
import std/[os, osproc, strutils]

const root = currentSourcePath().parentDir.parentDir
let work = root / "nimcache" / "skillexamples"

type Fence = object
  lang, code: string
  line: int

proc fences(path: string): seq[Fence] =
  var inside = false
  var n = 0
  for line in readFile(path).splitLines:
    inc n
    if not inside and line.startsWith("```"):
      inside = true
      result.add Fence(lang: line[3 .. ^1].strip, line: n)
    elif line == "```": inside = false
    elif inside: result[^1].code.add line & "\n"

var ran, wrong = 0

proc check(label, command, want: string) =
  let (got, code) = execCmdEx(command, workingDir = work)
  inc ran
  if code == 0 and got.strip == want.strip: return
  inc wrong
  echo "ERROR ", label, (if code == 0: " prints" else: " did not run"), ":\n", got.strip.indent(4)

createDir(work)
let nimony = findExe("nimony", extensions = [""])
let home = getEnv("NIMONY_HOME", getHomeDir() / ".local" / "nimony") / "bin" / "nimony"
let compiler = if nimony.len > 0: nimony elif fileExists(home): home else: ""
for path in walkDirRec(root / "skills"):
  if not path.endsWith(".md"): continue
  let all = fences(path)
  for k, f in all:
    if f.lang != "nim" or "import narry" notin f.code: continue
    let label = path.relativePath(root) & ":" & $f.line
    doAssert k + 1 < all.len and all[k + 1].lang == "text", label & " has no ```text block after it"
    let program = work / "example" & $f.line & ".nim"
    writeFile(program, f.code)
    let src = quoteShell(root / "src")
    check label & " on Nim", "nim r --hints:off --warnings:off --path:" & src & " " & quoteShell(program), all[k + 1].code
    if "nimony" in f.code:
      if compiler.len == 0: echo "no nimony here: ", label, " not run on it"
      else: check label & " on Nimony", quoteShell(compiler) & " c -r --path:" & src & " " & extractFilename(program), all[k + 1].code
echo "skill examples: ", ran, " runs, ", wrong, " wrong"
quit(if wrong > 0: 1 else: 0)
