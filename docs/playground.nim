## Playground, docs/playground/index.html: programs in Python that the reader changes and runs in the page, with narry in it (docs/playground/).
import std/os
import nimib
import blocks
import devlog/data/how_snow_crystals_grow/[reiter, picture]

doAssert execShellCmd("cd " & quoteShell(repoDir) & " && sh docs/devlog/data/narry_in_pyscript/fetch.sh") == 0, "Pyodide could not be fetched"

nbInit
nb.doc.filename = docsDir / "playground" / "index.html"
nb.usePage(section = "Playground", title = "Playground · narry", homeHref = "../",
           description = "Change a few lines of Python and press Run: snow crystals, the game of life, a drum, made with narry in the page.")
nbTitle "", "Playground", "Pick a program, change a line or move a slider, and press *Run*. It is Python with [narry](../in-python/), and it all happens in this page: nothing to install."

nbInteractive "playground", frame(waterDrawing(reiter.grown(0.5, 0.001).water, 0.5), "A snow crystal"), "Python in your browser, with narry in it."
nbAppScript "playground/app.nim"
nbSave
