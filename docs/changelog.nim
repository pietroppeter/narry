## The changelog, docs/changelog/index.html: every release and every pull request merged. The notes of a release are its section of
## CHANGELOG.md, and the pull requests are read from git's history (changes.nim), so the page is complete whenever it is built.
import std/[algorithm, os, sequtils, strformat, strutils, tables, times]
import nimib
import tabelline, tabelline/nimib
import blocks, changes

type Notes = object
  version, date, lede, rest: string    ## a section of CHANGELOG.md; `version` is `Unreleased` for the first

var links: seq[(string, string)]       ## what the notes name, and the same as a link
let posts = devlogPosts()
for p in posts: links.add ("*" & p.title & "*", "[" & p.title & "](../devlog/" & p.slug & "/)")
for path in toSeq(walkFiles(docsDir / "decisions" / "*.md")):
  let number = path.extractFilename[0 .. 3]
  for line in lines(path):
    if line.startsWith("title: "):
      links.add ("decision " & number, "[decision " & number & "](../decisions/#" & slugify(number & " " & line[7 .. ^1]) & ")")
      break

proc readNotes(): seq[Notes] =
  let parts = ("\n" & readFile(repoDir / "CHANGELOG.md")).split("\n## ")
  for part in parts[1 .. ^1]:
    let lines = part.split("\n", maxsplit = 1)
    let head = lines[0].strip.split(" (", maxsplit = 1)
    let body = (if lines.len > 1: lines[1] else: "").strip.multiReplace(links)
    var n = Notes(version: head[0], date: (if head.len > 1: head[1].strip(chars = {')'}) else: ""))
    if body.startsWith("- ") or body.startsWith("#"): n.rest = body
    else:
      let two = body.split("\n\n", maxsplit = 1)
      n.lede = two[0]
      if two.len > 1: n.rest = two[1]
    n.rest = ("\n" & n.rest).replace("\n### ", "\n##### ").strip   # a heading inside a fold is not in the contents
    result.add n

let notes = readNotes()
var all = releases()
# a release whose notes are written and whose tag is not there yet takes what no release holds
let waiting = notes.filterIt(it.version != "Unreleased" and it.version notin all.mapIt(it.version))
doAssert waiting.len <= 1, "CHANGELOG.md has releases without a tag: " & waiting.mapIt(it.version).join(", ") & ". Fetch the tags: git fetch --tags"
if waiting.len == 1: all[0].version = waiting[0].version

let total = all.mapIt(it.changes.len).foldl(a + b, 0)

nbInit
nb.doc.filename = docsDir / "changelog" / "index.html"
nb.usePage(section = "Changelog", title = "Changelog · " & libraryName, homeHref = "../",
           description = "Every release of " & libraryName & " and every pull request merged, with a search.")

nbTitle "", "Changelog", &"""
Every change to {libraryName}, release by release: first the notes for who uses it, then every pull request, {total} so far.
Many are small and have no post in the [devlog](../devlog/).
"""

nbToc

func heading(r: Release): string = (if r.version.len == 0: "Not released yet" else: "Version " & r.version)
proc count(r: Release; kind: string): int = r.changes.countIt(it.kind == kind)

nbText: "## Look for a change"
nbChangeSearch changeKinds.mapIt((it[0], it[1]))

let postOf = block:
  var t: Table[string, Post]
  for p in posts: t[p.slug] = p
  t

proc asLines(changes: seq[Change]): seq[ChangeLine] =
  for c in changes:
    var l = ChangeLine(number: c.number, title: c.title, kind: c.kind, date: c.at.format("d MMM"))
    if c.post.len > 0:
      let p = postOf[c.post]
      l.post = "../devlog/" & p.slug & "/"
      l.reference = p.reference
      l.postKind = p.kind
    result.add l

for i, r in all:
  var n: Notes
  for one in notes:
    if one.version == (if r.version.len == 0: "Unreleased" else: r.version): n = one
  doAssert n.version.len > 0 or r.version.len == 0, "CHANGELOG.md has no section for the release " & r.version
  if r.changes.len == 0 and n.rest.len == 0: continue
  nbText: "## " & r.heading & "\n\n" & (if n.date.len > 0: "*" & n.date & "*\n\n" else: "") & n.lede
  if n.rest.len > 0:
    nbFold "Release notes":
      nbText: n.rest
  for (kind, _, name) in changeKinds:
    let here = r.changes.filterIt(it.kind == kind)
    if here.len == 0: continue
    nbFold name & " (" & $here.len & ")":
      nbChanges asLines(here)

nbText: """
## How many changes

What each pull request was about. A claim only says on the [roadmap](../roadmap/) who takes the next step.
"""

block:
  type Row = object
    release: string
    all, library, posts, edits, site, tools, plans, claims: int
  proc row(name: string; changes: seq[Change]): Row =
    func n(kind: string): int = changes.countIt(it.kind == kind)
    Row(release: name, all: changes.len, library: n("library"), posts: n("posts"), edits: n("edits"), site: n("site"), tools: n("tools"),
        plans: n("plans"), claims: n("claims"))
  var rows: seq[Row]
  for r in all:
    if r.changes.len > 0: rows.add row("[" & (if r.version.len == 0: "next" else: r.version) & "](#" & slugify(r.heading) & ")", r.changes)
  rows.add row("**all**", all.mapIt(it.changes).concat)
  let t = tabella(rows, rownameCol = "release"):
    optHorizontalPadding 0.5
    tabOptions(columnLabelsFontSize = "80%")
    colsLabel {"posts": "new posts", "edits": "post edits"}
    fmtMarkdown "release"
    colsWidth {"release": "12%", "all": "11%", "library": "12%", "posts": "11%", "edits": "10%", "site": "9%", "tools": "10%", "plans": "10%", "claims": "15%"}
    subZero zeroText = "·"
    optCssTheme()
  nbTable t

nbAppScript "changelog_app.nim"
nbSave
