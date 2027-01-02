## Not a page: the first module of docs/all.nim. It compiles the programs of the interactive figures of every page at once, so that no page
## waits for its own: 45 programs took 80 seconds one after the other, and take about 20 on four cores.
import std/os
import blocks
compileAllJs(currentSourcePath().parentDir, also = ["search_app.nim"])
