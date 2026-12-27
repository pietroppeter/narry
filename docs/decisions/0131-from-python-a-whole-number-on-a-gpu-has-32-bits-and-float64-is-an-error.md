---
title: From Python, a whole number on a GPU has 32 bits, and float64 is an error
domain: The design of the library
status: proposed
date: 2026-12-27
touches: what a user types
look: "`xp.zeros(3, dtype=xp.int64, device=\"gpu\")` gives `int32` without a word. The other way is an error, as for `float64`, and then two thirds of scikit-learn's tests fail."
---

## Context

A GPU reached through WebGPU has numbers of 32 bits only. In narry a dtype that a backend lacks is an error when a program names it (decision 0115). From Python, programs name `int64` all the time, for labels, counts and positions, because it is NumPy's own whole number: with that rule 502 of scikit-learn's 770 array API tests failed on the GPU, nearly all for an `int64`.

Others had to choose too. PyTorch has whole numbers of 64 bits on a Mac's GPU, and refuses `float64` there. JAX turns everything into 32 bits, with a warning, unless a program asks for 64.

## Decision

From Python, on a device without 64 bits:

- **A whole dtype it lacks means the one of 32 bits**: `int64`, `int16` and `int8` give `int32`, and the unsigned ones `uint32`. The array says so in its `dtype`.
- **No whole number is changed without a word**: moving an array there with a number that does not fit is an `OverflowError`.
- **`float64` stays an error**, for a new array and for one that moves there. A program writes `dtype=xp.float32` or `xp.astype(x, xp.float32)`.
- **`astype(x, xp.float64)` of an array that is on the GPU already gives `float32`**: its numbers have 32 bits, and more would add nothing. For whole numbers above 16,777,216 the last digits go, where NumPy's `float64` would keep them.
- **`devices()` names the GPU only where one works**, and the library that reaches it is opened at the first array that asks for it.

In Nim nothing changes: a dtype that is named and missing is an error there.

## Consequences

- 755 of the 770 tests pass on Linux, and 753 on a Mac, where two stop in the last digits of `float32`. Of the other 15, 12 are in functions of scikit-learn that hand back `float64` on any device but PyTorch's name for a Mac's GPU, and 3 want complex numbers.
- A sum of whole numbers on the GPU may pass 2 billion and wrap around, as it does in Nim.
- The package `wgpu` brings the library, and its version is tied to the one the backend is written for: the two move together.
