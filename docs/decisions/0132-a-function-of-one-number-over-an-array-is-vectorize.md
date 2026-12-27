---
title: A function of one number over an array is `vectorize`
domain: The design of the library
status: accepted
date: 2026-12-27
---

## Context

Some formulas are written badly with arrays: one with a choice in it, or a sum that stops when its terms are small. The gamma function, on which statistics stands, is both. narry had no way to call a function of one number for every number of an array. Pietro wanted one before the complete release, and calls it lifting. A name that a user types is hard to change later, so the step tried each way on real functions first.

NumPy, JAX, Numba and pybind11 call it `vectorize`, and R `Vectorize`. Nim's lists and Arraymancer have `map`, with the array first. Julia writes `f.(x, y)`, which Nim's grammar does not have.

## Decision

- **`vectorize(f, x)`, `vectorize(f, x, y)`, `vectorize(f, x, y, z)`**: Pietro's choice between this and `map(x, f)`, on 27 December 2026. In Python, `xp.vectorize(f)(x, y)`, as NumPy's.
- **It gives the answers, not a new function**, unlike NumPy's in Python: in Nim a line, `proc f(x: Array): Array = vectorize(f, x)`, makes the function for arrays.
- **`f` is a value**, not a piece of code put in the loop. The call costs one or two nanoseconds. In exchange it can be any procedure, and can hold numbers from around it.
- **The dtype of the answer is what `f` gives**, so nothing is guessed from the first answer, and an array with no numbers has an answer too. Floats are as precise as the arrays that went in. Whole numbers go to a function of floats, and floats never to a function of whole numbers.
- **`f` is called once for each number, in reading order.**
- **It runs outside the backends**, like the decompositions: the numbers are taken out, and the answer goes back where they came from. On a GPU that is a trip to the processor.

## Consequences

- A function of four numbers has to hold one of them, or wait until somebody needs it.
- A formula of a few additions stays faster with the operators.
- A name shared by several functions is taken as the one of floats. For the others the compiler asks, and the function is put in a procedure of its own name.
- The special functions of SciPy that a later piece needs can be written for one number, as SciPy writes them.
