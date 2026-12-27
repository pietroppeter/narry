---
title: "An error says whether the call or the numbers are at fault"
domain: The design of the library
status: proposed
date: 2026-12-26
touches: what a user types
look: "One type of error, as before, with a new field: `e.kind` is `aeCall` or `aeNoAnswer`. The other way is a second type of error, as NumPy has (`LinAlgError`), which a program catches by its name."
---

## Context

narry raises one error, `ArrayError`, with a message (decision 0019). A program that catches it could tell what had happened only by reading the message. scikit-learn needs to know one thing: when a table has no inverse it tries another way, and any other error is a mistake to show. The Python try-out looked for the words *has no inverse* in the message, so a better sentence would have broken it.

NumPy has a type of its own for that, `LinAlgError`. On Nimony a procedure that can fail names the error it raises, `{.raises: ArrayError.}`, and it names one: a second type would have to be declared by everything that calls `inv`.

## Decision

- **`ArrayError` has a field `kind`**, with two values:
  - `aeCall`: what was asked for cannot be. Shapes that do not fit, a dtype, an index. The program has to change.
  - `aeNoAnswer`: the call was right, and these numbers have no answer. A table with no inverse (`inv`, `solve`), one that is not positive (`cholesky`), eigenvalues that were not found. Other numbers would do.
- **`aeCall` is what an error is unless it says otherwise.** `fail(message)` stays as it was; `fail(message, aeNoAnswer)` is the new form.
- **A third value needs a program that would act on it.** Whether a shape or a dtype was wrong changes nothing for whoever catches it.

## Consequences

- No program written before changes.
- It is the same on Nim 2, in JavaScript and on Nimony. With `-d:narryStop` nothing is caught, so nothing is asked.
- A layer for another language turns `aeNoAnswer` into the error its users know: `LinAlgError` in Python.
