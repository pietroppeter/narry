## narry in Python, docs/in-python/index.html: python/README.md as a page, read when the page is built. PyPI shows the same file, and
## python/tests/test_package.py runs its examples.
import std/[os, strutils]
import nimib
import blocks

let text = readFile(repoDir / "python" / "README.md")
let cut = text.find("\n```")      # the page has its own title and lede: the file's heading and its first paragraph
let intro = text[0 ..< cut]

nbInit
nb.doc.filename = docsDir / "in-python" / "index.html"
nb.usePage(section = "narry in Python", cadence = "kept up to date", title = "narry in Python", homeHref = "../",
           description = "The Python package of narry: what it is, how to start, and what to know.")
nbTitle "narry in Python · kept up to date", "narry in Python", intro[intro.find('\n') .. ^1].strip
nbNote("The package is not on PyPI yet. Until it is, build it from a checkout, as [below](#build-it).", nkInfo, "Not published yet")
nbText "## Start\n" & text[cut .. ^1]
nbSave
