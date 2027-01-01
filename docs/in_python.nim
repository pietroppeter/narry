## narry in Python, docs/in-python/index.html: python/README.md as a page, read when the page is built. PyPI shows the same file, and
## python/tests/test_package.py runs its examples. `docs/in-python/index.md` is the same text for an
## agent, with how to install it.
import std/[os, strutils]
import nimib
import narry
import narry/draw
import blocks

let text = readFile(repoDir / "python" / "README.md")
let cut = text.find("\n```")      # the page has its own title and lede: the file's heading and its first paragraph
let intro = text[0 ..< cut]

const install = "`uv add narry` in a project of [uv](https://docs.astral.sh/uv/) (`uv init` makes one), or `pip install narry`. The package is on [PyPI](https://pypi.org/project/narry/) from version 0.2.1 on, with the same number as the Nim library. To try it first, with nothing to install, there is [the playground](../playground/)."

nbInit
nb.doc.filename = docsDir / "in-python" / "index.html"
nb.usePage(section = "narry in Python", title = "narry in Python", homeHref = "../", markdown = "index.md",
           description = "The Python package of narry: what it is, how to start, and what to know.")
nbTitle "", "narry in Python", intro[intro.find('\n') .. ^1].strip
nbNote(install, nkInfo, "Install it")
let shown = text.find("\nSystems of equations whose table")
doAssert shown > cut, "python/README.md has no paragraph on systems of equations: the picture goes before it"
nbText "## Start\n" & text[cut ..< shown]
let x = reshape(arange(6), [2, 3])
nbSvg(draw(x, siteDrawing(drawOptions(memory = true, mark = itemsReadBy(x, slice(x, 1, 1, 2))))), "The picture of `x.svg`, in the colours of this site: the marked column is every third number in memory.")
nbText text[shown .. ^1]
nbSave
writeFile(docsDir / "in-python" / "index.md",
          text[0 ..< cut] & "\n\n## Install it\n\n" & install.replace("](../", "](" & siteUrl) & "\n\n## Start\n" & text[cut .. ^1])
