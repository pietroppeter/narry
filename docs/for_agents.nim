## For agents using narry, docs/for-agents/index.html: the skill `skills/narry/SKILL.md` as a page, read when the page is built, so
## that what a person reads here is what an agent reads. `docs/for-agents/index.md` is the same text for an agent.
import std/[os, strutils]
import nimib
import blocks

let file = readFile(repoDir / "skills" / "narry" / "SKILL.md")
let front = file.find("\n---\n", 4)
doAssert file.startsWith("---\n") and front > 0, "skills/narry/SKILL.md does not start with a front matter"
let text = file[front + 5 .. ^1].strip.replace("https://pietroppeter.github.io/narry/", "../")      # on the site, its own links are short
let cut = text.find("\n## ")      # the page has its own title: the file's `# ` heading goes, its first paragraph is the lede
let intro = text[0 ..< cut]

nbInit
nb.doc.filename = docsDir / "for-agents" / "index.html"
nb.usePage(section = "For agents using narry", title = "For agents using narry · narry", homeHref = "../", markdown = "index.md",
           description = "What a coding agent needs to write a program with narry: how to work, what stops a program, and where the rest is.")
nbTitle "", "For agents using narry", intro[intro.find('\n') .. ^1].strip
nbNote("""
This page is a *skill*: a file of instructions that a coding agent reads when a task calls for it. In Claude Code:

```sh
claude plugin marketplace add pietroppeter/narry
claude plugin install narry@narry
```

With any other agent, give it the address of [the same text in Markdown](index.md), or copy [the file](https://github.com/pietroppeter/narry/blob/main/skills/narry/SKILL.md) where it looks for its instructions.
""", nkInfo, "Give it to your agent")
nbToc
nbText text[cut .. ^1]
nbSave
createDir(docsDir / "for-agents")
writeFile(docsDir / "for-agents" / "index.md", text & "\n")
