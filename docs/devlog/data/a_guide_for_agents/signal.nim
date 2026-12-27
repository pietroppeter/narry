## The case signal, ported by a helper that had the guide: its first version, which ran on both compilers.
import std/[math, strutils]
import narry
when defined(nimony): import std/syncio

proc hanning(n: int): Array {.raises: ArrayError.} =
  result = 0.5 - 0.5 * cos(2.0 * PI * arange(n) / float(n - 1))

proc main() {.raises: ArrayError.} =
  let t = arange(512) / 128.0
  let rng = randomState(3)
  let y = 0.4 * t + 1.5 * sin(2 * PI * 7 * t) + 0.8 * cos(2 * PI * 19.5 * t) + 0.2 * rng.randn(512)
  let A = stack([t, onesLike(t)], axis = 1)
  let line = solve(A.T ∙ A, A.T ∙ y)               # the straight line under it
  let flat = y - A ∙ line
  let power = abs(rfft(flat * hanning(512))) ^ 2
  let freqs = rfftfreq(512, d = 1.0 / 128.0)
  var p = copy(power)
  var top: seq[float] = @[]
  for _ in 1 .. 2:                                 # the two strongest, two places apart at least
    let i = toInt(argmax(p))
    top.add toFloat(freqs[i])
    p[max(0, i - 2) ..< min(p.shape[0], i + 3)] = 0
  let total = cumulativeSum(flat, includeInitial = true)
  let smooth = (total[9 .. _] - total[_ .. ^10]) / 9  # a moving average
  echo round(line[0] * 10000) / 10000, " ", round(line[1] * 10000) / 10000, " ", top
  echo smooth.shape, " ", round(smooth[0 ..< 4] * 10000) / 10000, " ",
    formatFloat(toFloat(std(smooth)), ffDecimal, 5)
  let clipped = where(abs(flat) > 2, sign(flat) * 2, flat)
  echo round(clipped[_ .. _ | 100] * 1000) / 1000

try: main()
except ArrayError as e: echo "failed: ", e.msg
