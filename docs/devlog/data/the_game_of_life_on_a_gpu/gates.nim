## A logic gate in the game of life: the board of a figure of the post. A glider gun is the clock, and gliders that come from the
## right, one in each beat or none, are the bits of A and of B. Where two gliders meet at a right angle both are gone.
## `gates_search.nim` looked for the places and the moments, and running this file sends every pair of bits through the gate.
import std/strformat
from ../game_of_life_on_an_array/life import gliderGun

const
  columns* = 84
  rows* = 64
  beat* = 30              ## generations from one glider of the gun to the next
  travel* = 5             ## beats from the moment a bit is sent to the moment its answer is read
  leftward* = [".O.", "O..", "OOO"]          ## a glider that walks down and to the left
  hook = ["OO..", "O.O.", "..O.", "..OO"]   ## an eater: it swallows a glider and mends itself
  hookTurned* = ["..OO", ".O.O", ".O..", "OO.."]
  fromA = 63              ## the column where the gliders of A come in, and of B
  fromB = 79

type
  Stage* = enum
    sClock = "clock", sNot = "not", sAnd = "and"
  Board* = array[rows * columns, uint8]      ## 0 is dead, 1 a cell of the clock, 2 a cell of a bit
  Gate* = object
    stage*: Stage
    cells*: Board
    generation*: int
    sentA*, sentB*: seq[bool]               ## a bit for each beat
    ahead*, aside*: seq[bool]               ## what arrived at the end of the clock's line, and at the end of B's

proc put*(b: var Board; pattern: openArray[string]; row, column: int; what: uint8) =
  for r, line in pattern:
    for c, x in line:
      if x == 'O': b[(row + r) * columns + column + c] = what

proc next*(b: Board): Board =
  ## A generation. A cell that is born takes the colour that most of its three parents have. The edge of the board stays dead.
  for r in 1 ..< rows - 1:
    for c in 1 ..< columns - 1:
      let i = r * columns + c
      var alive, bits = 0
      for j in [i - columns - 1, i - columns, i - columns + 1, i - 1, i + 1, i + columns - 1, i + columns, i + columns + 1]:
        if b[j] != 0: inc alive
        if b[j] == 2: inc bits
      if b[i] != 0: (if alive == 2 or alive == 3: result[i] = b[i])
      elif alive == 3: result[i] = (if bits >= 2: 2'u8 else: 1'u8)

proc glider*(b: Board; row, column: int): bool =
  ## Whether a glider is in the three by three cells whose first is there.
  var alive = 0
  for r in row .. row + 2:
    for c in column .. column + 2:
      if b[r * columns + c] != 0: inc alive
  alive == 5

proc advance*(g: var Gate; a, b: bool) =
  ## One generation. At the start of a beat, A and B send a glider or nothing. At its end, the two ends are read.
  if g.generation mod beat == 0:
    let (a, b) = (a and g.stage != sClock, b and g.stage == sAnd)
    g.sentA.add a
    g.sentB.add b
    if a: g.cells.put(leftward, 1, fromA, 2)
    if b: g.cells.put(leftward, 1, fromB, 2)
  g.cells = next(g.cells)
  inc g.generation
  if g.generation mod beat == 0:
    g.ahead.add g.cells.glider(48, 61)
    g.aside.add g.cells.glider(46, 34)

proc newGate*(stage: Stage): Gate =
  ## The gun, an eater at the end of each line, and time enough for the clock's line to fill.
  result.stage = stage
  result.cells.put(gliderGun, 1, 1, 1)
  result.cells.put(hook, 58, 72, 1)
  if stage == sAnd: result.cells.put(hookTurned, 58, 21, 2)
  for k in 1 .. 20 * beat: result.cells = next(result.cells)

proc answers*(g: Gate): int = max(g.ahead.len - travel, 0)   ## How many of the bits sent have their answer.

proc drawing*(g: Gate): string =
  ## The board as SVG, four units for a cell.
  proc path(what: uint8): string =
    for r in 0 ..< rows:
      for c in 0 ..< columns:
        if g.cells[r * columns + c] == what: result.add &"M{c * 4} {r * 4}h3.6v3.6h-3.6z"
  proc word(x, y: int; anchor, text: string): string = &"<text class=\"mark\" x=\"{x}\" y=\"{y}\" text-anchor=\"{anchor}\">{text}</text>"
  result = &"<svg class=\"arr\" xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 {columns * 4} {rows * 4 + 16}\" width=\"{columns * 4}\" role=\"img\" aria-label=\"A glider gun and the streams that cross its gliders\">"
  result.add &"<path d=\"{path(1)}\" fill=\"var(--primary)\"/><path d=\"{path(2)}\" fill=\"var(--secondary)\"/>"
  result.add word(4, 58, "start", "the clock")
  if g.stage != sClock: result.add word(fromA * 4 - 8, 14, "end", "A")
  if g.stage == sAnd:
    result.add word(fromB * 4 - 8, 14, "end", "B")
    result.add word(92, rows * 4 + 11, "middle", "A and B")
  result.add word(columns * 4 - 4, rows * 4 + 11, "end", (case g.stage
    of sClock: "1, 1, 1, 1..."
    of sNot: "not A"
    of sAnd: "neither A nor B"))
  result.add "</svg>"

when isMainModule:
  var g = newGate(sAnd)
  let quiet = g.cells
  var x = 2026
  const sent = 1000
  for k in 0 ..< sent + 2 * travel:
    x = (x * 75) mod 65537
    let (a, b) = (k < sent and x mod 4 >= 2, k < sent and x mod 2 == 1)
    for q in 1 .. beat: g.advance(a, b)
  var seen: array[2, array[2, int]]
  for k in 0 ..< sent:
    let (a, b) = (g.sentA[k], g.sentB[k])
    inc seen[int(a)][int(b)]
    doAssert g.aside[k + travel] == (a and b)
    doAssert g.ahead[k + travel] == not (a or b)
  doAssert g.cells == quiet, "something was left on the board"
  echo &"{sent} pairs of bits sent (00: {seen[0][0]}, 01: {seen[0][1]}, 10: {seen[1][0]}, 11: {seen[1][1]}): every answer is right, and nothing is left on the board"
