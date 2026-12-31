## Three pieces of narry's source as they were when this post was written (25 December 2026), which the post shows. Not a program.

# ---- src/narry/kernels.nim
proc floatToSigned*(v: float; bits: int): int64 {.inline.} =
  ## A float as a signed integer of `bits` bits: its fraction is cut off. A float the integer
  ## cannot hold becomes the nearest one it can, and a NaN becomes 0 (decision 0047): C leaves
  ## those undefined, and NumPy's answers for them move.
  ##
  ## ```nim
  ## echo astype(asarray(@[1.9, -1.9, 300.0, -inf, nan]), dtInt8)
  ## ```
  ## ```text
  ## [1, -1, 127, -128, 0]
  ## ```
  let half = (if bits == 64: 9223372036854775808.0 else: float(pow2i(bits) div 2'i64))
  if v != v: result = 0'i64
  elif v >= half: result = (if bits == 64: high(int64) else: pow2i(bits) div 2'i64 - 1'i64)
  elif v <= -half: result = (if bits == 64: low(int64) else: -(pow2i(bits) div 2'i64))
  else: result = int64(v)

# ---- src/narry/dtypes.nim, from the procedure `promote`
  # a float or a complex dtype decides alone, with the bits every other one asks for
  var complex = false
  var inexact = false
  var width = 32                  # the bits of a float that holds them all
  var signed = 0                  # the widest signed integer, unsigned integer
  var unsigned = 0
  for d in dtypes:
    width = max(width, floatBitsFor(d))
    case kind(d)
    of dkBool: discard
    of dkSigned: signed = max(signed, bits(d))
    of dkUnsigned: unsigned = max(unsigned, bits(d))
    of dkFloat: inexact = true
    of dkComplex: complex = true
  ok = true
  if complex: result = (if width == 32: dtComplex64 else: dtComplex128)
  elif inexact: result = (if width == 32: dtFloat32 else: dtFloat64)
  elif signed > 0 and unsigned > 0:
    # a signed integer with an unsigned one: the signed type that holds both
    if unsigned == 64:
      ok = false
      result = dtUint64
    else: result = signedOf(max(signed, 2 * unsigned))
  elif signed > 0: result = signedOf(signed)
  elif unsigned > 0: result = unsignedOf(unsigned)
  else: result = dtBool

proc promote*(a, b: DType; ok: var bool): DType =
  result = promote([a, b], ok)

# ---- src/narry/functions.nim
proc foldAs(op: ReduceOp; x: Array; axes: seq[int]; dtype: DType; keepdims: bool): Array {.canFail.} =
  ## A sum or a product computed in a dtype: the numbers are cast first, then folded.
  # NumPy casts the numbers 8192 at a time, and adds each part on its own: for floats the order
  # of the additions is in the last bits. An array of more, summed whole, is cut the same way
  const part = 8192
  let n = size(x)
  if op == rSum and kind(dtype) == dkFloat and dtype(x) != dtype and n > part and axes.len == ndim(x):
    let row = reshape(x, @[-1])
    var start = 0
    result = filled(dtype, @[], scalar(0.0), backend(x))
    while start < n:
      let numbers = astype(slice(row, 0, start, min(start + part, n)), dtype)
      result = add(result, reduce(op, numbers, @[0], false))
      start = start + part
    if keepdims:
      var ones: seq[int] = @[]
      for a in axes: ones.add 1
      result = reshape(result, ones)
  else:
    # a small integer is folded as an int64 and cast back: it wraps around to the same number
    result = astype(reduce(op, astype(x, dtype, copy = false), axes, keepdims), dtype, copy = false)
