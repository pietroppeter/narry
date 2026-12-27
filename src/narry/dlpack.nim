## DLPack: an array handed to another library, or taken from one, with no number copied. Import it by itself: `import narry/dlpack`.
##
## [DLPack](https://dmlc.github.io/dlpack/latest/) is an agreement on a few lines of C that NumPy, PyTorch, JAX and others keep: one library writes down where its
## numbers are, their dtype, the shape and the strides, and the other reads them where they are. The Array API standard asks for it under the names
## `__dlpack__`, `__dlpack_device__` and `from_dlpack`; here they are `toDlpack`, `dlpackDevice` and `fromDlpack`. It is for a program in C: an array of
## JavaScript has no address.
##
## Whoever receives a parcel owes it one call of its `deleter`, when it has finished. `fromDlpack` does so by itself, when no array reads the memory any more. A parcel of narry's
## has to be given back by the thread that runs the array's program, or under a lock of yours: narry counts who holds an array without one.
import dtypes, shapes, backend
import compat/[failing, cpubackend]
include compat/canfail

when defined(js):
  {.error: "narry/dlpack hands over the address of numbers, and an array of JavaScript has none: import it in a program for C".}

# ---- The agreement, as C lays it out (version 1)

type
  DLDevice* {.bycopy.} = object
    ## Where the numbers are. `kind` is 1 for the memory of the processor, 2 for a GPU of NVIDIA's, and so on.
    kind*, id*: int32

  DLDataType* {.bycopy.} = object
    ## A dtype: `code` is 0 for `int`, 1 `uint`, 2 `float`, 5 `complex`, 6 `bool`; then the bits, and how many numbers an item is (always one here).
    code*, bits*: uint8
    lanes*: uint16

  DLTensor* {.bycopy.} = object
    ## The array itself. The strides count items, as narry's do.
    data*: pointer
    device*: DLDevice
    ndim*: int32
    dtype*: DLDataType
    shape*, strides*: ptr UncheckedArray[int64]
    byteOffset*: uint64

  DLParcel* {.bycopy.} = object
    ## What passes from one library to the other: C's `DLManagedTensorVersioned`.
    major*, minor*: uint32
    owner*: pointer                                                  ## for whoever made it: nobody else reads it
    deleter*: proc (parcel: ptr DLParcel) {.cdecl, raises: [].}      ## to call once, when the numbers are not read any more
    flags*: uint64                                                   ## 1 for numbers that are only to be read, 2 for a copy that is all the receiver's
    tensor*: DLTensor

  DLOldParcel* {.bycopy.} = object
    ## The parcel of before version 1, C's `DLManagedTensor`, which cannot say that its numbers are only to be read. Some libraries still ask for it.
    tensor*: DLTensor
    owner*: pointer
    deleter*: proc (parcel: ptr DLOldParcel) {.cdecl, raises: [].}

const
  onlyRead = 1'u64
  isACopy = 2'u64
  onTheProcessor = 1'i32

  dlpackMajor* = 1'u32
    ## The version of the agreement: a parcel of another major version cannot be read, except to call its `deleter`.
  dlpackMinor* = 0'u32
    ## The minor version: what it adds never moves what was there.

proc zeroed(bytes: int): pointer {.canFail.} =
  var place = 0
  when defined(nimony): place = cast[int](alloc0(bytes))
  else: place = cast[int](allocShared0(bytes))
  if place == 0: fail("DLPack: no memory for a parcel")
  result = cast[pointer](place)

proc freed(p: pointer) {.raises: [].} =
  when defined(nimony): dealloc(p)
  else: deallocShared(p)

type Kept = object
  ## The parcel, and what has to stay until it is given back.
  parcel: DLParcel
  array: CpuArray            # as long as it is here, the numbers are
  sizes: array[1, int64]     # the shape and then the strides: longer than it says

proc givenBack(parcel: ptr DLParcel) {.cdecl, raises: [].} =
  let kept = cast[ptr Kept](parcel)
  kept.array = emptyCpuArray()
  `=destroy`(kept.array)
  freed(kept)

proc codeOf(d: DType): uint8 =
  case kind(d)
  of dkSigned: result = 0'u8
  of dkUnsigned: result = 1'u8
  of dkFloat: result = 2'u8
  of dkComplex: result = 5'u8
  of dkBool: result = 6'u8

proc ownedOnCpu(x: Array; name: string): CpuArray {.canFail.} =
  if backend(x) != bkCpu:
    fail(name & ": the array is on " & $backend(x) & ", whose numbers have no address in the processor's memory: `to(x, bkCpu)` first")
  result = own(x, CpuArray)

proc dlpackDevice*(x: Array): tuple[kind, id: int] {.canFail.} =
  ## Where the array's numbers are, in DLPack's words: `(1, 0)`, the memory of the processor. The standard's `__dlpack_device__`.
  ##
  ## ```nim
  ## import narry/dlpack
  ## echo dlpackDevice(ones([2, 3])).kind
  ## ```
  ## ```text
  ## 1
  ## ```
  discard ownedOnCpu(x, "dlpackDevice")
  result = (kind: int(onTheProcessor), id: 0)

proc toDlpack*(x: Array; copied: bool = false): ptr DLParcel {.canFail.} =
  ## The array as a parcel for another library, which reads the same numbers: what one writes, the other sees. The numbers stay until the parcel's
  ## `deleter` is called, also when `x` is gone. With `copied` the receiver gets numbers of its own. The standard's `__dlpack__`, and NumPy's.
  ##
  ## ```nim
  ## import narry/dlpack
  ## let a = arange(6).reshape([2, 3])
  ## let parcel = toDlpack(a.T)
  ## echo parcel.tensor.ndim, " ", parcel.tensor.strides[0], " ", parcel.tensor.strides[1]
  ## parcel.deleter(parcel)
  ## ```
  ## ```text
  ## 2 1 3
  ## ```
  var a = ownedOnCpu(x, "toDlpack")
  if copied: a = copy(a)
  let shape = shape(a)
  let steps = strides(a)
  let n = shape.len
  let bytes = sizeof(Kept) + 2 * n * sizeof(int64)
  let kept = cast[ptr Kept](zeroed(bytes))
  let sizes = cast[ptr UncheckedArray[int64]](addr kept.sizes)
  for k in 0 ..< n:
    sizes[k] = int64(shape[k])
    sizes[n + k] = int64(steps[k])
  kept.parcel.major = dlpackMajor
  kept.parcel.minor = dlpackMinor
  kept.parcel.deleter = givenBack
  if not writeable(a): kept.parcel.flags = onlyRead
  if copied: kept.parcel.flags = isACopy
  kept.parcel.tensor.data = cast[pointer](firstNumber(a))
  kept.parcel.tensor.device = DLDevice(kind: onTheProcessor, id: 0'i32)
  kept.parcel.tensor.ndim = int32(n)
  kept.parcel.tensor.dtype = DLDataType(code: codeOf(dtype(a)), bits: uint8(bits(dtype(a))), lanes: 1'u16)
  kept.parcel.tensor.shape = sizes
  kept.parcel.tensor.strides = cast[ptr UncheckedArray[int64]](addr sizes[n])
  kept.array = a
  result = cast[ptr DLParcel](kept)

proc finished(owner: pointer) {.cdecl, raises: [].} =
  let parcel = cast[ptr DLParcel](owner)
  if cast[int](parcel.deleter) != 0: parcel.deleter(parcel)

proc firstOf(t: DLTensor): int = cast[int](t.data) + int(t.byteOffset)

proc refuseWhatCannotBeRead(t: DLTensor): DType {.canFail, discardable.} =
  ## The dtype of the numbers, once everything narry needs of them has been asked.
  if t.device.kind != onTheProcessor:
    fail("fromDlpack: the numbers are on a device of kind " & $t.device.kind & ", and narry reads the processor's memory, kind 1")
  result = dtBool
  var known = false
  for d in DType:
    if codeOf(d) == t.dtype.code and bits(d) == int(t.dtype.bits) and t.dtype.lanes == 1'u16:
      result = d
      known = true
  if not known:
    fail("fromDlpack: narry has no dtype for the parcel's (code " & $t.dtype.code & ", " & $t.dtype.bits & " bits, " & $t.dtype.lanes & " to an item)")
  for k in 0 ..< int(t.ndim):
    if t.shape[k] == 0: return                 # no numbers, so no address
  let first = firstOf(t)
  if first == 0: fail("fromDlpack: the parcel says nowhere its numbers are")
  if first mod (bits(result) div (if isComplex(result): 16 else: 8)) != 0:
    fail("fromDlpack: the first number is at an address that is not a multiple of its size, where narry cannot read it")

proc fromDlpack*(parcel: ptr DLParcel; copied: bool = false): Array {.canFail.} =
  ## An array on the numbers another library has handed over, on the CPU backend. Nothing is copied, unless `copied` asks for it, and the other library is told
  ## when no array of narry's reads them any more. Numbers that are only to be read give an array that is not `writeable`. If it fails, the parcel is still yours.
  ##
  ## ```nim
  ## import narry/dlpack
  ## let a = arange(4)
  ## let b = fromDlpack(toDlpack(a))
  ## b[0] = 9
  ## echo a
  ## ```
  ## ```text
  ## [9, 1, 2, 3]
  ## ```
  if cast[int](parcel) == 0: fail("fromDlpack: there is no parcel")
  if parcel.major != dlpackMajor:
    fail("fromDlpack: the parcel is of version " & $parcel.major & " of DLPack, and narry reads version " & $dlpackMajor)
  let d = refuseWhatCannotBeRead(parcel.tensor)
  let n = int(parcel.tensor.ndim)
  var shape = newSeq[int](n)
  for k in 0 ..< n: shape[k] = int(parcel.tensor.shape[k])
  var steps = rowStrides(shape)
  if cast[int](parcel.tensor.strides) != 0:
    for k in 0 ..< n: steps[k] = int(parcel.tensor.strides[k])
  let there = borrow(d, shape, steps, firstOf(parcel.tensor), (parcel.flags and onlyRead) == 0'u64, finished, cast[pointer](parcel))
  if copied: result = asarray(copy(there))
  else: result = asarray(there)

# ---- The parcel of before version 1

proc oldGivenBack(old: ptr DLOldParcel) {.cdecl, raises: [].} =
  let parcel = cast[ptr DLParcel](old.owner)
  parcel.deleter(parcel)
  freed(old)

proc toOldDlpack*(x: Array; copied: bool = false): ptr DLOldParcel {.canFail.} =
  ## `toDlpack` for a library that knows only the parcel of before version 1. That one cannot say that numbers are only to be read, so an array that is not
  ## `writeable` goes as a copy.
  ##
  ## ```nim
  ## import narry/dlpack
  ## echo fromDlpack(toOldDlpack(arange(3)))
  ## ```
  ## ```text
  ## [0, 1, 2]
  ## ```
  let parcel = toDlpack(x, copied or not writeable(x))
  result = cast[ptr DLOldParcel](zeroed(sizeof(DLOldParcel)))
  result.tensor = parcel.tensor
  result.owner = cast[pointer](parcel)
  result.deleter = oldGivenBack

proc oldFinished(parcel: ptr DLParcel) {.cdecl, raises: [].} =
  let old = cast[ptr DLOldParcel](parcel.owner)
  if cast[int](old.deleter) != 0: old.deleter(old)
  freed(parcel)

proc fromDlpack*(old: ptr DLOldParcel; copied: bool = false): Array {.canFail.} =
  if cast[int](old) == 0: fail("fromDlpack: there is no parcel")
  refuseWhatCannotBeRead(old.tensor)
  let parcel = cast[ptr DLParcel](zeroed(sizeof(DLParcel)))
  parcel.major = dlpackMajor
  parcel.owner = cast[pointer](old)
  parcel.deleter = oldFinished
  parcel.tensor = old.tensor
  result = fromDlpack(parcel, copied)
