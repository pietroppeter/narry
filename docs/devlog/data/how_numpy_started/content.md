<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# How NumPy started

```yaml
did:
  - {kind: found, part: posts, what: "Python had two arrays that could not be used together until Travis Oliphant joined them in NumPy"}
```

## Point

Python had one array, Numeric, then two that could not be used together, Numeric and numarray, then one again, NumPy, because Travis Oliphant spent about a year and a half joining them.

## Facts

- 1995: Jim Hugunin, a graduate student at MIT, proposed a matrix object for Python on a mailing list, starting from Jim Fulton's of 1994. His reason: numerical libraries need one agreed object to work together. Views, elementwise operators, any number of dimensions, a list of number types and functions that work on whole arrays were in it. The library was Numeric.
- 2000: the Space Telescope Science Institute began numarray, for large images: memory-mapped files, records without copies, a plain number that does not change the array's type. Numeric's maintainers agreed that its code should be rewritten before significant changes. Not a fork: new code with Numeric's interface, manual and optional packages.
- numarray was fast on large arrays and slow on small ones. It never recreated the C interface that SciPy, begun in 2001 on Numeric, depended on. Oliphant: "the split was not intentional".
- Early 2005: Oliphant put numarray's features into Numeric's code. The work was called Numeric3, then scipy core, and NumPy from January 2006. NumPy 1.0 is of 25 October 2006.
- From September 2005 to October 2006, 1,472 of 2,306 commits in NumPy's repository are his, 64%, merges left out. In 2006 he has 1,023, in 2010 20. He wrote that it cost him his tenure-track position.
- In 2012 he wrote six things he would do differently. The first: do not promise never to break the ABI. The post compares each with narry 0.3.1.
- From 2008 came Theano, then Dask, CuPy, TensorFlow and MXNet (2015), PyTorch (2017) and JAX (2018). Most copied NumPy's interface, not its code. TensorFlow's names are its own. In 2020 the answer was a standard, because one reference library was judged infeasible.
- For narry: the C interface carries a number, `NARRY_ABI` (decision 0087); the step `faster-loops` measures at two sizes, a handful and a million. Three decisions have a precedent and stay.

## Terms

- ABI: what compiled programs rely on in a library. When it changes, they must be compiled again.
- Array-scalar: what NumPy gives for one element, an object with a class for each dtype.
- BDF12: Oliphant's play on BDFL (benevolent dictator for life), for the role he offered to take for 6 to 12 months.
- Backend: the part of narry that holds the numbers and computes.

## Not known

- Commits before September 2005 were in another repository and are not counted.
- Not read: the numarray paper (PyCon 2003), the Numeric manual of 2001, Oliphant's article of 2007 and his talks.

## Links

- Data: `timeline.json` (each date with its source), `commits.json` and `commits.py`, `libraries.json`, `first_uploads.json`
- Posts: `../../why_arrays.nim`, `../../the_array_api_standard.nim`
