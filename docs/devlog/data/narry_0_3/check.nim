## Shakes the globe with the town in it, and asks: does the snow leave the ground, come down again, lie on roofs, and stay out of the houses?
import std/[math, strformat]
import narry except round
import ../a_town_of_arrays/town
import ../what_happens_in_a_snow_globe/[water, globe]
import plate, shakes
import std/times

proc main() {.raises: [ArrayError, ValueError, IOError].} =
  let town = buildTown(7)
  var g = newGlobe(usual())
  g.water.complete()
  var p = newPlate(town, g.glass.many)
  var angle = 0.0
  proc run(what: Shake; seconds: float) {.raises: [ArrayError, ValueError, IOError].} =
    for k in 0 ..< int(seconds / step):
      let felt = feels(what, float(k) * step, angle)
      g.turn(felt.turning)
      g.move(felt.pull)
      g.land(p)
      if k mod 30 == 29: stdout.write &" {p.lying * 100.0:.0f}"
    echo ""
  let t0 = cpuTime()
  run(rest, 14.0)
  doAssert p.lying > 0.95, "the snow comes down"
  let still = g.x
  run(rest, 1.0)
  let moved = sort(vectorNorm(g.x - still, axis = 0))
  echo &"moved in a second at rest: 95 in 100 less than {toFloat(moved[1520]):.4f}, the last one {toFloat(moved[^1]):.4f}"
  doAssert toFloat(moved[1520]) < 0.01, "and stays"
  run(shake, 2.0)
  doAssert p.lying < 0.3, "a shake lifts it"
  run(rest, 16.0)
  run(over, 2.7)
  doAssert p.lying < 0.2, "turned over"
  run(rest, 16.0)
  echo cpuTime() - t0, " s"
  doAssert toFloat(max(vectorNorm(g.x, axis = 0))) < 1.01
  echo "town in a globe: ok"
main()
