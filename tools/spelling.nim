## Finds British spellings: narry writes American ones, as *color* and *neighbor* (decision 0151).
##
##   nim r tools/spelling.nim            # checks every text file that git knows; an `ERROR` line per word, and a summary last
##   nim r tools/spelling.nim --update   # writes the American spelling in their place; read the diff
##
## It looks inside names too, such as `isColour`. What stays British is in `kept` and `skipped`, each with its reason. A word that both
## sides of the ocean write (*towards*, *afterwards*) is left alone.
import std/[os, osproc, strutils, tables]

const
  root = currentSourcePath().parentDir.parentDir
  parts = {             # wherever they are in a word
    "colour": "color", "neighbour": "neighbor", "behaviour": "behavior", "favour": "favor", "vapour": "vapor", "harbour": "harbor",
    "honour": "honor", "labour": "labor", "flavour": "flavor", "humour": "humor", "rumour": "rumor", "endeavour": "endeavor",
    "centred": "centered", "centring": "centering", "centre": "center", "grey": "gray", "licence": "license", "judgement": "judgment",
    "acknowledgement": "acknowledgment", "metre": "meter", "theatre": "theater", "fibre": "fiber", "artefact": "artifact",
    "sceptic": "skeptic", "chequer": "checker", "catalogue": "catalog", "amongst": "among", "manoeuvre": "maneuver",
    "cancelled": "canceled", "cancelling": "canceling", "labelled": "labeled", "labelling": "labeling", "travell": "travel",
    "modelled": "modeled", "modelling": "modeling", "levelled": "leveled", "levelling": "leveling", "dialled": "dialed",
    "quarrelled": "quarreled", "signalled": "signaled", "signalling": "signaling", "channelled": "channeled", "fuelled": "fueled",
    "tunnelled": "tunneled", "totalled": "totaled", "analysed": "analyzed", "analyser": "analyzer", "analysing": "analyzing", "defence": "defense",
    "offence": "offense", "aluminium": "aluminum", "skilful": "skillful"}
  whole = {             # only as a word of their own, or as one word of a name
    "learnt": "learned", "spoilt": "spoiled", "leant": "leaned", "spelt": "spelled", "maths": "math", "disc": "disk", "discs": "disks",
    "tyre": "tire", "tyres": "tires", "programme": "program", "programmes": "programs", "practise": "practice", "practised": "practiced",
    "ageing": "aging", "mould": "mold", "plough": "plow", "cosy": "cozy", "litre": "liter", "litres": "liters", "fulfil": "fulfill",
    "whilst": "while", "analyse": "analyze"}
  stems = [             # with -ise, -ised, -ising, -isation and the like
    "apolog", "capital", "categor", "central", "character", "critic", "crystall", "custom", "digit", "discret", "emphas", "equal",
    "factor", "final", "general", "initial", "item", "local", "material", "maxim", "memor", "minim", "modern", "normal", "optim", "organ",
    "parallel", "parenthes", "penal", "polar", "popular", "priorit", "quant", "random", "raster", "real", "recogn", "regular", "serial",
    "special", "stabil", "standard", "summar", "symmetr", "synchron", "synthes", "token", "util", "vector", "visual"]
  endings = ["isational", "isations", "isation", "isable", "isers", "iser", "ised", "ises", "ise", "ising"]
  skipped = [           # files, by how their path starts or ends
    "tools/spelling.nim",                         # this list
    "docs/assets/katex/",                         # somebody else's
    "docs/devlog/data/telling_the_forum/draft.txt",  # Pietro's text for the forum
    "docs/devlog/data/array_libraries_in_javascript/npm.json",  # packages, as their authors describe them
    "docs/devlog/data/narry_0_3/spelling.",       # they count the two spellings
    ".patch", ".diff"]                            # they apply to an old commit, letter by letter
  kept = [              # texts that stay, wherever they are
    "an_optimiser_beside_scipys", "an-optimiser-beside-scipys", "how_an_optimiser_stops", "how-an-optimiser-stops",  # addresses of posts
    "optimiser-research", "\"optimiser\"", "`optimiser`", "#optimiser", "-optimiser.yaml",                            # ids of steps
    "compat/maths", "maths.nim", "[single, maths", "[failing, single, maths]", "\"maths\": 72",  # a module beside `std/math`
    "f\"maths/{dt}\"", "f\"{dt}/maths\"",         # what random numbers start from: another text, other numbers
    "cancelled()", "\"cancelled\"", "CancelledError", "labelledby", "list-style: disc",  # names of GitHub's, Python's and the browser's
    "[colour](", "colour-science",                           # a Python package
    "maths-library",                              # an address on the page Nim 2 and Nimony
    "Squaring the Disc", "Squaring the disc", "Modelling the evolution", "compact disc",  # titles of papers, and how it is written everywhere
    "lkGrey* {", "lkColour* {", "greys* {", "greys == grays", "lkGrey == lkGray", "lkColour == lkColor",       # the names before 0.3.3, which still work
    "`colours`", "`colours =", "`greys`", "`lkGrey`", "`lkColour`",  # the same in the changelog and in the post on 0.3
    "`color` and `colour`", "[colour](https", "\"ggplot2\", \"colour\"", "ggplot2 and colour are British",  # the post on 0.3 again, which counts them
    "COLORS_BEFORE = {\"grey\"", "before.pop(\"colours\"",  # the same in the page Playground
    "const spelledBefore = {\"color\": \"colour\", \"gray\": \"grey\", \"neighbor\": \"neighbour\", \"learned\": \"learnt\", \"optimizer\": \"optimiser\", \"math\": \"maths\", \"license\": \"licence\"}",                     # the addresses of sections before they were respelled
    "RNG, optimised by", "consensus amongst",                         # quoted
    "uninitialised value",                        # what two tools print
    "I do like pink for the colour"]              # Pietro's words

func caseOf(like, word: string): string =
  ## `word` in capitals, with a capital or in small letters, as `like` is.
  if like.len > 1 and like == like.toUpperAscii: word.toUpperAscii
  elif like[0] in {'A' .. 'Z'}: word.capitalizeAscii
  else: word

func put(text: var string, at, length: int, word: string) =
  text = text[0 ..< at] & caseOf(text[at ..< at + length], word) & text[at + length .. ^1]

func americanWord(word: string): string =
  ## A run of letters with every British part replaced.
  result = word
  for (british, american) in parts:
    var at = result.toLowerAscii.find(british)
    while at >= 0:
      result.put(at, british.len, american)
      at = result.toLowerAscii.find(british, at + american.len)
  for stem in stems:
    let at = result.toLowerAscii.find(stem & "is")
    if at < 0: continue
    let s = at + stem.len + 1                     # where the s is
    for ending in endings:
      let after = s - 1 + ending.len
      if result.toLowerAscii.continuesWith(ending, s - 1) and (after == result.len or result[after] in {'A' .. 'Z'} or result[s] == 'S'):
        result[s] = (if result[s] == 'S': 'Z' else: 'z')
        break
  # the words of a name: `discOf` is `disc` and `Of`
  var start = 0
  while start < result.len:
    var stop = start + 1
    if stop < result.len and result[start] in {'A' .. 'Z'} and result[stop] in {'A' .. 'Z'}:
      while stop < result.len and result[stop] in {'A' .. 'Z'}: inc stop
    else:
      while stop < result.len and result[stop] in {'a' .. 'z'}: inc stop
    for (british, american) in whole:
      if result[start ..< stop].toLowerAscii == british:
        result.put(start, stop - start, american)
        stop = start + american.len
        break
    start = stop

var known: Table[string, string]      # the words seen so far: most come back thousands of times

proc american(text: string, found: var seq[(int, string, string)]): string =
  ## The text in American spelling, and what was changed: the line, the word and the new one.
  var i = 0
  var line = 1
  while i < text.len:
    block step:
      if text[i] == '\n': inc line
      for k in kept:
        if text[i] == k[0] and text.continuesWith(k, i):
          result.add k
          i += k.len
          break step
      if text[i] == 'h' and (text.continuesWith("https://", i) or text.continuesWith("http://", i)) and
          not text.continuesWith("https://pietroppeter.github.io/", i):
        # an address on another site
        while i < text.len and text[i] notin Whitespace + {'"', '\'', ')', '>', '<', '`', '\\'}:
          result.add text[i]
          inc i
        break step
      if text[i] in Letters:
        var stop = i
        while stop < text.len and text[stop] in Letters: inc stop
        let word = text[i ..< stop]
        if word notin known: known[word] = americanWord(word)
        let better = known[word]
        if better != word: found.add (line, word, better)
        result.add better
        i = stop
        break step
      result.add text[i]
      inc i

when isMainModule:
  for (word, want) in {"lkColour": "lkColor", "COLOURS": "COLORS", "Neighbouring": "Neighboring", "optimisation": "optimization",
                       "standardisesAll": "standardizesAll", "optimism": "optimism", "analyses": "analyses", "raised": "raised", "discOf": "diskOf",
                       "discount": "discount", "centredOn": "centeredOn", "symmetric": "symmetric", "programmer": "programmer",
                       "kilometres": "kilometers", "realised": "realized", "MATHS": "MATH"}:
    doAssert americanWord(word) == want, word & " became " & americanWord(word)
  let update = "--update" in commandLineParams()
  let (listed, failed) = execCmdEx("git -C " & quoteShell(root) & " -c core.quotePath=false ls-files")
  doAssert failed == 0, listed
  var words, files = 0
  for path in listed.splitLines:
    if path.len == 0 or not fileExists(root / path) or symlinkExists(root / path): continue
    block file:
      for s in skipped:
        if path.startsWith(s) or path.endsWith(s): break file
      let text = readFile(root / path)
      if '\0' in text[0 ..< min(text.len, 8000)]: break file      # not a text
      var found: seq[(int, string, string)]
      let better = american(text, found)
      if found.len == 0: break file
      inc files
      words += found.len
      if update: writeFile(root / path, better)
      else:
        for (line, word, want) in found: echo "ERROR ", path, ":", line, ": ", word, " is ", want, " in American spelling"
  if words == 0: echo "spelling: every word is American"
  elif update: echo "spelling: ", words, " words changed in ", files, " files"
  else:
    echo "spelling: ", words, " British words in ", files, " files (nim r tools/spelling.nim --update changes them)"
    quit 1
