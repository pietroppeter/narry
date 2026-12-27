## Whole programs, timed: what people do with an array, where `bench.nim` times one operation at a time. `programs.py` has the
## same ones in Python, on the same numbers, and `whole.py` runs them all and compares the answers.
##
##   programs NAME [float32]       # one program: `name | milliseconds, the best | milliseconds, the middle | runs | answer`
##
## Every program starts from arrays that are where they will be used, and ends with one number in its hands, so a GPU has finished
## when the clock stops. It compiles on Nim 2, on Nimony and with `nim js -d:nodejs`, on the CPU backend; with
## `-d:onArraymancer` and `-d:onGpu` its arrays live there (`tools/arraymancer.sh`, `tools/gpu.sh`). With `-d:noExamples`, and `-d:noPca`, it leaves out what
## stands on `examples/`: for the library as it was, before they were there.
import std/[monotimes, cmdline]
import narry
when defined(nimony): import std/syncio
when defined(onArraymancer):
  import narry/backends/arraymancer
when defined(onGpu):
  from narry/backends/gpu import gpuPatience
when not defined(noExamples):
  import ../../examples/scikit_learn/logistic_regression
  when declared(eigh) and not defined(noPca):
    import ../../examples/scikit_learn/pca
include narry/compat/canfail

when defined(onGpu):
  const place = bkGpu
elif defined(onArraymancer):
  const place = bkArraymancer
else:
  const place = bkCpu

const
  longest = 500_000_000'i64      ## a program is run again until this many nanoseconds have passed
  fewest = 5                       ## and at least so many times
  most = 400
var asked {.threadvar.}: string
var small {.threadvar.}: bool

proc there(x: Array): Array {.canFail.} =
  ## The numbers of a program, in its dtype and on its backend.
  to(astype(x, if small: dtFloat32 else: dtFloat64), place)

proc middleOf(times: seq[float]): float =
  var t = times
  for i in 1 ..< t.len:
    var k = i
    while k > 0 and t[k - 1] > t[k]:
      let x = t[k]
      t[k] = t[k - 1]
      t[k - 1] = x
      dec k
  result = t[t.len div 2]

template timed(name: string; body: untyped) =
  ## `body` is a float, the answer. The first run is not counted: it is where a GPU makes its kernels and a browser compiles.
  block:
    var answer = float(body)
    var times: seq[float] = @[]
    let whole = getMonoTime()
    while times.len < most and (times.len < fewest or ticks(getMonoTime()) - ticks(whole) < longest):
      let start = getMonoTime()
      answer = float(body)
      times.add float(ticks(getMonoTime()) - ticks(start)) / 1e6
    var best = times[0]
    for t in times:
      if t < best: best = t
    echo name, " | ", best, " | ", middleOf(times), " | ", times.len, " | ", answer

proc table(rows, columns, seed: int): Array {.canFail.} =
  let rng = randomState(seed)
  result = there(rng.uniform(-1.0, 1.0, @[rows, columns]))

# ---- the programs

proc planet(start, speed: Array): float {.canFail.} =
  ## Five planets around a sun, 200 small steps: ten numbers at a time, where a call costs more than its loop.
  var x = start
  var v = speed
  for step in 1 .. 200:
    let far = sum(x * x, axis = 1, keepdims = true)
    v = v - 0.001 * x / (far * sqrt(far))
    x = x + 0.001 * v
  result = toFloat(sum(x * x))

proc bell(x: Array): float {.canFail.} =
  ## One formula over a million numbers: the density of the normal distribution, and its mean.
  toFloat(mean(exp(-0.5 * square((x - 0.1) / 0.7)) / 1.7546))

proc standardise(t: Array): float {.canFail.} =
  ## Every column of a table shifted to mean 0 and scaled to spread 1.
  toFloat(sum(abs((t - mean(t, axis = 0)) / std(t, axis = 0))))

proc clusters(points, centres: Array): float {.canFail.} =
  ## A step of k-means: the closest of 16 centres for each of 100,000 points.
  let across = matmul(points, centres.T)
  let far = sum(points * points, axis = 1, keepdims = true) - 2.0 * across + sum(centres * centres, axis = 1)
  result = toFloat(sum(astype(argmin(far, axis = 1), dtype(points))))

proc life(board: Array): float {.canFail.} =
  ## Ten generations of the game of life, on a board of 512 by 512 whose edges meet.
  var a = board
  for generation in 1 .. 10:
    let up = roll(a, 1, axis = 0)
    let down = roll(a, -1, axis = 0)
    let near = up + down
    let n = near + roll(near + a, 1, axis = 1) + roll(near + a, -1, axis = 1)
    a = astype(logicalOr(n == 3, logicalAnd(n == 2, a == 1)), dtInt32)
  result = toFloat(sum(a))

proc learn(X, y: Array): float {.canFail.} =
  ## Ten steps of a logistic regression by hand, down the slope: 100,000 rows of 20 numbers.
  var w = there(zeros(20))
  for step in 1 .. 10:
    let chance = 1.0 / (1.0 + exp(-matmul(X, w)))
    w = w - 0.5 * matmul(X.T, chance - y) / 100_000.0
  result = toFloat(sum(abs(w)))

proc chances(scores: Array): float {.canFail.} =
  ## Ten scores a row, for 100,000 rows, turned into ten chances: the softmax at the end of a classifier.
  let e = exp(scores - max(scores, axis = 1, keepdims = true))
  result = toFloat(sum(square(e / sum(e, axis = 1, keepdims = true))))

proc orders(x: Array): float {.canFail.} =
  ## A million prices: sorted for their median, and how often each price comes.
  let ordered = sort(x)
  result = toFloat(ordered[500_000]) + toFloat(max(uniqueCounts(ordered).counts))

proc over(x: Array; limit: float): float {.canFail.} =
  ## What a mask picks out of a million numbers: their mean.
  toFloat(mean(x[x > limit]))

when declared(rfft):
  proc spectrogram(sound, window: Array): float {.canFail.} =
    ## A sound of a million numbers cut in frames of 1024: how loud each pitch is in each.
    toFloat(sum(square(abs(rfft(sound * window)))))

proc run() {.canFail.} =
  case asked
  of "planets":
    let x = table(5, 2, 1) + 2.0
    let v = table(5, 2, 2) * 0.1
    timed(asked, planet(x, v))
  of "bell":
    let x = table(1_000_000, 1, 3)[_, 0]
    timed(asked, bell(x))
  of "standardise":
    let t = table(100_000, 20, 4)
    timed(asked, standardise(t))
  of "clusters":
    let points = table(100_000, 10, 5)
    let centres = table(16, 10, 6)
    timed(asked, clusters(points, centres))
  of "life":
    let board = to(astype(randomState(7).randint(0, 2, 512 * 512), dtInt32), place)
    let a = reshape(board, @[512, 512])
    timed(asked, life(a))
  of "learn":
    let X = table(100_000, 20, 8)
    let y = astype(X[_, 0] + X[_, 1] > 0.0, dtype(X))
    timed(asked, learn(X, y))
  of "chances":
    let scores = table(100_000, 10, 16) * 3.0
    timed(asked, chances(scores))
  of "orders":
    let x = there(randomState(9).randint(0, 1000, 1_000_000))
    timed(asked, orders(x))
  of "over":
    let x = table(1_000_000, 1, 10)[_, 0]
    timed(asked, over(x, 0.2))
  of "product":
    let a = table(500, 500, 11)
    let b = table(500, 500, 12)
    timed(asked, toFloat(sum(abs(matmul(a, b)))))
  of "solve":
    when declared(solve):
      let a = table(500, 500, 13)
      let b = a[_, 0] * 2.0
      timed(asked, toFloat(sum(solve(a, b))))
  of "spectrogram":
    when declared(rfft):
      let sound = reshape(table(1_048_576, 1, 14), @[1024, 1024])
      let window = there(0.5 - 0.5 * cos(arange(1024.0) * 6.283185307179586 / 1024.0))
      timed(asked, spectrogram(sound, window))
  of "fit":
    when not defined(noExamples):
      # ten classes, as many columns as a small picture has points
      let rng = randomState(42)
      let truth = rng.uniform(-1.0, 1.0, @[64, 10])
      let rows = rng.uniform(-1.0, 1.0, @[10_000, 64])
      let noise = rng.uniform(-2.0, 2.0, @[10_000, 10])
      let y = to(astype(argmax(matmul(rows, truth) + noise, axis = 1), dtInt32), place)
      let X = there(rows)
      timed(asked, toFloat(sum(abs(logisticRegression().fit(X, y).coef))))
  of "pca":
    when declared(pca):
      let X = table(100_000, 50, 15)
      timed(asked, toFloat(sum(pca(5).fit(X).explainedVariance)))
  else: quit("no program " & asked)

proc main() {.canFail.} =
  asked = paramStr(1)
  small = paramCount() >= 2 and paramStr(2) == "float32"
  when defined(onGpu): gpuPatience(1_000_000)      # ask the GPU again and again: a Mac says that it is done some milliseconds late
  run()

when failuresCanBeCaught:
  try: main()
  except ArrayError as e: quit(e.msg)
else: main()
