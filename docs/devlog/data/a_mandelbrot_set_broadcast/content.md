<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The Mandelbrot set without a loop

```yaml
did:
  - {kind: found, part: cpu, what: "The Mandelbrot set written with arrays takes 24 times as long as plain loops that stop early"}
```

## Point

The Mandelbrot set is two lines of array code, repeated, with no loop over points and no mask. It takes 24 times as long as plain loops on C: arrays cannot stop early, and each operation is a walk of its own.

## Facts

- `c` is a row (the part across) and a column (the part up), and broadcasting makes the picture. The same file runs on Nim to C, on `nim js` and on Nimony.
- No mask is needed: a number that goes farther than 2 from the origin grows to infinity, then becomes `nan`, and `nan <= 4.0` is false, so the point is not counted again.
- 300 by 400 points, 50 turns, C, nanoseconds a point (less is better): loops that stop 55, loops that do all turns 209, NumPy with a complex array 301, NumPy with two real arrays 587, narry with two real arrays 1,310.
- The 24 times are 3.8 (a point needs 14 turns on average, and the arrays do 50) times 6.3 (12 operations a turn, each a walk that makes a new array).
- An operation of narry costs 4.0 ns an item on 9 by 12 points, 1.2 on 90 by 120 and 3.7 on 750 by 1000.
- On 300 by 400 numbers, adding a row or a column by broadcasting costs the same as adding a whole array.
- In a browser narry takes 8,945 ns a point, 151 times the loops there (59).
- Keeping only the points that have not left, on 90 by 120 points: 1,014 ns against 726 at 50 turns (slower), 3,529 against 12,792 at 800 (faster). `nonzero` costs 10.6 ns an item.
- All counts are those of the loops on four windows of 61 by 80 points, on the three targets.
- The area found with 1000 turns is 1.512; careful estimates say 1.506592.

## Terms

- Turn: one application of `z = z * z + c` to every point.
- Leave: `z` gets farther than 2 from the origin, and never comes back.
- Tape: the backend of narry that records operations and runs them when the numbers are read.

## Not known

- How much of the time on 9 by 12 points is the fixed cost, and whether memory is why an operation costs more on large pictures: both are a reading of the numbers, not a profile.
- narry was not timed on Nimony.

## What was missing that day

Complex numbers, a mask between the brackets, a write at a list of places, and a tape that survives a loop (9 turns of 5 by 7 points took 0.7 seconds).

## Links

- `mandelbrot.nim`, `check.nim`, `measured.json` here
- [What does `a + b * c` cost?](https://pietroppeter.github.io/narry/devlog/what-does-a-plus-b-times-c-cost/)
- [Game of Life on an array](https://pietroppeter.github.io/narry/devlog/game-of-life-on-an-array/)
- [From Python to NumPy](https://www.labri.fr/perso/nrougier/from-python-to-numpy/)
