## The Arraymancer backend (`src/narry/backends/arraymancer.nim`), beside the suite: an array and a tensor on the
## same numbers, both ways, and an array the program made with Arraymancer. `nim.cfg` here has the flags.
import std/math
import narry
import narry/backends/arraymancer
import arraymancer/tensor
include narry/compat/canfail

template fails(expression: untyped): bool =
  var stopped = false
  try: discard expression
  except ArrayError: stopped = true
  stopped

# a tensor becomes an array, and back, without a copy
var t = [[1.0, 2.0, 3.0], [4.0, 5.0, 6.0]].toTensor()
let a = asarray(fromTensor(t))
doAssert a.backend == bkArraymancer and a.dtype == dtFloat64 and a.shape == @[2, 3]
t[1, 2] = 60.0
doAssert toFloat(a[1, 2]) == 60.0
a[0, 0] = 10.0
doAssert t[0, 0] == 10.0
let back = asTensor(own(a, ArraymancerArray), float64)
doAssert back.get_data_ptr == t.get_data_ptr
doAssert fails(asTensor(own(a, ArraymancerArray), int64))

# a view on either side is a view on the other
let turned = asTensor(own(a.T, ArraymancerArray), float64)
doAssert turned.shape[0] == 3 and turned[2, 1] == 60.0
doAssert turned.get_data_ptr == t.get_data_ptr

# the same function on both backends, with the same bits
proc spread(x: Array): Array {.canFail.} =
  let centered = x - mean(x, axis = 0, keepdims = true)
  sqrt(mean(centered ^ 2, axis = 0)) + exp(-abs(centered)).sum(axis = 0)

let ours = asarray(@[1.5, -2.0, 3.25, 0.1, 5.0, 6.5], backend = bkCpu).reshape(@[3, 2])
doAssert $spread(ours) == $spread(ours.to(bkArraymancer))

# the product: views, a stack of matrices, a vector, a dtype that goes another way
proc products(m: Array): string {.canFail.} =
  let turned = m.mT
  let first = m[0, _, _]
  $(m ∙ turned) & $(turned[_, 1 .. 2, _] ∙ m) & $(first ∙ first[1, _]) & $(first[1, _] ∙ first[1, _])

for dtype in [dtFloat32, dtFloat64, dtInt64]:
  let m = arange(24.0).reshape(@[2, 3, 4]).astype(dtype)
  doAssert products(m) == products(m.to(bkArraymancer))

# large enough for Arraymancer's own product, on a stack of matrices and on views of every kind
for dtype in [dtFloat32, dtFloat64]:
  let m = (arange(4000.0) % 7.0).reshape(@[2, 40, 50]).astype(dtype)
  let there = m.to(bkArraymancer)
  doAssert $sum(m ∙ m.mT, axis = 2) == $sum(there ∙ there.mT, axis = 2)
  doAssert $sum(m[0, _, _].T ∙ m, axis = 2) == $sum(there[0, _, _].T ∙ there, axis = 2)
  let (part, same) = (flip(m)[_, 0 .. 39 | 1, 0 .. 49 | 2], flip(there)[_, 0 .. 39 | 1, 0 .. 49 | 2])
  doAssert $sum(part ∙ part.mT, axis = 2) == $sum(same ∙ same.mT, axis = 2)

# what the CPU backend works out becomes a tensor where it lies, and lies where Arraymancer's loops want it
for n in [1, 3, 1000]:
  let sorted = asTensor(own(sort(flip(arange(float(n)).to(bkArraymancer))), ArraymancerArray), float64)
  doAssert cast[int](sorted.get_data_ptr) mod 64 == 0
  doAssert sorted[n - 1] == float(n - 1)

# an answer that the CPU backend gives on the memory it was lent is a copy: a write into it does not reach the array
block:
  let x = arange(6.0).to(bkArraymancer)
  var y = astype(x, dtFloat64)
  y += 1.0
  var z = repeat(x, 1)
  z += 1.0
  doAssert toFloat(sum(x)) == 15.0 and toFloat(sum(y)) == 21.0 and toFloat(sum(z)) == 21.0

# a row and a column beside a table, new and in place, and in place over part of a table from the table itself
for dtype in [dtFloat32, dtFloat64, dtInt64]:
  proc beside(t: Array): string {.canFail.} =
    let row = t[1, _]
    let column = t[_, 2 .. 2]
    var inPlace = copy(t)
    inPlace += row
    inPlace *= column
    inPlace[_, 0] += inPlace[_, 1]
    inPlace[1 .. _, _] -= inPlace[0 .. ^2, _]
    $(t - row) & $(column * t) & $(t < row) & $(t.T + t[_, 0]) & $inPlace
  let t = arange(12.0).reshape(@[4, 3]).astype(dtype)
  doAssert beside(t) == beside(t.to(bkArraymancer))

# writes at positions, from the array itself too
proc placed(t: Array): string {.canFail.} =
  var a = copy(t)
  let places = asarray(@[2, 0], dtInt64, backend(t))
  a[places] = a[0 .. 1]
  a[places] += 1.0
  $a
doAssert placed(arange(4.0)) == placed(arange(4.0).to(bkArraymancer))

echo "ok: the Arraymancer backend"
