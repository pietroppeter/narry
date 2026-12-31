## Reads the repository and says what each part of `parts.json` holds and imports: which file belongs to which part, how many lines, and
## which part imports which, with the module that does it. Then it asks git which parts the pull request of each post changed.
## Run from the root of a checkout, with the whole history: `nim r docs/devlog/data/does_c4_fit_a_library/parts.nim`. It writes measured.json here.
import std/[algorithm, json, os, osproc, sequtils, strutils, tables]

const here = currentSourcePath().parentDir
let model = parseFile(here / "parts.json")

proc run(cmd: string): string =
  let (output, code) = execCmdEx(cmd)
  doAssert code == 0, cmd & "\n" & output
  output

proc partOf(path: string): string =
  ## The first part with a pattern that the path starts with; the exact name of a file wins over a folder's.
  for whole in [true, false]:
    for p in model["parts"]:
      for f in p["files"]:
        if (if whole: path == f.getStr else: path.startsWith(f.getStr)): return p["id"].getStr

proc imports(path: string): seq[string] =
  ## The modules of this library that a module imports or includes, as paths. It reads the text, on every branch of a `when`.
  let lines = readFile(path).splitLines
  var i = 0
  while i < lines.len:
    var line = lines[i].split('#')[0].strip
    if line.startsWith("when ") or line.startsWith("else:"):       # `when defined(js): import gpu/page`
      let at = line.find(": ")
      line = if at > 0: line[at + 2 .. ^1].strip else: ""
    let word = line.split(' ')[0]
    if word in ["import", "from", "include"]:
      var rest = line[word.len .. ^1]
      while rest.strip.endsWith(",") or rest.count('[') > rest.count(']'):
        inc i
        rest.add " " & lines[i].split('#')[0].strip
      rest = rest.split(" import ")[0].split(" except ")[0].replace("\"", "").replace("{.all.}", "")
      # `compat/[rows, owners]` is two modules
      var name, folder = ""
      for c in rest & ",":
        case c
        of '[': folder = name.strip; name = ""
        of ',', ']':
          if name.strip.len > 0:
            let found = normalizedPath(path.parentDir / folder / name.strip.split(" as ")[0] & ".nim")
            let fromRoot = "src" / (folder / name.strip) & ".nim"
            if fileExists(found): result.add found
            elif fileExists(fromRoot): result.add fromRoot
          name = ""
          if c == ']': folder = ""
        else: name.add c
    inc i

var files = run("git ls-files").splitLines.filterIt(it.len > 0)
var homeless: seq[string]
var count, size: CountTable[string]
for f in files:
  if f.startsWith("docs/devlog/data/does_c4_fit_a_library/"): continue
  let part = partOf(f.replace("nimarray", "narry"))
  if part.len == 0: homeless.add f
  count.inc part
  if f.splitFile.ext in [".nim", ".c", ".h", ".js"] and f.startsWith("src/"): size.inc part, readFile(f).countLines

# which part imports which, and through which modules
var arrows: OrderedTable[string, OrderedTable[string, seq[string]]]
var modules = 0
for f in files:
  if not (f.startsWith("src/") and f.endsWith(".nim")): continue
  inc modules
  for other in imports(f):
    let (a, b) = (partOf(f), partOf(other))
    if a != b: arrows.mgetOrPut(a, initOrderedTable[string, seq[string]]()).mgetOrPut(b, @[]).add f.extractFilename & " imports " & other.extractFilename

var found = %*{"about": "What parts.nim found in the repository, at `commit`: the files and the lines of each part, which part imports which, and the parts that the pull request of each post changed.",
  "commit": run("git log -1 --format=%h origin/main").strip, "files": files.len, "modules": modules, "homeless": homeless, "parts": {}, "imports": arrows, "posts": []}
for p in model["parts"]:
  let id = p["id"].getStr
  found["parts"][id] = %*{"files": count[id], "lines": size[id]}

# the parts that the pull request of each post changed: git knows which commit brought the post's notebook
let brought = run("git log origin/main --first-parent --diff-merges=first-parent --diff-filter=A --name-only --format=@%H -- docs/devlog/*.nim")
var commit = ""
for line in brought.splitLines:
  if line.startsWith("@"): commit = line[1 .. ^1]
  elif line.startsWith("docs/devlog/") and line.count('/') == 2 and fileExists(line) and not line.endsWith("/index.nim"):
    var touched: seq[string]
    for f in run("git show --first-parent --diff-merges=first-parent --name-only --format= " & commit).splitLines:
      if f.len > 0:
        let part = partOf(f.replace("nimarray", "narry"))
        touched.add (if part.len == 0: "gone" else: part)
    touched = touched.deduplicate
    touched.sort
    let kind = readFile(line).splitLines.filterIt(it.startsWith("## kind:"))[0].split(':')[1].strip
    found["posts"].add %*{"post": line.extractFilename.changeFileExt(""), "kind": kind, "parts": touched}

# the working rules on what may use what, each as AGENTS.md says it, and the modules where the code does otherwise
proc code(path: string): seq[string] =
  ## The lines of a module without its comments.
  for line in readFile(path).splitLines:
    if not line.strip.startsWith("#"): result.add line.split(" #")[0]
let sources = files.filterIt(it.startsWith("src/") and it.endsWith(".nim"))
proc breaking(paths: seq[string]; bad: proc (path: string): bool): JsonNode =
  %paths.filterIt(bad(it)).mapIt(it.replace("src/narry/", ""))
let theirs = ["requests", "tape", "gpu", "arraymancer", "cpu", "library-c"]
found["rules"] = %*[
  {"rule": "Only `backend.nim`, `dispatch.nim` and the backends name a backend", "broken": breaking(sources, proc (path: string): bool =
    partOf(path) notin theirs and (code(path).anyIt("bkCpu" in it or "bkGpu" in it or "bkTape" in it) or
      imports(path).anyIt(partOf(it) in theirs[1 .. ^1])))},
  {"rule": "Import `compat/cpubackend`, which chooses the CPU backend, never `backends/cpu`", "broken": breaking(sources, proc (path: string): bool =
    partOf(path) notin ["cpu", "library-c"] and imports(path).anyIt(partOf(it) == "cpu"))},
  {"rule": "`when defined(...)` only in `compat/` and in the backends", "broken": breaking(sources, proc (path: string): bool =
    "/compat/" notin path and partOf(path) notin theirs[1 .. ^1] and code(path).anyIt("defined(" in it))},
  {"rule": "No package but Nim's own library, except Arraymancer in its backend", "broken": breaking(sources, proc (path: string): bool =
    partOf(path) != "arraymancer" and code(path).anyIt(it.strip.startsWith("import arraymancer") or it.strip.startsWith("import nimib")))},
  {"rule": "`import narry` does not bring `draw`, `dlpack`, `oneloop` or `pages`", "broken": breaking(@["src/narry.nim"], proc (path: string): bool =
    imports(path).anyIt(it.extractFilename in ["draw.nim", "dlpack.nim", "oneloop.nim", "pages.nim"]))},
  {"rule": "The library never imports an example", "broken": breaking(sources, proc (path: string): bool =
    code(path).anyIt("import" in it and "examples" in it))}]
writeFile(here / "measured.json", found.pretty)
echo homeless.len, " files belong to no part; ", modules, " modules, ", found["posts"].len, " posts"
