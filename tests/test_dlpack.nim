## DLPack, an array's numbers handed to somebody else and back, and the two errors, and corners of a sign. The parcels are read here as another library would, in C's
## own terms; NumPy and PyTorch read them in the Python layer's tests. Not on JavaScript, whose arrays have no address.
import std/assertions
import narry
when not defined(js):
  import narry/dlpack

include narry/compat/canfail

proc inverseSays(table: Array): string {.canFail.} =
  ## What `inv` says of a table.
  result = "an answer"
  when failuresCanBeCaught:
    try: discard inv(table)
    except NoAnswerError: result = "no answer"
    except ArrayError: result = "a wrong call"

proc nearest(table: Array): Array {.canFail.} =
  ## Goes another way for one of the two errors, and lets the other go on: with the mark that names only `ArrayError`.
  result = table
  when failuresCanBeCaught:
    try: result = inv(table)
    except NoAnswerError: result = pinv(table)

proc checkErrors(backend: Backend) {.canFail.} =
  when failuresCanBeCaught:
    assert inverseSays(eye(2, backend = backend)) == "an answer"
    assert inverseSays(zeros([2, 2], backend = backend)) == "no answer"
    assert inverseSays(zeros([2, 3], backend = backend)) == "a wrong call"
    assert values(nearest(zeros([2, 2], backend = backend))).f == @[0.0, 0.0, 0.0, 0.0]
    assert fails(nearest(zeros([2, 3], backend = backend)))      # not caught by the branch for the other
    assert fails(inv(zeros([2, 2], backend = backend)))          # who catches `ArrayError` catches both
    var positive = true
    try: discard cholesky(eye(2, backend = backend) * -1.0)
    except NoAnswerError: positive = false
    assert not positive
    var solved = true
    try: discard solveTriangular(zeros([2, 2], backend = backend), ones([2], backend = backend))
    except NoAnswerError: solved = false
    assert not solved

proc checkNanSign(backend: Backend) {.canFail.} =
  ## The bit of the sign, where the target shows it.
  let x = asarray([0.0, -0.0, 1.0, -1.0], backend = backend)
  let nans = copysign(asarray([NaN, NaN, NaN, NaN], backend = backend), x)
  let got = values(signbit(nans)).i
  assert got.len == 4
  when not defined(js):
    assert got[0] == 0'i64 and got[1] == 1'i64 and got[2] == 0'i64 and got[3] == 1'i64

proc checkZero() {.canFail.} =
  ## Where NumPy's zero has one sign on one system and the other on another: the standard's answer (decision 0127).
  for d in [dtComplex64, dtComplex128]:
    for im in [1.0, 2.0, -1.0, -2.0]:
      for re in [inf, -inf]:
        let y = tanh(asarray([complex(re, im)], d))
        assert toFloat(real(y)[0]) == (if re > 0.0: 1.0 else: -1.0) and toBool(signbit(imag(y))[0]) == (im < 0.0)

when not defined(js):
  proc same(a, b: Array): bool {.canFail.} =
    result = dtype(a) == dtype(b) and shape(a) == shape(b) and toBool(all(a == b))

  proc there(a: Array) {.canFail.} =
    ## There and back: the same numbers, in the same places.
    let b = fromDlpack(toDlpack(a))
    assert same(a, b) and (size(a) == 0 or strides(a) == strides(b))
    assert same(a, fromDlpack(toOldDlpack(a)))
    let apart = fromDlpack(toDlpack(a, copied = true))
    assert same(a, apart)

  proc checkRoundTrips() {.canFail.} =
    for d in DType:
      let a = astype(arange(24), d).reshape([2, 3, 4])
      there(a)
      there(permuteDims(a, [2, 0, 1]))
      there(flip(a))
      there(a[1, _, 1 .. _ | 2])
      there(a[0, 0, 0])
      there(zeros([0, 3], d))
      there(broadcastTo(a[0, 0], [5, 4]))

  proc checkSharing() {.canFail.} =
    let a = arange(4.0)
    let b = fromDlpack(toDlpack(a))
    b[0] = 9.0
    assert toFloat(a[0]) == 9.0
    a[1] = 7.0
    assert toFloat(b[1]) == 7.0
    let mine = fromDlpack(toDlpack(a, copied = true))
    mine[0] = 0.0
    assert toFloat(a[0]) == 9.0
    # nobody has a name for what was borrowed, and still its numbers are the lender's: a sum is not written over them
    let sum = fromDlpack(toDlpack(a)) + 100.0
    assert toFloat(sum[0]) == 109.0 and toFloat(a[0]) == 9.0

  proc checkOnlyRead() {.canFail.} =
    var a = arange(3)
    a.writeable = false
    let parcel = toDlpack(a)
    assert parcel.flags == 1'u64
    let b = fromDlpack(parcel)
    assert not writeable(b)
    assert refuses((b[0] = 1))
    assert writeable(fromDlpack(toOldDlpack(a)))       # it cannot say so, so it is a copy
    assert not writeable(a)

  var told {.threadvar.}: int
  proc told1(parcel: ptr DLParcel) {.cdecl, raises: [].} = told = told + 1

  type Foreign = object
    ## A parcel of somebody else's, on numbers of their own.
    numbers: array[6, float32]
    sizes: array[4, int64]
    parcel: DLParcel

  proc fill(f: ptr Foreign) =
    for k in 0 ..< 6: f.numbers[k] = float32(k)
    f.sizes = [2'i64, 2'i64, 3'i64, -1'i64]          # two rows, three apart, read from right to left
    f.parcel.major = 1'u32
    f.parcel.deleter = told1
    f.parcel.tensor.data = cast[pointer](addr f.numbers)
    f.parcel.tensor.byteOffset = 8'u64                   # from the third number
    f.parcel.tensor.device.kind = 1'i32
    f.parcel.tensor.ndim = 2'i32
    f.parcel.tensor.dtype = DLDataType(code: 2'u8, bits: 32'u8, lanes: 1'u16)
    f.parcel.tensor.shape = cast[ptr UncheckedArray[int64]](addr f.sizes)
    f.parcel.tensor.strides = cast[ptr UncheckedArray[int64]](addr f.sizes[2])

  proc read(f: ptr Foreign) {.canFail.} =
    let a = fromDlpack(addr f.parcel)
    let view = a[1]
    assert same(a, asarray([[2.0, 1.0], [5.0, 4.0]], dtFloat32)) and told == 0
    view[0] = 50.0
    assert f.numbers[5] == 50'f32

  proc checkForeign() {.canFail.} =
    let place = cast[int](alloc0(sizeof(Foreign)))
    let f = cast[ptr Foreign](place)
    fill(f)
    told = 0
    read(f)
    assert told == 1                                       # once, when the array and its view were gone
    f.parcel.tensor.device.kind = 2'i32
    assert fails(fromDlpack(addr f.parcel))       # on a GPU
    fill(f)
    f.parcel.major = 2'u32
    assert fails(fromDlpack(addr f.parcel))
    fill(f)
    f.parcel.tensor.dtype.code = 4'u8                      # bfloat, which narry has not
    assert fails(fromDlpack(addr f.parcel))
    fill(f)
    f.parcel.tensor.byteOffset = 2'u64
    assert fails(fromDlpack(addr f.parcel))
    assert told == 1                                       # one that was refused is still its owner's
    dealloc(cast[pointer](f))

  proc checkOtherBackends() {.canFail.} =
    assert dlpackDevice(ones([2])) == (kind: 1, id: 0)
    for backend in Backend:
      if backend != bkCpu:
        let x = ones([2], backend = backend)
        assert fails(toDlpack(x))
        assert same(to(x, bkCpu), fromDlpack(toDlpack(to(x, bkCpu))))

proc main() {.canFail.} =
  checkZero()
  for backend in Backend:
    checkErrors(backend)
    checkNanSign(backend)
  when not defined(js):
    checkRoundTrips()
    checkSharing()
    checkOnlyRead()
    checkForeign()
    checkOtherBackends()

when failuresCanBeCaught:
  try: main()
  except ArrayError as e: assert false, e.msg
else: main()
