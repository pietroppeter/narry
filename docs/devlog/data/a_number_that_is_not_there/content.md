<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Three ways to say that a value is missing

```yaml
did:
  - {kind: found, part: posts, what: "A masked array can be built outside narry in under forty lines, with numpy.ma's answers"}
```

## Point

An array has no empty places, so a missing value is a sentinel (a number that means "no number"), a NaN, or a mask beside the numbers. narry keeps missing values out of its array: in an array of floats a missing number is a NaN, and a masked array can be built outside the library.

## Facts

- One -9999 in a week of temperatures turns a mean of 22 into about -1410.
- NaN spreads through sums, but `NaN > 22` is false, so a lost day is counted as a cool one. Only floats have NaN.
- R writes 1954 in the free bits of a NaN to mark `NA`. In narry the 1954 survives `NA + 1` on C and Nimony. In `NA + NaN` it depends on the compiler's options, and in JavaScript it is mostly lost.
- Paul Dubois's masked arrays (Numeric, 1999): fill each hole with a harmless number (0 for a sum, 1 for a product), compute, put the holes back.
- The same idea in narry takes under forty lines and gives the answers of `numpy.ma` in arithmetic and reductions, on both backends, on C, JavaScript and Nimony.
- "Missing" can mean unknown (the sum is unknown too) or to be skipped. numpy.ma, pandas, Polars and SQLite skip in a sum; R and Julia do not unless asked. Only numpy.ma says that *unknown or true* is missing; it is true in the others.
- In a weather file from Milan, 1788, -9999 stands both for 31 November, which does not exist, and for days whose number is unknown.
- NumPy had `np.NA` from 27 August 2011 to 21 June 2012, in no release. It was removed because there was no consensus on what should be done.
- Sum of a million float64 with one in ten missing, nanoseconds an item, less is better. Plain loop: 0.7 with nothing missing, 0.7 skipping NaN, 0.8 a sentinel, 1.8 a mask. narry: 0.5 with nothing missing, 6.3 with `where`, 7.2 the masked toy, 33 with brackets. NumPy: 0.5, 4.1 with `nansum`, 3.7 with `numpy.ma`. The time goes into the arrays made on the way.
- scikit-learn prefers NaN; SciPy has `nan_policy`.
- Pietro agreed on 25 December 2026: missing values stay out of the array (decision 0057).

## Terms

- Hole: a missing number in an array.
- Mask: an array of bools, true where a number is missing.
- NEP: a proposal for a change to NumPy.

## Not known

- R and Julia were not run; their rules are from documentation and source.
- Why the loop with a mask is slower on a million numbers and not on a thousand. JavaScript was not timed.

## Links

- `masked.nim`, `check.nim`, `luggage.nim`, `measured.json`, `semantics.json`, here
- [NEP 26](https://numpy.org/neps/nep-0026-missing-data-summary.html)
- [Kahan's lecture notes](https://people.eecs.berkeley.edu/~wkahan/ieee754status/IEEE754.PDF)
