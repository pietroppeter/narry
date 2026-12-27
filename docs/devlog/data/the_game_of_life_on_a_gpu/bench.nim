## Times one generation of 1024 by 1024 cells, every way, on C: narry on the processor, the loops, and, with the GPU backend in the
## program, narry on the GPU. Prints: where | way | nanoseconds a cell | kernels a generation. measure.sh runs it.
import ../what_does_a_plus_b_times_c_cost/timing
import std/strutils
import narry
import ways, loops
when compiles(bkGpu): import narry/backends/gpu except emptyGpuArray

const side = 1024
const cells = float(side * side)
let first = randomBoard(side, side, 2026)
var next = first
var sink = 0

when not compiles(bkGpu):
  echo "processor | loop | ", r2(nsEach(1, (generation(first, next, side, side); sink += int(next[1]))) / cells), " | 0"
  let right = next
  echo "processor | swift loop | ", r2(nsEach(1, (swiftGeneration(first, next, side, side); sink += int(next[1]))) / cells), " | 0"
  sure next == right

proc board(dtype: DType; backend: Backend): Array =
  var ints: seq[int]
  for c in first: ints.add int(c)
  reshape(asarray(ints, dtype, backend), [side, side])

proc timed(name: string; way: proc (a: Array): Array; start: Array; together: int) =
  ## `together` generations before a number is read, as a program on a GPU would do.
  var kernels = 0
  when compiles(bkGpu):
    let before = gpuCounts().kernels
    discard values(way(way(way(way(start))))[0 .. 0, 0 .. 0])
    kernels = (gpuCounts().kernels - before) div 4
  let ns = nsEach(1, (
    var a = start
    for k in 1 .. together: a = way(a)
    sink += values(a[0 .. 0, 0 .. 0]).shape[0])) / cells / float(together)
  echo (if backend(start) == bkCpu: "processor" else: "GPU"), " | ", name, " | ", ns.formatFloat(ffDecimal, 3), " | ", kernels

proc main() =
  when compiles(bkGpu):
    echo "# ", gpuName()
    gpuPatience(1_000_000)
    gpuStrict(true)
    let (a, together) = (board(dtInt32, bkGpu), 20)
  else:
    let (a, together) = (board(dtUint8, bkCpu), 4)
  timed("rolls", byRolls, a, together)
  timed("slices", bySlices, a, together)
  timed("sums", bySums, a, together)
  when not compiles(bkGpu): timed("sums, int32", bySums, board(dtInt32, bkCpu), together)
  timed("bits", byBits, packed(a), together)
main()
sure sink != 0
