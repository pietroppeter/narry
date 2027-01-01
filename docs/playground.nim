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

nbText: """
## The programs

- **Crystal** and **Lace** grow ice on a floor of six-sided tiles. *Crystal* is Clifford Reiter's model: water moves through the air and freezes at the edge. Try 0.70 for `water` and 0.002 for `added`. *Lace* is Norman Packard's rule. The story of both is in [How snow crystals grow](../devlog/how-snow-crystals-grow/).
- **Life** is John Conway's game, with a glow where a cell has just died. It comes from [Game of Life on an array](../devlog/game-of-life-on-an-array/).
- **Mandelbrot** is one picture of the famous set. Start with `closer` at 0, and move `x` and `y` to go somewhere. More in [The Mandelbrot set without a loop](../devlog/a-mandelbrot-set-broadcast/).
- **Drum** shows how a round skin moves for each of its tones, 24 pictures for each swing. The idea is from [You cannot hear the shape of a drum](../devlog/two-drums-that-sound-the-same/).
- **Magnet** is a sheet of small magnets that like to agree. Below 2.27 for `heat` they do, in large patches, and above it they do not. It was an example in the standard of [Fortran 90](../devlog/fortran-90-in-plain-sight/).
- **Array** draws an array and the row of numbers in memory behind it.

## Write your own

The page shows what the last line of a program gives. These are the things it knows:

- **A table of numbers**: `picture(x)`, with `from playground import picture`. It takes `colours` (`"ice"`, `"fire"`, `"sea"`, `"grey"`, or a list such as `["#102030", "#ffffff"]`), `low` and `high` for the two ends of the colours, and `hexagons=True`.
- **Pictures that move**: a function that says `yield picture(x)` again and again, called in the last line.
- **An array**, or `ny.draw(x)`, shows itself. Anything else is written out, and so is what you `print`.
- **A slider**: write a number and its range on a line of its own, such as `heat = 2.2     # 0.5 to 5.0`.

All of narry for Python is there: [its page](../in-python/) says how to start. NumPy is not in this page.

## What happens to your program

It runs on your device, and nothing is sent anywhere. *Share* makes a link that holds the program itself, so whoever opens it gets your lines, and presses *Run* to see them. The first press downloads Python and narry from this site, about 7 MB. Later visits take them from the browser's memory, when it has kept them.
"""
nbSave
