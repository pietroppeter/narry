<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The same random numbers

```yaml
did:
  - {kind: added, part: beyond, what: "randomState draws the same numbers as NumPy's RandomState from the same seed"}
```

## Point

`randomState(42)` in narry draws what `np.random.RandomState(42)` draws in NumPy, on Nim, Nimony and JavaScript. Ports of scikit-learn need this: its tests are written with a seed and the numbers that seed gives, so both sides must draw the same data.

## Facts

- NumPy's old generator is the Mersenne Twister: 624 words of 32 bits, remade when all are used. NumPy promises not to change what it draws. The new one, `default_rng`, may change, and scikit-learn does not use it yet.
- scikit-learn 1.10.0 writes 2,255 calls of the generator. The eleven draws built here are 95 in 100 of them.
- Whole numbers, permutations, shuffles, choices, `rand` and `uniform` are NumPy's bits on all three targets, because every machine rounds that arithmetic the same way.
- `randn`, `normal` and `exponential` take a logarithm, and maths libraries differ in its last bit. Of 100,000 `randn` draws, all are NumPy's bits compiled to C with Nim 2 on Linux; about 3 in 100 differ in JavaScript and on Nimony, the farthest by 3 units in the last place. For `exponential` about 7 in 100 differ, by 1 unit.
- The draws are never out of step: which words are kept does not depend on the logarithm.
- A tolerance of 2 units passed every case and was too tight; the longer measurement showed it. Normal draws are now allowed 4.
- A whole number in a range is made with a mask, and a word that is too large is thrown away. So the count of words used depends on luck, and a port must copy the method step for step.
- A normal draw makes two numbers. The second waits for the next normal draw, whatever is drawn in between.
- No generator is hidden in the library, and none is made without a seed. The names are NumPy's old ones, in `import narry` (agents chose, Pietro accepted on 25 December 2026).
- The numbers are made in plain Nim and handed to the backend whole.
- The referee has 397 calls (14,109 numbers). In JavaScript 45 cannot be asked, because their range does not fit an `int` of 32 bits.
- Rule: a new draw is a port of NumPy's old code, never a textbook formula.

## Terms

- **Word**: 32 random bits from the generator.
- **Unit in the last place**: the step from a float to the next.
- **Polar method**: two normal numbers from a random point in a circle.
- **Referee**: the test that compares narry with NumPy.

## Not known

- How other libraries spell a draw was written from memory.
- The paper on the Mersenne Twister was not read; the port follows NumPy's code.
- Missing: binomial, Poisson, gamma, multinomial, normals of several dimensions, `default_rng`.

## Links

- Decisions 0041 and 0009: ../../decisions/
- User guide: ../../guide/#random-numbers
- NumPy's policy: https://numpy.org/neps/nep-0019-rng-policy.html
