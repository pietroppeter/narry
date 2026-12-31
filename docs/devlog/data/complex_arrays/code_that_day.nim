## The pieces of the library that the page shows, as they were on the day of the post (commit f959b42).
## They were in complexnumbers.nim, backends/cpu.nim, complexkernels.nim, ops.nim, tools/referee.nim
## and formulas/formulas.nim. This file is to be read: it does not compile alone.

proc `'j`*(digits: string): Complex[float] =
  ## The imaginary number, written after its digits: `2'j` is Python's `2j`. It cannot be `2j`,
  ## which is no number in Nim, and it is `j` because `i` is what loops count with.
  ##
  ## ```nim
  ## let z = 3 + 4'j
  ## echo z, " ", abs(z), " ", 1'j * 1'j
  ## ```
  ## ```text
  ## 3.0+4.0j 5.0 -1.0+0.0j
  ## ```
  result = number(0.0, NaN)
  try: result.im = parseFloat(digits)
  except: discard                          # never: the compiler has read the digits as a number

proc asPairs(a: CpuArray): CpuArray =
  ## The array of floats a complex array is made of: its shape and an axis of length 2, last.
  result = CpuArray(buf: a.buf, dt: a.buf.dtype, shape: a.shape, strides: a.strides, offset: 2 * a.offset,
                    readOnly: a.readOnly)
  var k = 0
  while k < a.strides.len:
    result.strides[k] = 2 * a.strides[k]
    k = k + 1
  result.shape.add 2
  result.strides.add 1

proc part(a: CpuArray; which: int): CpuArray =
  ## The real parts (0) or the imaginary parts (1), where they are: a view that steps over the
  ## others, so writing into it writes into the complex array.
  result = asPairs(a)
  result.shape = a.shape
  result.strides.setLen(a.shape.len)
  result.offset = result.offset + which

proc quotient*(a, b: Number; narrow: bool): Number {.inline.} =
  ## NumPy's quotient: both sides are divided by the larger part of `b`, so that no square is
  ## taken, which would be infinite from 1e155 on (Robert L. Smith, 1962).
  let br = fabs(b.re)
  let bi = fabs(b.im)
  if br >= bi:
    if br == 0.0 and bi == 0.0:                # by zero: an infinity or a NaN in each part
      result = Number(re: rounded(a.re / br, narrow), im: rounded(a.im / bi, narrow))
    else:
      let ratio = rounded(b.im / b.re, narrow)
      let scale = rounded(1.0 / rounded(b.re + rounded(b.im * ratio, narrow), narrow), narrow)
      result = Number(re: rounded(rounded(a.re + rounded(a.im * ratio, narrow), narrow) * scale, narrow),
                      im: rounded(rounded(a.im - rounded(a.re * ratio, narrow), narrow) * scale, narrow))
  else:
    let ratio = rounded(b.re / b.im, narrow)
    let scale = rounded(1.0 / rounded(b.im + rounded(b.re * ratio, narrow), narrow), narrow)
    result = Number(re: rounded(rounded(rounded(a.re * ratio, narrow) + a.im, narrow) * scale, narrow),
                    im: rounded(rounded(rounded(a.im * ratio, narrow) - a.re, narrow) * scale, narrow))

proc nearAsNumbers*(gotRe, gotIm, wantRe, wantIm: float; single: bool; epsilons: int): bool =
  ## Whether a complex number is within `epsilons` epsilons of the modulus of the one wanted. An
  ## infinity or a NaN in a part is wanted as it is, and so is a zero that has only zeros
  ## beside it, with its sign: on a cut the sign says which side.
  if isNaN(wantRe) or isNaN(wantIm) or wantRe - wantRe != 0.0 or wantIm - wantIm != 0.0:
    let re = sameBits(gotRe, wantRe) or ulpDistance(gotRe, wantRe, single) <= float(epsilons)
    let im = sameBits(gotIm, wantIm) or ulpDistance(gotIm, wantIm, single) <= float(epsilons)
    return re and im
  let re = if wantRe < 0.0: -wantRe else: wantRe
  let im = if wantIm < 0.0: -wantIm else: wantIm
  let size = if re > im: re else: im
  if size == 0.0: return sameBits(gotRe, wantRe) and sameBits(gotIm, wantIm)
  if (wantRe == 0.0 and gotRe == 0.0 and not sameBits(gotRe, wantRe)) or
     (wantIm == 0.0 and gotIm == 0.0 and not sameBits(gotIm, wantIm)): return false
  # divided by the larger part first, so that no square overflows
  let x = gotRe / size - wantRe / size
  let y = gotIm / size - wantIm / size
  let allowed = float(epsilons) * scale2(1.0, if single: -23 else: -52)
  let modulus = (re / size) * (re / size) + (im / size) * (im / size)
  result = x * x + y * y <= allowed * allowed * modulus

proc refusal*(what: string; d: DType): string =
  ## What a backend says when it refuses the operation called `what` on a dtype. For the ones
  ## that need an order, which complex numbers do not have (decision 0052), it says what to
  ## write instead.
  ##
  ## ```nim
  ## echo refusal("sort", dtComplex128)
  ## ```
  ## ```text
  ## sort of complex128: complex numbers have no order. Say which number is meant: abs(z) or real(z)
  ## ```
  if isComplex(d) and (what == "less" or what == "less_equal" or what == "maximum" or what == "minimum" or
                       what == "max" or what == "min" or what == "sort" or what == "argsort" or
                       what == "searchsorted"):
    result = what & " of " & name(d) & ": complex numbers have no order. Say which number is meant: abs(z) or real(z)"
  else: result = what & " is not here for " & name(d)

proc complexArithmetic(op: BinaryOp; w: var Walk; x, y, o: Buffer) =
  complexTrio(x, y, o):
    if op == bMultiply:
      pairs(w):
        let ar = xre(i)
        let ai = xim(i)
        let br = yre(j)
        let bi = yim(j)
        opair(k, productRe(ar, ai, br, bi, narrow), productIm(ar, ai, br, bi, narrow))


proc fourierByDefinition*(x: Array): Array {.canFail.} =
  let n = arange(size(x), backend = backend(x))
  let turns = exp(-2'j * pi * (n[_, newaxis] * n) / size(x))
  result = sum(turns * x, axis = 1)

# ---- the end
