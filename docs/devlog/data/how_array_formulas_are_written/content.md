<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# How array formulas are written

```yaml
did:
  - {kind: added, part: referee, what: "34 real formulas typed with narry, compared with NumPy"}
  - {kind: added, part: typed, what: "The matrix product is written ∙, and the transpose x.T"}
```

## Point

narry is an array library for Nim. We compared what a user types for the same thing in nine libraries, counted what scikit-learn and SciPy write, and typed 34 real formulas. The findings confirmed narry's brackets and led Pietro to choose `∙` for the matrix product.

## Facts

- `*` between two matrices is the matrix product in MATLAB, Julia, Arraymancer, neo and manu. It is item by item in NumPy, the Array API standard, R and Rust's ndarray. narry follows the standard.
- scikit-learn and SciPy write `@` 380 times: 95 (25%) beside another operator without parentheses, 13 in chains.
- Nim takes an operator's strength from its first character, and `@` is weaker than `+`: `x @ w + b` would mean `x @ (w + b)`. Operators that start with `*` or `%`, and twenty Unicode ones, are as strong as `*`.
- Pietro chose `∙`, with `x.matmul(w)` in ASCII. `@` is removed from narry.
- `.T` appears 920 times, more than `@`, so narry gained `x.T`.
- `//` (313 uses) and `%` (276) are rare. Each other library that has a remainder keeps its own language's; narry's is Python's, since its values are NumPy's.
- Of 21,117 subscripts, 2,929 have a slice with a bound or a step; 1,538 count from the end with a negative number.
- `..` with its end included and `^1` are in all three Nim libraries read; `_` for a whole axis and a bar for a step are Arraymancer's.
- One element: the standard asks for an array with no axes and leaves open whether it shares numbers. Libraries that return the number know the element type when compiling; NumPy is the exception. A copy would break `a[i] += x`, written 348 times.
- 29 of the 34 formulas run in narry: on Nim 2, 23 give NumPy's bits and 6 are within four units in the last place (21 and 8 elsewhere). 3 of the 29 take a detour, for lack of a power or a standard deviation. 5 wait for a write through a mask, `argmax`, `argmin`, a linear solve and a median.
- The comparison runs on Nim 2, Nimony and JavaScript, on both backends; the two formulas that write into an array ran on the CPU backend only that day.

## Terms

- Nimony: Nim's next compiler.
- Backend: the part of narry that holds the numbers and computes. The CPU backend computes at once; the tape records and computes when the numbers are read.

## Not known

- The counts know no types: an operator between plain numbers counts like one between arrays, and masks kept in a variable are not seen.
- MATLAB's own documents were not read; of PyTorch, one page.

## Links

- [Decisions](https://pietroppeter.github.io/narry/decisions/) 0026, 0027 and 0029
- [Pull request 61](https://github.com/pietroppeter/narry/pull/61)
- `surface.json`, `usage.json`, `tolerances.txt`
- [PEP 465](https://github.com/python/peps/blob/d4e9da7/peps/pep-0465.rst)
