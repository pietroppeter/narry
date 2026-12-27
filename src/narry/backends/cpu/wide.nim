## Internal: the matrix product of two tables in blocks, with a kernel as wide as the processor's registers. On C with
## gcc or clang, for Nim 2 and Nimony, on a processor of 64 bits of Intel's or AMD's, and on Apple's; everything else
## keeps the loops of `product.nim`.
##
## The way is Goto's, as BLIS and Mamy Ratsimbazafy's Laser tell it (the posts A matrix product that fits the cache and
## A product as wide as the processor): the steps of `k` go a block at a time, a block of each table is copied in the
## order in which it will be read, and a small kernel makes a tile of the answer at a time, which stays in the
## processor's registers for all the steps of the block. The kernels are in `kernels.c`. A register holds four `float64`
## on a processor with AVX2 and eight on one with AVX-512, and the program asks the processor it runs on which it has.
## Apple's has registers of two, and more of them.
##
## Every item of the answer still takes its products from the first to the last, each one rounded and each sum rounded,
## so the bits are the ones of the other loops.
import ../../plain
import ../../compat/rows

{.compile("kernels.c", "-O3 -ffp-contract=off").}

type Tile[T] = proc (steps: int; x, y, z: ptr T; down: int) {.cdecl.}

proc tileFour(steps: int; x, y, z: ptr float64; down: int) {.importc: "narryTileFour", cdecl.}
proc tileEight(steps: int; x, y, z: ptr float64; down: int) {.importc: "narryTileEight", cdecl.}
proc tileFour32(steps: int; x, y, z: ptr float32; down: int) {.importc: "narryTileFour32", cdecl.}
proc tileEight32(steps: int; x, y, z: ptr float32; down: int) {.importc: "narryTileEight32", cdecl.}

proc wideLanes*(): int {.importc: "narryLanes", cdecl.}
  ## The width the product works at: 8, 4 or 0 (the loops of `product.nim`).

proc setWideLanes*(wanted: int) {.importc: "narrySetLanes", cdecl.}
  ## Narrows the product, for a test or a measurement: 8, 4 or 0. Never wider than the processor is.

const
  deep = 256     ## how many steps of `k` go in a block
  high = 96      ## how many rows of the left table go in a block: a multiple of both heights of a tile
  tallFour = 6   ## rows of a tile: twelve registers of the sixteen there are hold it
  tallEight = 12 ## and twenty-four of the thirty-two

when not defined(nimony):
  {.push checks: off.}

proc blocks[T: Plain](tile: Tile[T]; tall, wide: int; none: T; n, k, m: int; x: Row[T]; xAt, xr, xc: int; y: Row[T];
                      yAt, yr, yc: int; z: Row[T]; zAt: int) =
  ## The whole product around a kernel: `x` is `n` by `k` from `xAt`, with `xr` to its next row and `xc` to its next
  ## column, `y` is `k` by `m` likewise, and the answer lies row after row from `zAt`.
  for at in 0 ..< n * m: z[zAt + at] = none
  var left = unwritten[T]((min(high, n) + tall) * min(deep, k))
  var right = unwritten[T]((m + wide) * min(deep, k))
  var spare = unwritten[T](tall * wide)
  let xs = rowToWrite(left)
  let ys = rowToWrite(right)
  let edge = rowToWrite(spare)
  var i = 0
  while i < k:                                              # a block of steps
    let steps = min(deep, k - i)
    var to = 0
    var c = 0
    while c < m:                                            # the right table, in slices of `wide` columns
      let full = c + wide <= m
      for s in 0 ..< steps:
        let at = yAt + (i + s) * yr + c * yc
        if full:
          for q in 0 ..< wide: ys[to + q] = y[at + q * yc]
        else:
          for q in 0 ..< wide: ys[to + q] = (if c + q < m: y[at + q * yc] else: none)
        to = to + wide
      c = c + wide
    var r = 0
    while r < n:                                            # a block of rows of the left table
      let rows = min(high, n - r)
      to = 0
      var q = 0
      while q < rows:                                       # in slices of `tall` rows
        let full = q + tall <= rows
        for s in 0 ..< steps:
          let at = xAt + (r + q) * xr + (i + s) * xc
          if full:
            for a in 0 ..< tall: xs[to + a] = x[at + a * xr]
          else:
            for a in 0 ..< tall: xs[to + a] = (if q + a < rows: x[at + a * xr] else: none)
          to = to + tall
        q = q + tall
      c = 0
      while c < m:                                          # a slice of the right table
        q = 0
        while q < rows:                                     # a slice of the left one: a tile of the answer
          let at = zAt + (r + q) * m + c
          if q + tall <= rows and c + wide <= m:
            tile(steps, addr xs[q * steps], addr ys[c * steps], addr z[at], m)
          else:
            # a tile that hangs over the edge is made aside, and the part inside is copied
            for a in 0 ..< min(tall, rows - q):
              for b in 0 ..< min(wide, m - c): edge[a * wide + b] = z[at + a * m + b]
            tile(steps, addr xs[q * steps], addr ys[c * steps], addr edge[0], wide)
            for a in 0 ..< min(tall, rows - q):
              for b in 0 ..< min(wide, m - c): z[at + a * m + b] = edge[a * wide + b]
          q = q + tall
        c = c + wide
      r = r + high
    i = i + deep

when not defined(nimony):
  {.pop.}

proc wideTall*(): int {.inline.} = (if wideLanes() == 0: high(int) else: 2 * tallFour)
  ## The fewest rows the left table must have for the product to go in blocks: two tiles. With fewer, copying the
  ## right table costs more than the kernel gains.

proc wideProduct*(n, k, m: int; x: Row[float64]; xAt, xr, xc: int; y: Row[float64]; yAt, yr, yc: int;
                  z: Row[float64]; zAt: int) =
  ## The product of two tables of `float64`, at the width of `wideLanes`, which is not 0. A small
  ## answer takes the narrower kernel, whose tile is half as tall and half as wide: fewer of its tiles hang over the edge.
  if wideLanes() == 8 and n >= 4 * tallEight and m >= tallEight: blocks(tileEight, tallEight, 16, 0.0, n, k, m, x, xAt, xr, xc, y, yAt, yr, yc, z, zAt)
  else: blocks(tileFour, tallFour, 8, 0.0, n, k, m, x, xAt, xr, xc, y, yAt, yr, yc, z, zAt)

proc wideProduct*(n, k, m: int; x: Row[float32]; xAt, xr, xc: int; y: Row[float32]; yAt, yr, yc: int;
                  z: Row[float32]; zAt: int) =
  ## The same for `float32`, whose registers hold twice as many: a tile is twice as wide, and the widest kernel
  ## pays from a wider answer on (measured).
  if wideLanes() == 8 and n >= 4 * tallEight and m >= 192: blocks(tileEight32, tallEight, 32, 0'f32, n, k, m, x, xAt, xr, xc, y, yAt, yr, yc, z, zAt)
  else: blocks(tileFour32, tallFour, 16, 0'f32, n, k, m, x, xAt, xr, xc, y, yAt, yr, yc, z, zAt)
