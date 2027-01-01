<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Type a formula, see its landscape

```yaml
did:
  - {kind: added, part: posts, what: "A map of a formula that the reader types, computed on whole arrays"}
```

## Point

The figure draws a formula of x and y as a map with hills and seas, while the reader types it. A small reader of formulas, in Nim, turns the text into a list of steps, and narry runs each step on whole arrays.

## Facts

- A running Nim program has no compiler, so the page brings its own reader: about 300 lines, nothing to download.
- `2x + sin(y)` becomes `2 x * y sin +`: numbers go on a pile, operations take from its top. Products are finished before sums because the procedure that reads a sum asks another one for each product.
- For 99,856 points in C, reading the list once is 6.8 times faster than reading it for every point with `vectorize` for a formula of 18 steps, and 61 times for `sin(x) * cos(y)`.
- Two reasons: the program asks which step comes next 18 times and not 1.8 million times; and x is a row and y a column, so `sin(x)` is computed for 316 numbers only.
- The long formula written into the program and compiled takes 8.3 ns a point in C, and the typed one, read once, 6.6 ns. In Node, a function that the engine made of the text takes 59 ns, the list read once 57 ns.
- For a single point in C `vectorize` is faster: 1.3 microseconds against 4.5. At 100 points the two are about even in C; in Node reading once is already faster (178 ns against 299).
- For the colours, a function called for every point is faster than arrays. The function is known when the page is built and has choices in it: with `vectorize` it takes 115 ns a point in Node, against 731 for about sixty operations on arrays. In C it is 36 against 78.
- `sin(x^2 + y^2)` seen 100 wide shows rings that do not exist (aliasing). With points a distance d apart, false middles appear at x = π/d, 28.27 for 900 points. With another number of points they move; the real rings stay.
- Nim's `min(NaN, 0.5)` is 0.5, and narry's `minimum` gives NaN, as NumPy's does.
- Checked: 40 formulas at 3 places each, 120 heights in all, against Python, 13 mistakes, 400 random formulas both ways at 52,000 points, 100 of them also on the backend that records.

## Terms

- `vectorize`: carries a function of one number, or a few, over arrays.
- Closure: a function that holds the values it needs.

## Not known

- It was not tried on a real iPhone, only in Chromium at that size.
- The times come from a shared machine in the cloud: trust ratios.

## Links

- `formula.nim` (the reader), `ways.nim` (two ways to run it), `picture.nim` (the colours), `times.txt`, here
- [`vectorize`](https://pietroppeter.github.io/narry/devlog/every-number/)
- [Himmelblau's function](https://en.wikipedia.org/wiki/Himmelblau%27s_function)
