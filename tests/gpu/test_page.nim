## What only a page has: numbers that come later, and a browser that takes the GPU back. Compiled with `nim js` and run in a browser
## by `sh tools/page.sh tests/gpu/test_page.nim`.
import narry, narry/pages

proc takeItBack() {.importjs: "narryGpu.device.destroy(@)".}

proc message(a: Array): string =
  ## What reading the array says, or nothing when it has its numbers.
  try: discard values(a)
  except ArrayError as e: result = e.msg

proc later() {.async.} =
  ## The numbers are the same ones, bit for bit, whichever way they come, and after `arrive` nobody waits for them.
  for n in [1, 7, 256, 257, 4097, 300_000]:
    let x = linspace(-3.0, 3.0, n, dtype = dtFloat32, backend = bkGpu)
    let atOnce = values(exp(-(x ^ 2)))
    let y = exp(-(x ^ 2))
    await arrive(y)
    let waits = gpuCounts().waits
    let after = values(y)
    assert gpuCounts().waits == waits
    for k in 0 ..< n: assert after.f[k] == atOnce.f[k]
  # bools and whole numbers too, a view, an array of another backend, and one that was read before
  let k = arange(12, backend = bkGpu).reshape([3, 4])
  let small = k < 5
  await arrive(k.T)
  await arrive(small)
  await arrive(arange(3))
  await arrive(k)
  assert $k.T[1] == "[1, 5, 9]"
  assert values(small).i == @[1'i64, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0]

proc aWriteOnTheWay() {.async.} =
  ## What is written while the numbers travel is in the array, and not lost.
  let x = zeros([5], backend = bkGpu)
  let coming = arrive(x)
  x[2] = 7.0
  await coming
  assert toFloat(item(x, [2])) == 7.0

proc takenBack() {.async.} =
  ## The browser may take the GPU back at any time. Nothing gives zeros in place of numbers, and a page can ask for it again.
  let x = linspace(0.0, 1.0, 5, dtype = dtFloat32, backend = bkGpu)
  assert message(x + 1.0) == ""
  takeItBack()
  assert message(x + 2.0) != ""
  await gpuReady()
  assert message(x + 3.0) != ""                       # the old arrays are gone
  let again = linspace(0.0, 1.0, 5, dtype = dtFloat32, backend = bkGpu)
  assert message(again + 1.0) == "" and toFloat(item(again + 1.0, [4])) == 2.0
  takeItBack()
  var told = ""
  try: await arrive(again + 5.0)
  except ArrayError as e: told = e.msg
  assert told != ""
  await gpuReady()

proc main() {.async.} =
  await gpuReady()
  await later()
  await aWriteOnTheWay()
  await takenBack()

var finished {.exportc: "narryTest".}: Future[void] = main()
