<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A plain number in every function

```yaml
did:
  - {kind: added, part: typed, what: "Every function of two arrays that the standard lets take a plain number takes one"}
  - {kind: added, part: referee, what: "302 cases of NumPy with a number beside an array"}
```

## Point

`x % 360` worked and `remainder(x, 360)` did not compile, although the operator and the function are meant to be the same thing. Now every function of two arrays that the Array API standard lets take a plain number takes one. True of 26 December 2026.

## Facts

- The need came from the side quest on the planet Ceres, which had to bring angles back to one turn.
- Twenty-two functions refused a number: seven of arithmetic, six comparisons, three of logic, five on bits, and `searchsorted` for the value searched. `clip` took some mixes of bounds and refused others. `maximum`, `atan2`, `where` and a few more took a number already.
- The operators `==`, `and`, `or` and `xor` gained a plain bool, as in `mask xor true`.
- The number takes the array's dtype when it can. A number with decimals beside whole numbers makes everything `float64`. This is NumPy's rule.
- 300 beside an `int8` array: `add` fails with a message, and a comparison answers, because it compares as `int64` and stores no number of the array's dtype.
- Each kind of number has a form of its own on each side, and nearly all call `beside`, which makes the number into an array with no axes. One generic form would be shorter, but the compiler would explain a wrong call in terms of the generic and not with the list of what is accepted.
- Powers: NumPy computes `x ** 2` as `x * x`, which is faster and rounded once, `x ** 0.5` as a square root and `x ** -1` as a division. `numpy.power` with a plain number does the same for real numbers, to the last bit. For complex numbers it takes a true power, with other last digits. In narry `^` follows `**`, and `pow` follows `numpy.power`.
- `pow(x, 2)` equals `x * x` for all of 1,000 real numbers. With an array of twos `pow` takes a true power, and one of the 1,000 has another last digit, less than 1e-15 of the number away.
- Checked with 302 new cases from NumPy, on Nim 2, on Nimony and in JavaScript, on both backends. A case of an operator with a number beside an array runs through the operator and through its function, except powers of complex arrays.
- Nothing that compiled before means something else now.

## Terms

- dtype: the kind of number an array holds.
- Generic: a procedure written once for many types.
- Nimony: the new Nim compiler.

## Not known

- Nothing is said about speed: the post did not measure it.

## Links

- `src/narry/withnumbers.nim` (the forms), `src/narry/beside.nim` (the dtype of the number), `tests/test_withnumbers.nim`
- [A planet lost, and found with least squares](https://pietroppeter.github.io/narry/devlog/a-planet-lost-and-found/)
- [The elementwise functions of the Array API standard](https://data-apis.org/array-api/latest/API_specification/elementwise_functions.html)
