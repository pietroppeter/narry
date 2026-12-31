## Whose site this is: the name of the library, where it lives, what it is measured against, and what its framework pages say about it. The rest of the
## site's framework (blocks, look, roadmap, decisions, human decisions, devlog, checks) names no library, so `tools/stage.nim` can
## copy it to a new repository and write another file like this one.
import std/strutils

const
  libraryName* = "narry"
  libraryOwner* = "pietroppeter"
  repoUrl* = "https://github.com/" & libraryOwner & "/" & libraryName
  siteUrl* = "https://" & libraryOwner & ".github.io/" & libraryName & "/"
  rawUrl* = "https://raw.githubusercontent.com/" & libraryOwner & "/" & libraryName & "/main/"
  mediaUrl* = "https://" & libraryOwner & ".github.io/" & libraryName & "-media/"
    ## where the films, GIFs and heavy pictures are: another repository, whose files docs/data/media.json lists
  reviewHelpUrl* = "review-a-page/index.html"
    ## the page that explains Bubble Star, with which a reader comments on a page; the small window behind its ? links there. A file of this site, so that a copy of the site leads to its own
  plausibleSite* = libraryOwner & ".github.io/" & libraryName
    ## the site's name on Plausible, which counts the visits to every page (decision 0140); "" counts nothing
  plausibleScript* = "https://plausible.io/js/pa-I_YKpuCIZi8j4801FzaCV.js"
    ## its script, which Plausible makes for each site (Site settings, General, Site installation)
  plausibleShared* = "https://plausible.io/share/pietroppeter.github.io%2Fnarry?auth=wsSSeimO2TRuxgNraXbVn"
    ## the shared link of its dashboard, `https://plausible.io/share/...?auth=...`, which the page Visitors shows; "" while there is none
  libraryIcon* = "❄️"      ## the icon in a browser's tab: one emoji

# ---- what it is measured against

type Pin* = object
  ## What narry is measured against: `reference/PIN`, read when the pages are compiled, so
  ## every page shows the same pin (in its footer) and a new pin is one file to change.
  arrayApi*, numpy*, scipy*, scikitLearn*, nim*, nimony*, nimonyDate*, nimonyVersion*: string

proc readPin(text: string): Pin =
  for line in text.splitLines:
    let kv = line.split('=', maxsplit = 1)
    if line.startsWith("#") or kv.len != 2: continue
    case kv[0]
    of "ARRAY_API": result.arrayApi = kv[1]
    of "NUMPY": result.numpy = kv[1]
    of "SCIPY": result.scipy = kv[1]
    of "SCIKIT_LEARN": result.scikitLearn = kv[1]
    of "NIM": result.nim = kv[1]
    of "NIMONY": result.nimony = kv[1]
    of "NIMONY_DATE": result.nimonyDate = kv[1]
    of "NIMONY_VERSION": result.nimonyVersion = kv[1]
    else: discard

const pin* = readPin(staticRead("../reference/PIN"))

const
  arrayApiUrl* = "https://data-apis.org/array-api/"
  nimonyUrl* = "https://github.com/nim-lang/nimony"

func shortNimony*(p: Pin): string = p.nimony[0 ..< min(7, p.nimony.len)]
func nimonyName*(p: Pin): string =
  ## Which Nimony, in Markdown: its version when the pin is a release, or else its commit.
  if p.nimonyVersion.len > 0: p.nimonyVersion else: "at `" & p.shortNimony & "`"
func link*(p: Pin): string =
  ## The pin in a sentence, as Markdown.
  "the [Array API standard](" & arrayApiUrl & p.arrayApi & "/) " & p.arrayApi & ", NumPy " & p.numpy &
    ", Nim " & p.nim & " and [Nimony](" & nimonyUrl & "/tree/" & p.nimony & ") " & p.nimonyName

const
  measuredAgainst* = "Measured against the [Array API standard](" & arrayApiUrl & pin.arrayApi & "/) " & pin.arrayApi & " and NumPy " & pin.numpy &
    ", on Nim " & pin.nim & " and [Nimony](" & nimonyUrl & "/tree/" & pin.nimony & ") " & pin.nimonyName & " (" & pin.nimonyDate &
    "). Programs written with it are measured against scikit-learn " & pin.scikitLearn & " and SciPy " & pin.scipy & "."
    ## the first line of every page's footer, in Markdown
  whoMakesIt* = "narry is an independent experiment by Pietro Peterlongo with Claude. It is not affiliated with " &
    "the Consortium for Python Data API Standards, NumPy, SciPy, scikit-learn or the Nim project."
    ## the second

# ---- what the framework pages say about this library alone

const
  decisionDomains* = ["The design of the library", "The reference", "How we work", "The examples"]
    ## What a decision is about, in the order the page Decisions shows them. A new domain is added here. "The examples" is last: what
    ## the programs of examples/ do, which changes nothing in the library.
  decisionDomainNotes* = ["", "", "",
    "How the programs written with narry are made. Nothing here changes the library. Only what the next example has to follow is written down."]
    ## a line under the heading of a domain, or ""
  decisionsNote* = "Records up to 0112 were written when the library was called nimarray: the name\n" &
    "changed in them too, and nothing else ([0113](#0113-nimarray-is-renamed-narry))."
    ## the end of that page's first paragraph
  humanDecisionsNote* = "The post\n[The human decisions](../devlog/the-human-decisions/) tells how the record started and looks\nback at the first two phases."
    ## where the log of the human decisions came from
  humanDecisionsKept* = "Pietro chose the classes on 24 December 2026, and accepted the next day that each thread records\n" &
    "the decisions it hears ([decision 0044](../decisions/)). The post that ends a phase lists and\nreviews the decisions of that phase."
    ## how that log is kept
