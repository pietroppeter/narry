## The one door between Python and narry: a function by its name in the standard, some arrays, and the other arguments as JSON. `capi.nim` puts it behind a C
## interface, which Python calls with ctypes (decision 0073).
##
## It can be this short because an array's dtype and backend are values (decisions 0011 and 0015): there is one type to hand over, and not one function
## for each dtype. It has no arithmetic of its own.
import std/[json, tables]
import narry
import narry/dlpack
when declared(bkGpu):                                       # not in a web page: hatch_build.py leaves the backend out there
  from narry/backends/gpu as graphics import gpuLibrary, gpuName, gpuStrict, gpuCounts
import narry/draw as drawings
import narry/defaults
import narry/compat/cpubackend
export narry, dlpack

type Answer* = seq[Array]
  ## What a function gives: one array, or several.

proc dtypeOf*(name: string): DType =
  var ok = false
  result = dtypeNamed(name, ok)
  if not ok: fail("no dtype is called " & name)

proc backendNamed*(s: string): Backend =
  for b in Backend:
    if name(b) == s: return b
  fail("no backend is called " & s)

let everyBackend* = block:
  var names = ""
  for b in Backend: names.add (if names.len > 0: "," else: "") & name(b)
  names

proc ints(j: JsonNode): seq[int] =
  if j.kind == JInt: return @[j.getInt]
  for it in j: result.add it.getInt

# elementwise: the name in the standard, and narry's function
type
  OneArray = proc (x: Array): Array {.nimcall.}
  TwoArrays = proc (x1, x2: Array): Array {.nimcall.}
template one(f: untyped): OneArray = OneArray(proc (x: Array): Array {.nimcall.} = f(x))
template two(f: untyped): TwoArrays = TwoArrays(proc (x1, x2: Array): Array {.nimcall.} = f(x1, x2))
let oneArray: Table[string, OneArray] = {
  "negative": one(negative), "positive": one(positive), "abs": one(abs), "square": one(square), "reciprocal": one(reciprocal),
  "sign": one(sign), "sqrt": one(sqrt), "exp": one(exp), "log": one(log), "sin": one(sin), "cos": one(cos), "expm1": one(expm1), "log1p": one(log1p),
  "log2": one(log2), "log10": one(log10), "tan": one(tan), "asin": one(asin), "acos": one(acos), "atan": one(atan), "sinh": one(sinh), "cosh": one(cosh),
  "tanh": one(tanh), "asinh": one(asinh), "acosh": one(acosh), "atanh": one(atanh), "floor": one(floor), "ceil": one(ceil), "trunc": one(trunc),
  "round": one(round), "real": one(real), "imag": one(imag), "conj": one(conj), "logical_not": one(logicalNot), "isnan": one(isnan),
  "isfinite": one(isfinite), "isinf": one(isinf), "signbit": one(signbit), "bitwise_invert": one(bitwiseInvert),
  "matrix_transpose": one(matrixTranspose), "unique_values": one(uniqueValues)}.toTable
let twoArrays: Table[string, TwoArrays] = {
  "add": two(add), "subtract": two(subtract), "multiply": two(multiply), "divide": two(divide), "floor_divide": two(floorDivide),
  "remainder": two(remainder), "pow": two(pow), "logaddexp": two(logaddexp), "atan2": two(atan2), "hypot": two(hypot), "copysign": two(copysign),
  "nextafter": two(nextafter), "maximum": two(maximum), "minimum": two(minimum), "equal": two(equal), "not_equal": two(notEqual),
  "less": two(less), "less_equal": two(lessEqual), "greater": two(greater), "greater_equal": two(greaterEqual),
  "logical_and": two(logicalAnd), "logical_or": two(logicalOr), "logical_xor": two(logicalXor), "bitwise_and": two(bitwiseAnd),
  "bitwise_or": two(bitwiseOr), "bitwise_xor": two(bitwiseXor), "bitwise_left_shift": two(bitwiseLeftShift),
  "bitwise_right_shift": two(bitwiseRightShift), "matmul": two(matmul)}.toTable

template folded(f: untyped): untyped =
  ## A function that folds axes away: over all of them, or over the ones named.
  if axes.kind == JNull: f(x, keepdims = keepdims)
  else: f(x, axes.ints, keepdims = keepdims)
template foldedAs(f: untyped): untyped =
  ## The same, with a dtype for the answer.
  if p{"dtype"}.isNil or p["dtype"].kind == JNull: folded(f)
  elif axes.kind == JNull: f(x, dtypeOf(p["dtype"].getStr), keepdims = keepdims)
  else: f(x, axes.ints, dtypeOf(p["dtype"].getStr), keepdims = keepdims)
template spread(f: untyped): untyped =
  if axes.kind == JNull: f(x, correction = p{"correction"}.getFloat, keepdims = keepdims)
  else: f(x, axes.ints, correction = p{"correction"}.getFloat, keepdims = keepdims)
template placed(f: untyped): untyped =
  if axes.kind == JNull: f(x, keepdims = keepdims) else: f(x, axes.getInt, keepdims = keepdims)

proc linearAlgebra(name: string; xs: seq[Array]; p: JsonNode; known: var bool): Answer =
  ## The linalg extension.
  template x: Array = xs[0]
  template order: float = (if p["ord"].kind != JString: p["ord"].getFloat elif p["ord"].getStr == "inf": Inf else: -Inf)     # JSON has no infinity
  proc given(key: string): bool = not p{key}.isNil and p[key].kind != JNull
  let keepdims = p{"keepdims"}.getBool
  case name
  of "cholesky": @[cholesky(x, upper = p{"upper"}.getBool)]
  of "cross": @[cross(x, xs[1], p["axis"].getInt)]
  of "det": @[det(x)]
  of "diagonal": @[diagonal(x, p["offset"].getInt)]
  of "eig":
    let e = eig(x)
    @[e.eigenvalues, e.eigenvectors]
  of "eigh":
    let e = eigh(x)
    @[e.eigenvalues, e.eigenvectors]
  of "eigvals": @[eigvals(x)]
  of "eigvalsh": @[eigvalsh(x)]
  of "inv": @[inv(x)]
  of "matrix_power": @[matrixPower(x, p["n"].getInt)]
  of "matrix_rank": @[if xs.len == 2: matrixRank(x, xs[1]) elif given("rtol"): matrixRank(x, p["rtol"].getFloat) else: matrixRank(x)]
  of "outer": @[outer(x, xs[1])]
  of "pinv": @[if xs.len == 2: pinv(x, xs[1]) elif given("rtol"): pinv(x, p["rtol"].getFloat) else: pinv(x)]
  of "qr":
    let f = qr(x, p["mode"].getStr)
    @[f.Q, f.R]
  of "solve_triangular":
    @[solveTriangular(x, xs[1], upper = p["upper"].getBool, trans = p["trans"].getInt, unitDiagonal = p["unit_diagonal"].getBool)]
  of "cho_solve": @[choSolve(x, xs[1], upper = p["upper"].getBool)]
  of "slogdet":
    let d = slogdet(x)
    @[d.sign, d.logabsdet]
  of "solve": @[solve(x, xs[1])]
  of "svd":
    let f = svd(x, fullMatrices = p["full_matrices"].getBool)
    @[f.U, f.S, f.Vh]
  of "svdvals": @[svdvals(x)]
  of "trace": @[trace(x, p["offset"].getInt)]
  of "vector_norm":
    if given("axis"):
      var axes: seq[int] = @[]
      if p["axis"].kind == JInt: axes.add p["axis"].getInt
      else: (for a in p["axis"]: axes.add a.getInt)
      @[vectorNorm(x, axes, ord = order, keepdims = keepdims)]
    else: @[vectorNorm(x, ord = order, keepdims = keepdims)]
  of "matrix_norm":
    if p["ord"].kind == JString and p["ord"].getStr in ["fro", "nuc"]: @[matrixNorm(x, p["ord"].getStr, keepdims = keepdims)]
    else: @[matrixNorm(x, order, keepdims = keepdims)]
  else:
    known = false
    @[]

proc fourier(name: string; xs: seq[Array]; p: JsonNode; known: var bool): Answer =
  ## The fft extension.
  template x: Array = xs[0]
  proc given(key: string): bool = not p{key}.isNil and p[key].kind != JNull
  template whole(key: string): seq[int] = p[key].ints
  let norm = p{"norm"}.getStr("backward")
  template along(f: untyped): untyped =
    ## A transform along one axis.
    @[if given("n"): f(x, n = p["n"].getInt, axis = p["axis"].getInt, norm = norm) else: f(x, axis = p["axis"].getInt, norm = norm)]
  template over(f: untyped): untyped =
    ## A transform over several axes. With lengths and no axes, the last ones are meant.
    if given("s"):
      var axes = if given("axes"): whole("axes") else: @[]
      if axes.len == 0: (for i in 0 ..< whole("s").len: axes.add ndim(x) - whole("s").len + i)
      @[f(x, axes = axes, s = whole("s"), norm = norm)]
    elif given("axes"): @[f(x, axes = whole("axes"), norm = norm)]
    else: @[f(x, norm = norm)]
  template shifted(f: untyped): untyped = @[if given("axes"): f(x, whole("axes")) else: f(x)]
  case name
  of "fft": along(fft)
  of "ifft": along(ifft)
  of "rfft": along(rfft)
  of "irfft": along(irfft)
  of "hfft": along(hfft)
  of "ihfft": along(ihfft)
  of "fftn": over(fftn)
  of "ifftn": over(ifftn)
  of "rfftn": over(rfftn)
  of "irfftn": over(irfftn)
  of "fftshift": shifted(fftshift)
  of "ifftshift": shifted(ifftshift)
  of "fftfreq": @[fftfreq(p["n"].getInt, p["d"].getFloat)]
  of "rfftfreq": @[rfftfreq(p["n"].getInt, p["d"].getFloat)]
  else:
    known = false
    @[]

proc bincount(x: Array; weights: seq[Array]; minlength: int): Array =
  ## How many times each whole number comes, from 0 on, or the sum of the weights beside it: NumPy's `bincount`. narry has no request that adds at places, so
  ## the numbers are counted here, on the processor, and the answer goes back to where `x` is.
  if ndim(x) != 1 or kind(dtype(x)) notin {dkSigned, dkUnsigned}: fail("bincount counts whole numbers in one row")
  if minlength < 0: fail("bincount: minlength is " & $minlength)
  let at = values(astype(to(x, bkCpu), dtInt64)).i
  var most = minlength
  for n in at:
    if n < 0: fail("bincount: " & $n & " is less than 0")
    most = max(most, int(n) + 1)
  if weights.len == 0:
    var counts = newSeq[int](most)
    for n in at: inc counts[n]
    to(asarray(counts, fitted(dtInt64, backend(x)), bkCpu), backend(x))
  else:
    if shape(weights[0]) != shape(x): fail("bincount: one weight for each number")
    let w = values(astype(to(weights[0], bkCpu), dtFloat64)).f
    var sums = newSeq[float](most)
    for k, n in at: sums[n] += w[k]
    to(asarray(sums, fitted(dtFloat64, backend(x)), bkCpu), backend(x))

proc call*(name: string; xs: seq[Array]; p: JsonNode): Answer =
  ## Calls a function of the standard. Fails with `ArrayError`, as narry does.
  if name in oneArray: return @[oneArray[name](xs[0])]
  if name in twoArrays: return @[twoArrays[name](xs[0], xs[1])]
  let none = newJNull()
  let axes = (if p{"axis"}.isNil: none else: p["axis"])
  let keepdims = p{"keepdims"}.getBool
  let on = (if p{"backend"}.isNil: defaultBackend else: backendNamed(p["backend"].getStr))
  template x: Array = xs[0]
  template axis(default: int): int = (if axes.kind == JInt: axes.getInt else: default)
  template dt(default: DType): DType =
    (if p{"dtype"}.isNil or p["dtype"].kind == JNull: fitted(default, on) else: dtypeOf(p["dtype"].getStr))
  case name
  # folds
  of "sum": @[foldedAs(sum)]
  of "prod": @[foldedAs(prod)]
  of "max": @[folded(max)]
  of "min": @[folded(min)]
  of "any": @[folded(any)]
  of "all": @[folded(all)]
  of "mean": @[folded(mean)]
  of "count_nonzero": @[folded(countNonzero)]
  of "var": @[spread(variance)]
  of "std": @[spread(std)]
  of "argmax": @[placed(argmax)]
  of "argmin": @[placed(argmin)]
  of "cumulative_sum", "cumulative_prod":
    let y = (if p{"dtype"}.isNil or p["dtype"].kind == JNull: x else: astype(x, dt(dtFloat64)))
    let first = p{"include_initial"}.getBool
    if axes.kind == JNull and ndim(x) != 1: fail(name & " of an array with " & $ndim(x) & " axes needs one named")
    let along = axis(0)
    @[if name == "cumulative_sum": cumulativeSum(y, along, first) else: cumulativeProd(y, along, first)]
  # making arrays
  of "full": @[filled(dt(dtFloat64), p["shape"].ints, scalar(p["value"].getFloat, dt(dtFloat64)), on)]
  of "full_int": @[filled(dt(dtInt64), p["shape"].ints, scalar(p["value"].getInt, dt(dtInt64)), on)]
  of "arange_int": @[arange(p["start"].getInt, p["stop"].getInt, p["step"].getInt, dt(dtInt64), on)]
  of "arange": @[arange(p["start"].getFloat, p["stop"].getFloat, p["step"].getFloat, dt(dtFloat64), on)]
  of "linspace": @[linspace(p["start"].getFloat, p["stop"].getFloat, p["num"].getInt, p["endpoint"].getBool, dt(dtFloat64), on)]
  of "eye": @[eye(p["n_rows"].getInt, p["n_cols"].getInt, p["k"].getInt, dt(dtFloat64), on)]
  of "tril": @[tril(x, p["k"].getInt)]
  of "triu": @[triu(x, p["k"].getInt)]
  of "meshgrid": meshgrid(xs, p["indexing"].getStr)
  of "astype": @[astype(x, dtypeOf(p["dtype"].getStr), p{"copy"}.getBool(true))]
  of "copy": @[copy(x)]
  of "to": @[to(x, on)]
  # shapes
  of "reshape":
    if p{"copy"}.isNil or p["copy"].kind == JNull: @[reshape(x, p["shape"].ints)]
    else: @[reshape(x, p["shape"].ints, p["copy"].getBool)]
  of "permute_dims": @[permuteDims(x, p["axes"].ints)]
  of "expand_dims": @[expandDims(x, axis(0))]
  of "squeeze": @[squeeze(x, axis(0))]
  of "broadcast_to": @[broadcastTo(x, p["shape"].ints)]
  of "broadcast_arrays": broadcastArrays(xs)
  of "concat": @[concat(xs, axis(0))]
  of "stack": @[stack(xs, axis(0))]
  of "unstack": unstack(x, axis(0))
  of "flip": @[if axes.kind == JNull: flip(x) else: flip(x, axes.ints)]
  of "moveaxis": @[moveaxis(x, p["source"].ints, p["destination"].ints)]
  of "roll":
    if axes.kind == JNull: @[roll(x, p["shift"].getInt)]
    else: @[roll(x, p["shift"].ints, axes.ints)]
  of "tile": @[tile(x, p["repetitions"].ints)]
  of "repeat":
    if xs.len == 2: @[if axes.kind == JNull: repeat(x, xs[1]) else: repeat(x, xs[1], axes.getInt)]
    else: @[if axes.kind == JNull: repeat(x, p["repeats"].getInt) else: repeat(x, p["repeats"].getInt, axes.getInt)]
  # choosing and searching
  of "slice": @[slice(x, p["axis"].getInt, p{"start"}.getInt(unset), p{"stop"}.getInt(unset), p["step"].getInt)]
  of "pick": @[pick(x, p["axis"].getInt, p["at"].getInt)]
  of "take": @[take(x, xs[1], axis(0))]
  of "take_where": @[takeWhere(x, xs[1], axis(0))]
  of "take_along_axis": @[takeAlongAxis(x, xs[1], axis(-1))]
  of "write": write(x, xs[1]); @[]
  of "write_where": writeWhere(x, xs[1], xs[2]); @[]
  of "scatter": scatter(x, xs[1], axis(0), p["axes"].getInt, xs[2]); @[]
  of "where": @[where(x, xs[1], xs[2])]
  of "clip": @[clip(x, xs[1], xs[2])]
  of "pow_number": @[x ^ p["to"].getFloat]            # by itself: the powers 2, 0.5 and -1 have a shorter way
  of "clip_below": @[maximum(x, xs[1])]
  of "clip_above": @[minimum(x, xs[1])]
  of "nonzero": nonzero(x)
  of "searchsorted":
    @[if xs.len == 3: searchsorted(x, xs[1], xs[2], p["side"].getStr) else: searchsorted(x, xs[1], p["side"].getStr)]
  of "sort": @[sort(x, axis(-1), p["descending"].getBool)]
  of "argsort": @[argsort(x, axis(-1), p["descending"].getBool)]
  of "diff": @[diff(x, axis(-1), p["n"].getInt)]
  of "bincount": @[bincount(x, xs[1 .. ^1], p["minlength"].getInt)]
  of "isin": @[isin(x, xs[1], p["invert"].getBool)]
  of "unique_all":
    let u = uniqueAll(x)
    @[u.values, u.indices, u.inverseIndices, u.counts]
  of "unique_counts":
    let u = uniqueCounts(x)
    @[u.values, u.counts]
  of "unique_inverse":
    let u = uniqueInverse(x)
    @[u.values, u.inverseIndices]
  # products
  of "vecdot": @[vecdot(x, xs[1], axis(-1))]
  of "tensordot":
    if p["axes"].kind == JInt: @[tensordot(x, xs[1], p["axes"].getInt)]
    else: @[tensordot(x, xs[1], (p["axes"][0].ints, p["axes"][1].ints))]
  else:
    var known = true
    var got = linearAlgebra(name, xs, p, known)
    if not known:
      known = true
      got = fourier(name, xs, p, known)
    if not known: fail("narry has no " & name)
    got

# ---- Random numbers: a generator is a handle too

proc generator*(seed: JsonNode): RandomState =
  # a seed has 32 bits with no sign, more than an `int` holds in a web page
  proc word(seed: JsonNode): uint32 =
    let n = seed.getBiggestInt
    if n < 0 or n > 4294967295: fail("a seed is between 0 and 4294967295, not " & $n)
    uint32(n)
  if seed.kind == JInt: return randomState(word(seed))
  var words: seq[uint32]
  for s in seed: words.add word(s)
  randomState(words)

proc random*(rng: RandomState; name: string; xs: seq[Array]; p: JsonNode): Answer =
  ## A draw. Without a `size` the shape has no axes, which takes the same numbers from the generator as a draw of one number.
  let on = (if p{"backend"}.isNil: defaultBackend else: backendNamed(p["backend"].getStr))
  template size: seq[int] = p["size"].ints
  proc f(key: string): float = p[key].getFloat
  case name
  of "seed": (rng[] = generator(p["seed"])[]; @[])
  of "random_sample": @[rng.randomSample(size, on)]
  of "uniform": @[rng.uniform(f"low", f"high", size, on)]
  of "standard_normal": @[rng.standardNormal(size, on)]
  of "normal": @[rng.normal(f"loc", f"scale", size, on)]
  of "exponential": @[rng.exponential(f"scale", size, on)]
  of "randint": @[rng.randint(p["low"].getBiggestInt, p["high"].getBiggestInt, size, if p["dtype"].kind == JNull: fitted(dtInt64, on) else: dtypeOf(p["dtype"].getStr), on)]
  of "permutation": @[if xs.len > 0: rng.permutation(xs[0]) else: rng.permutation(p["n"].getInt, on)]
  of "shuffle": (rng.shuffle(xs[0]); @[])
  of "choice":
    let replace = p["replace"].getBool
    let weighed = p["weighed"].getBool                     # the last array has the probabilities
    if p{"n"}.isNil: @[if weighed: rng.choice(xs[0], size, xs[^1], replace) else: rng.choice(xs[0], size, replace)]
    elif weighed: @[to(rng.choice(p["n"].getInt, size, xs[^1], replace), on)]
    else: @[rng.choice(p["n"].getInt, size, replace, on)]
  else: fail("narry's generator has no " & name)

# ---- What answers with words: a drawing, and what an array says of its memory

proc sayOfGpu(name: string; p: JsonNode): string =
  when declared(bkGpu):
    case name
    of "open_gpu":
      gpuLibrary(p["library"].getStr)
      result = gpuName()
    of "gpu_strict": gpuStrict(p["on"].getBool)
    else:
      let c = gpuCounts()
      result = $(%*{"kernels": c.kernels, "lists": c.lists, "waits": c.waits, "rooms": c.rooms, "by_processor": c.byProcessor, "compiled": c.compiled})
  else: fail("this narry was built without the GPU")

proc say*(name: string; xs: seq[Array]; p: JsonNode): string =
  case name
  of "draw":
    let mark = (if xs.len > 1: itemsReadBy(xs[0], xs[1]) else: p["mark"].ints)
    drawings.draw(xs[0], memory = p["memory"].getBool, header = p["header"].getBool, notes = p["notes"].getBool, arrows = p["arrows"].getBool,
      numbers = p["numbers"].getBool, edge = p["edge"].getInt, mark = mark, legend = p["legend"].getStr)
  of "draw_text": drawings.drawText(xs[0], memory = p["memory"].getBool)
  of "strides": $(%strides(xs[0]))
  of "shares_memory": $(%sharesMemory(xs[0], xs[1]))
  of "dtypes":                                             # those that a backend holds, and what narry chooses there for a float, a complex number and a whole one
    let on = backendNamed(p["backend"].getStr)
    var there: seq[string]
    for d in DType: (if held(d, on): there.add name(d))
    $(%*{"held": there, "float": name(fitted(dtFloat64, on)), "complex": name(fitted(dtComplex128, on)), "int": name(fitted(dtInt64, on))})
  of "open_gpu", "gpu_strict", "gpu_counts": sayOfGpu(name, p)
  else: fail("narry has no " & name)

# ---- Numbers through the door

proc releasedByPython(owner: pointer) {.cdecl, raises: [].} = discard

proc fromAddress*(d: DType; shape, strides: seq[int]; address: int; on: Backend): Array =
  ## An array of its own from numbers that lie at an address: the strides count items.
  if size(shape) == 0: return zeros(shape, d, on)
  result = asarray(copy(borrow(d, shape, strides, address, false, releasedByPython, nil)))
  if on != bkCpu: result = to(result, on)

proc toBytes*(a: Array; target: pointer) =
  ## The numbers of an array written in reading order at an address, at their own width.
  if size(a) == 0: return
  let row = own(reshape(to(a, bkCpu), [size(a)]), CpuArray)
  let bytes = bits(dtype(a)) div 8
  if strides(row)[0] == 1: copyMem(target, cast[pointer](firstNumber(row)), size(a) * bytes)
  else:                                            # one axis with steps, such as a column: no copy was needed to make it a row
    let first = firstNumber(row)
    let step = strides(row)[0] * bytes
    let places = cast[ptr UncheckedArray[byte]](target)
    for i in 0 ..< size(a): copyMem(addr places[i * bytes], cast[pointer](first + i * step), bytes)

# ---- An array as a handle: a number the other language keeps and gives back

type Box[T] = object
  it: T

proc handle*[T](it: T): int =
  let b = createShared(Box[T])
  b.it = it
  cast[int](b)
proc held*(h: int; T: typedesc = Array): T = cast[ptr Box[T]](h).it
proc release*(h: int; T: typedesc = Array) =
  let b = cast[ptr Box[T]](h)
  `=destroy`(b[])
  deallocShared(b)
