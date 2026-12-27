## devlog: @DAY@ 09:00 plan.1 | The plan for the library | What @NAME@ is for, what says that its answers are right, and what comes first.
## kind: plan
import nimib
import ../blocks

nbInit
nb.usePost()

nbText: """
## What it is for

@WHAT@
"""

nbNote("""
1. Which program should be possible at the end of the first phase, and who would run it?
2. What says that an answer is right: which project, at which version?
3. Where must it run: Nim 2, Nimony, a web page, a GPU?
""", nkQuestion, "To settle in this post")

nbText: """
## The way of working

The work goes in steps, each small enough to check, and each ships with a post like this one. The [roadmap](../../roadmap/) says who works on
what. The [working rules](../../agents/) are the file every coding agent reads first. They began as narry's, and change here from now on.

## What this changes for the library

Everything: it is the first post.

## Sources

- [narry](https://pietroppeter.github.io/narry/), where the stage comes from.
"""

nbSave
