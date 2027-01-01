## Keeps README.md true: it names the version of the library, its Nim example prints what it says, and its list of pages is the
## site's (`sitePages` in docs/pages.nim).
##
##   nim r tools/readme.nim            # checks; an `ERROR` line per problem, and a summary last
##   nim r tools/readme.nim --update   # writes the version, what the example prints, the list of pages and the copy; read the diff
##
## It also keeps src/README.md the same: nimble installs what is in `src/`, and somebody who looks for a README in the installed
## package should find one.
##
## What it cannot see is whether the words are still true: that is read at every release (AGENTS.md, *Steps*).
import std/[os, osproc, strutils]
import ../docs/[library, pages]
import ../src/narry/version

const
  root = currentSourcePath().parentDir.parentDir
  readme = root / "README.md"
  packaged = root / "src" / "README.md"
  opens = "from docs/pages.nim -->\n"
  closes = "<!-- /pages -->"
  versionBefore = "The last release is **"

proc between(text, a, b: string, start = 0): Slice[int] =
  ## Where the text between `a` and `b` is.
  let first = text.find(a, start)
  if first < 0: quit "ERROR README.md: no `" & a.strip & "`"
  let last = text.find(b, first + a.len)
  if last < 0: quit "ERROR README.md: no `" & b.strip & "` after `" & a.strip & "`"
  first + a.len .. last - 1

proc pageList(): string =
  ## The pages of the site as a Markdown list, a group at a time.
  var group = ""
  for p in sitePages:
    if p.group != group:
      group = p.group
      result.add "\n**" & group & "**\n\n"
    result.add "- [" & p.title & "](" & siteUrl & p.href & "): " & p.what & "\n"
  result.add "\n"

proc printed(code: string): string =
  ## What a program of the README prints.
  let work = root / "nimcache" / "readme"
  createDir work
  writeFile(work / "example.nim", code)
  let (text, failed) = execCmdEx("nim r --hints:off --warnings:off --path:" & quoteShell(root / "src") & " example.nim", workingDir = work)
  if failed != 0: quit "ERROR README.md: the example did not run:\n" & text
  text.strip & "\n"

var text = readFile(readme)
let update = "--update" in commandLineParams()
var problems = 0

proc hold(what: string, at: Slice[int], want: string) =
  if text[at] == want: return
  if update: text[at] = want
  else:
    inc problems
    echo "ERROR README.md: ", what, " (nim r tools/readme.nim --update writes it)"

hold "the version is not " & narryVersion, text.between(versionBefore, "**"), narryVersion
let code = text.between("```nim\n", "```\n")
hold "the example prints something else", text.between("```text\n", "```\n", code.b), printed(text[code])
hold "the list of pages is not the site's", text.between(opens, closes), pageList()
if update:
  writeFile(readme, text)
  writeFile(packaged, text)
elif not fileExists(packaged) or readFile(packaged) != text:
  inc problems
  echo "ERROR src/README.md is not README.md (nim r tools/readme.nim --update writes it)"
echo "README.md: the version, an example and ", sitePages.len, " pages, ", problems, " problems"
quit(if problems > 0: 1 else: 0)
