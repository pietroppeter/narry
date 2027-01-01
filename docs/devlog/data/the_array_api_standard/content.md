<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The Array API standard

```yaml
did:
  - {kind: found, part: functions, what: "The Array API standard gives narry its list of functions, and leaves gaps on purpose"}
```

## Point

narry takes its list of functions from the Python array API standard, version 2025.12. The standard is a document and a test suite, not a library. It lets code written for one array library run on another, and it leaves gaps on purpose, which narry has to fill.

## Facts

- 2025.12 has 135 core functions, 39 in two optional extensions (`linalg`, `fft`), 6 for inspection, and 41 methods and attributes on the array. 13 data types, 5 constants. Counted from the standard's stub files.
- Code asks an array for its module (`xp = x.__array_namespace__()`) and uses only what the standard promises. Python chooses the library when the program runs; Nim, with concepts, when it compiles.
- Written by the maintainers of the libraries, in a consortium announced on 17 August 2020, started by Quansight Labs and chaired by Ralf Gommers. Athan Reines has the most commits.
- One version a year since 2021.12. The last two added 6 and 4 functions.
- NumPy first had a separate module (1.22), good for testing and bad for real use. NumPy 2.0 (16 June 2024) became a superset of the standard.
- scikit-learn since 1.2 (experimental; 97 entries on its main branch) and SciPy since 1.12 accept other libraries' arrays, where the code is not compiled for NumPy's memory.
- Left out on purpose: `out=`, view or copy, integer mixed with float, accuracy of 22 functions such as `sin`, behaviour on wrong input, a C API. Libraries disagree, a compiler or a GPU cannot do it, or there are too many cases. It has no random numbers.
- Correct rounding is asked only for `+ - * / %`, `sqrt`, `reciprocal`.
- Functions whose output shape depends on the values (`nonzero`, `unique_values`, boolean indexing) may be missing.
- For narry: generate the coverage map from the stubs; compare to the last bit only where the standard is exact; make extensions and value-dependent functions optional; no `out=`; DLPack as the bridge to Python; standard names in camelCase.
- Pietro's answer, 24 December 2026: an integer with a float follows NumPy (`int64` with `float32` is `float64`), a slice is a view, `uint64` with a signed integer is refused with an error (decision 0012).

## Terms

- `xp`: the module that holds an array's functions.
- Type promotion: which type comes out when two go in; it depends only on the types.
- DLPack: a C structure that describes an array, to share it without a copy.
- NEP: NumPy Enhancement Proposal.
- array-api-compat: a wrapper that makes libraries behave as the standard says. array-api-strict: an array with only what the standard has.

## Not known

- Whether PyTorch conforms without the wrapper.
- The paper was not read in full; the pages were read as source files on GitHub.

## Links

- The standard: https://data-apis.org/array-api/2025.12/
- Data: `counts.json` (by `collect.py`), `history.json`
- Decisions 0002, 0003, 0004, 0011, 0012
