---
title: "Where NumPy's answer changes with the system, ours is the standard's"
domain: The design of the library
status: proposed
date: 2026-12-26
touches: what stays inside
look: "It is about signs of zero and NaNs in corners of complex functions, such as `tanh(∞ + 2j)`. The other way is to copy what NumPy says on Linux, where the referee's files are written."
---

## Context

NumPy says the values, and when narry and NumPy disagree narry is wrong (decision 0004). For some functions of complex numbers NumPy asks the C library of the system, so there is more than one NumPy to agree with. NumPy 2.5.5, asked on five systems on 26 December 2026:

| | Linux, Intel and ARM | Mac, Intel and Apple's | Windows | The standard |
| --- | --- | --- | --- | --- |
| `tanh(∞ + 2j)` | `1 - 0j` | `1 - 0j` | `1 + 0j` | `1 + 0j` |
| `tanh(0 + ∞j)` | `0 + NaN j` | `NaN + NaN j` | `NaN + NaN j` | `0 + NaN j` |
| `acosh(0 + NaN j)` | `NaN + π/2 j` | `NaN + NaN j` | `NaN + NaN j` | `NaN + π/2 j` |

## Decision

- **Where NumPy's answers differ between systems and the standard names one, that one is narry's**, on every system.
- **Where NumPy says the same everywhere, NumPy is right**, as before, also against the standard: `expm1(-0 + 0j)` is `-0 + 0j`, and `//` with an infinity.

## Consequences

- narry gives the same answer everywhere, and on each system some of them are not that system's NumPy's.
- `docs/devlog/data/the_last_names/python/corners.py` prints both for these corners.
