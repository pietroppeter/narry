## `general`, which `eig` and `eigvals` share, as it was on the day of the post: from src/narry/decompositions.nim at the commit 395f0da.

proc general(x: Array; name: string; vectors: bool): tuple[eigenvalues, eigenvectors: Array] {.canFail.} =
  let s = stackOf(x, name, true)
  if not s.finite: fail(name & ": the table holds a NaN or an infinity")
  let n = s.rows
  let complexDType = if s.dtype == dtFloat32 or s.dtype == dtComplex64: dtComplex64 else: dtComplex128
  var ws = part(s, complexDType, @[n])
  var vs = part(s, complexDType, @[n, n])
  var k = 0
  while k < s.count:
    var by = 1.0
    let a = tableAt(s, k, by)
    var w: seq[float] = @[]
    var v = newGrid(0, 0, 2)
    eigOf(a, vectors, w, v)
    if s.w == 1:
      # A real table has real eigenvalues, or pairs of conjugates. The walk is in complex numbers, and leaves a real one with an imaginary
      # part of a few roundings: that dust is swept, and so is the dust of its vector, whose largest number is real already.
      var size = 0.0
      for number in a.at: size = size + number * number
      let dust = 4.0 * 2.220446049250313e-16 * float(n) * sqrt(size)
      var j = 0
      while j < n:
        if abs(w[2 * j + 1]) <= dust:
          w[2 * j + 1] = 0.0
          if vectors:
            var length = 0.0
            var i = 0
            while i < n:
              v.at[2 * (i * n + j) + 1] = 0.0
              length = length + v.at[2 * (i * n + j)] * v.at[2 * (i * n + j)]
              i = i + 1
            length = sqrt(length)
            i = 0
            while i < n:
              if length > 0.0: v.at[2 * (i * n + j)] = v.at[2 * (i * n + j)] / length
              i = i + 1
        j = j + 1
    put(ws, w, by)
    if vectors: put(vs, v, 1.0)
    k = k + 1
  let values = asarray(ws, s.backend)
  result = (eigenvalues: values, eigenvectors: (if vectors: asarray(vs, s.backend) else: values))

