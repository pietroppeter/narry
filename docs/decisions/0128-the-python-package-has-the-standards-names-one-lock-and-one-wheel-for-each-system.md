---
title: The Python package has the standard's names, one lock, and one wheel for each system
domain: The design of the library
status: proposed
date: 2026-12-27
touches: what a user types
look: "That the package has the names of the standard and no others, so there is no `xp.random` and no `xp.transpose`. The other way is to add what narry has and the standard lacks, from the first release."
---

## Context

Decision 0073 chose the door, a C library called with `ctypes`, and one package. Building it left four choices. The post [narry in Python](../devlog/narry-in-python/) has the reasons and the measurements.

- Libraries that take arrays of the standard, as scikit-learn does, ask for its names. A name of our own would be ours to keep.
- narry counts who holds an array without a lock, because a program in Nim mostly has one thread. Python programs have several, and there is now a Python that runs them at the same moment.
- The library knows nothing of Python, so the same file serves every version of it.

## Decision

- **The names are the standard's**, with `linalg` and `fft`, and Python's own words for what the standard leaves open: brackets as NumPy reads them, `tolist`, pickling. `set_backend` is the only name of ours.
- **The errors are Python's**: `ValueError`, `IndexError`, `TypeError`, `OverflowError` for a whole number that the dtype cannot hold, as in NumPy, and `narry.linalg.LinAlgError`, a `ValueError`, where Nim has `NoAnswerError`.
- **One lock for the whole library.** Threads may share arrays, and one call computes at a time. An array lent to another library comes back without waiting for the lock.
- **One wheel for each system**, for every Python from 3.10: Linux with glibc and with musl, on Intel and on ARM, macOS from version 11 on both, and Windows on Intel. The version is the Nim package's.

## Consequences

- Random numbers and drawings stay in Nim until somebody asks for them in Python.
- Two threads do not make a program faster here, as they can with NumPy. Counting with atomic numbers instead would cost every array in Nim, too.
- A call from Python takes a few microseconds, so a loop over single items is slow.
