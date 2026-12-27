## The three candidates in a real page, each beside the `fetch` of the browser (std/jsfetch) and Nim's own words of the same name. From the
## repository's root: `NO_GPU=1 sh tools/page.sh docs/devlog/data/words_for_a_gpu_in_a_page/names.nim`, with NO_GPU for a machine without one.
import narry, narry/pages
import std/[jsfetch, streams]

proc read(a: Array): Future[void] = fetch(a)            # `fetch` was chosen, so it is narry's own; the other two are only here
proc ready(a: Array): Future[void] = fetch(a)

proc formula(): Array =
  let x = linspace(-3.0, 3.0, 5, dtype = dtFloat32, backend = bkGpu)
  exp(-(x ^ 2))

proc waitsAfter(a: Array): int =
  ## How many times the page stood still to print the array.
  let before = gpuCounts().waits
  discard $a
  gpuCounts().waits - before

proc main() {.async.} =
  await gpuReady()
  let (a, b, c) = (formula(), formula(), formula())
  await fetch(a)
  await read(b)
  await ready(c)
  assert $a == $b and $b == $c
  echo $a
  echo "times the page stood still to print: after fetch ", waitsAfter(a), ", after read ", waitsAfter(b), ", after ready ", waitsAfter(c), ", with none of them ", waitsAfter(formula())
  let page = await fetch("/program.js".cstring)          # the browser's own, in the same program
  echo "the browser's own fetch, in the same program: ", if page.ok: "it brought a file" else: "it failed"

var finished {.exportc: "narryTest".}: Future[void] = main()          # `tools/page.sh` waits for it
