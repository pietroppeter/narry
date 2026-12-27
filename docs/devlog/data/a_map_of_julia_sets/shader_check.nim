## Writes, as JSON, the pictures that shader_check.js asks of the shader, and the answers of the loops in float64.
import std/[json, strutils]
import digits, deep, panel

const side = 96
var jobs = newJArray()
for (k, limit, julia) in [(1, 1500, false), (3, 6000, false), (4, 9000, false), (2, 900, false), (2, 900, true)]:
  let place = places[k]
  let (x, y) = (parseLong(place.x), parseLong(place.y))
  let fromZero = follow(long(0.0), long(0.0), x, y, limit)
  let p = (if julia: paths(follow(x, y, x, y, limit), fromZero) else: paths(fromZero))
  let pixel = place.width / float(side)
  var turns: seq[string]
  for j in 0 ..< side:
    for i in 0 ..< side:
      let s = look(p, julia, (float(i) + 0.5 - 0.5 * side) * pixel, (0.5 * side - 0.5 - float(j)) * pixel, pixel, limit)
      turns.add formatFloat(s.turns, ffDecimal, 3)
  jobs.add %*{"name": place.name & (if julia: ", its Julia set" else: ""), "limit": limit, "julia": julia, "pixel": pixel, "side": side, "x": p.x, "y": p.y,
              "start": p.start, "last": p.last, "zero": p.zero, "zeroLast": p.zeroLast, "turns": turns.join(" ")}
echo jobs
