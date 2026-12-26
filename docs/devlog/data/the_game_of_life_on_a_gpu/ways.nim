## One generation of the Game of Life on a world without edges, written five ways with narry: with rolls, with slices of a board
## that has a border, with sums of three, and with 32 cells in each number. The fifth is not an array: two loops by hand.
## Every way gives the same board. Compiles on Nim 2, with `nim js` and on Nimony.
import narry

proc rule*(board, nine: Array): Array {.raises: ArrayError.} =
  ## Who is alive next. `nine` counts the cells alive in the square of nine around each cell, the cell itself included.
  astype((nine == 3) or ((board == 1) and (nine == 4)), dtype(board))

proc byRolls*(board: Array): Array {.raises: ArrayError.} =
  ## The whole board, moved by one step in each of the eight directions.
  let up = roll(board, 1, axis = 0)
  let down = roll(board, -1, axis = 0)
  let nine = board + up + down +
    roll(board, 1, axis = 1) + roll(board, -1, axis = 1) +
    roll(up, 1, axis = 1) + roll(up, -1, axis = 1) +
    roll(down, 1, axis = 1) + roll(down, -1, axis = 1)
  rule(board, nine)

proc bordered*(board: Array): Array {.raises: ArrayError.} =
  ## The board with one more row and column on each side, copied from the opposite edge.
  let tall = concat([board[^1 .. ^1, _], board, board[0 .. 0, _]], axis = 0)
  concat([tall[_, ^1 .. ^1], tall, tall[_, 0 .. 0]], axis = 1)

proc bySlices*(board: Array): Array {.raises: ArrayError.} =
  ## Nine views of a board with a border, added.
  let b = bordered(board)
  let nine = b[0 .. ^3, 0 .. ^3] + b[0 .. ^3, 1 .. ^2] + b[0 .. ^3, 2 .. ^1] +
             b[1 .. ^2, 0 .. ^3] + board + b[1 .. ^2, 2 .. ^1] +
             b[2 .. ^1, 0 .. ^3] + b[2 .. ^1, 1 .. ^2] + b[2 .. ^1, 2 .. ^1]
  rule(board, nine)

proc bySums*(board: Array): Array {.raises: ArrayError.} =
  ## Three neighbours in a row first, then three of those sums in a column: four additions in place of eight.
  let b = bordered(board)
  let three = b[_, 0 .. ^3] + b[_, 1 .. ^2] + b[_, 2 .. ^1]
  rule(board, three[0 .. ^3, _] + three[1 .. ^2, _] + three[2 .. ^1, _])

# ---- 32 cells in one number

proc alive*[T](cell, a0, a1, b0, b1, c0, c1: T): T =
  ## The rule for 32 cells at once, on bits. The counts of three rows come in as two bits each: `a0` is worth 1 and `a1` worth 2.
  mixin `xor`, `and`, `or`, `not`
  let ones = a0 xor b0 xor c0                                  # the count is odd
  let carry = (a0 and b0) or (c0 and (a0 xor b0))              # one more 2
  let ab = a1 xor b1
  let cd = c1 xor carry
  let twos = ab xor cd                                         # an odd number of twos
  let fours = (a1 and b1) xor (c1 and carry) xor (ab and cd)
  (ones and twos and not fours) or (cell and fours and not (ones or twos))     # three, or four with the cell itself

proc packed*(board: Array): Array {.raises: ArrayError.} =
  ## 32 neighbours of a row in one uint32, the first in the lowest bit.
  let bits = reshape(astype(board, dtUint32), [shape(board)[0], shape(board)[1] div 32, 32])
  sum(bits shl arange(32, dtype = dtUint32, backend = backend(board)), axis = 2, dtype = dtUint32)

proc unpacked*(words: Array; like: Array): Array {.raises: ArrayError.} =
  let bits = (expandDims(words, axis = 2) shr arange(32, dtype = dtUint32, backend = backend(words))) and 1
  astype(reshape(bits, shape(like)), dtype(like))

proc byBits*(words: Array): Array {.raises: ArrayError.} =
  ## A generation of a packed board.
  let left = (words shl 1) or (roll(words, 1, axis = 1) shr 31)
  let right = (words shr 1) or (roll(words, -1, axis = 1) shl 31)
  let b0 = left xor words xor right
  let b1 = (left and words) or (right and (left xor words))
  alive(words, roll(b0, 1, axis = 0), roll(b1, 1, axis = 0), b0, b1, roll(b0, -1, axis = 0), roll(b1, -1, axis = 0))
