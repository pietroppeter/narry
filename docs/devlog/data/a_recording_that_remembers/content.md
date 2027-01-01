<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A recording that remembers

```yaml
did:
  - {kind: faster, part: tape, what: "The recording backend keeps what it computed: a logistic regression on 10,000 rows takes 7.6 ms in place of 742"}
  - {kind: added, part: tape, what: "The recording backend accepts writes"}
```

## Point

`bkTape`, narry's backend that writes operations down and computes them when a number is read, now keeps what it computed and accepts writes. A logistic regression on 10,000 rows went from 742 ms to 7.6 on it. For speed on the processor, recording does not pay. The tape is there to try what a GPU backend will do.

## Facts

- Before, the tape kept only the numbers of the array that was read, so in a loop every round computed all the rounds before it.
- Now, when it runs, it keeps the numbers of every array the program still holds. `alone` asks Nim for the count of references.
- Two problems. After a failure, steps had forgotten what they read: `giveBack` restores it. On large arrays, which run in blocks, results in between were never written out: now those that the program holds are.
- In JavaScript nobody counts, so everything computed is kept, and nothing runs in blocks.
- One step of L-BFGS on 10,000 numbers: 111 ms before, 0.79 now, 0.57 on the CPU backend (less is better).
- A write is a new step that makes the whole array with the write in it. A part (a slice, a transpose) remembers its path from the whole, so parts see writes and can be written, as views do. The array is copied only when somebody can still see the old numbers.
- Checks: 3,000 random programs agree with the CPU backend; 60 run with the tests. The 1,368 cases from NumPy that write, of 19,356, now run on the tape and pass.
- One difference that the random programs found stays: `reshape(m.T * 2, ...)` is a copy on the CPU backend and a part on the tape. The standard allows both; `copy = true` settles it.
- Tape beside CPU backend, in time (below 1 the tape is faster): a long formula 2.2 on 1,000 items, 0.9 on 100,000, 0.6 on a million; a logistic regression 3.4, 1.5 and 1.0 on 100, 10,000 and 100,000 rows; the game of life 2.3 and 1.2 on 1,024 and 1,048,576 cells.
- Blocks are of 8,192 items, 1,024 before.
- Writing one number and reading one, in turn, in 1,000 numbers: 3.2 µs a round against 0.6, because each write copies the array.
- The CPU backend goes on computing at once.
- The tape lacks two capabilities: strides (`Viewed`), and being asked to write over an operand (`Reused`).

## Terms

- Backend: the part of narry that holds the numbers and computes with them.
- Step: one operation on the tape, and the steps it reads.

## Not known

- The memory of the kept arrays.
- Whether small writes are worse on a GPU (expected).

## Links

- `speed.nim`, `measure.sh`, `before.txt`, `c.txt`, `js.txt`, beside this file
- [Decision 0116](https://pietroppeter.github.io/narry/decisions/#0116-a-backend-that-records-remembers-what-it-computed-and-records-every-write)
- [The plan for a GPU](https://pietroppeter.github.io/narry/devlog/the-plan-for-a-gpu/)
