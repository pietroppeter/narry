## The parts of narry, one list (`docs/data/parts.json`, decision 0138), compared with the code. The page *Architecture* imports this
## module for its data; CI runs it:
##
##   nim r tools/parts.nim            # says what is wrong, one `ERROR` line each, then a summary
##   nim r tools/parts.nim FILE...    # says to which part each file belongs
##
## It fails when:
## - a file of the repository is in no part;
## - a module imports one of a part that the list does not allow (`needs`, or `exceptions` with the reason), or the list allows what no module does;
## - the allowed imports go round in a circle;
## - a module breaks one of the `rules`, or is excused from one that it follows;
## - the `did` of a post's `content.md` has a word that is not a kind, or names a part that does not exist, or a post from 2 January 2027 on has none.
import std/[json, os, osproc, sequtils, sets, strutils, tables]
import yammy

const root = currentSourcePath().parentDir.parentDir

type
  DidKind* = enum
    ## What a piece of a post's content is.
    dAdded = "added", dFixed = "fixed", dFaster = "faster", dFound = "found", dRule = "rule", dOpen = "open"
  Did* = object
    ## One thing that a post brought: its kind, the part of narry it is about, and a line.
    kind*: DidKind
    part*, what*: string
  DidList = object
    did: seq[Did]
  Imports* = OrderedTable[(string, string), seq[string]]
    ## For two parts, the modules of the first that import one of the second: `gpu.nim imports cpu.nim`.

let list* = parseFile(root / "docs" / "data" / "parts.json")
let allParts* = list["parts"].getElems

proc partOf*(path: string): string =
  ## The id of the part that a file belongs to, or "". The whole name of a file wins over the folder it is in.
  for whole in [true, false]:
    for p in allParts:
      for f in p["files"]:
        if (if whole: path == f.getStr else: path.startsWith(f.getStr)): return p["id"].getStr

proc repoFiles*(): seq[string] =
  ## Every file that git follows, as a path from the root: a new one counts once it is added. What a machine of CI puts beside them does not.
  let (output, code) = execCmdEx("git -C " & quoteShell(root) & " ls-files")
  doAssert code == 0, output
  output.splitLines.filterIt(it.len > 0 and fileExists(root / it))

proc importsOf*(path: string): seq[string] =
  ## The modules of this library that a module imports or includes, as paths. It reads the text, so on every branch of a `when`.
  let lines = readFile(root / path).splitLines
  var i = 0
  while i < lines.len:
    var line = lines[i].split('#')[0].strip
    if line.startsWith("when ") or line.startsWith("else:"):       # `when defined(js): import gpu/page`
      let at = line.find(": ")
      line = if at > 0: line[at + 2 .. ^1].strip else: ""
    let word = line.split(' ')[0]
    if word in ["import", "from", "include"]:
      var rest = line[word.len .. ^1]
      while (rest.strip.endsWith(",") or rest.count('[') > rest.count(']')) and i + 1 < lines.len:
        inc i
        rest.add " " & lines[i].split('#')[0].strip
      rest = rest.split(" import ")[0].split(" except ")[0].replace("\"", "").replace("{.all.}", "")
      var name, folder = ""      # `compat/[rows, owners]` is two modules
      for c in rest & ",":
        case c
        of '[': folder = name.strip; name = ""
        of ',', ']':
          if name.strip.len > 0:
            let module = folder / name.strip.split(" as ")[0]
            for found in [normalizedPath(path.parentDir / module & ".nim"), "src" / module & ".nim"]:
              if fileExists(root / found):
                result.add found.replace('\\', '/')
                break
          name = ""
          if c == ']': folder = ""
        else: name.add c
    inc i

proc modules*(files: seq[string]): seq[string] =
  ## The modules of the library.
  files.filterIt(it.startsWith("src/") and it.endsWith(".nim"))

proc importsBetween*(files: seq[string]): Imports =
  ## Which part imports which.
  for f in files.modules:
    for other in importsOf(f):
      let (a, b) = (partOf(f), partOf(other))
      if a != b: result.mgetOrPut((a, b), @[]).add f.extractFilename & " imports " & other.extractFilename

proc didOf*(content: string): seq[Did] =
  ## What a post brought: the block of YAML under the title of its `content.md`, or nothing when it has none.
  let at = content.find("```yaml\ndid:")
  if at < 0: return
  let first = at + "```yaml\n".len
  content[first ..< content.find("\n```", first)].fromYaml(DidList, strict = true).did

proc code(path: string): seq[string] =
  ## The lines of a module without its comments.
  for line in readFile(root / path).splitLines:
    if not line.strip.startsWith("#"): result.add line.split(" #")[0]

proc breaks(rule, path: string): bool =
  ## Whether a module does what a rule of the list forbids, its exceptions left aside.
  let part = partOf(path)
  let backend = part in ["tape", "gpu", "arraymancer", "cpu", "library-c"]
  case rule
  of "names a backend":
    part != "requests" and not backend and
      (code(path).anyIt("bkCpu" in it or "bkGpu" in it or "bkTape" in it or "bkArraymancer" in it) or
       importsOf(path).anyIt("/backends/" in it))
  of "defined": "/compat/" notin path and not backend and code(path).anyIt("defined(" in it)
  of "packages": part != "arraymancer" and code(path).anyIt(it.strip.startsWith("import arraymancer") or it.strip.startsWith("import pkg/"))
  of "asked for": path == "src/narry.nim" and importsOf(path).anyIt(it.extractFilename in ["draw.nim", "dlpack.nim", "oneloop.nim", "pages.nim"])
  of "examples": code(path).anyIt(it.strip.startsWith("import") and "examples" in it)
  else: raise newException(ValueError, "parts.json has a rule that tools/parts.nim cannot check: " & rule)

proc problems*(files: seq[string]): seq[string] =
  ## Everything that the list and the code do not agree on.
  let ids = allParts.mapIt(it["id"].getStr).toHashSet
  for f in files:
    if partOf(f).len == 0: result.add f & ": in no part of docs/data/parts.json"

  let found = importsBetween(files)
  var allowed: HashSet[(string, string)]
  for p in allParts:
    for n in p{"needs"}.getElems: allowed.incl (p["id"].getStr, n.getStr)
  for e in list["exceptions"]: allowed.incl (e["from"].getStr, e["to"].getStr)
  for (pair, who) in found.pairs:
    if pair notin allowed and (pair[0], "*") notin allowed:
      result.add "the part `" & pair[0] & "` may not import `" & pair[1] & "`: " & who.join(", ") &
        " (move the code, or allow it in docs/data/parts.json and say why in the pull request)"
  for pair in allowed:
    if pair[1] != "*" and pair notin found:
      result.add "docs/data/parts.json lets `" & pair[0] & "` import `" & pair[1] & "`, and no module does: take it off"

  # two parts that lead to each other are one part, or a module in the wrong place
  proc reached(a: string; seen: var HashSet[string]) =
    for (x, y) in allowed:
      if x == a and not seen.containsOrIncl(y): reached(y, seen)
  for id in ids:
    var seen: HashSet[string]
    reached(id, seen)
    if id in seen: result.add "docs/data/parts.json: the imports of `" & id & "` lead back to it"

  for r in list["rules"]:
    let id = r["id"].getStr
    var excused = r["except"].getFields.keys.toSeq.toHashSet
    for m in files.modules:
      let name = m.replace("src/narry/", "")
      if breaks(id, m):
        if name notin excused: result.add m & ": against a rule of docs/data/parts.json: " & r["rule"].getStr
        excused.excl name
    for name in excused: result.add "docs/data/parts.json excuses " & name & " from a rule that it follows (" & id & "): take it off"

  for path in files:
    if not (path.startsWith("docs/devlog/data/") and path.endsWith("/content.md")): continue
    try:
      let did = didOf(readFile(root / path))
      for d in did:
        if d.part notin ids: result.add path & ": no part `" & d.part & "` in docs/data/parts.json"
        if d.what.len == 0: result.add path & ": an entry of `did` without its line"
      if did.len == 0:
        let post = root / "docs" / "devlog" / path.parentDir.lastPathPart & ".nim"
        if fileExists(post):
          let first = readFile(post).split('\n', 1)[0]      # ## devlog: 2 Jan 2027 10:00 build.70 | ...
          let year = first.splitWhitespace
          if year.len > 4 and year[4].parseInt >= 2027 and not (year[3] == "Jan" and year[2].parseInt < 2):
            result.add path & ": no `did` under its title (AGENTS.md, A devlog post)"
    except CatchableError as e: result.add path & ": its `did` cannot be read: " & e.msg.splitLines[0]

when isMainModule:
  if paramCount() > 0:
    for f in commandLineParams(): echo f, ": ", (let p = partOf(f); if p.len > 0: p else: "no part")
  else:
    let files = repoFiles()
    let wrong = problems(files)
    for w in wrong: echo "ERROR ", w
    echo files.len, " files in ", allParts.len, " parts, ", files.modules.len, " modules, ", wrong.len, " problem(s)"
    if wrong.len > 0: quit 1
