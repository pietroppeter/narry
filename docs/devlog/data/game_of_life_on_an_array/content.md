<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Game of Life on an array

```yaml
did:
  - {kind: added, part: posts, what: "The Game of Life in two short procedures"}
  - {kind: found, part: functions, what: "The game showed five things that narry lacked"}
```

## Point

Conway's Game of Life needs two short procedures of narry and no loop over cells: eight views of one board, added, count the neighbours. The game is right on every target, slower than two plain loops, and it showed five things that narry lacked on 24 December 2026.

## Facts

- Rules: a dead cell with three neighbours alive is born, a living cell with two or three stays, every other cell is dead in the next generation.
- The board is an array of bytes with a border of dead cells, so every moved view fits. For a world without edges, four writes copy the opposite edges into the border, and `step` does not change.
- Checked against two plain loops for 40 generations of 30 by 41 random cells, with edges and without, on C, JavaScript and Nimony.
- The R-pentomino has 116 cells at generation 1103, on C.
- Nanoseconds a cell for one generation of 1000 by 1000 cells, less is better: narry 11.7 on C, two loops 6.5, NumPy 2.2; in a browser narry 524, two loops 33.
- narry does fourteen operations on the whole board, and thirteen of them make a new array; the loops do all in one walk. On 10 by 10 cells an operation costs about 575 ns, mostly the price of an array.
- Missing: a number in `where`; `roll`; a mask between the brackets; a way to put a border around an array (`concat` twice does it); a tape that knows an array it has seen.
- On the tape backend each operation copies the tapes of its operands, and a generation uses the board before it seventeen times. So each generation costs about 19 times the one before: four take 2.1 seconds on 8 by 8 cells, and a fifth does not fit in memory. One list for all arrays would avoid it.
- Nothing changed in the library.

## Terms

- View: a part of an array read in the same memory, without a copy.
- Tape: the backend that writes operations down and computes them when the numbers are read.
- Glider: five cells that are themselves again after four generations, one cell down and one to the right.

## Not known

- Why a generation takes narry five times as long as NumPy.
- Where the time goes in a browser. That bytes are the reason is concluded from two measurements, not from a profile.
- The gun was typed from memory; the check says that it behaves as the gun does.

## Links

- `life.nim`, `plain.nim`, `check.nim`, `tape.nim`, `measured.json`, here
- [Gardner's column, October 1970](https://www.ibiblio.org/lifepatterns/october1970.html)
- [From Python to NumPy](https://www.labri.fr/perso/nrougier/from-python-to-numpy/#the-game-of-life)
- The post *What does `a + b * c` cost?*
