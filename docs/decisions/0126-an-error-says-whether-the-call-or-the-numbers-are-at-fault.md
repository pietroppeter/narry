---
title: "An error says whether the call or the numbers are at fault"
domain: The design of the library
status: accepted
date: 2026-12-27
---

## Context

narry raises one error, `ArrayError`, with a message (decision 0019). A program that catches it could tell what had happened only by reading the message. scikit-learn needs to know one thing: when a table has no inverse it tries another way, and any other error is a mistake to show. The Python try-out looked for the words *has no inverse* in the message, so a better sentence would have broken it.

NumPy has a type of its own for that, `LinAlgError`. This record first proposed a field of `ArrayError` instead, because a second type would have to be named, on Nimony, by everything that calls `inv`. That was wrong: a type that inherits from `ArrayError` is covered by `{.raises: ArrayError.}` on both compilers. With a field, a program that handles one of the two has to raise the other again by itself, and can forget to. Pietro chose the second type on 27 December 2026, before any release had the field. The post [*The last names*](https://pietroppeter.github.io/narry/devlog/the-last-names/) has the two side by side.

## Decision

- **`NoAnswerError` is a second type of error, and an `ArrayError` too.** It says that the call was right and these numbers have no answer: a table with no inverse (`inv`, `solve`), one that is not positive (`cholesky`), eigenvalues that were not found. Other numbers would do.
- **Everything else is a plain `ArrayError`**: shapes that do not fit, a dtype, an index. The program has to change.
- In the library, `failNoAnswer(message)` raises the first and `fail(message)` the second.
- **A third type needs a program that would act on it.** Whether a shape or a dtype was wrong changes nothing for whoever catches it.

## Consequences

- No program written before changes: who catches `ArrayError` catches both, and `{.raises: ArrayError.}` covers both.
- It is the same on Nim 2, in JavaScript and on Nimony. With `-d:narryStop` nothing is caught, so both stop the program.
- A layer for another language turns `NoAnswerError` into the error its users know: `LinAlgError` in Python.
- NumPy raises `LinAlgError` for a table that is not square too. There narry raises a plain `ArrayError`, because it is the call that is wrong.
