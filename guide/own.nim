## The guide's examples on a function of your own: one number at a time, over a whole array.
import std/math
import narry

# ---- vectorize
proc fare(km: float): float =          # a taxi: 4 to start, then cheaper after ten kilometers
  if km <= 0: 0.0
  elif km <= 10: 4 + 1.5 * km
  else: 19 + 1.1 * (km - 10)

let trips = asarray([0.0, 2.0, 10.0, 30.0])
echo vectorize(fare, trips)
echo vectorize(proc (km, people: float): float = fare(km) / people, trips, asarray([[1], [2]]))
echo vectorize(proc (km: float): bool = km > 5, trips)

# ---- same-name
proc steps(n: int): int =              # Collatz: halve it, or triple it and add one, until 1
  result = 0
  var m = n
  while m != 1:
    m = if m mod 2 == 0: m div 2 else: 3 * m + 1
    result += 1

proc steps(n: Array): Array {.raises: ArrayError.} =
  let one = proc (n: int): int = steps(n)
  result = vectorize(one, n)

echo steps(arange(1, 11))
