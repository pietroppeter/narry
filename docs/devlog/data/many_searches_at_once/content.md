<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Many searches at once

```yaml
did:
  - {kind: added, part: examples, what: "SciPy's findRoot, findMinimum, bracketRoot and bracketMinimum, for many problems at once, with SciPy's bits on C"}
```

## Point

`examples/scipy/elementwise.nim` is a port of SciPy's `find_root`, `find_minimum`, `bracket_root` and `bracket_minimum`, written with what a user of narry has. Each solves a separate problem for every item of an array. With Nim 2 compiled to C, every bit is SciPy's. The library lacked nothing it needed.

## Facts

- 69 cases, 5,368 numbers from SciPy 1.18.1. On Nim compiled to C none differs, also why a search stopped and how often it asked. JavaScript moves 38 and Nimony 40, all in cases with `sin` or `exp`, whose last digit differs there; they ask at most 2 times more or less often. Roots stay within 1e-14 (relative), lowest places within 1e-7.
- About 350 lines of code, SciPy 770: fewer checks of arguments, and `where` in place of copies and masks.
- Time, less is better. For 1 or 100 problems narry is faster, because SciPy pays for Python at every step. For 100,000: `findRoot` 79 ms (SciPy 78), `findMinimum` 146 (158), `bracketRoot` 83 (52), `bracketMinimum` 93 (47). JavaScript is 12 to 15 times slower than C.
- In JavaScript almost a fifth of `bracketRoot` goes in copying lists of positions made from masks. The cure is known and left to a later step.
- `findRoot` and `findMinimum` fit a parabola through three places, and take the middle or a fixed part where it cannot be trusted; the two that bracket walk away in growing steps.
- One procedure, `search`, is the loop of all four. Problems that are done leave the arrays, so the function is not asked about them again. `fields` walks through the arrays of a search, on both compilers.
- A choice between two numbers is a `where`. A mask is for work that must not be done, or for writing in a few places.
- A lowest place is right to about half of the digits, in SciPy too: a curve is flat there, and a ten-millionth of a degree changes the distance by less than a float can say.
- Awkward: an argument that may be left out (one NaN, `notGiven()`, stands for it); a plain number where a procedure wants an `Array`; `asarray(0.0)` is `float64` and turns a `float32` search into one; `bkTape` cannot write through positions, so it is refused; a generic with `fields` needs `untyped` on Nimony.
- Differences from SciPy: `callback` answers true to stop, there is no `kwargs`, and the tolerances are an object.

## Terms

- Bracket: two places with a root between them, or three with the lowest in the middle.
- Elementwise: a separate problem for each item.

## Not known

- Chandrupatla's two papers were not read; the port follows SciPy's code.
- Times are from a shared machine: read the ratios.

## Links

- [Which piece of SciPy](https://pietroppeter.github.io/narry/devlog/which-piece-of-scipy/)
- `tests/test_scipy_elementwise.nim`, `reference/scipy/elementwise.nim`, `tools/fits.py`
- `measure.sh`, `timings/`, `targets/`
