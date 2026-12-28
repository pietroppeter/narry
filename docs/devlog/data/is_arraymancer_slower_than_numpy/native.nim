## Twelve of the fourteen programs of tools/bench/programs.nim, written with Arraymancer alone: no narry in what is timed.
##
##   native NAME plain|fused      # one program: `name | milliseconds, the best | milliseconds, the middle | runs | answer`
##
## `plain` writes one operation after another, as the NumPy program does. `fused` writes them as Arraymancer's documentation
## advises: one loop for a whole formula, with `map_inline` and its like. Left out: `spectrogram` (Arraymancer has no Fourier
## transform) and `fit` (it has no logistic regression with L-BFGS). Built and run by ways.py.
import std/[monotimes, cmdline, math, algorithm]
import arraymancer/[tensor, linear_algebra]
import seeded

type T = float64

proc middleOf(times: seq[float]): float = sorted(times)[times.len div 2]

template timed(name: string; body: untyped) =
  block:
    var answer = float(body)
    var times: seq[float]
    let whole = getMonoTime()
    while times.len < 400 and (times.len < 5 or ticks(getMonoTime()) - ticks(whole) < 500_000_000):
      let start = getMonoTime()
      answer = float(body)
      times.add float(ticks(getMonoTime()) - ticks(start)) / 1e6
    echo name, " | ", min(times), " | ", middleOf(times), " | ", times.len, " | ", answer

proc tensor(rows, columns, seed: int): Tensor[T] = table(rows, columns, seed).toTensor.reshape(rows, columns)

# ---- one operation after another

proc planets(start, speed: Tensor[T]): float =
  var x = start.clone
  var v = speed.clone
  for step in 1 .. 200:
    let far = sum(x *. x, axis = 1)
    v = v -. 0.001 * x /. (far *. sqrt(far))
    x = x + 0.001 * v
  sum(x *. x)

proc bell(x: Tensor[T]): float = mean(exp(-0.5 * square((x -. 0.1) / 0.7)) / 1.7546)

proc standardise(t: Tensor[T]): float =
  let n = float(t.shape[0])
  # Arraymancer divides by n - 1, and NumPy by n
  sum(abs((t -. mean(t, axis = 0)) /. (std(t, axis = 0) * sqrt((n - 1) / n))))

proc clusters(points, centres: Tensor[T]): float =
  let far = sum(points *. points, axis = 1) -. 2.0 * (points * centres.transpose) +. sum(centres *. centres, axis = 1).transpose
  float(sum(argmin(far, axis = 1)))

proc life(board: Tensor[int32]): float =
  var a = board
  for generation in 1 .. 10:
    let near = roll(a, 1, axis = 0) + roll(a, -1, axis = 0)
    let n = near + roll(near + a, 1, axis = 1) + roll(near + a, -1, axis = 1)
    let alive = (n ==. 3'i32) or ((n ==. 2'i32) and (a ==. 1'i32))
    a = alive.map_inline(int32(x))       # `asType` does not compile with threads
  float(sum(a))

proc learn(X, y: Tensor[T]): float =
  var w = zeros[T](20)
  for step in 1 .. 10:
    let chance = 1.0 /. (1.0 +. exp(-(X * w)))
    w = w - 0.5 * (X.transpose * (chance - y)) / 100_000.0
  sum(abs(w))

proc chances(scores: Tensor[T]): float =
  let e = exp(scores -. max(scores, axis = 1))
  sum(square(e /. sum(e, axis = 1)))

proc orders(x: Tensor[T]): float =
  let ordered = sorted(x)
  # Arraymancer's `unique` does not count, so this counts by hand
  var run, longest = 0
  for i in 0 ..< ordered.size:
    run = (if i > 0 and ordered[i] == ordered[i - 1]: run + 1 else: 1)
    longest = max(longest, run)
  ordered[500_000] + float(longest)

proc over(x: Tensor[T]): float = mean(x.masked_select(x >. 0.2))
proc product(a, b: Tensor[T]): float = sum(abs(a * b))

proc pca(X: Tensor[T]): float =
  let n = float(X.shape[0])
  let m = mean(X, axis = 0)
  let C = (X.transpose * X - n * (m.transpose * m)) / (n - 1)
  let (values, _) = symeig(C, return_eigenvectors = true)
  sum(values[values.size - 5 ..< values.size])

# ---- one loop for a formula

proc planetsFused(start, speed: Tensor[T]): float =
  var x = start.clone
  var v = speed.clone
  for step in 1 .. 200:
    let far = sum(x.map_inline(x * x), axis = 1)
    let cube = far.map_inline(x * sqrt(x)).broadcast(5, 2)
    apply3_inline(v, x, cube): x - 0.001 * y / z
    apply2_inline(x, v): x + 0.001 * y
  sum(x *. x)

proc bellFused(t: Tensor[T]): float =
  template at(v: float): float = exp(-0.5 * square((v - 0.1) / 0.7)) / 1.7546
  let total = t.fold_inline() do:
    x = at(y)
  do:
    x += at(y)
  do:
    x += y
  total / float(t.size)

proc standardiseFused(t: Tensor[T]): float =
  let n = float(t.shape[0])
  let m = mean(t, axis = 0).broadcast(t.shape)
  let s = (std(t, axis = 0) * sqrt((n - 1) / n)).broadcast(t.shape)
  sum(map3_inline(t, m, s, abs((x - y) / z)))

proc clustersFused(points, centres: Tensor[T]): float =
  let across = points * centres.transpose
  let p = sum(points.map_inline(x * x), axis = 1).broadcast(across.shape)
  let c = sum(centres.map_inline(x * x), axis = 1).transpose.broadcast(across.shape)
  float(sum(argmin(map3_inline(across, p, c, y - 2.0 * x + z), axis = 1)))

proc lifeFused(board: Tensor[int32]): float =
  var a = board
  for generation in 1 .. 10:
    let near = map2_inline(roll(a, 1, axis = 0), roll(a, -1, axis = 0), x + y)
    let wide = map2_inline(near, a, x + y)
    let n = map3_inline(near, roll(wide, 1, axis = 1), roll(wide, -1, axis = 1), x + y + z)
    a = map2_inline(n, a, int32((x == 3) or ((x == 2) and (y == 1))))
  float(sum(a))

proc learnFused(X, y: Tensor[T]): float =
  let truth = y
  var w = zeros[T](20)
  for step in 1 .. 10:
    let slope = X.transpose * map2_inline(X * w, truth, 1.0 / (1.0 + exp(-x)) - y)
    apply2_inline(w, slope): x - 0.5 * y / 100_000.0
  sum(abs(w))

proc chancesFused(scores: Tensor[T]): float =
  let e = map2_inline(scores, max(scores, axis = 1).broadcast(scores.shape), exp(x - y))
  sum(map2_inline(e, sum(e, axis = 1).broadcast(scores.shape), square(x / y)))

proc overFused(t: Tensor[T]): float =
  var total = 0.0
  var count = 0
  for v in t:
    if v > 0.2:
      total += v
      inc count
  total / float(count)

proc productFused(a, b: Tensor[T]): float =
  let c = a * b
  c.fold_inline() do:
    x = abs(y)
  do:
    x += abs(y)
  do:
    x += y

proc main() =
  # a procedure, and not the top of the file: a variable there is one for all threads, and with -d:openmp some answers were wrong
  let name = paramStr(1)
  let fused = paramStr(2) == "fused"
  template both(a, b: untyped) =
    if fused: timed(name, b) else: timed(name, a)
  template only(a: untyped) = timed(name, a)      # nothing to fuse

  case name
  of "planets":
    let x = tensor(5, 2, 1) +. 2.0
    let v = tensor(5, 2, 2) * 0.1
    both(planets(x, v), planetsFused(x, v))
  of "bell":
    let x = table(1_000_000, 1, 3).toTensor
    both(bell(x), bellFused(x))
  of "standardise":
    let t = tensor(100_000, 20, 4)
    both(standardise(t), standardiseFused(t))
  of "clusters":
    let points = tensor(100_000, 10, 5)
    let centres = tensor(16, 10, 6)
    both(clusters(points, centres), clustersFused(points, centres))
  of "life":
    let a = whole(2, 512 * 512, 7).toTensor.map_inline(int32(x)).reshape(512, 512)
    both(life(a), lifeFused(a))
  of "learn":
    let X = tensor(100_000, 20, 8)
    let y = map2_inline(X[_, 0], X[_, 1], (if x + y > 0.0: 1.0 else: 0.0)).reshape(100_000)
    both(learn(X, y), learnFused(X, y))
  of "chances":
    let scores = tensor(100_000, 10, 16) * 3.0
    both(chances(scores), chancesFused(scores))
  of "orders":
    let x = whole(1000, 1_000_000, 9).toTensor.map_inline(float(x))
    only(orders(x))
  of "over":
    let x = table(1_000_000, 1, 10).toTensor
    both(over(x), overFused(x))
  of "product":
    let a = tensor(500, 500, 11)
    let b = tensor(500, 500, 12)
    both(product(a, b), productFused(a, b))
  of "solve":
    let a = tensor(500, 500, 13)
    let b = (a[_, 0] * 2.0).reshape(500)
    only(sum(solve(a, b)))
  of "pca":
    let X = tensor(100_000, 50, 15)
    only(pca(X))
  else: quit("no program " & name)

main()
