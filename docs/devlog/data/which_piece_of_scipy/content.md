<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Which piece of SciPy

```yaml
did:
  - {kind: found, part: examples, what: "Of three pieces of SciPy tried on narry, the family of the root finder is the one to build"}
```

## Point

One of the three pieces of work that start the phase in which narry is used on real code. Three small ports of SciPy were written on narry's arrays and compared with SciPy 1.18.1, to choose which piece to build. The recommendation is the root finder and its family, `scipy.optimize.elementwise`. The ports are in the post's data folder, not in the library.

## Facts

- A candidate had to need no decomposition and no Fourier transform, be Python over arrays, be hardly called by scikit-learn, and have an answer that can be compared.
- All three work on Nim, Nimony and JavaScript.
- **Root finder** (`find_root`, Chandrupatla's method, 121 lines). It solves an array of problems at once; a mask takes out the ones that are done. On C it has SciPy's bits in 6 cubic equations and 200 problems of Kepler. On JavaScript and Nimony, whose `sin` differs now and then, 194 of 200 roots have the same bits, the others are within 5e-16.
- **Solver** (`solve_ivp`, RK45, 102 lines). It makes as many calls as SciPy in three runs. The places differ from SciPy's about as much as SciPy's own answers differ when OpenBLAS uses the loops of 6 processors (3e-7 in both cases for the eight at tolerance 1e-9). Compare at chosen times: for rabbits and foxes that gives 6e-15 of each number.
- **Gamma distribution** (184 lines, shapes 1.1 to 20). On C, 405 of 405 values of the distribution have SciPy's bits. Each number needs its own formula and its own count of terms, so arrays suit it badly.
- Milliseconds on C, less is better, narry against SciPy: 100,000 problems of Kepler 137 and 77; 100,000 gamma values 70 with arrays, 7.6 with a plain loop, 5.5 in SciPy.
- narry has no way to apply a function of one number to every item of an array.
- On Nimony `1/3` is a `float32`, also in a `float` variable, with no warning. Write `1.0/3.0`.
- Why the root finder: it uses masks most, it can be checked to the bit, and it is small enough to be done whole (four functions and their loop). Against it: it is the least known of the three.
- Formulas that skip a NaN get no module in narry: they are written where they are used (decision 0070).

## Terms

- Mask: an array of bools that picks items of another.
- `nan_policy`: the argument with which SciPy's statistics say what to do with a NaN.

## Not known

- Pietro's choice among the three was still open.
- Times are from a shared machine: read the ratios. Nimony was not timed.

## Links

- Decisions 0048, 0053 and 0070 in `docs/decisions/`; the page *Nim 2 and Nimony*; the step *A piece of SciPy, on narry* on the roadmap.
