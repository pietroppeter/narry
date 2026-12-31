## Whose site this is: the name of the library, where it lives, what it is measured against, and what its framework pages say about it. The rest of the
## site's framework (blocks, look, roadmap, decisions, human decisions, devlog, checks) names no library: it came from narry
## (https://github.com/pietroppeter/narry) at commit @COMMIT@, by its `tools/stage.nim`.
import std/strutils

const
  libraryName* = "@NAME@"
  libraryOwner* = "@OWNER@"
  repoUrl* = "https://github.com/" & libraryOwner & "/" & libraryName
  siteUrl* = "https://" & libraryOwner & ".github.io/" & libraryName & "/"
  rawUrl* = "https://raw.githubusercontent.com/" & libraryOwner & "/" & libraryName & "/main/"
  mediaUrl* = "https://" & libraryOwner & ".github.io/" & libraryName & "-media/"
    ## where the films, GIFs and heavy pictures are: another repository, whose files docs/data/media.json lists
  reviewHelpUrl* = "https://pietroppeter.github.io/narry/review-a-page/"
    ## the page that explains Bubble Star, with which a reader comments on a page; the small window behind its ? links there
  plausibleSite* = ""
    ## the site's name on Plausible (https://plausible.io), such as "@OWNER@.github.io/@NAME@", which then counts the visits to every page; "" counts nothing
  plausibleScript* = ""
    ## its script, which Plausible makes for each site (Site settings, General, Site installation)
  plausibleShared* = ""
    ## the shared link of its dashboard, for a page with `nbVisitors`
  libraryIcon* = "🌱"      ## the icon in a browser's tab: one emoji
  libraryWhat* = "@WHAT@"      ## what it is, in a sentence

# ---- what it is measured against

type Pin* = object
  ## `reference/PIN`, read when the pages are compiled: a new pin is one file to change.
  nim*, nimony*, nimonyDate*, nimonyVersion*: string

proc readPin(text: string): Pin =
  for line in text.splitLines:
    let kv = line.split('=', maxsplit = 1)
    if line.startsWith("#") or kv.len != 2: continue
    case kv[0]
    of "NIM": result.nim = kv[1]
    of "NIMONY": result.nimony = kv[1]
    of "NIMONY_DATE": result.nimonyDate = kv[1]
    of "NIMONY_VERSION": result.nimonyVersion = kv[1]
    else: discard

const pin* = readPin(staticRead("../reference/PIN"))

const nimonyUrl* = "https://github.com/nim-lang/nimony"

func shortNimony*(p: Pin): string = p.nimony[0 ..< min(7, p.nimony.len)]
func nimonyName*(p: Pin): string =
  ## Which Nimony, in Markdown: its version when the pin is a release, or else its commit.
  if p.nimonyVersion.len > 0: p.nimonyVersion else: "at `" & p.shortNimony & "`"

const
  measuredAgainst* = "Built with Nim " & pin.nim & " and [Nimony](" & nimonyUrl & "/tree/" & pin.nimony & ") " & pin.nimonyName & " (" & pin.nimonyDate & ")."
    ## the first line of every page's footer, in Markdown: add what the library is measured against
  whoMakesIt* = libraryName & " is an independent experiment by Pietro Peterlongo with Claude."
    ## the second: name the projects it could be taken to belong to, and say that it does not

# ---- what the framework pages say about this library alone

const
  decisionDomains* = ["The design of the library", "The reference", "How we work"]
    ## What a decision is about, in the order the page Decisions shows them. A new domain is added here.
  decisionDomainNotes* = ["", "", ""]
    ## a line under the heading of a domain, or ""
  decisionsNote* = ""
    ## the end of that page's first paragraph
  humanDecisionsNote* = ""
    ## where the log of the human decisions came from
  humanDecisionsKept* = "Each thread records the decisions it hears. The post that ends a phase lists and reviews the decisions of that phase."
    ## how that log is kept
