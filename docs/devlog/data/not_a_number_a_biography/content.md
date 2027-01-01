<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Not a number, a biography

```yaml
did:
  - {kind: added, part: tests, what: "A NaN in every place where a loop could lose it"}
  - {kind: found, part: posts, what: "Sorting, searching, some compilers and some GPUs go wrong when they meet a NaN"}
```

## Point

NaN, the result of 0/0, is the only float that is not equal to itself. That was a deliberate choice, so that a program could find it. Sorting, searching, some compilers and some GPUs still go wrong when they meet it.

## Facts

- A float is NaN when its exponent is all ones and its fraction is not empty: 14 of the 256 floats of 8 bits.
- Before NaN: Zuse's Z3 (1941) lit a lamp and stopped. The CDC 6600 (1964) had an "indefinite" with today's addition table, but Fortran had no word for it. DEC's reserved operand stopped the program.
- William Kahan set NaN's rules in 1977, for Intel's 8087. IEEE 754 was approved in 1985.
- Why `NaN == NaN` is false: so that `x != x` finds a NaN in languages without `isnan` (Kahan); because "equal" would promise something unknown (our explanation). `==` raises no flag, unlike `<`, so that it can be used for the search.
- Of twelve languages and libraries, three (Polars, DuckDB, PostgreSQL) say that NaN equals itself. Python, JavaScript and Nim sort a list wrongly when it holds one NaN, with no error.
- The largest of 1, NaN and 3 is NaN for some and 3 for others. IEEE 754 of 2019 has both: `maximum` and `maximumNumber`.
- Fifteen things one expects of numbers were asked of seven numbers. narry gives NumPy's 102 answers.
- With `-ffast-math` the programmer promises the C compiler that no number is NaN. Built that way, narry changes 11 answers from false to true: `x == x` is true and `isnan` finds nothing.
- WebGPU's language lets a GPU assume that there are no NaNs. An iPhone and Apple's M1 say `a == a` is true for a NaN. Looking at the bits was right on all four that were asked.
- narry follows the Array API standard: each NaN is a value of its own in `uniqueValues`, and a sort puts NaN last.
- narry lost no NaN in the search. It got `tests/test_nan.nim` and a warning in the user guide against `-ffast-math`.

## Terms

- Signaling NaN: one that stops the program when it is used.
- Flag: a mark the processor sets when something unusual happened, such as `<` meeting a NaN.
- Kernel: a program that runs on the GPU.

## Not known

- Julia was read, not run.
- One machine of each kind of GPU, asked once. The iPhone's chip is not known.
- For the Z3 we read a letter, and for DEC's machines only what Kahan says.

## Links

- `at_school.json`, `hurts.nim`, `customs.nim`, `targets.txt`, here
- [Kahan's lecture notes](https://people.eecs.berkeley.edu/~wkahan/ieee754status/IEEE754.PDF)
- [Interview with Kahan](https://history.siam.org/pdfs2/Kahan_final.pdf)
- [Three ways to say that a value is missing](https://pietroppeter.github.io/narry/devlog/a-number-that-is-not-there/)
