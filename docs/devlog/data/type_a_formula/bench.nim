## The timings of the post *Type a formula, see its landscape*: four ways to run a formula, and two to paint. Prints
## `way | formula | points | ns a point`, the best of several rounds. measure.sh runs it on C and in Node.
import std/[math, strutils]
import narry
import formula, ways, picture
when defined(js):
  proc now(): float {.importjs: "performance.now(@)".}
  proc compiled(body: cstring): (proc (x, y: float): float {.closure, raises: [].}) {.importjs: "new Function('x', 'y', 'return ' + #)".}
else:
  import std/monotimes
  proc now(): float = float(getMonoTime().ticks) / 1e6

var kept = 0.0                       # so that nothing is left out as useless

template best(body: untyped): float =
  ## The least milliseconds of a run, over about half a second.
  var least = 1e30
  var times = 1
  let since = now()
  while now() - since < 350.0:
    let t = now()
    for k in 1 .. times: body
    let took = now() - t
    if took < 5.0: times *= 2
    else: least = min(least, took / float(times))
  least

proc four(x, y: float): float =
  ## The one of the formulas that is timed at every size, as a program known when it is compiled.
  let a = x * x + y - 11.0
  let b = x + y * y - 7.0
  ln(1.0 + a * a + b * b)

proc run() {.raises: ArrayError.} =
  const valleys = "log(1 + (x^2 + y - 11)^2 + (x + y^2 - 7)^2)"
  for (text, sides) in [(valleys, @[1, 3, 10, 32, 100, 316, 1000]), ("sin(x) * cos(y)", @[316]), ("sin(x * y)", @[316]), ("x^2 - y^2", @[316]),
                        ("sin(5a) * r * e^(-r)", @[316])]:
    let f = parse(text)
    for side in sides:
      let x = linspace(-6.0, 6.0, side)[newaxis, _]
      let y = linspace(-6.0, 6.0, side)[_, newaxis]
      let n = side * side
      let ns = 1e6 / float(n)
      echo "arrays | ", text, " | ", n, " | ", formatFloat(ns * best(kept += toFloat(ways.overArrays(f, x, y)[0, 0])), ffDecimal, 2)
      let g = heightOf(f)
      echo "each | ", text, " | ", n, " | ", formatFloat(ns * best(kept += toFloat(vectorize(g, x, y)[0, 0])), ffDecimal, 2)
      if text == valleys:
        echo "known | ", text, " | ", n, " | ", formatFloat(ns * best(kept += toFloat(vectorize(four, x, y)[0, 0])), ffDecimal, 2)
        when defined(js):
          let h = compiled("Math.log(1 + (x * x + y - 11) ** 2 + (x + y * y - 7) ** 2)")
          echo "engine | ", text, " | ", n, " | ", formatFloat(ns * best(kept += toFloat(vectorize(h, x, y)[0, 0])), ffDecimal, 2)
  var colours: seq[float] = @[]
  for i in 0 ..< 3 * shades: colours.add float(i mod 256)
  let palette = reshape(asarray(colours), [shades, 3])
  let w = Window(x: 0.0, y: 0.0, width: 12.0)
  let h = ways.overArrays(parse(valleys), w.across(316), w.down(316, 316))
  let s = scaleOf(h)
  echo "paint arrays | ", valleys, " | 99856 | ", formatFloat(1e6 / 99856.0 * best(kept += toFloat(picture.overArrays(h, s, palette)[0, 0, 0])), ffDecimal, 2)
  let p = paint(s, colours, 316)
  echo "paint each | ", valleys, " | 99856 | ", formatFloat(1e6 / 99856.0 * best(kept += toFloat(vectorize(p, h[_ .. ^2, _ .. ^2], h[_ .. ^2, 1 .. _], h[1 .. _, _ .. ^2])[0, 0])), ffDecimal, 2)

try: run()
except ArrayError as e: quit "failed: " & e.msg
if kept == 1.5: echo kept
