## The guide's first program: two lists of numbers, one line of arithmetic.
import narry

# ---- hello
let prices = asarray([1.5, 0.5, 2.25])
let bought = asarray([3, 10, 2])
echo prices * bought
echo sum(prices * bought)

# ---- facts
echo shape(prices), " ", dtype(prices), " ", backend(prices)
echo ndim(prices), " ", size(prices)

# ---- type
proc centered(x: Array): Array {.raises: ArrayError.} =
  x - mean(x)

let halves: Array = asarray([0.5, 1.0, 1.5])
let small: Array = asarray([1, 2, 6], dtFloat32)
for x in [halves, small]:
  echo centered(x), " ", dtype(x)
