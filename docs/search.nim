## Not a page: the index that the search of every page reads, `docs/assets/search.json`, written when all the pages are built (`docs/all.nim`
## imports this module last). It is read from the pages themselves, so nothing has to be kept up to date. The search itself is
## `docs/search_app.nim`; the button and the window it opens are in `docs/blocks.nim` (`searchScript`).
##
## What can be found, an **entry**, is a post, a living page, a decision or a name of the Reference. An entry has **parts**, its sections.
## The index says for each word in which parts it stands, and not how often or where: so it is a fifth of the text, and a result shows a section and not a sentence.
##
##   entries: [title, address, kind, the tag's text, what it is about, its first part]
##   parts:   [heading, anchor], in the order of the entries
##   common:  the words that more than half of the posts and pages have, which choose nothing
##   words:   word -> its parts, as the distance of each from the one before, in base 36, with commas between
import std/[algorithm, json, os, sets, strutils, tables]
import nimib
import blocks, pages, search_words
import ../tools/pagetext

type
  Part = object
    heading, anchor: string
    words: HashSet[string]
  Entry = object
    title, href, kind, tag, about: string
    parts: seq[Part]

const
  aboutLength = 170
  leftOut = ["script", "style", "nav", "svg", "math", "button", "template", "video", "audio"]
  wrongOnPurpose = ["langhi"]     # the post on the search shows what happens when a word is misspelled: with the word in the index, nothing would
  letters = {"&lt;": "<", "&gt;": ">", "&quot;": "\"", "&#39;": "'", "&nbsp;": " ", "&amp;": "&"}

func plain(text: string): string =
  result = text.multiReplace(letters).splitWhitespace.join(" ")

func short(text: string): string =
  ## The first sentence, or as many whole words as fit.
  result = text
  let stop = text.find(". ")
  if stop in 20 .. aboutLength: return text[0 .. stop]
  if text.len > aboutLength: result = text[0 ..< text.rfind(' ', 0, aboutLength)] & "…"

func isWorth(word: string): bool =
  ## Leaves out the long numbers of tables and listings, which nobody looks for, and words longer than any name.
  if word.len > 40 or word in wrongOnPurpose: return false
  if word.allCharsInSet({'0'..'9'}): return word.len <= 4
  if word.allCharsInSet({'0'..'9', '.'}): return word.count('.') == 2   # a version, and not a time
  not word[0].isDigit or word.len <= 12

proc read(file: string; page: Entry): seq[Entry] =
  ## The entry of a page with its sections, then the entries inside it: a decision is a section whose title starts with its number, a name of the
  ## Reference a heading of the fourth level (`addHeadingIds` in docs/blocks.nim gives it its address).
  let html = readFile(file)
  result = @[page]
  result[0].parts = @[Part()]
  var at = html.find("</header>")
  let stop = html.rfind("<footer id=\"footer\"")
  doAssert at > 0 and stop > at, file & ": no header or footer"
  var current = 0       # the entry that the text belongs to
  var text, paragraph = ""
  proc close(into: var Entry) =
    for word in searchWords(text.multiReplace(letters)):
      if word.isWorth: into.parts[^1].words.incl word
    text = ""
  while at < stop:
    if html[at] != '<':
      let next = html.find('<', at)
      text.add html[at ..< next]
      at = next
      continue
    let ends = html.find('>', at)
    let tag = html[at + 1 ..< ends]
    let name = tag.split({' ', '\n'}, maxsplit = 1)[0]
    if name in leftOut or "class=\"toc" in tag:
      at = html.afterElement(name, at)
      text.add ' '
    elif (name in ["h2", "h3"] or name == "h4" and page.href == "api/") and " id=\"" in tag:
      let closes = html.find("</" & name, ends)
      let id = tag.split(" id=\"")[1].split('"')[0]
      let heading = pageText("<body>" & html[ends + 1 ..< closes]).plain
      result[current].close()
      let isDecision = name == "h3" and heading.len > 5 and heading[0 .. 3].allCharsInSet({'0'..'9'}) and heading[4] == ' ' and page.href == "decisions/"
      if isDecision or name == "h4":
        result.add Entry(title: (if isDecision: heading[5 .. ^1] else: heading), href: page.href & "#" & id, kind: (if isDecision: "decision" else: "name"),
                         tag: (if isDecision: "decision " & heading[0 .. 3] else: id.split('.')[0].replace('-', '/')), parts: @[Part()])
        current = result.high
      else:
        current = 0
        result[0].parts.add Part(heading: heading, anchor: id)
      text.add heading & ' '
      at = closes
    elif name == "p" and current > 0 and result[current].about.len == 0:
      let closes = html.find("</p>", ends)
      let said = pageText("<body>" & html[ends + 1 ..< closes]).plain.short
      if result[current].kind != "decision" or said.split({',', ' '})[0] notin ["accepted", "proposed", "replaced"]:     # the status comes first
        result[current].about = said
      at = ends + 1
    else:
      if name.strip(chars = {'/'}) notin ["code", "em", "strong", "a", "b", "i", "span", "sub", "sup"]: text.add ' '
      at = ends + 1
  result[current].close()

func toBase36(n: int): string =
  const digits = "0123456789abcdefghijklmnopqrstuvwxyz"
  var n = n
  while result.len == 0 or n > 0:
    result.insert($digits[n mod 36])
    n = n div 36

proc main() =
  var entries: seq[Entry]
  for p in devlogPosts():
    entries.add read(docsDir / "devlog" / p.slug / "index.html", Entry(title: p.title, href: "devlog/" & p.slug & "/", kind: "post",
                     tag: p.kind & " " & p.reference, about: pageText("<body>" & markdownToHtml(p.lede)).plain))
  for p in sitePages:
    entries.add read(docsDir / p.href / "index.html", Entry(title: p.title, href: p.href, kind: "page", tag: "page", about: p.what))
  entries.add read(docsDir / "index.html", Entry(title: "Home", href: "", kind: "page", tag: "page"))

  var where: OrderedTable[string, seq[int]]
  var among: CountTable[string]     # in how many posts and pages a word is
  var jEntries, jParts, jCommon = newJArray()
  var (n, whole) = (0, 0)
  for e in entries:
    jEntries.add %*[e.title, e.href, e.kind, e.tag, e.about, n]
    var all: HashSet[string]
    for p in e.parts:
      jParts.add %*[p.heading, p.anchor]
      for w in p.words: where.mgetOrPut(w, @[]).add n
      all.incl p.words
      inc n
    if e.kind in ["post", "page"]:
      inc whole
      for w in all: among.inc w
  where.sort(proc (a, b: (string, seq[int])): int = cmp(a[0], b[0]))
  var jWords = newJObject()
  for word, parts in where:
    if among.getOrDefault(word) * 2 > whole:
      jCommon.add %word
      continue
    var (text, last) = ("", 0)
    for p in parts:
      if text.len > 0: text.add ','
      text.add toBase36(p - last)
      last = p
    jWords[word] = %text
  let index = $ %*{"entries": jEntries, "parts": jParts, "common": jCommon, "words": jWords}
  let file = docsDir / "assets" / "search.json"
  writeFile(file, index)
  createDir(docsDir / "assets" / "apps")
  # Inside a function: what `nim js` writes is global, with names such as nimCopy and NTI33554449 that the figures of the page have too, for other types.
  writeFile(docsDir / "assets" / "apps" / "search.js", "(function () {\n" & compileJs(docsDir / "search_app.nim") & "\n})();\n")

main()
