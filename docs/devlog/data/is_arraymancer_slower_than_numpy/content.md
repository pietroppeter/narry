<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Is Arraymancer slower than NumPy?

```yaml
did:
  - {kind: found, part: arraymancer, what: "On one core Arraymancer keeps up with NumPy in most programs, and most of the time lost through narry was in narry's own code"}
```

## Point

Not by itself: on one core it keeps up with NumPy in most of our programs. The 1.6 times NumPy's time on narry's home page was the time of narry with Arraymancer inside, and most of that time was spent in narry's own code.

## Facts

- Measured on 28 December 2026: Intel processor of 2023, four cores, NumPy 2.5.5, Arraymancer 0.7.33. Ratios are time over NumPy's on one core, geometric mean, below 1 is faster.
- Arraymancer without narry, twelve of the fourteen programs: 1.2 with one operation after another, 1.0 with one loop for each formula, 0.71 also on four cores, 0.49 also with `-march=native` and `-ffast-math`.
- Far behind in two: the sort (7.8 times; Nim's standard sort compares two numbers at a time) and the game of life (9.4 times, written with `roll`). Without them: 0.85, 0.70 in one loop, 0.44 on four cores.
- Through narry, Arraymancer does more than nine tenths of the work only in the matrix product (99%) and one long formula (95%). narry's pages now show only those two under its name.
- narry's backend cannot use the one loop, because narry asks for one operation at a time. Two things we chose to leave out: `-ffast-math` (changes answers) and OpenBLAS (one more library to install). Without OpenBLAS the product is slower; passing through narry is not what costs.
- Three mistakes in the backend, mended: arrays were copied to narry's CPU backend and back (game of life 33 ms to 11), a slow loop was used (on one core standardize 29 to 15, k-means 26 to 17; on four, standardize went from 9.9 to 13.6), and threads started for ten numbers (five planets on four cores 3.1 to 1.5).
- The threads started because Arraymancer's template `omp_parallel_if` writes its condition as a text, which C takes as true.
- The typical of the fourteen programs through narry: 1.6 to 1.3 on one core, 1.2 to 0.97 on four.
- `-d:avx512` makes the product faster (7.5 ms to 5.1) and is left out: the whole program then stops on a processor without such registers.
- Arraymancer's claim on whole numbers holds: 1,500 by 1,500 takes 357 ms on one core, 106 on four, NumPy 3,149.
- NumPy became faster since 1.17 (2019): `exp` 5.3 times, sorting 9.3 times. On eleven programs NumPy 1.17 takes 1.3 times the time of today's, as Arraymancer does with one operation after another.

## Terms

- Arraymancer backend: narry's arrays kept in Arraymancer's tensors.
- One loop: a whole formula computed for each number in turn, with `map_inline`.
- OpenMP: how a C compiler runs a loop on several threads.
- AVX-512: processor registers that hold eight `float64` numbers.

## Not known

- Other processors. On Apple's, Arraymancer has no fast product.
- Whether Arraymancer can do the game of life faster.

## Links

- `ways.json`, `claims.json`, `share.json`, `native.nim`, beside this file
- [Arraymancer as a backend](https://pietroppeter.github.io/narry/devlog/arraymancer-as-a-backend/)
- [How fast is narry?](https://pietroppeter.github.io/narry/devlog/how-fast-is-narry/)
- [Upstream debt](https://pietroppeter.github.io/narry/upstream/)
