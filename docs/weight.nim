## Weight, docs/weight/index.html: what somebody downloads to use narry or to read its site, release by release. Its numbers are in
## docs/data/weight.json, written by tools/weigh.nim, which runs after a release (AGENTS.md, Steps).
import std/[json, math, sequtils, strformat, strutils, times]
import nimib
import tabelline, tabelline/nimib
import blocks
import devlog/data/what_does_a_plus_b_times_c_cost/chart

let
  told = parseFile(docsDir / "data" / "weight.json")
  releases = told["releases"].getElems
  now = told["main"]
  last = releases[^1]
  newest = last["version"].getStr

func mb(bytes: float): string =
  ## Megabytes, with a decimal under ten.
  let x = bytes / 1e6
  if x >= 9.95: $int(round(x)) else: formatFloat(x, ffDecimal, 1)
proc mb(n: JsonNode): string = mb(n.getFloat)
proc wheels(r: JsonNode): string =
  if r["pip"].kind == JNull: "" else: mb(r["pip"][0]) & " to " & mb(r["pip"][1])
proc percent(part, whole: JsonNode): string = $int(round(100 * part.getFloat / whole.getFloat))
let day = parse(told["weighed"].getStr, "yyyy-MM-dd").format("d MMMM yyyy")

nbInit
nb.doc.filename = docsDir / "weight" / "index.html"
nb.usePage(section = "Weight", title = "Weight · narry", homeHref = "../",
           description = "What you download to use narry or to read its site: the installs, the repository and the home page, release by release.")

nbTitle "", "Weight", &"""
What you download to use narry, or to read this site. We weigh everything again after each release. The last time was
{day}, and the newest release was {newest}.
"""

nbToc

nbText: "## Today"

block:
  type Row = object
    what, size: string
  let rows = @[
    Row(what: "Open the home page", size: mb(told["home"]["bytes"])),
    Row(what: "pip install narry", size: wheels(last)),
    Row(what: "nimble install narry", size: mb(last["nimble"])),
    Row(what: "Clone the repository", size: mb(told["clone"])),
    Row(what: "This whole site", size: mb(told["site"]))]
  let t = tabella(rows, rownameCol = "what"):
    colsLabel {"size": "MB"}
    colsAlign alRight, "size"
    tabSourceNote "The home page as a phone opens it, before you scroll. The two installs are of narry " & newest & ". A Python wheel's size depends on the system."
    optCssTheme()
  nbTable t

nbText: &"""
nimble downloads much more than it installs. It clones the repository at the release, with this site and the tests in it, and
then asks for the tags of the older releases. Of those {mb(last["nimble"])} MB it keeps {mb(last["installed"])} MB in its folder of packages, and the rest
in its cache. So whatever we add to the repository is also downloaded by everyone who installs narry with nimble.

A clone brings every branch, also the ones we are still working on. The main branch alone, with its whole history, is
{mb(now["history"])} MB. GitHub [recommends](https://docs.github.com/en/repositories/creating-and-managing-repositories/repository-limits)
staying under 10 GB.

The site is the heaviest, because every page carries its own figures. You download only the pages you open. GitHub
[allows](https://docs.github.com/en/pages/getting-started-with-github-pages/github-pages-limits) a site 1 GB, and we use
{percent(told["site"], %1_000_000_000)}% of it.

## Release by release
"""

block:
  type Row = object
    release, nimble, pip, history: string
  var rows: seq[Row]
  for r in releases:
    rows.add Row(release: r["version"].getStr, nimble: mb(r["nimble"]), pip: wheels(r), history: mb(r["history"]))
  let t = tabella(rows, rownameCol = "release"):
    colsLabel {"nimble": "nimble install", "pip": "pip install", "history": "main branch"}
    colsAlign alRight, cols("nimble", "pip", "history")
    tabSourceNote "In MB. Where pip has no number, there was no Python package."
    optCssTheme()
  nbTable t

nbSvg(barChart(releases.mapIt(Bar(name: "narry " & it["version"].getStr, value: it["nimble"].getFloat / 1e6, colour: 1)),
               "MB", "What nimble downloads to install each release"),
      "What nimble downloads to install each release.")

nbText: &"""
Each release adds to the next one, because nimble also fetches the tags of all the releases before it.

## What is in the repository

The files on the main branch add up to {mb(now["files"])} MB, before git compresses them:
"""

block:
  const named = {"answers": "answers of NumPy and SciPy, for the tests", "site": "text, code and data of this site",
                 "media": "pictures, films, sounds", "library": "the library", "rest": "tests, tools, Python"}
  type Row = object
    what, size, share: string
  var rows: seq[Row]
  var seen = 0.0
  for (key, name) in named:
    let part = now["parts"][key]
    seen += part.getFloat
    rows.add Row(what: name, size: $int(round(part.getFloat / 1e6)), share: percent(part, now["files"]) & "%")
  doAssert seen == now["files"].getFloat, "weight.json has a part that this page does not name"
  let t = tabella(rows, rownameCol = "what"):
    colsLabel {"size": "MB", "share": "share"}
    colsAlign alRight, cols("size", "share")
    optCssTheme()
  nbTable t

nbText: """
Git keeps every version of a file, also after it is deleted. So a check runs on every pull request and stops a file over 1 MB, unless
[this list](https://github.com/pietroppeter/narry/blob/main/tools/bigfiles.txt) names it and says why. These are the ones
it names today:
"""

block:
  type Row = object
    file, why: string
  var rows: seq[Row]
  for line in lines(docsDir / ".." / "tools" / "bigfiles.txt"):
    if line.strip.len > 0 and not line.startsWith("#"):
      let at = line.find("  ")
      rows.add Row(file: line[0 ..< at].rsplit('/', maxsplit = 1)[^1], why: line[at .. ^1].strip)
  let t = tabella(rows, rownameCol = "file"):
    colsLabel {"why": "why it is there"}
    optCssTheme()
  nbTable t

nbText: &"""
## The films, in narry-media

The films, the GIFs and some pictures of this site are in a repository of their own,
[narry-media](https://github.com/pietroppeter/narry-media): {told["media"]["files"].getInt} files, and a clone of it is {mb(told["media"]["bytes"])} MB. Films hardly
compress, so in narry's repository they would add nearly as much to every install with nimble. The same check stops a film or a GIF in narry, of any size. A reader of this
site downloads a film only when a page plays it.

They moved there on 30 December 2026. The post [The films move out](../devlog/the-films-move-out/) tells how, and what it took to get them out of narry's
history too.
"""

nbText: """
## How we weigh

[tools/weigh.nim](https://github.com/pietroppeter/narry/blob/main/tools/weigh.nim) does it, in less than a minute. For each release it
repeats the commands that nimble gives to git, on a copy that has only the tags of that day. We checked it against the real
`nimble install narry` for 0.3.0, and the two agree within 1%. The sizes of the wheels are PyPI's.

The home page, the clone, the site and narry-media have no history here: we first weighed them on 29 and 30 December 2026.

What narry costs to make is on another page, [Effort](../effort/), and how long it takes to compute is on
[Benchmark](../benchmark/).
"""

nbSave
