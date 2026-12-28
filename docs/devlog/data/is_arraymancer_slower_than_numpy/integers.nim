## The product of two tables of 1500 by 1500 whole numbers (`int64`), as on Arraymancer's page on speed, with Arraymancer alone. It calls
## `gemm_strided`, the product itself: `a * b` for whole numbers does not compile with Nim 2.4 (see the post).
## Prints the line of claims.nim.
import std/[monotimes, algorithm]
import arraymancer/laser/primitives/matrix_multiplication/gemm
import seeded

const n = 1500
let a = whole(100, n * n, 1)
let b = whole(100, n * n, 2)
var c = newSeq[int](n * n)
var times: seq[float]
for again in 1 .. 4:
  let start = getMonoTime()
  gemm_strided(n, n, n, 1, unsafeAddr a[0], n, 1, unsafeAddr b[0], n, 1, 0, addr c[0], n, 1)
  times.add float(ticks(getMonoTime()) - ticks(start)) / 1e6
echo "integers | ", min(times), " | ", sorted(times)[2], " | ", times.len, " | ", c[7 * n + 7]
