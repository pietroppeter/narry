## The start of the program that tools/guide.nim wrote for its check on 24 December 2026.

when defined(nimony):
  import std/syncio
import narry
import narry/draw
include narry/compat/canfail

proc announce(name: string) =
  echo "#### ", name

proc guide_brackets() {.canFail.} =
  let table = reshape(arange(12), @[3, 4])
  announce("brackets/one")
  echo table[1]
  echo table[1, 2]
  echo table[^1, ^1]
  announce("brackets/ranges")
  echo table[0 .. 1]
  echo table[0 ..< 2]
  echo table[1 .. ^1, 1 .. 2]
  announce("brackets/whole")
  echo table[_, 0]
  echo table[_, 0 .. ^1 | 2]
  echo table[^1 .. 0 | -1, 0]
  announce("brackets/newaxis")
  echo shape(table[_, 0])
  echo shape(table[_, 0][_, newaxis])
  announce("brackets/outside")
  echo fails(table[-1])
  echo fails(table[0 .. 3])
  announce("brackets/write")
  let board = zeros(@[3, 4], dtInt64)
  board[0] = arange(4)
  board[1 .. 2, ^1] = 7
  board[2, 0] += 100
  echo board
