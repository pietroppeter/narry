## Looks for places and moments where the gliders of A and B make a gate with the clock of `gates.nim`: every answer right, for 50
## pairs of bits chosen by chance, and nothing left on the board. It takes a minute or two, and printed gates_search.txt:
##   sh tools/gpu.sh c -r -d:danger docs/devlog/data/the_game_of_life_on_a_gpu/gates_search.nim
import std/[random, strformat]
import gates

const
  sent = 50
  flush = 10               ## empty beats at the end

let clock = newGate(sNot).cells

proc whereIs(row, column, moment: int): (int, int) =
  ## The corner of a glider's square at the end of a beat, six beats after the start of its own.
  let steps = (6 * beat - moment) div 4      # a glider walks a cell in four generations
  (row + steps, column - steps)

proc rightAlways(a, momentA, b, momentB: int): bool =
  ## Sends the bits, with a glider of A at column `a` in generation `momentA` of a beat, and the same for B.
  var board = clock
  board.put(hookTurned, 58, 21 + b - 79, 2)
  let quiet = board
  var chance = initRand(7)
  var bits: seq[(bool, bool)]
  var ahead, aside: seq[bool]
  let (row, column) = whereIs(1, b, momentB)
  for k in 0 ..< sent + flush:
    bits.add (if k < sent: (chance.rand(1) == 1, chance.rand(1) == 1) else: (false, false))
    for q in 0 ..< beat:
      if q == momentA and bits[k][0]: board.put(leftward, 1, a, 2)
      if q == momentB and bits[k][1]: board.put(leftward, 1, b, 2)
      board = next(board)
    ahead.add board.glider(48, 61)
    # a glider that is between two shapes may lie a cell further
    aside.add board.glider(row, column) or board.glider(row + 1, column) or board.glider(row, column - 1) or board.glider(row + 1, column - 1)
    if k >= travel and aside[k] != (bits[k - travel][0] and bits[k - travel][1]): return false      # most ways end here
  for i in 0 ..< board.len:
    if (board[i] == 0) != (quiet[i] == 0): return false
  proc after(late: int; answers: seq[bool]; want: proc (a, b: bool): bool): bool =
    for k in 0 ..< sent:
      if answers[k + late] != want(bits[k][0], bits[k][1]): return false
    true
  after(travel, ahead, proc (a, b: bool): bool = not (a or b)) or after(travel + 1, ahead, proc (a, b: bool): bool = not (a or b))

var tried, good = 0
for a in countup(57, 65, 2):
  for b in [77, 79]:
    for momentA in 0 ..< beat:
      for momentB in 0 ..< beat:
        inc tried
        if rightAlways(a, momentA, b, momentB):
          inc good
          if momentA == momentB: echo &"A at column {a}, B at column {b}, both at generation {momentA} of the beat"
echo &"{good} of {tried} ways to send A and B are right every time"
