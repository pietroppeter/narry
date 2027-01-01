## The page of AGENTS.md, docs/agents/index.html: the file word for word, read when the page is built,
## so the rules Pietro reviews on his phone are the rules the agents follow.
import std/[os, strutils]
import nimib
import blocks

let text = readFile(repoDir / "AGENTS.md")
let cut = text.find("\n## ")   # the page has its own title: the file's `# ` heading goes, its first paragraph is a block of its own
let (intro, body) = if cut >= 0: (text[0 ..< cut], text[cut .. ^1]) else: ("", text)
var first: seq[string]
for line in intro.splitLines:
  if not line.startsWith("# "): first.add line

nbInit
nb.doc.filename = docsDir / "agents" / "index.html"
nb.usePage(section = "AGENTS.md", title = "AGENTS.md, the rules for agents · " & libraryName, homeHref = "../",
           description = "The file AGENTS.md, word for word: the working rules for the coding agents (and people) that build " & libraryName & ".")
nbTitle "The file, word for word", "AGENTS.md, the rules for agents", """
This page shows [the file `AGENTS.md`](""" & repoUrl & """/blob/main/AGENTS.md) of the repository as it is. A coding agent reads it before it works on """ & libraryName & """ itself, so it is long and written for agents.
"""
# >>> only narry
nbNote("[How agents build narry](../how-agents-build-narry/) explains the same work for people, in ten minutes. An agent that writes a program *with* narry needs [another file](../for-agents/).", nkInfo, "Not an agent?")
# <<< only narry
nbToc
nbText first.join("\n").strip
nbText body
nbSave
