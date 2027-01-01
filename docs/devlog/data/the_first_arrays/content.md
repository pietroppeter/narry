<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The first arrays

```yaml
did:
  - {kind: found, part: posts, what: "The words of today's arrays come from Fortran and from Iverson's notation"}
```

## Point

The array has two beginnings. Fortran (1954 to 1956) said where an array is in memory. Iverson's notation (1962), later APL, said what an array means: a value on which one operation works whole. Most of today's words come from these two families.

## Facts

- The Fortran report of November 1954 has variables with one, two or three subscripts, and a dimension sentence that gives each array's largest size.
- The Fortran manual of 1956 stores arrays by columns, the first subscript varying fastest.
- The limit was three subscripts because the compiler's cases grew exponentially with each one. Backus wrote in 1978 that the three index registers of the IBM 704 were "not a factor".
- Relabel, in the report of 1954, gave elements new subscripts without moving them. Never built; today, a view.
- Algol 60 made `array` a word of the language, with any bounds, computed at run time.
- Iverson's book of 1962 has elementwise operations, reduction, and rank, a word it takes from tensor analysis.
- The paper on APL\360 (1967) has arrays of any rank, a scalar that meets any array, axis, and "row major order".
- The APL\360 manual of August 1968 uses *shape* at least twice and does not define it. A manual of 1973 defines it.
- Fortran 90 (1991) has whole-array operations, rank, shape and stride. Its limit of seven dimensions was already in FORTRAN 77.
- *Conformable* is in the APL\360 manual of 1968 too. *Dimension* is in the Fortran report of 1954.
- Broadcasting: Paul Dubois used the word for Basis on Python's matrix list on 19 October 1995. On 10 November he forwarded David Munro's rule from Yorick: an axis of length one matches any length.
- Jim Hugunin's paper of November 1995 describes the object that became Numeric, then NumPy.
- For narry: the user guide should have a glossary with older names; a matrix can go to a Fortran routine as a transpose, without a copy; limits belong to backends.

## Terms

- Rank: how many axes an array has. Shape: the length of every axis.
- Stride: how far to move in memory for the next element along an axis.
- Column order (Fortran order in NumPy): the first subscript varies fastest. Row major order: the last one does.
- Reduction: an operation, such as a sum, that turns a vector into one number.
- View: an array that reads the same numbers in another way.

## Not known

- Who said *broadcast* first at Livermore, Basis or Yorick.
- Whether Fortran 90 took *rank* and *shape* from APL.
- Who wrote *shape* first.
- Not read: languages before 1954. Not run: the Fortran and APL fragments.

## Links

- `words.json`, `fortran1956.nim`, beside this file
- [Fortran 90, the array language in plain sight](https://pietroppeter.github.io/narry/devlog/fortran-90-in-plain-sight/)
- [Iverson's examples, run again](https://pietroppeter.github.io/narry/devlog/iversons-examples-run-again/)
