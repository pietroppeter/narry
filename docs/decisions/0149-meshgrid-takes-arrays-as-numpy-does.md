---
title: meshgrid also takes its arrays one after the other
domain: The design of the library
status: accepted
date: 2027-01-01
---

## Context

Decision 0051 gives several arrays as one list, so `meshgrid` was typed `meshgrid([x, y])`. NumPy's is `np.meshgrid(x, y)`. On 1 January 2027 four coding agents that
knew nothing of narry each wrote a page with it. One of them typed `meshgrid(x, y)`, as in NumPy, and it did not compile.

`concat` and `stack` take a list in NumPy too, so nobody is stopped there.

## Decision

`meshgrid(x, y)` and `meshgrid(x, y, z)` work, beside the list, which takes any number of arrays. The answer is the same seq. All three take `indexing`. Pietro said
"Ok" to making both work, so that no program breaks.

They are two overloads and not `varargs`: with `varargs`, an argument with a name after the arrays is harder to tell apart on two compilers (decision 0051).

This changes point 1 of decision 0051 for `meshgrid` only. The rest of 0051 holds.

## Consequences

- Four axes or more still need the list.
- `broadcastArrays` and `broadcastShapes` have the same difference from NumPy, and still take a list only. Nobody was stopped by them yet.
