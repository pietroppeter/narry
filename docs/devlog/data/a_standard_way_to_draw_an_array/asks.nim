## The program of plain.nim, which also asks for the memory, the strides and the start of the array, and draws nothing. Compiled
## as sizes.sh compiles the other two, it says how much of what a drawing adds is not the drawing code (asks.json).
when defined(nimony):
  import std/syncio
import narry
include narry/compat/canfail

proc main() {.canFail.} =
  let a = reshape(asarray(@[1, 2, 3, 4, 5, 6]), @[2, 3])
  echo $matrixTranspose(a)
  let m = memory(matrixTranspose(a))
  echo m, strides(a), offset(a)

try: main()
except ArrayError as e: echo e.msg
