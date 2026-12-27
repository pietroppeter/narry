## A second type of error that inherits from the first, on Nim 2, in JavaScript and on Nimony: a procedure names only the first, and a program can catch
## the second by its name. nim r two_errors.nim, nim js -d:nodejs -r two_errors.nim, nimony c -r two_errors.nim
when defined(nimony):
  import std/syncio
  type
    ArrayError = ref object of Exception
    NoAnswerError = ref object of ArrayError
  proc noInverse(): NoAnswerError = NoAnswerError(msg: "no inverse")
  proc wrongShape(): ArrayError = ArrayError(msg: "a wrong shape")
else:
  type
    ArrayError = object of CatchableError
    NoAnswerError = object of ArrayError
  proc noInverse(): ref NoAnswerError = (ref NoAnswerError)(msg: "no inverse")
  proc wrongShape(): ref ArrayError = (ref ArrayError)(msg: "a wrong shape")

proc inv(k: int): int {.raises: ArrayError.} =
  if k == 0: raise noInverse()
  if k == 1: raise wrongShape()
  result = k

proc careful(k: int): int {.raises: ArrayError.} =
  try: result = inv(k)
  except NoAnswerError: result = -1        # the other error goes on by itself

try:
  echo careful(2)
  echo careful(0)
  echo careful(1)
except ArrayError as e: echo "seen: ", e.msg
try: echo inv(0)
except ArrayError as e: echo "caught as the first: ", e.msg
