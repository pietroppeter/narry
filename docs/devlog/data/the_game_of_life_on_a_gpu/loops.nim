## The Game of Life by hand, on one row of memory: a loop over cells of a byte, and the same with 32 cells in a number.
type Bytes* = seq[uint8]

proc generation*(board: Bytes; next: var Bytes; rows, columns: int) =
  ## The next generation of a world without edges. For each row, three rows are read and one is written.
  for r in 0 ..< rows:
    let up = (if r == 0: rows - 1 else: r - 1) * columns
    let here = r * columns
    let down = (if r == rows - 1: 0 else: r + 1) * columns
    template cell(c, before, after: int) =
      let nine = board[up + before] + board[up + c] + board[up + after] +
                 board[here + before] + board[here + c] + board[here + after] +
                 board[down + before] + board[down + c] + board[down + after]
      next[here + c] = uint8(nine == 3) or (board[here + c] and uint8(nine == 4))
    cell(0, columns - 1, 1)
    for c in 1 ..< columns - 1: cell(c, c - 1, c + 1)
    cell(columns - 1, columns - 2, 0)

proc randomBoard*(rows, columns, seed: int): Bytes =
  ## About three cells in ten alive, the same on every target.
  result = @[]
  var x = seed
  for i in 0 ..< rows * columns:
    x = (x * 75) mod 65537
    result.add(if x mod 10 < 3: 1'u8 else: 0'u8)

when not defined(js) and not defined(nimony):
  type Row = ptr UncheckedArray[uint8]

  proc middle(up, here, down, next {.noalias.}: Row; columns: int) =
    ## A row, but for its two ends. The rows come in as plain addresses that do not overlap, so the C compiler does many cells at a time.
    for c in 1 ..< columns - 1:
      let nine = up[c - 1] + up[c] + up[c + 1] + here[c - 1] + here[c] + here[c + 1] + down[c - 1] + down[c] + down[c + 1]
      next[c] = uint8(nine == 3) or (here[c] and uint8(nine == 4))

  proc swiftGeneration*(board: Bytes; next: var Bytes; rows, columns: int) =
    ## The same board as `generation`, a row at a time.
    for r in 0 ..< rows:
      let (up, here, down) = ((r + rows - 1) mod rows * columns, r * columns, (r + 1) mod rows * columns)
      template address(at: int): Row = cast[Row](unsafeAddr board[at])
      middle(address(up), address(here), address(down), cast[Row](addr next[here]), columns)
      for (c, before, after) in [(0, columns - 1, 1), (columns - 1, columns - 2, 0)]:
        let nine = board[up + before] + board[up + c] + board[up + after] + board[here + before] + board[here + c] +
                   board[here + after] + board[down + before] + board[down + c] + board[down + after]
        next[here + c] = uint8(nine == 3) or (board[here + c] and uint8(nine == 4))
