## Side quests, docs/side-quests/index.html: what was made with narry for fun, a picture and a few words each. The shelves are in
## made.nim; how side quests work, and the planned ones, are on a page of their own (about_side_quests.nim).
import std/[strformat, tables]
import nimib
import blocks, site, made

let quests = finishedQuests()
var bySlug: Table[string, Post]
for p in devlogPosts(): bySlug[p.slug] = p

nbInit
nb.doc.filename = docsDir / "side-quests" / "index.html"
nb.usePage(section = "Side quests", title = "Side quests · narry", homeHref = "../",
           description = "What was made with narry for fun: snow globes, rainbows, old songs and the history of arrays, each a page to play with or to read.")
nb.builtWith("docs/made.nim")

nbTitle "", "Side quests", &"""
{quests.len} things made with narry while it was being built, to play with, to listen to or to read. Press a picture to open its page, which also explains how the thing works.
"""

nbToc

for shelf in shelves:
  nbText: &"## {shelf.title}\n\n{shelf.what}\n"
  var shown: seq[tuple[picture, slug, tag, title, lede: string]]
  for q in shelf.quests:
    let p = bySlug[q.post]
    shown.add (q.picture, p.slug, refTag(p.reference, p.kind), p.title, p.lede)
  nbGallery shelf.title, shown

nbText: """
## Where they come from

Each uses the library as a stranger would, so it finds what is awkward and says so at its end. [How side quests work](../about-side-quests/) has the
guidelines, and the page [Ideas](../ideas/#side-quests) the ones that still wait for somebody.
"""

nbSave
