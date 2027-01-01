<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Every loop over plain rows

```yaml
did:
  - {kind: faster, part: cpu, what: "Every loop checks a walk once and not at each number: a[mask] takes 2.0 ns in place of 19, a comparison 0.62 in place of 2.3"}
  - {kind: open, part: cpu, what: "Tables with short rows became slower in a browser"}
```

## Point

Every loop of the CPU backend now reads plain rows, with one check for the whole walk in place of one for each index. Many operations take NumPy's time on C, and no value changed.

## Facts

Nanoseconds an item, a million items, on C, narry on one core of a virtual machine (Intel Xeon, 2.1 GHz, 25 December 2026), before → after (NumPy); less is better.

- `a < b` 2.3 → 0.62 (0.64). `sum` 0.79 → 0.33 (0.43). `a[mask]` 19 → 2.0 (4.1). `argmax` 19 → 0.57 (0.34), one pass in place of four.
- The old loop followed references, checked every index and converted to 64 bits at each item. The check alone keeps C at one item at a time.
- `checkWalk` compares the first and last place of a walk with the length of the row, once, in every build. Short bodies have four loops, by step, so that C can use vector instructions.
- New memory is no longer zeros: a loop that forgets an item gives rubbish. `sqrt` no longer sets `errno`.
- A sum with a mask stays a formula, `sum(where(isnan(x), 0, x))`: 1.6 (1.5).
- `take` and `scatter` accept a mask. The places of the trues are written without an `if`, so the processor has nothing to guess.
- `sort` (stable) 233 → 78 (61). `uniqueValues` 213 → 74 (6.8): for floats NumPy uses its default sort, on vector instructions.
- Matrix product, side 100: 1.2 → 0.16 (0.03).
- `a[1]` of a small table: 278 → 107 ns a call (94), 15 pieces of memory → 5. `tests/test_pieces.nim` counts them.
- In a browser `nim js` copies a seq that comes out of an `if` or a call; `hand` avoids it. New memory starts with 0.5, so the engine expects fractions.
- Slower than before: in a browser, bools to `int64` 8.1 → 49, `nonzero` 121 → 165, and tables with rows of five; on C, `nonzero`, `uniqueValues` and `uniqueCounts` of ten items (the price of requests), and, at a million items, `exp`, `sqrt` and the length of complex numbers, by a tenth to a fifth in this run.
- Pietro, 25 December 2026: `pick` and `takeWhere` stay public.

## Terms

- Plain row: an array's numbers, taken out once before the loop (on C their address).
- Request: an operation that the library asks of a backend.
- Referee: the program that compares narry's answers with NumPy's.

## Not known

- Why tables with short rows got slower in a browser. That `int64` is slow there because the engine manages a million small objects is a guess.
- Only gcc, one Intel processor, and Node. The machine is shared: a number can move by a fifth.

## Links

- `bench.nim`, `left.nim`, `numpy_bench.py`, `measure.sh`, `measured.json`, here
- [Decision 0061](https://pietroppeter.github.io/narry/decisions/#0061-one-check-for-a-whole-walk-and-a-mask-where-positions-go)
- [An array nobody can name](https://pietroppeter.github.io/narry/devlog/an-array-nobody-can-name/)
- [The price of a small array](https://pietroppeter.github.io/narry/devlog/the-price-of-a-small-array/)
- [How array loops get fast](https://pietroppeter.github.io/narry/devlog/how-array-loops-get-fast/)
