<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# How other languages do arrays

```yaml
did:
  - {kind: found, part: requests, what: "Thirteen array ecosystems compared: narry takes a small checked interface, functions on views and a plain reference implementation"}
```

## Point

narry is an array library for Nim, not written yet that day. We read 13 array ecosystems outside Python and asked each where the array lives, how a new one plugs in, whether the rank is in the type, the order in memory, and whether it computes at once. narry takes a small checked interface, functions on views, an eager reference implementation, and a question from Burn about choosing the backend.

## Facts

- Arrays live in the language (Fortran, APL, R, Julia), in the standard library as a view (C++ `mdspan`), or in packages (Rust, Eigen, xtensor, Mojo, Zig).
- Julia: `size` and `getindex` give a new array type everything else. Nothing checks the interface, and code that assumes indices start at 1 can return wrong results.
- Burn 0.22.0 (6 October 2026) removed the backend from the type of tensors and models; a device chosen at run time selects it. Rebuilds after a small edit went from 28.42 s to 4.57 in one example and from 14.73 to 1.00 in another. Some checks moved from compile time to run time, and third parties cannot add a backend in 0.22.
- ndarray (Rust) got `ArrayRef`, a type that every array can be passed as, only in 0.17 (October 2025).
- Eigen and xtensor compute expressions later; both document wrong uses, such as computing twice or keeping a reference to something destroyed.
- `mdspan` is a view: a pointer, extents, a layout and an accessor.
- Fortran 2018 has `CFI_cdesc_t`, a C struct for a strided array.
- R recycles the shorter of two vectors by length alone.
- BQN, unlike APL and J, does not treat a number as an array.
- Mojo replaced its tensor type, because its design did not fit GPUs. Zig has no operator overloading.
- For narry: rank at run time, as the standard needs; strides for both row-major and column-major; no concept that assumes a pointer; a conformance test for backends.
- Pietro's answer to the question from Burn (24 December 2026, decision 0015): the backend is chosen at run time, from a set that is closed for now, and reached directly. Decision 0016: compile time is measured in the step *The concepts*.

## Terms

- Rank: the number of dimensions.
- Concept: Nim's way to say what a type must have.
- Eager and lazy: computed when written, or later.
- Row-major and column-major: a matrix stored row after row, or column after column.
- C ABI: functions and structs as C lays them out.

## Not known

- No code in the other languages was compiled for this post.
- D's Mir, Chapel, Futhark, Swift for TensorFlow, Gonum, Accelerate and Owl were not read, nor the C++ papers behind `mdspan`.

## Links

- `ecosystems.json`, beside this file
- [Decisions](https://pietroppeter.github.io/narry/decisions/) 0002, 0003, 0006, 0015, 0016
- [Burn 0.22.0](https://tracel.ai/blog/release-0.22.0/)
