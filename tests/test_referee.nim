## The referee tests itself, then compares the library with NumPy's values (tools/difftest.nim):
## the promotion table, and every backend through the conformance test, on the three targets.
import std/assertions
import narry
import narry/defaults
import ../tools/difftest

assert selfTest() == 0
let tally = difftest(true)
assert tally.errors == 0
# the promotion table, then every function that has values, on the CPU backend and on the
# tape, writes included (decision 0116). Nothing waits for a candidate on either. A backend the program
# was built with (-d:narryBackends=tally, which can do all the CPU backend can) is compared
# in full. No case waits on any target, also where an `int` has 32 bits (JavaScript)
var added = 0
var half = 0                 # a backend with no 64 bits is asked what it can hold (tests/outside/half.nim)
for backend in Backend:
  assert has(backend, capIndexed)
  if not held(dtFloat64, backend): half = half + 1
  elif backend != bkCpu and backend != bkTape: added = added + 1
if half == 0:
  assert tally.compared == 1 + (2 + added) * 182 and tally.withoutCandidate == 0
  assert tally.notYet == 0
  assert tally.casesCompared == 161 + (2 + added) * 19356
  assert tally.lacking == 0
else:
  assert tally.casesCompared >= 161 + (2 + added) * 19356 + half * 6400 and tally.lacking > 0
assert tally.values > 800000
