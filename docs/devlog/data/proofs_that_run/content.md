<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Running Iverson's proofs on random arrays

```yaml
did:
  - {kind: added, part: tests, what: "Identities on large random arrays, which find mistakes the stored cases cannot"}
```

## Point

In his Turing lecture of 1979 Kenneth Iverson wrote proofs as lists of APL lines that must all give the same answer. We translated them to narry and ran them on random arrays. They hold on whole numbers, show where floats differ, and gave the library a new test.

## Facts

- 86 steps, from 13 proofs and groups of identities. On whole numbers every step holds. Most were also run on 64-bit integers that overflow, which wrap around and obey the same rules.
- On floats, in 1,000 runs, 27 of the 86 steps changed the answer at least once: those that do the arithmetic in another order or in another way. The other 59 never did; almost half of these use only whole numbers or bools.
- The slope between two close points: the first line, `(f(x+y) - f(x)) / y`, is wrong by up to 32% at a distance of 1e-15. Line 6 and the lines after it are right to the last digit, because line 6 subtracts before it makes the two sums that line 5 subtracts, and what cancels is `1 - 1`, exactly 0. The last line works at distance 0.
- Slips in the lecture. By running: a `+` for a `×` in a theorem, on the web only. By reading: a `+/` too many, on the web only, which leaves the number right; a step that is skipped; and three lines that give D.12 as their reason and use something else (two use D.13, one D.11).
- Five bugs planted in copies of the library: narry's tests so far found 3, the lecture's proofs on small arrays 0, the new test on large arrays 5.
- A product that reads the wrong rows still passed the test of associativity. `(m ∙ n).T == n.T ∙ m.T` found it, because its two sides cut different matrices into blocks.
- Random lists seldom end with their largest number, so the new test also uses sorted lists.
- `tests/test_identities.nim` has almost thirty identities, on two backends and three targets. It found no bug in narry.
- New rule: a loop that works in blocks gets an identity whose two sides cut the work differently, at a size past the block.

## Terms

- Identity: two expressions that must give the same answer whatever the numbers are.
- Loss of significance: when two almost equal rounded numbers are subtracted, their first digits cancel and the rounding is a larger part of what is left.
- Tape: narry's second backend, which records operations and runs them when the numbers are read.

## Not known

- The APL itself was not run, only the translation. The proofs of D.12 and D.13 were not run line by line.

## Links

- Data: `proofs.nim`, `chains.nim`, `slopes.nim`, `exact.py`, `planted.py`, `planted.json`, `targets.txt`
- The lecture: https://www.jsoftware.com/papers/tot.htm
- Posts: `../../iversons_examples_run_again.nim`, `../../the_same_random_numbers.nim`
