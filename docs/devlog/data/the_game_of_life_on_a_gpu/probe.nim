## Why arrays on the GPU are so much slower in a page than the kernel: a generation of 1024 by 1024 cells, with a pause after every
## 1, 2, 5 or 20 generations, and how many pieces of memory were made. Beside it, the kernel of life.wgsl with two rooms, and with a
## new room for each generation. It answers mac.mjs as the figure of the page does. Compiled with `nim js`, run by measure.sh.
import std/[asyncjs, dom, strformat, strutils]
import narry, narry/pages
import gpu, ways, loops

proc now(): float {.importjs: "performance.now()".}
proc copyText(s: cstring) {.importjs: "navigator.clipboard.writeText(#)".}

const
  side = 1024
  oneCell = staticRead("life.wgsl")

proc main(root: Element) {.async.} =
  var log: seq[string]
  await gpuReady()
  let g = await openGpu()
  let life = await g.kernel(oneCell)
  let cells = randomBoard(side, side, 2026)
  var ints: seq[int]
  for c in cells: ints.add int(c)
  let start = reshape(asarray(ints, dtInt32, bkGpu), [side, side])
  let words = packed(start)
  await arrive(start[0 .. 0, 0 .. 0])
  block:                                            # a wait alone
    var t = 0.0
    for k in 0 .. 20:
      if k == 1: t = now()
      await arrive(start[0 .. 0, k .. k] + 1)
    log.add &"a wait | 1 | {(now() - t) / 20.0:.2f} | 0"
  for (name, way, first) in [("a cell in a number", bySums, start), ("32 cells in a number", byBits, words)]:
    for together in [1, 2, 5, 20]:
      var a = first
      var t = 0.0
      var rooms = 0
      for turn in 0 .. 60 div together:
        if turn == 1:
          t = now()
          rooms = gpuCounts().rooms
        for k in 1 .. together: a = way(a)
        await arrive(a[0 .. 0, 0 .. 0])
      let done = float(60 div together * together)
      log.add &"{name} | {together} | {(now() - t) / done:.2f} | {float(gpuCounts().rooms - rooms) / done:.1f}"
  let firsts = newWords(side * side)
  for i, c in cells: firsts[i] = uint32(c)
  for fresh in [false, true]:
    var a = g.room(side * side)
    var b = g.room(side * side)
    g.write(a, 0, firsts)
    discard await g.read(a, 1)
    let t = now()
    for k in 1 .. 60:
      if fresh: b = g.room(side * side)
      g.run(life, a, b, side, side)
      swap(a, b)
      if k mod 5 == 0: discard await g.read(a, 1)
    log.add (if fresh: "the kernel, a new room each time" else: "the kernel, two rooms") & &" | 5 | {(now() - t) / 60.0:.2f} | {(if fresh: 1 else: 0)}"
  root.innerHTML = "<button data-copy></button>"
  let all = log.join("\n")
  root.querySelector("button").addEventListener("click", proc (ev: Event) = copyText(all.cstring))

let root = document.querySelector(".app[data-app=\"sizes\"]")
root.innerHTML = "<button></button>"
root.querySelector("button").addEventListener("click", proc (ev: Event) = discard main(root))
