<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The rest of the elementwise functions

```yaml
did:
  - {kind: added, part: functions, what: "Every elementwise function of the standard for real numbers and bools"}
  - {kind: added, part: typed, what: "A power is ^, and bits are Nim's words: and, or, xor, not, shl, shr"}
```

## Point

narry now has every elementwise function of the Array API standard for real numbers and bools: a power, inverse and hyperbolic functions, logarithms, signs, the bits of integers, `/` between whole numbers. Only `conj`, `real` and `imag` wait, for complex numbers. Operators follow Nim, which sets two traps for Python users.

## Facts

- A power is `^`. Nim takes a minus in front first, so `-x ^ 2` is `(-x) ^ 2`. A bell curve copied from Python grows where it should fall, without an error. Nothing refuses it (decision 0046).
- With the exponents 2, 0.5 and -1, a power is a product, a square root and a division, as in NumPy. A negative whole exponent on integers fails, as in NumPy.
- Bits are Nim's words: `and`, `or`, `xor`, `not`, `shl`, `shr`. `x > 0 and x < 2` needs no parentheses, but `(flags and 4) == 4` does. Without them an integer meets a bool: NumPy's rule would go on, and narry's operators `and`, `or`, `xor` fail with advice. The functions (`bitwiseAnd`) mix the two as NumPy does.
- A shift by the full width or more pushes every bit out: 0, or -1 for a negative number moved right, as in NumPy. In C, a shift by the width of the number that is shifted, or more, is undefined.
- `1.0 // 0.1` is 9: the float nearest to 0.1 is a little more than a tenth. narry takes the exact remainder first, as NumPy does.
- `nextafter` uses one product and one sum (Rump and others, 2009). The referee, which compares narry with NumPy, found two wrong values: the border for tiny numbers was at 2 to the -970, and belongs at 2 to the -969.
- `logaddexp` takes the larger number out, because `exp` is infinite above about 709.
- NumPy was measured in four setups of one computer: all instructions, without AVX-512, without AVX2 too, and with the C library musl. 18 functions move by at most 2 floats, so narry may be 2 away there. 8 never moved, and there narry must give the same bits.
- 8,442 cases of 126 functions (141,750 values) passed on Nim, Nimony and JavaScript.

## Terms

- **Unit in the last place**: the step from a float to the next.
- **Subnormal**: a float below 2 to the -1022, with fewer digits.
- **Tape**: the backend that records operations and runs them later.

## Not known

- Speed was not measured.
- An ARM processor was not tried.
- The paper was not at hand while the code was written; the referee checks the result.

## Links

- Decisions 0046 (operators) and 0009 (same bits): ../../decisions/
- How array formulas are written: ../how-array-formulas-are-written/
- The reference CPU backend: ../the-reference-cpu-backend/
- Paper: https://link.springer.com/article/10.1007/s10543-009-0218-z
