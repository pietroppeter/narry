## Two pieces copied from src/narry/capi.nim as it was on 25 December 2026, when the library was called nimarray (the names here say narry): the lock around a call, and the function for two arrays.

template turn(failure, body: untyped) =
  ## `body`, when no other thread is in the library. Whatever goes wrong gives `failure`.
  acquire turnLock
  try: body
  except Exception as e:
    remember(e.msg)
    result = failure
  # An error is the one object here that could be part of a cycle: the thread's list of those is emptied, since
  # another thread may come next.
  if result == failure: GC_fullCollect()
  endTurn()

proc narry_binary(op: cint; a, b: Handle): Handle {.api.} =
  turn nil: result = give(binary(oneOf[BinaryOp](op, "operation on two arrays"), at a, at b))
