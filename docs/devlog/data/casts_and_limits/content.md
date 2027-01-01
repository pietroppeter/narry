<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Casts, limits, and one way to print a float

```yaml
did:
  - {kind: added, part: functions, what: "astype, finfo, iinfo, resultType, and what the library says of itself"}
  - {kind: added, part: tools, what: "An array prints the same text on Nim 2, Nimony and JavaScript"}
```

## Point

This step gives narry casts between dtypes, the limits of a dtype, the dtype that several become together, sums in another dtype, and functions with which the library describes itself. An array now prints the same text on Nim 2, Nimony and JavaScript.

## Facts

- `astype` from a float to an integer cuts the fraction off. It does not round.
- NumPy 2.5.5 on one x86 machine gives two answers for -3e9 from `float32` to `uint32`: 1294967296 alone in its array, 2147483648 in a longer one. `-inf` and NaN move too. C leaves such casts undefined.
- narry's rule there: the nearest integer the dtype has, and 0 for a NaN, as Rust's `as`. It gives one answer on every machine. Against it: a wrong scale passes in silence. NumPy warns, though only for floats far outside the range. Pietro accepted it on 25 December 2026 (decision 0047).
- The cast compares with a power of two, which is always a float exactly. The largest `int64` is not a float.
- `resultType` takes arrays, numbers and lists. `int8`, `uint16` and `float32` give `float32` together, and `float64` two at a time, because the `int32` in between needs it. NumPy looks at all three at once. `concat` went two at a time before, and gave a wider dtype than NumPy.
- `iinfo` and `finfo` give the limits. The ends of an integer dtype are scalars, because no Nim integer holds both the lowest `int64` and the highest `uint64`.
- `sum` and `prod` take the dtype to add in. For a float dtype that is not the array's own, an array of more than 8192 numbers summed whole is cast and added in parts of 8192, as NumPy does, so that the last bit is the same.
- Nim writes the same digits of a float on C and on JavaScript, and disagrees on when to use an exponent. narry lays the digits out itself, as Nim on C does. A checksum of the text of 20,000 floats is the same on the three targets.
- `arrayNamespaceInfo()` is the standard's `__array_namespace_info__()`.

## Terms

- Referee: narry's test that compares its answers with NumPy's.
- `eps`: the distance from 1 to the next float.
- Targets: Nim 2, Nimony, JavaScript.

## Not known

- NumPy's answers on an ARM machine: not run.
- A sum along one axis of more than 8192 numbers, with a cast, is not cut in parts, and may differ from NumPy's in the last bit.
- Complex numbers were still to come.

## Links

- `numpy_casts.py`, `numpy_casts.json`, `that_day.nim` (the code shown), here
- [Decision 0047](https://pietroppeter.github.io/narry/decisions/)
- [`astype` in the Array API standard](https://data-apis.org/array-api/latest/API_specification/generated/array_api.astype.html)
- [NumPy 1.24's release notes](https://numpy.org/doc/stable/release/1.24.0-notes.html)
