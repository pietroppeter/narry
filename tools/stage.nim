## Writes a new repository that starts from this one's stage: the site with its look and its blocks, the roadmap, the decisions, the
## human decisions, the devlog, the working rules, the checks and CI, without what is narry's own.
##
##   nim r tools/stage.nim FOLDER NAME "What the library is, in a sentence." [--owner:GITHUB_NAME]
##
## Two kinds of files go in. The framework is copied from this repository as it is today (`framework` below): it names no
## library, because what a site says of its own library is in docs/library.nim. In those files, the lines between `>>> only narry` and
## `<<< only narry` stay here, and so do the rules of docs/theme.nim whose comment names the post they were made for. What a library writes
## for itself starts from `stage/`, where `@NAME@` and the like are filled in. A file of `stage/` wins over one of the framework.
import std/[os, osproc, strutils, times, sequtils]

const
  root = currentSourcePath().parentDir.parentDir
  framework = [
    "docs/blocks.nim", "docs/highlighter.nim", "docs/theme.nim", "docs/site.nim", "docs/review.nim", "docs/phases_app.nim",
    "docs/roadmap.nim", "docs/decisions.nim", "docs/human_decisions.nim", "docs/agents.nim", "docs/devlog/index.nim",
    "docs/look.nim", "docs/changelog.nim", "docs/changelog_app.nim", "docs/changes.nim", "docs/figures", "docs/playground/pyeditor.nim", "docs/playground/pyworker.nim",
    "docs/data/human_decisions/classes.yaml",
    "docs/assets/fonts", "docs/assets/katex", "docs/assets/review.js", "docs/assets/talk.js", "docs/assets/REVIEW_VERSION",
    "tools/setup.sh", "tools/nimony.sh", "tools/nimonytest.sh", "tools/links.nim", "tools/drift.nim", "tools/agentfiles.nim", "tools/humandecisions.nim", "tools/pagetext.nim",
    ".github/actions/nim/action.yml", ".claude/skills/nimib-review/SKILL.md", ".claude/skills/fresh-reader/SKILL.md", ".claude/skills/clear-post/SKILL.md",
    "deps.lock", "nim.cfg", "config.nims", "LICENSE"]
  renamed = [("library.nimble", "@NAME@.nimble"), ("src/library.nim", "src/@NAME@.nim"), ("src/library/", "src/@NAME@/"),
             ("github/", ".github/"), ("gitignore", ".gitignore")]
    ## how a file of `stage/` is called in the new repository

proc withoutNarry*(text: string): string =
  ## The text without the lines between the marks, marks included.
  var inside = false
  for line in text.splitLines(keepEol = true):
    if ">>> only narry" in line:
      doAssert not inside, "a mark inside another: " & line
      inside = true
    elif "<<< only narry" in line:
      doAssert inside, "a mark that ends nothing: " & line
      inside = false
    elif not inside: result.add line
  doAssert not inside, "a mark `>>> only narry` without its end"

proc withoutPosts*(css: string): string =
  ## The rules without the groups made for one post: a group goes from its comment at the start of a line to the next one, or to the end of the text.
  var skipping = false
  for line in css.splitLines(keepEol = true):
    if line.startsWith("/* "): skipping = "the post " in line or "the posts " in line or "(the same post)" in line
    elif line.startsWith("\"\"\""): skipping = false
    if not skipping: result.add line

proc pinned(name: string): string =
  for line in lines(root / "reference" / "PIN"):
    if line.startsWith(name & "="): return line[name.len + 1 .. ^1]

proc main() =
  var args, owners: seq[string]
  for a in commandLineParams():
    if a.startsWith("--owner:"): owners.add a[8 .. ^1]
    else: args.add a
  if args.len != 3: quit "nim r tools/stage.nim FOLDER NAME \"What the library is, in a sentence.\" [--owner:GITHUB_NAME]"
  let (folder, name, what) = (absolutePath(args[0]), args[1], args[2])
  if not (name.len > 1 and name[0] in {'a' .. 'z'} and name.allCharsInSet({'a' .. 'z', '0' .. '9'})):
    quit "ERROR a name is lower case letters and digits, as a module's: " & name
  if not what.endsWith(".") or '"' in what: quit "ERROR the sentence ends with a full stop, and has no quotes"
  if dirExists(folder) and toSeq(walkDir(folder)).anyIt(it.path.extractFilename notin [".git", "README.md", "LICENSE"]):
    quit "ERROR " & folder & " is not empty"

  # the commit of narry that the pages of the new repository draw their arrays with: one that is on GitHub
  let (commit, code) = execCmdEx("git -C " & quoteShell(root) & " merge-base HEAD origin/main")
  doAssert code == 0, commit
  let today = now().utc
  let filled = {"@NAME@": name, "@OWNER@": (if owners.len > 0: owners[0] else: "pietroppeter"), "@WHAT@": what, "@COMMIT@": commit.strip,
                "@ISO@": today.format("yyyy-MM-dd"), "@DAY@": today.format("d MMM yyyy"),
                "@NIM@": pinned("NIM"), "@NIMONY@": pinned("NIMONY"), "@NIMONY_DATE@": pinned("NIMONY_DATE"),
                "@NIMONY_VERSION@": pinned("NIMONY_VERSION"), "@NIMONY_RELEASE@": pinned("NIMONY_RELEASE")}

  var nCopied, nWritten = 0
  proc put(source, target: string) =
    let into = folder / target
    createDir(into.parentDir)
    if source.splitFile.ext in [".woff2", ".js", ".css"]: copyFile(source, into)
    else:
      var text = withoutNarry(readFile(source))
      if target == "docs/theme.nim": text = withoutPosts(text)
      writeFile(into, text)
    setFilePermissions(into, getFilePermissions(source))
    inc nCopied
  for path in framework:
    if dirExists(root / path):
      for file in walkDirRec(root / path): put(file, file.relativePath(root).replace('\\', '/'))
    else: put(root / path, path)
  for file in walkDirRec(root / "stage"):
    var target = file.relativePath(root / "stage").replace('\\', '/')
    for (a, b) in renamed:
      if target.startsWith(a): target = b & target[a.len .. ^1]
    target = target.multiReplace(filled)
    createDir((folder / target).parentDir)
    writeFile(folder / target, readFile(file).multiReplace(filled))
    inc nWritten

  # narry draws the arrays of the pages
  proc more(path, text: string) = writeFile(folder / path, readFile(folder / path).strip & "\n" & text)
  more("deps.lock", "# narry draws the arrays of the pages (nbFigure).\nnarry      https://github.com/pietroppeter/narry      " & commit.strip & " src\n")
  more("nim.cfg", "# narry draws the arrays of the pages.\n--path:\"deps/narry/src\"\n")
  echo nCopied, " files of the framework and ", nWritten, " to start from, in ", folder
  echo "next: cd ", folder, " && git init && git add -A && git commit && sh tools/setup.sh && nim r docs/all.nim"

when isMainModule: main()
