<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The last names

```yaml
did:
  - {kind: added, part: beyond, what: "toDlpack and fromDlpack lend an array to another library, or borrow one, without a copy"}
  - {kind: added, part: tools, what: "An error says whether the call or the numbers were at fault"}
  - {kind: fixed, part: typed, what: "A sum is no longer written over borrowed memory"}
```

## Point

On 26 December 2026 narry got the last three names of the Array API standard, `toDlpack`, `fromDlpack` and `dlpackDevice`, which lend an array to another library, or borrow one, without copying a number. A new type of error says whether the call or the numbers were at fault.

## Facts

- DLPack is the agreement on how to write down where an array is, its shape and its strides; NumPy, PyTorch and JAX keep it.
- On GitHub's Mac, copying ten million numbers took 134 ms and lending them 0.139 ms.
- The lender keeps the array until the borrower calls the parcel's `deleter`.
- Found on the way: in `fromDlpack(p) + 1` the sum was written over the lender's memory. A borrowed buffer now says that it is one.
- An array on a GPU goes to the processor before it is lent: PyTorch takes WebGPU's memory only with a plug-in, and JAX has no place for it.
- `import narry/dlpack` does not compile for JavaScript, where an array has no address.
- `NoAnswerError` says that the call was right and these numbers have no answer, such as the inverse of a table that has none. It is an `ArrayError` too, so older programs go on. NumPy's `LinAlgError` covers wrong shapes as well.
- It was first a field of `ArrayError`. Pietro chose a second type on 27 December (decision 0126).
- `rtol` of `matrixRank` and `pinv` can be an array, with a tolerance for each table of a stack.
- `tanh`, `tan` and `acosh` of some complex numbers gave NaN for a part that can be known. Where NumPy's answer changes with the system, narry gives the standard's (decision 0127).
- `signbit` and `copysign` now read the sign of a NaN, except in JavaScript.
- The standard's tests, on five systems: 1,468 pass, 24 fail with NumPy too, none fails only with narry (before: 11 to 15). All 770 of scikit-learn's pass.
- The plan had said that the corners changed because narry asks each system's C library. It is NumPy that does.

## Terms

- **Parcel**: a small object laid out as C does, with the address, dtype, shape and strides of an array.
- **Strides**: how many places to step for the next item along each axis.
- **Singular values**: how much a table stretches each direction.
- **rtol**: a singular value that is not above this part of the largest counts as zero.

## Not known

- A parcel given back by another thread was not checked: it needs the program's own thread, or a lock.
- PyTorch was not asked on Intel's Macs, which have none for this Python, nor on Linux with Intel.

## Links

- [The plan for the complete library](https://pietroppeter.github.io/narry/devlog/the-plan-for-the-complete-library/)
- [DLPack](https://dmlc.github.io/dlpack/latest/), [data interchange in the standard](https://data-apis.org/array-api/latest/design_topics/data_interchange.html)
- `dlpack.nim`, `between.nim`, `two_errors.nim`, `python/both_ways.py`, `python/everywhere.sh`
