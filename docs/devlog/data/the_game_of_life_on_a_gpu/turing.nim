## Runs Paul Rendell's Turing machine, a pattern of the game of life from 2000, with the programs of this post: how long is one step
## of the machine, which is 11,040 generations? The pattern is not kept here: turing.sh fetches it, and gives its file to this program.
## A board of 2,048 by 2,048 cells leaves a margin around it. Prints: who | ms a step of the machine | cells alive after it.
import std/[monotimes, times, strutils, os]
import narry
import ways, pattern
when compiles(bkGpu): import narry/backends/gpu except emptyGpuArray

type Row = ptr UncheckedArray[uint32]

template three(before, x, after: uint32): (uint32, uint32) =
  ## 32 cells with their left and right neighbours, counted.
  let left = (x shl 1) or (before shr 31)
  let right = (x shr 1) or (after shl 31)
  (left xor x xor right, (left and x) or (right and (left xor x)))

proc middle(up, here, down, next {.noalias.}: Row) =
  ## The arithmetic of bits.wgsl on a row. The compiler does several numbers at a time, but for the two at the ends.
  template cell(c, before, after: int) =
    let (a0, a1) = three(up[before], up[c], up[after])
    let (b0, b1) = three(here[before], here[c], here[after])
    let (c0, c1) = three(down[before], down[c], down[after])
    let ones = a0 xor b0 xor c0
    let carry = (a0 and b0) or (c0 and (a0 xor b0))
    let ab = a1 xor b1
    let cd = c1 xor carry
    let twos = ab xor cd
    let fours = (a1 and b1) xor (c1 and carry) xor (ab and cd)
    next[c] = (ones and twos and not fours) or (here[c] and fours and not (ones or twos))
  cell(0, wide - 1, 1)
  for c in 1 ..< wide - 1: cell(c, c - 1, c + 1)
  cell(wide - 1, wide - 2, 0)

proc generation(board: seq[uint32]; next: var seq[uint32]) =
  for r in 0 ..< side:
    template address(at: int): Row = cast[Row](unsafeAddr board[(at + side) mod side * wide])
    middle(address(r - 1), address(r), address(r + 1), cast[Row](addr next[r * wide]))

template timed(name: string; body: untyped) =
  let t = getMonoTime()
  let living = body
  echo name, " | ", formatFloat(float((getMonoTime() - t).inMicroseconds) / 1000.0, ffDecimal, 0), " | ", living

proc main() =
  let first = pattern(readFile(paramStr(1)))
  var ints: seq[int]
  for x in first: ints.add int(x)
  proc play(a: Array): int =
    var a = a
    for k in 1 .. step:
      a = byBits(a)
      if k mod 40 == 0: discard values(a[0 .. 0, 0 .. 0])
    var words: seq[uint32]
    for x in toInts(a): words.add uint32(x)
    alive(words)
  when compiles(bkGpu):
    gpuPatience(1_000_000)
    gpuStrict(true)
    let a = reshape(asarray(ints, dtUint32, bkGpu), [side, wide])
    discard values(byBits(a)[0 .. 0, 0 .. 0])
    timed("narry on the GPU, 32 cells in a number"): play(a)
  else:
    echo "at the start | 0 | ", alive(first)
    var board = first
    var next = newSeq[uint32](first.len)
    timed("a tuned loop on one core, 32 cells in a number"):
      for k in 1 .. step:
        generation(board, next)
        swap(board, next)
      alive(board)
    timed("narry on the processor, 32 cells in a number"): play(reshape(asarray(ints, dtUint32), [side, wide]))
main()
