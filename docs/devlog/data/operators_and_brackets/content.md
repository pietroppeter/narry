<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Operators and brackets

```yaml
did:
  - {kind: added, part: typed, what: "Operators for the functions, and Nim's own brackets to read and write parts"}
```

## Point

A formula in narry, an array library for Nim, now reads as on paper: `1 / (1 + exp(-(x ∙ w + b)))`. Operators are other names for functions, brackets are Nim's own, and the backends needed one new request, `write`. True of 24 December 2026.

## Facts

- Operators: `+ - * /`, `//` and `%` (Python's), six comparisons, `not and or xor`, `∙`, a number on either side, and `+=` and its like.
- A number beside an array takes the array's dtype, as in NumPy 2; an integer beside bools is `int64`, a float beside integers or bools `float64`. 300 beside an `int8` array fails, except in a comparison.
- The matrix product is `∙` (U+2219), or `matmul` in ASCII. In Nim `@` is weaker than `+`, so `x @ w + b` would mean `x @ (w + b)`. The first version refused that line; then Pietro chose the dot. `@` is not defined on arrays.
- `lessEqual` is a new operation of the backends, because with NaN `a <= b` is not `not (b < a)`.
- `a += b` computes a new array, checks NumPy's `same_kind` rule and the shape, and writes it over `a`'s numbers. It fails on the tape backend.
- Brackets: a range includes its end, the last item is `^1`, a whole axis is `_`, a step follows a bar, a negative index fails, nothing is clipped. They become `slice`, `squeeze` and `expandDims`, so they give views.
- `a[1, 2]` is an array with no axes that shares the numbers, so `a[1, 2] += 1` works. NumPy gives a copy. The price: a swap through `let old = a[0]` needs `copy`.
- A float written into an integer array fails, where NumPy cuts the fraction.
- 1,123 new cases: 6,020 on the CPU backend, 85,281 values, no error on Nim 2, JavaScript and Nimony. The tape compares 5,805; the other 215 write. NumPy's strides agree on 1,720 chains of views, except the stride of an axis of one item, which nobody reads.
- At the version of Nimony used, a `macro` has one pair of files whichever module calls it, so two modules compiled at once read each other's answers. The brackets are a plugin there, and a macro on Nim 2.
- Pietro accepted decision 0029: the dot, `//` and `%`, one element as a view.

## Terms

- Request: one thing the library asks of a backend.
- Chain of views: a view of a view of an array.

## Not known

- Speed: nothing was measured. In place makes a temporary array.
- Missing: a power, integers divided into floats, operators on bits, arrays between the brackets, the ellipsis.

## Links

- `regression.nim`, `beside.py`, `counts.json` and `nimony_macro.txt`, beside this file
- [Decisions](https://pietroppeter.github.io/narry/decisions/) 0014, 0026, 0027 and 0029
- [How array formulas are written](https://pietroppeter.github.io/narry/devlog/how-array-formulas-are-written/)
- [NEP 50](https://numpy.org/neps/nep-0050-scalar-promotion.html)
