## The C interface of the Python package: a few functions around the door (`door.nim`). Python calls them with ctypes (`python/src/narry/_library.py`).
## Nothing here names Python, and nothing of Python is needed to build it.
##
## - **No failure leaves as an exception.** The answer is -1, or -2 when the call was right and the numbers have no answer, and `na_error` has the message.
## - **One call at a time.** narry counts who holds an array without a lock of its own, so two threads must not be inside at once. A thread that is inside may
##   come in again: giving an array back can tell another library so, and that library may give back an array of narry's.
## - **A parcel comes back at any moment**, from any thread, and the thread that brings it may hold Python's lock. It never waits: it leaves the parcel on a list, and
##   whoever is inside opens it on the way out. Waiting could last for ever, when the one inside is waiting for Python's lock.
import std/[atomics, json, rlocks]
import door

var lastError {.threadvar.}: array[2048, char]     # no string: a thread that Nim did not start would never free it

proc remember(msg: string) =
  let n = min(msg.len, lastError.len - 1)
  for k in 0 ..< n: lastError[k] = msg[k]
  lastError[n] = '\0'

type Lent = object
  ## A parcel that somebody else holds. What they get is the first or the second field.
  parcel: DLParcel
  old: DLOldParcel
  inside: ptr DLParcel       # narry's own, which holds the array
  next: ptr Lent

var turnLock: RLock
initRLock turnLock
var returned: Atomic[ptr Lent]      # the parcels that came back and are not opened yet

proc openReturned() =
  ## Lets go of the arrays of the parcels that came back. Only for the thread whose turn it is.
  var lent = returned.exchange(nil)
  while lent != nil:
    let next = lent.next
    lent.inside.deleter(lent.inside)
    deallocShared(lent)
    lent = next

proc endTurn() =
  ## A parcel can come back between the last look at the list and the moment the next thread may enter, so the list is looked at again after it.
  while true:
    openReturned()
    release turnLock
    if returned.load == nil or not tryAcquire(turnLock): return

proc comesBack(lent: ptr Lent) =
  lent.next = returned.load
  while not returned.compareExchange(lent.next, lent): discard
  if tryAcquire(turnLock): endTurn()

proc newBack(parcel: ptr DLParcel) {.cdecl, raises: [].} =
  {.cast(raises: []).}: comesBack(cast[ptr Lent](parcel.owner))
proc oldBack(parcel: ptr DLOldParcel) {.cdecl, raises: [].} =
  {.cast(raises: []).}: comesBack(cast[ptr Lent](parcel.owner))

template turn(body: untyped): cint =
  ## `body`, when no other thread is inside.
  acquire turnLock
  var code: cint
  try: code = body
  except NoAnswerError as e:
    remember(e.msg)
    code = -2
  except Exception as e:
    remember(e.msg)
    code = -1
  endTurn()
  code

proc arraysOf(xs: ptr UncheckedArray[int]; n: cint): seq[Array] =
  for i in 0 ..< n: result.add held(xs[i])

proc given(got: Answer; answers: ptr UncheckedArray[int]; room: cint): cint =
  if got.len > room: fail("too many answers")
  for i, a in got: answers[i] = handle(a)
  cint(got.len)

proc written(text: string; target: ptr UncheckedArray[char]; room: cint): cint =
  for i in 0 ..< min(text.len, int(room)): target[i] = text[i]
  cint(text.len)

{.push exportc, cdecl, dynlib.}
proc na_error(): cstring = cast[cstring](addr lastError[0])
proc na_version(): cstring = cstring(narryVersion)
proc na_backends(): cstring = everyBackend.cstring

proc na_call(name: cstring; xs: ptr UncheckedArray[int]; n: cint; params: cstring; answers: ptr UncheckedArray[int]; room: cint): cint =
  ## Calls a function of the standard. Gives the number of answers, and their handles in `answers`.
  turn:
    given(call($name, arraysOf(xs, n), if params.isNil: newJObject() else: parseJson($params)), answers, room)

proc na_generator(seed: cstring; answer: ptr int): cint =
  ## A generator of random numbers, from a whole number or a list of them.
  turn:
    answer[] = handle(generator(parseJson($seed)))
    0

proc na_random(rng: int; name: cstring; xs: ptr UncheckedArray[int]; n: cint; params: cstring; answers: ptr UncheckedArray[int]; room: cint): cint =
  ## A draw from a generator: `na_call` with a generator in front.
  turn: given(random(held(rng, RandomState), $name, arraysOf(xs, n), parseJson($params)), answers, room)

proc na_free_generator(rng: int) =
  discard turn((release(rng, RandomState); 0.cint))

proc na_from(dtype: cstring; ndim: cint; shape, strides: ptr UncheckedArray[int]; address: int; backend: cstring; answer: ptr int): cint =
  ## An array from the numbers at an address, which are copied.
  turn:
    var sizes, steps: seq[int]
    for i in 0 ..< ndim:
      sizes.add shape[i]
      steps.add strides[i]
    answer[] = handle(fromAddress(dtypeOf($dtype), sizes, steps, address, backendNamed($backend)))
    0

proc na_read(x: int; target: pointer): cint =
  ## The numbers of an array, copied to an address in reading order.
  turn:
    toBytes(held(x), target)
    0

proc na_text(x: int; target: ptr UncheckedArray[char]; room: cint): cint =
  ## The array as `echo` prints it. Gives its length, and writes what fits.
  turn: written($held(x), target, room)

proc na_say(name: cstring; xs: ptr UncheckedArray[int]; n: cint; params: cstring; target: ptr UncheckedArray[char]; room: cint): cint =
  ## Calls a function that answers with words, such as a drawing. Gives their length, and writes what fits.
  turn: written(say($name, arraysOf(xs, n), parseJson($params)), target, room)

proc na_about(x: int; dtype, backend, ndim: ptr cint; shape: ptr UncheckedArray[int]; room: cint): cint =
  ## What an array is. Its shape is written when it fits.
  turn:
    let a = held(x)
    dtype[] = cint(ord(dtype(a)))
    backend[] = cint(ord(backend(a)))
    ndim[] = cint(ndim(a))
    if ndim(a) <= room: (for i, n in shape(a): shape[i] = n)
    0

proc na_free(x: int) =
  discard turn((release(x); 0.cint))

# ---- DLPack: an array lent to another library, or borrowed from one

proc na_lend(x: int; copied, old: cint; answer: ptr pointer): cint =
  turn:
    var a = held(x)
    # a parcel of before version 1 cannot say that its numbers are only to be read
    let inside = toDlpack(a, copied != 0 or (old != 0 and not a.writeable))
    let lent = cast[ptr Lent](allocShared0(sizeof(Lent)))
    lent.inside = inside
    lent.parcel = lent.inside[]
    lent.parcel.owner = lent
    lent.parcel.deleter = newBack
    lent.old = DLOldParcel(tensor: lent.inside.tensor, owner: lent, deleter: oldBack)
    answer[] = (if old != 0: cast[pointer](addr lent.old) else: cast[pointer](addr lent.parcel))
    0

proc na_take_back(parcel: pointer; old: cint) =
  ## For a parcel that nobody has opened.
  if old != 0: (let p = cast[ptr DLOldParcel](parcel); p.deleter(p))
  else: (let p = cast[ptr DLParcel](parcel); p.deleter(p))

proc na_borrow(parcel: pointer; copied, old: cint; answer: ptr int): cint =
  turn:
    if old != 0: answer[] = handle(fromDlpack(cast[ptr DLOldParcel](parcel), copied != 0))
    else: answer[] = handle(fromDlpack(cast[ptr DLParcel](parcel), copied != 0))
    0
{.pop.}
