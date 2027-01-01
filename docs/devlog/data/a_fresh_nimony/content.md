<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A fresh Nimony, and fifty questions for two compilers

```yaml
did:
  - {kind: added, part: tests, what: "tools/differences.nim runs the differences between Nim 2 and Nimony again in a minute"}
  - {kind: rule, part: rules, what: "The Nimony pin moves with every release and when a phase opens"}
```

## Point

narry is one source for Nim 2 and for Nimony, the new Nim compiler. It is built with one fixed commit of Nimony, the pin. On 25 December 2026 the pin moved to a commit of that day and nothing broke. The differences between the two compilers are now small programs that a tool runs again in a minute.

## Facts

- The pin moved over 27 commits, from `26f2211` to `c50870a`, with no change to the library.
- Why keep it fresh: Nimony changes every day, and a difference that is gone lets us remove the code that works around it.
- Before, the page *Nim 2 and Nimony* had 74 differences, each with a sentence on how it was checked once. Now 48 of the rows name a program in `reference/differences/`, with the answers of the two compilers.
- `nim r tools/differences.nim` runs all of them with both compilers and prints the answers that changed. `NIMONY_HOME` points it at a Nimony that is not the pin.
- 51 programs that day: 40 accepted only by Nim 2, 3 only by Nimony, 5 run by both with different output, 2 with the same output, 1 accepted by neither. The old and the new commit give the same answers.
- The 5 silent differences: `"abcd"[0 ..< ^1]` keeps the last letter on Nimony; a cast that widens a negative integer fills with zeros on Nimony; `1/3` has 32 bits on Nimony; the two `sin` differ in the last digit; a value lent and handed to a `sink` parameter in one call is written over too early on Nim 2.
- Writing the programs corrected one row of the page and finished another: seqs of `Complex[float]` can be compared on Nimony, and a constant can hold an empty seq of references.
- Speed, narry built by the new commit against the old, more is slower: in the middle case 1.00 times at a thousand items, 1.02 at a million, 1.15 at ten.
- The remainder of two floats (1.6 times at a thousand items) and floor division (1.4) were clearly slower at ten, a thousand and a million items.
- The pin is refreshed with every release and when a phase opens. Whoever meets a new difference adds a program. The programs do not run in CI, because with both compilers pinned the answers cannot change.

## Terms

- Pin: the exact version that everything is built with, in `reference/PIN`.
- Silent difference: both compilers run the program and print different things.

## Not known

- Why the two operations are slower: the C written for `mod` is the same with both commits.
- The machine was noisy: read the middle.

## Links

- Decisions 0062 (`oneLoop()`) and 0081 in `docs/decisions/`; the page *Nim 2 and Nimony*; *For agents building narry*.
