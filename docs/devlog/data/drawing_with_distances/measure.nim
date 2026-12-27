## Times the three walks of march.nim on one picture, and counts how many distances each asks for. Prints a line for each:
## what | milliseconds | distances asked. measure.sh runs it on C and on JavaScript.
import std/[times, monotimes, strformat, strutils]
import narry
import march

const (rows, columns) = (when defined(js): (60, 90) else: (120, 180))
let rays = raysOf(rows, columns)

template timed(what: string; body: untyped) =
  ## The best of three.
  var best = Inf
  var asked = 0
  for again in 1 .. 3:
    let start = getMonoTime()
    asked = body.asked
    best = min(best, float(inMicroseconds(getMonoTime() - start)) / 1000.0)
  echo what & " | " & formatFloat(best, ffDecimal, 1) & " | " & $asked

echo &"picture | {rows} | {columns}"
timed("all", walkAll(rays))
timed("those", walkThose(rays))
timed("loop", walkLoop(rays))
let (a, b, c) = (walkAll(rays).gone, walkThose(rays).gone, asarray(walkLoop(rays).gone))
echo &"apart | {toFloat(max(abs(a - c)))} | {toFloat(max(abs(b - c)))}"
