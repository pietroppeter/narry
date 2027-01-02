## The search of the site, in the page: what a reader types, looked up in the index that `docs/search.nim` wrote (its first comment says
## what is in it). `searchScript` in docs/blocks.nim asks for this program when the window is first opened. Nothing typed leaves the page.
## `docs/search.nim` puts the program inside a function, so that it leaves the figures of the page alone.
##
## An entry is shown when it has every word typed, or a longer word that starts with it. A word in a title counts more than one in a heading, which
## counts more than one in the text; and in the text a rare word counts more than a common one. When no page has a word, the words
## closest to it are looked for in its place, and the window says so: *langhi* finds *lengi*.
import std/[algorithm, dom, math, sequtils, strutils]
import search_words

type
  JsIndex = ref object of JsRoot
  Entry = object
    title, href, kind, tag, about: cstring
    low: string                     # the title in small letters
    titleWords, aboutWords: seq[string]
    first, last: int                # its parts
  Part = object
    heading, anchor: cstring
    words: seq[string]
  Word = object                     # a word typed, and what it finds
    typed: string
    close: seq[string]              # the words looked for in its place, when no page has it
    usual: bool                     # most pages have it, or a word that starts with it
    entries: seq[float]             # what each entry, and each part, gets for it
    parts: seq[float]
  Hit = tuple[entry: int, score: float]

proc ask(address: cstring; got: proc (index: JsIndex); failed: proc ()) {.importjs: """((address, got, failed) =>
  fetch(address, {cache: 'no-cache'}).then(r => { if (!r.ok) throw r.status; return r.json() }).then(got, failed))(#, #, #)""".}   # the site is built often, and the index keeps its address
proc entryCount(x: JsIndex): int {.importjs: "#.entries.length".}
proc partCount(x: JsIndex): int {.importjs: "#.parts.length".}
proc entryText(x: JsIndex; i, field: int): cstring {.importjs: "#.entries[#][#]".}
proc firstPart(x: JsIndex; i: int): int {.importjs: "#.entries[#][5]".}
proc partText(x: JsIndex; i, field: int): cstring {.importjs: "#.parts[#][#]".}
proc isCommon(x: JsIndex; word: cstring): bool {.importjs: "#.common.includes(#)".}
proc vocabulary(x: JsIndex): seq[cstring] {.importjs: "Object.keys(#.words)".}
proc commonWords(x: JsIndex): seq[cstring] {.importjs: "#.common".}
proc places(x: JsIndex; word: cstring): seq[int] {.importjs: """((x, word) => {
  let at = 0; return x.words[word].split(',').map(step => at += parseInt(step, 36)) })(#, #)""".}
proc starts(a, b: cstring): bool {.importjs: "#.startsWith(#)".}
proc size(s: cstring): int {.importjs: "#.length".}
proc typed(e: Element): cstring {.importjs: "#.value".}
proc closeSheet(e: Element) {.importjs: "#.close()".}
proc focusOn(e: Element) {.importjs: "#.focus()".}

const
  shownAtFirst = 20
  kinds = [("all", "Everything"), ("post", "Posts"), ("page", "Pages"), ("decision", "Decisions"), ("name", "Names")]

let
  found = document.querySelector(".search-found")
  sheet = document.querySelector(".search-sheet")
  field = document.querySelector(".search-line input")
  site = found.getAttribute("data-site")
var
  index: JsIndex
  entries: seq[Entry]
  parts: seq[Part]
  entryOf: seq[int]        # the entry of each part
  words, common: seq[cstring]
  kind = "all"
  shown = shownAtFirst

func escaped(s: string): string = s.multiReplace(("&", "&amp;"), ("<", "&lt;"), (">", "&gt;"), ("\"", "&quot;"))

func marked(text: cstring; words: seq[Word]): string =
  ## The text with the letters that were typed on a light ground.
  let s = $text
  let low = s.toLowerAscii
  var on = newSeq[bool](s.len)
  for w in words:
    for look in (if w.close.len > 0: w.close else: @[w.typed]):
      var at = low.find(look)
      while at >= 0:
        if at == 0 or not low[at - 1].isAlphaNumeric or look.len > 2:
          for i in at ..< at + look.len: on[i] = true
        at = low.find(look, at + look.len)
  var i = 0
  while i < s.len:
    var j = i
    while j < s.len and on[j] == on[i]: inc j
    let piece = s[i ..< j].escaped
    result.add (if on[i]: "<mark>" & piece & "</mark>" else: piece)
    i = j

func apart(a, b: cstring; most: int): int =
  ## How many letters to add, take out or change to go from one word to the other, two neighbors that changed places being one; more than `most` is `most + 1`.
  if abs(a.len - b.len) > most: return most + 1
  var before, last, now: seq[int]
  last = toSeq(0 .. b.len)
  for i in 1 .. a.len:
    now = @[i]
    var least = i
    for j in 1 .. b.len:
      var d = min(min(last[j], now[j - 1]) + 1, last[j - 1] + ord(a[i - 1] != b[j - 1]))
      if i > 1 and j > 1 and a[i - 1] == b[j - 2] and a[i - 2] == b[j - 1]: d = min(d, before[j - 2] + 1)
      now.add d
      least = min(least, d)
    if least > most: return most + 1
    before = last
    last = now
  min(last[^1], most + 1)

proc inText(w: var Word; look: string; whole: bool) =
  ## Adds what the word, or the words that start with it unless it has to be `whole`, get from the text of the pages.
  let start = look.cstring
  for word in words:
    if not word.starts(start) or (whole and word.size != start.size): continue
    let at = index.places(word)
    let rare = ln(float(parts.len) / float(at.len)) * (if word.size == start.size: 1.0 else: 0.6)
    for p in at: w.parts[p] = max(w.parts[p], rare)

proc inTitles(w: var Word; look: string; whole: bool) =
  let usual = index.isCommon(look.cstring)      # how, do and the in a title say little of it
  for i, e in entries:
    var score = 0.0
    if look == e.low: score = 40.0             # the name itself, before everything else
    elif look in e.titleWords: score = 14.0
    elif whole: discard
    elif e.titleWords.anyIt(it.startsWith(look)): score = 9.0
    elif look.len > 2 and look in e.low: score = 6.0
    if e.aboutWords.anyIt(it == look): score += 6.0
    elif not whole and e.aboutWords.anyIt(it.startsWith(look)): score += 3.0
    w.entries[i] = max(w.entries[i], if usual and look != e.low: score * 0.2 else: score)
  for p, part in parts:
    if part.words.anyIt(it == look or (not whole and it.startsWith(look))): w.parts[p] += 5.0

proc gather(w: var Word) =
  ## The best part counts whole, and the others a little: a page that speaks of a thing in ten sections is more about it than one that names it once.
  for i, e in entries:
    var (best, sum) = (0.0, 0.0)
    for p in e.first ..< e.last:
      best = max(best, w.parts[p])
      sum += w.parts[p]
    w.entries[i] += best + 1.5 * ln(1.0 + sum - best)

proc lookFor(typed: string; whole = false): Word =
  result = Word(typed: typed, entries: newSeq[float](entries.len), parts: newSeq[float](parts.len))
  result.inText(typed, whole)
  result.inTitles(typed, whole)
  result.gather()
  if (if whole: index.isCommon(typed.cstring) else: common.anyIt(it.starts(typed.cstring))):
    result.usual = true
    for s in result.entries.mitems: s += 0.01        # a word of most pages, or the beginning of one, excludes none
  elif not whole and typed.len > 2 and result.entries.allIt(it == 0):
    var least = (if typed.len < 5: 1 else: 2)
    for word in words & common:
      let d = apart(typed.cstring, word, least)
      if d < least: result.close.setLen 0
      if d <= least:
        least = d
        result.close.add $word
    # of the words as close as each other, the three that a page is most about
    var all = result.close.mapIt(lookFor(it, whole = true))
    all.sort(proc (a, b: Word): int = cmp(b.entries.max, a.entries.max))
    result.close = all.mapIt(it.typed)
    if result.close.len > 3: result.close.setLen 3
    for w in all[0 ..< result.close.len]:
      for i, s in w.entries: result.entries[i] = max(result.entries[i], s)
      for p, s in w.parts: result.parts[p] = max(result.parts[p], s)

proc sectionsOf(e: Entry; asked: seq[Word]): seq[int] =
  ## The sections that say the most about what was typed, two at most.
  if e.kind != "post" and e.kind != "page": return
  var best: seq[Hit]
  for p in e.first + 1 ..< e.last:
    var score = 0.0
    for w in asked: score += w.parts[p]
    if score > 0: best.add (p, score)
  best.sort(proc (a, b: Hit): int = cmp(b.score, a.score))
  for b in best:
    if result.len < 2: result.add b.entry

func item(e: Entry; asked: seq[Word]; site: cstring; sections: seq[int]; parts: seq[Part]): string =
  let address = escaped($site & $e.href)
  result = "<li><a class=\"title " & $e.kind & "\" href=\"" & address & "\">" & marked(e.title, asked) & "</a>"
  let words = ($e.tag).split(' ')
  result.add (if e.kind == "post": "<span class=\"kind ref " & words[0] & "\">" & words[^1] & "</span>" else: "<span class=\"from\">" & escaped($e.tag) & "</span>")
  if e.about.size > 0: result.add "<p>" & marked(e.about, asked) & "</p>"
  for p in sections:
    result.add "<a class=\"in\" href=\"" & address & "#" & escaped($parts[p].anchor) & "\">" & marked(parts[p].heading, asked) & "</a>"
  result.add "</li>"

proc show() =
  var typed = searchWords($field.typed).deduplicate
  if typed.len == 0 and ($field.typed).strip.len > 0: typed = @[($field.typed).strip]     # an operator: + or ∙
  if typed.len == 0:
    found.innerHTML = cstring("<p class=\"search-said\" role=\"status\">Type a few letters: " & $entries.countIt(it.kind == "post") & " posts, " & $entries.countIt(it.kind == "page") &
      " pages, " & $entries.countIt(it.kind == "decision") & " decisions" & (if entries.anyIt(it.kind == "name"): " and " & $entries.countIt(it.kind == "name") & " names of the Reference" else: "") &
      ". What you type stays in your browser.</p>")
    return
  let asked = typed.mapIt(lookFor(it))
  var hits: seq[Hit]
  for i in 0 ..< entries.len:
    var score = 0.0
    for w in asked:
      if w.entries[i] == 0: (score = 0.0; break)
      score += w.entries[i]
    if asked.len > 1 and score > 0 and ($field.typed).strip.toLowerAscii == entries[i].low: score += 40.0      # a title of several words
    if score > 0.02 * float(asked.len): hits.add (i, score)
  hits.sort(proc (a, b: Hit): int = (if a.score == b.score: cmp(a.entry, b.entry) else: cmp(b.score, a.score)))
  if kind != "all" and not hits.anyIt(entries[it.entry].kind == kind.cstring): kind = "all"

  var html = "<p class=\"search-said\" role=\"status\">"
  for w in asked:
    if w.close.len > 0: html.add "No page has <b>" & escaped(w.typed) & "</b>. These have " & w.close.mapIt("<b>" & escaped(it) & "</b>").join(" or ") & ". "
  if hits.len == 0 and asked.allIt(it.usual):
    html.add "Most pages have " & asked.mapIt("<b>" & escaped(it.typed) & "</b>").join(" and ") & ". Add a rarer word.</p>"
  else: html.add (if hits.len == 0: "Nothing found. Try fewer words, or the first letters of one." elif hits.len == 1: "1 result." else: $hits.len & " results.") & "</p>"
  if hits.len > 0:
    html.add "<div class=\"search-only\">"
    for (key, name) in kinds:
      let n = if key == "all": hits.len else: hits.countIt(entries[it.entry].kind == key.cstring)
      if n > 0 and (key == "all" or n < hits.len):
        html.add "<button type=\"button\" data-only=\"" & key & "\" aria-pressed=\"" & $(key == kind) & "\">" & name & " " & $n & "</button>"
    html.add "</div><ul class=\"search-list\">"
    let wanted = hits.filterIt(kind == "all" or entries[it.entry].kind == kind.cstring)
    for hit in wanted[0 ..< min(shown, wanted.len)]:
      html.add item(entries[hit.entry], asked, site, entries[hit.entry].sectionsOf(asked), parts)
    html.add "</ul>"
    if wanted.len > shown: html.add "<div class=\"search-only\"><button type=\"button\" data-more>Show more</button></div>"
  found.innerHTML = html.cstring

proc learn(x: JsIndex) =
  index = x
  words = x.vocabulary
  common = x.commonWords
  for i in 0 ..< x.entryCount:
    var e = Entry(title: x.entryText(i, 0), href: x.entryText(i, 1), kind: x.entryText(i, 2), tag: x.entryText(i, 3), about: x.entryText(i, 4), first: x.firstPart(i),
                  last: (if i + 1 < x.entryCount: x.firstPart(i + 1) else: x.partCount))
    e.low = ($e.title).toLowerAscii
    e.titleWords = searchWords(e.low)
    if e.kind != "name": e.titleWords.add searchWords($e.tag)      # side.19, decision 0098
    e.aboutWords = searchWords($e.about)
    entries.add e
  for p in 0 ..< x.partCount:
    let heading = x.partText(p, 0)
    parts.add Part(heading: heading, anchor: x.partText(p, 1), words: searchWords($heading))
  show()

field.addEventListener("input", proc (ev: Event) =
  if index == nil: return
  shown = shownAtFirst
  show()
  sheet.scrollTop = 0)
sheet.addEventListener("keydown", proc (ev: Event) =
  # the arrows go from the field to the results and back, and Enter in the field opens the first
  let key = KeyboardEvent(ev).key
  if key notin ["ArrowDown".cstring, "ArrowUp", "Enter"]: return
  let links = found.querySelectorAll("a")
  if links.len == 0: return
  let at = links.find(Element(document.activeElement))
  if key == "Enter":
    if at < 0 and document.activeElement == field: links[0].click()
    return
  ev.preventDefault()
  let to = at + (if key == "ArrowDown": 1 else: -1)
  if to < 0: field.focusOn() elif to < links.len: links[to].focusOn())
found.addEventListener("click", proc (ev: Event) =
  let pressed = Element(ev.target)
  if pressed.closest("a") != nil:
    sheet.closeSheet()        # the result may be on this very page
    return
  let only = pressed.closest("[data-only]")
  if only != nil:
    kind = $only.getAttribute("data-only")
    shown = shownAtFirst
    show()
  elif pressed.closest("[data-more]") != nil:
    shown += 40
    show())
sheet.addEventListener("close", proc (ev: Event) =
  kind = "all"
  if index != nil: show())
ask(cstring($site & "assets/search.json"), learn, proc () =
  found.innerHTML = "<p class=\"search-said\" role=\"status\">The index did not load. Are you online? Close the search and load the page again.</p>")
