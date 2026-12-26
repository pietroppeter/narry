## Checks every way of ways.nim against the loop of loops.nim: 60 generations of a random board without edges, on every backend
## of the program. targets.sh runs it on the three targets, and once more with the GPU backend.
when defined(nimony): import std/syncio
import narry
import ways, loops

proc board(cells: Bytes; rows, columns: int; dtype: DType; backend: Backend): Array {.raises: ArrayError.} =
  var ints: seq[int] = @[]
  for c in cells: ints.add int(c)
  reshape(asarray(ints, dtype, backend), [rows, columns])

proc main() {.raises: ArrayError.} =
  const (rows, columns, generations) = (40, 96, 60)
  var asked = 0
  for backend in Backend:
    let dtype = (if backend == bkCpu: dtUint8 else: dtInt32)       # a GPU has no numbers of 8 bits
    var cells = randomBoard(rows, columns, 2026)
    var next = cells
    var a = board(cells, rows, columns, dtype, backend)
    var words = packed(a)
    for k in 1 .. generations:
      generation(cells, next, rows, columns)
      cells = next
      let want = board(cells, rows, columns, dtype, backend)
      let (rolls, slices, sums) = (byRolls(a), bySlices(a), bySums(a))
      words = byBits(words)
      if not toBool(all((rolls == want) and (slices == want) and (sums == want) and (unpacked(words, a) == want))):
        fail("generation " & $k & " is another board")
      a = asarray(values(sums), backend)                            # numbers again, so that a backend that records starts anew
      words = asarray(values(words), backend)
      inc asked
  echo "every way gives the board of the loop: ", asked, " generations of ", rows, " by ", columns, " cells, on ", ord(high(Backend)) + 1, " backends"

try: main()
except ArrayError as e: echo "ERROR ", e.msg
