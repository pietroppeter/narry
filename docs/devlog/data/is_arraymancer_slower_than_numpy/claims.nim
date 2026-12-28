## The two examples of Arraymancer's page on speed (https://mratsim.github.io/Arraymancer/uth.speed.html), and single operations, with
## Arraymancer alone: `claims NAME` prints `name | milliseconds, the best | milliseconds, the middle | runs | answer`. claims.py is the same in NumPy.
import std/[monotimes, cmdline, math, algorithm]
import arraymancer/tensor
import seeded

template timed(name: string; body: untyped) =
  block:
    var answer = float(body)
    var times: seq[float]
    let whole = getMonoTime()
    while times.len < 400 and (times.len < 3 or ticks(getMonoTime()) - ticks(whole) < 500_000_000):
      let start = getMonoTime()
      answer = float(body)
      times.add float(ticks(getMonoTime()) - ticks(start)) / 1e6
    echo name, " | ", min(times), " | ", sorted(times)[times.len div 2], " | ", times.len, " | ", answer

proc main() =
  let name = paramStr(1)
  let t = table(1_000_000, 1, 3).toTensor
  let u = table(1_000_000, 1, 4).toTensor
  case name
  of "sigmoid": timed(name, (1.0 /. (1.0 +. exp(-t)))[7])
  of "sigmoid in one loop": timed(name, t.map_inline(1.0 / (1.0 + exp(-x)))[7])
  of "a + b": timed(name, (t + u)[7])
  of "exp(a)": timed(name, exp(t)[7])
  of "tanh(a)": timed(name, tanh(t)[7])
  of "sin(a)": timed(name, sin(t)[7])
  of "sum(a)": timed(name, sum(t))
  of "max(a)": timed(name, max(t))
  of "a < b": timed(name, (if (t <. u)[7]: 1 else: 0))
  of "sort(a)": timed(name, sorted(t)[7])
  else: quit("no claim " & name)

main()
