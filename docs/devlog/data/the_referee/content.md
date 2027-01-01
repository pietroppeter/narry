<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The referee

```yaml
did:
  - {kind: added, part: referee, what: "NumPy's answers in files, and a program that compares to the last bit on three targets"}
```

## Point

NumPy decides which values narry must return. The referee is the program that compares: NumPy's answers are kept in files in the repository, and the comparison runs on Nim, Nimony and JavaScript, to the last bit. narry had no array yet, so this step compared Nim's own arithmetic.

## Facts

- `tools/reference.py` asked NumPy 2.5.5 (Linux, x86-64 with AVX-512) for 138 cases (calls) of 23 functions, once, outside CI. The files are in `reference/values/`. CI never runs Python.
- The files are Nim modules that hold text, because the three targets do not share a way to open a file.
- A float is written as the hexadecimal of its bits. The referee rebuilds it with arithmetic, because JavaScript cannot look at the bytes of a number.
- A last bit that differs is caught, and so is `-0.0` for `0.0`. A NaN equals any NaN. The referee tests itself first.
- `tools/difftest.nim` compared 15,792 values of 22 functions, with 0 errors. 512 of them are of `exp`, `log`, `sin` and `cos`; all the others have NumPy's bits on the three targets.
- Three corrections were needed: rounding to float32 with `Math.fround` on JavaScript, integers that wrap around, and integer division that rounds down (0 for a division by zero).
- `sum` was not compared. NumPy adds in pairs, so a plain loop gives other bits in 3 of 9 float64 cases, up to 9 ulp away.
- The same NumPy on one computer, with AVX-512 and AVX2 turned off, moves `exp` by up to 2 ulp, and `log`, `sin` and `cos` by 1. No other value of these cases moves, NaNs apart (their bits are not compared).
- Nim, Nimony and JavaScript each have their own `exp`, `log`, `sin` and `cos`. All are within 2 ulp of the stored values.
- Pietro decided on 23 December 2026: the same bits, except a tolerance of 2 ulp for the four functions where NumPy itself moves (decision 0009). The other ways were porting NumPy's loops, and correct rounding.
- The coverage map lists the 226 entries of the Array API standard, all planned that day.

## Terms

- Target: a way narry's source is compiled: Nim, Nimony, JavaScript.
- ulp, unit in the last place: the distance between two neighbouring floats.
- Case: one call, its arguments and NumPy's answer.
- Kernel: what a backend does to one number.

## Not known

- Arm processors, other operating systems and real browsers were not tried. A Mac may move more than 2 ulp.
- No case had complex numbers.

## Links

- `machines.py`, `machines.json`, `targets.sh`, `targets.txt`, here
- [Decisions 0004, 0008 and 0009](https://pietroppeter.github.io/narry/decisions/)
- [Coverage map](https://pietroppeter.github.io/narry/coverage/)
- [Accuracy in the Array API standard](https://data-apis.org/array-api/2025.12/design_topics/accuracy.html)
