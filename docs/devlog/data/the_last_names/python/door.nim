## The door of the post *The plan for the complete library*, with what was missing then: a tolerance for each table, and which kind an error is.
## `everywhere.sh` puts this file in front of that post's door, which it calls third_door.nim.
import std/json
import third_door except call
export third_door except call

var noAnswer* {.threadvar.}: bool     # whether the last failure was one of the numbers, and not of the call

proc call*(name: string; xs: seq[Array]; p: JsonNode): Answer =
  noAnswer = false
  try:
    if xs.len == 2 and name == "pinv": result = @[pinv(xs[0], xs[1])]
    elif xs.len == 2 and name == "matrix_rank": result = @[matrixRank(xs[0], xs[1])]
    else: result = third_door.call(name, xs, p)
  except ArrayError as e:
    noAnswer = e.kind == aeNoAnswer
    raise
