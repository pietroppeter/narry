## The name of narry's wheel for a web page, for every figure that runs Python. The one wheel in `docs/devlog/data/narry_in_pyscript/` decides it, which
## `fetch.sh` there puts beside Pyodide: a new release replaces that file, and nothing else has to change.
import std/strutils

const
  found = staticExec("cd ../devlog/data/narry_in_pyscript && ls narry-*.whl").splitLines
  narryWheel* = found[0]

static: doAssert found.len == 1 and narryWheel.startsWith("narry-") and narryWheel.endsWith(".whl"), "one wheel of narry is wanted, not: " & found.join(", ")
