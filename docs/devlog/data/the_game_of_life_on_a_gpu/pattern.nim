## Reads a pattern of the game of life from the text that programs exchange, RLE, into a board with 32 cells in a number.
import std/[bitops, strutils]

const
  side* = 2048
  wide* = side div 32          ## numbers in a row
  step* = 11040                ## generations in one step of Paul Rendell's Turing machine

proc pattern*(text: string): seq[uint32] =
  ## The pattern on a board of `side` by `side` cells. The first cell of a number is its lowest bit.
  result = newSeq[uint32](side * wide)
  let (top, left) = (200, 167)
  var r, c, n = 0
  for line in text.splitLines:
    if line.startsWith("#") or line.startsWith("x"): continue
    for x in line:
      case x
      of '0' .. '9':
        n = 10 * n + ord(x) - ord('0')
        continue
      of 'b': c += max(n, 1)
      of 'o':
        for k in 1 .. max(n, 1):
          let at = left + c
          let i = (top + r) * wide + at div 32
          result[i] = result[i] or (1'u32 shl (at mod 32))
          inc c
      of '$':
        r += max(n, 1)
        c = 0
      of '!': return
      else: discard
      n = 0

proc alive*(board: seq[uint32]): int =
  for x in board: result += countSetBits(x)
