## What must be true of the explorer's numbers, asked on the three targets: check.nim prints one line.
import narry
import std/assertions
when defined(nimony): import std/syncio
import digits, deep, spots, arrays

proc slow(cx, cy: Long; limit: int): int =
  ## A point followed with all the digits, all the way: the plain and slow way, which nobody can doubt.
  let p = follow(long(0.0), long(0.0), cx, cy, limit)
  let n = p.x.len - 1
  if p.x[n] * p.x[n] + p.y[n] * p.y[n] > far: n else: -1

proc slowJulia(zx, zy, cx, cy: Long; limit: int): int =
  let p = follow(zx, zy, cx, cy, limit)
  let n = p.x.len - 1
  if p.x[n] * p.x[n] + p.y[n] * p.y[n] > far: n else: -1

proc left(s: Seen): int =
  ## The whole turn at which a point left. The fraction added to it is between 0 and 1.
  if s.turns < 0.0: -1 else: int(s.turns)

proc points(place: Spot; side, limit: int; julia: bool): tuple[same, near, all: int] =
  ## Points of a picture, the quick way and the slow way.
  result = (0, 0, 0)
  let x = parseLong(place.x)
  let y = parseLong(place.y)
  let fromZero = follow(long(0.0), long(0.0), x, y, limit)
  let p = (if julia: paths(follow(x, y, x, y, limit), fromZero) else: paths(fromZero))
  let pixel = place.width / float(side)
  for j in 0 ..< side:
    for i in 0 ..< side:
      let right = (float(i) + 0.5 - 0.5 * float(side)) * pixel
      let up = (float(j) + 0.5 - 0.5 * float(side)) * pixel
      let quick = left(look(p, julia, right, up, pixel, limit))
      let exact = (if julia: slowJulia(x + long(right), y + long(up), x, y, limit) else: slow(x + long(right), y + long(up), limit))
      inc result.all
      if quick == exact: inc result.same
      elif quick >= 0 and exact >= 0 and abs(quick - exact) <= 1: inc result.near

proc withArrays(place: Spot; side, limit: int): int {.raises: ArrayError.} =
  ## The points on which narry's version and the loops do not agree. The loops wait until 256, narry's count stops at 2: a few turns.
  let known = follow(long(0.0), long(0.0), parseLong(place.x), parseLong(place.y), limit)
  let path = asarray(known.x) + asarray(known.y) * 1'j
  let counts = stayBeside(path, plane(0.0, 0.0, place.width, side, side), limit)
  let p = paths(known)
  let pixel = place.width / float(side)
  result = 0
  for r in 0 ..< side:
    for c in 0 ..< side:
      let s = look(p, false, (float(c) - 0.5 * float(side - 1)) * pixel, (0.5 * float(side - 1) - float(r)) * pixel, pixel, limit)
      let n = toInt(item(counts, [r, c]))
      if s.turns < 0.0:
        if n != limit: inc result
      elif s.turns - float(n) < 1.0 or s.turns - float(n) > 6.0: inc result

proc checkAll*(): string {.raises: ArrayError.} =
  let a = parseLong("-0.743643887037158704752191506114774")
  let b = parseLong("0.131825904205311970493132056385139")
  doAssert (a * b).text(45) == "-0.098031527815426319638197897382894493725736730"      # Python's decimal says the same
  doAssert (a - b).text(12) == "-0.875469791242"
  doAssert long(0.1).text(50) == "0.10000000000000000555111512312578270211815834045410" # what the float64 called 0.1 is
  var same, near, all = 0
  for (k, limit, julia) in [(1, 500, false), (3, 3000, false), (4, 3000, false), (2, 400, false), (2, 400, true)]:
    let r = points(places[k], 14, limit, julia)
    same += r.same
    near += r.near
    all += r.all
  let off = withArrays(places[4], 20, 3000) + withArrays(places[2], 20, 500)
  "map of Julia sets: " & $same & " of " & $all & " points as with all the digits, " & $near & " a turn away, " & $(all - same - near) & " wrong; " & $off & " of 800 differ with arrays"

when isMainModule:
  proc main() {.raises: ArrayError.} = echo checkAll()
  try: main()
  except ArrayError as e: echo "failed: ", e.msg
