## What a long loop leaves in the GPU's memory, in a page: `nim js` (`memory.sh` compiles and runs it). Each line is a page of its own.
import narry, narry/pages
import std/[strutils, strformat]
proc now(): float {.importjs: "performance.now()".}
proc made(): float {.importjs: "(globalThis.narryMade)".}
proc how(): cstring {.importjs: "(globalThis.narryHow)".}

proc main() {.async.} =
  let asked = splitWhitespace($how())          # how to wait, the items, the turns
  let (wait, items, turns) = (asked[0], parseInt(asked[1]), parseInt(asked[2]))
  await gpuReady()
  let t = now()
  var done = 0
  var why = ""
  try:
    var x = ones([items], dtFloat32, bkGpu)
    for k in 1 .. turns:
      x = x * 0.5 + 1.0
      if k mod 10 == 0:
        if wait == "later": await arrive(sum(x))        # read a number, and let the page go on
        discard toFloat(item(sum(x), []))
      done = k
  except CatchableError as e: why = e.msg
  echo &"nim js, {wait} | {items} | {done} | {gpuCounts().rooms} | {made() / 1e6:.1f} | {int(now() - t)} | {why}"
  echo "over"
discard main()
