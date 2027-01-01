<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# What the formulas waited for

```yaml
did:
  - {kind: added, part: functions, what: "variance, std, argmax and argmin"}
  - {kind: added, part: typed, what: "A range with an open end, as in a[1 .. _]"}
  - {kind: fixed, part: cpu, what: "A new array lies in memory in the order of its arguments, as in NumPy"}
```

## Point

The post *How array formulas are written* typed 34 real formulas with narry and listed what got in the way. This step adds the small missing things: `variance`, `std`, `argmax`, `argmin`, and ranges with an open end. 31 of the 34 formulas now run. Testing the variance showed that a new array in NumPy lies in memory in the order of its arguments, and narry now does the same.

## Facts

- The standard's `var` is `variance` in narry, because `var` is a keyword of Nim. It is the first name of the standard that narry changes.
- `variance` divides by `n`, as NumPy and the standard do; `correction = 1` divides by `n - 1`. Arraymancer's `variance` divides by `n - 1`.
- `a[1 .. _]` is NumPy's `a[1:]`. `_` at either end of a range leaves it open. With a negative step, `_` is where the walk down starts or stops. `0 ..< _` does not compile.
- `argmax` is built from operations that narry's backends already had: the largest, where the array equals it, the places, the smallest place. Equal numbers give the first, and a NaN wins, as in NumPy. `argsort` would not do, because it puts a NaN last.
- `argmax` is slow: 12.40 ns an item on 100,000 rows of 10, against 1.34 for a loop by hand and 0.86 for NumPy (less is faster). The step *Faster loops* will give it a request of its own.
- On transposed arrays of three axes, 40 variances and 13 standard deviations differed from NumPy by one or two units in the last place. The formula was right. A variance sums a new array, the sum follows the memory, and narry wrote every new array in rows.
- NumPy calls its rule `'K'`: two axes change places when the outer one has the smaller stride. An array stretched by broadcasting has no say. When arrays disagree, rows win.
- With the same rule, `a.T + a.T` takes as long as `a + a`: at side 1024 it went from 4.86 to 1.73 ns an item. NumPy takes 0.65.
- 1,347 new cases have NumPy's bits on Nim 2, Nimony and JavaScript. The memory order is checked on 500 random operations on views.

## Terms

- **Detour**: the longer way a formula is written when narry lacks something.
- **Request**: an operation that the library asks a backend for.
- **Stride**: how far apart in memory two neighbours along an axis are.

## Not known

- How much looking at the memory order costs on small arrays.
- Three formulas still wait for a write through a mask, a linear solve and a median.

## Links

- Decision 0045: ../../decisions/
- How array formulas are written: ../how-array-formulas-are-written/
- Are smaller strides faster?: ../are-smaller-strides-faster/
- NumPy's ufuncs: https://numpy.org/doc/stable/reference/ufuncs.html
