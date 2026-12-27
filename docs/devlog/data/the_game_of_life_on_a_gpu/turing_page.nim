## Paul Rendell's Turing machine on the GPU of a page: one step of the machine is 11,040 generations of the kernel of bits.wgsl. Then the
## largest board that a page may have without asking for more. It answers mac.mjs as the figure of the page does. turing.sh compiles and runs it.
import std/[asyncjs, dom, strformat, strutils]
import gpu, pattern

proc now(): float {.importjs: "performance.now()".}
proc copyText(s: cstring) {.importjs: "navigator.clipboard.writeText(#)".}

const
  machine {.strdefine.} = ""
  text = staticRead(machine)
  manyCells = staticRead("bits.wgsl")

proc main(root: Element) {.async.} =
  var log: seq[string]
  let g = await openGpu()
  let kernel = await g.kernel(manyCells)
  let first = pattern(text)
  let words = newWords(first.len)
  for i, x in first: words[i] = x
  let (a, b) = (g.room(first.len), g.room(first.len))
  for turn in 1 .. 3:                               # the first compiles the kernel
    g.write(a, 0, words)
    discard await g.read(a, 1)
    let t = now()
    for k in 1 .. step div 80:
      g.run(kernel, a, b, wide, side, 80)           # an even number of times, so the board is in `a` again
      discard await g.read(a, 1)
    let ms = now() - t
    let last = await g.read(a, first.len)
    var living: seq[uint32]
    for i in 0 ..< last.len: living.add last[i]
    log.add &"the kernel in a page, 32 cells in a number | {ms:.0f} | {alive(living)}"
  let large = 32768
  if g.largest >= large * large div 8:
    let (c, d) = (g.room(large * large div 32), g.room(large * large div 32))
    g.run(kernel, c, d, large div 32, large, 2)
    discard await g.read(c, 1)
    let t = now()
    for k in 1 .. 10:
      g.run(kernel, c, d, large div 32, large, 2)
      discard await g.read(c, 1)
    log.add &"a generation of {large} by {large} cells | {(now() - t) / 20.0:.2f} | "
  root.innerHTML = "<button data-copy></button>"
  let all = log.join("\n")
  root.querySelector("button").addEventListener("click", proc (ev: Event) = copyText(all.cstring))

let root = document.querySelector(".app[data-app=\"sizes\"]")
root.innerHTML = "<button></button>"
root.querySelector("button").addEventListener("click", proc (ev: Event) = discard main(root))
