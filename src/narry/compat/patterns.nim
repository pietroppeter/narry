## Internal: a number as the 32 bits it is stored in, and back. A compatibility module (decision 0006): on C a `cast` says it, and on
## JavaScript, where every number has 64 bits, two views of the same four bytes do.

when defined(js):
  {.emit: "const narryBits = new Int32Array(1), narrySame = new Float32Array(narryBits.buffer);".}
  proc bitsOf*(x: float32): int32 {.importjs: "((narrySame[0] = #), narryBits[0])".}
  proc bitsOf*(x: uint32): int32 {.importjs: "(#|0)".}
  proc floatOf*(bits: int32): float32 {.importjs: "((narryBits[0] = #), narrySame[0])".}
  proc unsignedOf*(bits: int32): uint32 {.importjs: "(#>>>0)".}
else:
  proc bitsOf*(x: float32): int32 {.inline.} = cast[int32](x)
    ## The bits of a float32.
  proc bitsOf*(x: uint32): int32 {.inline.} = cast[int32](x)
    ## The bits of a uint32.
  proc floatOf*(bits: int32): float32 {.inline.} = cast[float32](bits)
    ## The float32 that has these bits.
  proc unsignedOf*(bits: int32): uint32 {.inline.} = cast[uint32](bits)
    ## The uint32 that has these bits.
