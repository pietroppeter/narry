## Weighs what somebody downloads to use narry or to read its site, for the page *Weight*.
##
##   nim r tools/weigh.nim [--site FOLDER]
##
## Run it after a release (AGENTS.md, Steps), from the root of a whole clone with its tags. It writes docs/data/weight.json,
## which the page reads. All numbers are bytes. It needs git, curl, and node with Playwright.
##
## For each release, and for main as it is now:
##
## nimble   what `nimble install narry` downloads. nimble makes a clone of the release alone (`git clone --depth 1 -b TAG`) and then
##          asks for every tag (`git fetch --tags`), so this does the same from a copy that has only the tags of that day, and
##          weighs what git received. For main, a tag is put on it.
## installed  what stays: src/ and narry.nimble.
## history  the main branch with all its history until then, as GitHub sends it to `git clone --single-branch`.
## files    the files of the checkout, and `parts` how they split.
## pip      the smallest and the largest wheel on PyPI, for the releases that have some.
##
## And as they are today: `clone`, a clone with every branch; `home`, what a browser receives when it opens the home page of the
## site, before the reader moves; `media`, a clone of narry-media, the repository with the films, and how many files are in it; `site`, the whole site. The site needs FOLDER, the site as CI puts it together (the job
## `pages`, step *Assemble site*); without it, the number there is stays.
import std/[algorithm, json, os, parseopt, sequtils, strutils, tables, times]
import asking

const
  address = "https://github.com/pietroppeter/narry"
  films = "https://github.com/pietroppeter/narry-media"
  site = "https://pietroppeter.github.io/narry/"
  pictures = [".gif", ".mp4", ".jpg", ".png", ".webp", ".wav"]
  # opens the home page as a phone does, and counts what arrives. JavaScript, because Playwright is
  home = """
const { chromium } = require('playwright');
(async () => {
  const browser = await chromium.launch();
  const page = await browser.newPage({ viewport: { width: 390, height: 844 } });
  const line = await page.context().newCDPSession(page);
  await line.send('Network.enable');
  let bytes = 0, files = 0;
  line.on('Network.loadingFinished', e => { bytes += e.encodedDataLength; files += 1 });
  await page.goto(process.argv[1], { waitUntil: 'networkidle' });
  console.log(JSON.stringify({ bytes: Math.round(bytes), files }));
  await browser.close();
})();
"""

var siteFolder = ""
for kind, key, value in getopt(longNoVal = @["help"]):
  if kind == cmdLongOption and key == "site" and value.len > 0: siteFolder = value
  else: quit "nim r tools/weigh.nim [--site FOLDER]"
if siteFolder != "" and not dirExists(siteFolder): quit "ERROR no folder " & siteFolder

let output = root / "docs/data/weight.json"
let before = if fileExists(output): parseFile(output) else: newJObject()

proc folder(at: string, ending = ""): int =
  ## The bytes of the files of a folder. Of a repository, those that end in `.pack` are near enough what git received.
  for file in walkDirRec(at):
    if file.endsWith(ending): result += getFileSize(file).int

proc part(path: string): string =
  if path.startsWith("reference/"): "answers"
  elif path.startsWith("docs/"): (if path.splitFile.ext in pictures: "media" else: "site")
  elif path.startsWith("src/"): "library"
  else: "rest"

proc asNimble(reference: string, tags: seq[string], at: string): string =
  ## The commands that nimble gives to git, as one line of shell. `tags` are the releases there were when `reference` was
  ## the newest, itself left out.
  let shop = at / "shop"
  let commit = run("git", "rev-parse", reference & "^{commit}").strip
  let fetched = @[commit & ":refs/tags/this"] & tags.mapIt("refs/tags/" & it & ":refs/tags/" & it)
  @[quoteShellCommand(["git", "init", "-q", "--bare", shop]),
    quoteShellCommand(@["git", "-C", shop, "fetch", "-q", "--no-tags", root] & fetched),
    quoteShellCommand(["git", "-c", "advice.detachedHead=false", "clone", "-q", "--depth", "1", "-b", "this", "file://" & shop, at / "home"]),
    quoteShellCommand(["git", "-C", at / "home", "fetch", "-q", "--tags", "--force"])].join(" && ")

proc weigh(reference: string, nimble, history: int): JsonNode =
  var parts: OrderedTable[string, int]
  var installed, files = 0
  for line in run("git", "ls-tree", "-r", "-l", reference).strip.splitLines:
    let (meta, path) = (line.split('\t')[0], line.split('\t')[1])
    let size = parseInt(meta.splitWhitespace[3])
    files += size
    parts.mgetOrPut(part(path), 0) += size
    if path.startsWith("src/") or path.endsWith("narry.nimble") or path == "nimarray.nimble": installed += size
  %*{"date": run("git", "log", "-1", "--format=%cs", reference).strip, "nimble": nimble, "installed": installed,
     "history": history, "files": files, "parts": parts}

proc wheels(version: string): JsonNode =
  ## The smallest and the largest, or null for a release that is not on PyPI.
  let answer = run("curl", "-sS", "-w", "\n%{http_code}", "https://pypi.org/pypi/narry/" & version & "/json").rsplit('\n', maxsplit = 1)
  if answer[1] == "404": return newJNull()
  if answer[1] != "200": quit "ERROR PyPI answers " & answer[1] & " for " & version
  var sizes: seq[int]
  for file in parseJson(answer[0])["urls"]:
    let name = file["filename"].getStr
    if name.endsWith(".whl") and "pyemscripten" notin name: sizes.add file["size"].getInt
  if sizes.len > 0: %[sizes.min, sizes.max] else: newJNull()

proc number(tag: string): (int, int, int) =
  let n = tag[1 .. ^1].split('.').mapIt(parseInt(it))
  (n[0], n[1], n[2])

let tags = run("git", "tag", "--list", "v*").splitWhitespace.sortedByIt(number(it))
let weighed = tags & "origin/main"
let temporary = getTempDir() / "narry_weigh_" & $getCurrentProcessId()
var commands: seq[string]
for i, reference in weighed:
  createDir temporary / $i
  commands.add asNimble(reference, tags[0 ..< i], temporary / $i)
  commands.add quoteShellCommand(["git", "clone", "-q", "--bare", "--single-branch", "--no-tags", "-b", reference.replace("origin/", ""), address, temporary / $i / "history"])
commands.add quoteShellCommand(["git", "clone", "-q", "--bare", address, temporary / "all"])
commands.add quoteShellCommand(["git", "clone", "-q", films, temporary / "films"])
runAll(commands, 4)

var releases = newJArray()
var main: JsonNode
for i, reference in weighed:
  let weight = weigh(reference, folder(temporary / $i / "home", ".pack"), folder(temporary / $i / "history", ".pack"))
  echo reference, " ", weight
  if i == tags.len: main = weight
  else:
    let release = %*{"version": reference[1 .. ^1], "pip": wheels(reference[1 .. ^1])}
    for key, value in weight: release[key] = value
    releases.add release
let clone = folder(temporary / "all", ".pack")
let media = %*{"bytes": folder(temporary / "films" / ".git", ".pack"),
               "files": run("git", "-C", temporary / "films", "ls-files").splitLines.countIt('/' in it)}
removeDir temporary
let opened = parseJson(run("node", "-e", home, site))
let whole = if siteFolder != "": %folder(siteFolder) else: before{"site"}
if siteFolder != "" and whole.getInt == 0: quit "ERROR no site in " & siteFolder
save output, %*{"about": "Written by tools/weigh.nim: what somebody downloads, in bytes.", "weighed": now().utc.format("yyyy-MM-dd"),
                "releases": releases, "main": main, "clone": clone, "home": opened, "media": media, "site": whole}
echo "clone ", clone, " home ", opened, " films ", media, " site ", whole
