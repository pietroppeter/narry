## The case signal, ported by the thread that writes the guide, before there was one: its last version.
import std/math
import narry
when defined(nimony): import std/syncio

proc main() {.raises: ArrayError.} =
  let t = arange(512) / 128.0
  let rng = randomState(3)
  let y = 0.4 * t + 1.5 * sin(2 * PI * 7 * t) + 0.8 * cos(2 * PI * 19.5 * t) + 0.2 * rng.randn(512)
  let A = stack([t, onesLike(t)], axis = 1)
  let line = solve(A.T ∙ A, A.T ∙ y)
  let flat = y - A ∙ line
  let hanning = 0.5 - 0.5 * cos(2 * PI * arange(512) / 511)
  let power = abs(rfft(flat * hanning)) ^ 2
  let freqs = rfftfreq(512, d = 1.0 / 128)
  var p = copy(power)
  var top: seq[float] = @[]
  for _ in 0 ..< 2:
    let i = toInt(argmax(p))
    top.add toFloat(freqs[i])
    p[max(0, i - 2) .. i + 2] = 0
  let total = cumulativeSum(flat, includeInitial = true)
  let smooth = (total[9 .. _] - total[_ .. ^10]) / 9
  echo round(line * 1e4) / 1e4, " ", top
  echo smooth.shape, " ", round(smooth[0 .. 3] * 1e4) / 1e4, " ", round(std(smooth) * 1e5) / 1e5
  echo round(where(abs(flat) > 2, sign(flat) * 2, flat)[_ | 100] * 1e3) / 1e3

try: main()
except ArrayError as e: echo e.msg
