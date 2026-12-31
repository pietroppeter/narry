## `foldNumbers`, copied from src/narry/backends/cpu/folds.nim as it was on 25 December 2026: what the file of the reductions hands to the others.

proc foldNumbers*(op: ReduceOp; w: var Walk; g: Gather; isPairs: bool; x, o: Buffer) {.canFail.} =
  ## The fold of numbers into `o`, which holds what each item starts from. `isPairs`: complex numbers.
  case x.dtype
  of dtFloat32:
    if isPairs and op == rSum: pairSummed(w, g, x.f32, o.f32, 0'f32)
    elif isPairs: complexProduct(w, x, o)
    elif op == rSum: summed(w, g, x.f32, o.f32, 0'f32)
    elif op == rProd: floatProduct(w, x, o)
    else: largest(op, w, x.f32, o.f32)
  of dtFloat64:
    if isPairs and op == rSum: pairSummed(w, g, x.f64, o.f64, 0.0)
    elif isPairs: complexProduct(w, x, o)
    elif op == rSum: summed(w, g, x.f64, o.f64, 0.0)
    elif op == rProd: floatProduct(w, x, o)
    else: largest(op, w, x.f64, o.f64)
  else:
    if op == rMax or op == rMin:
      case x.dtype
      of dtInt8: largest(op, w, x.i8, o.i8)
      of dtInt16: largest(op, w, x.i16, o.i16)
      of dtInt32: largest(op, w, x.i32, o.i32)
      of dtInt64: largest(op, w, x.i64, o.i64)
      of dtUint8: largest(op, w, x.u8, o.u8)
      of dtUint16: largest(op, w, x.u16, o.u16)
      of dtUint32: largest(op, w, x.u32, o.u32)
      of dtUint64: largest(op, w, x.u64, o.u64)
      else: discard
    elif kind(x.dtype) == dkSigned: signedFold(op, w, x, rowToWrite(o.i64), o.i64.len)
    else: unsignedFold(op, w, x, rowToWrite(o.u64), o.u64.len)
