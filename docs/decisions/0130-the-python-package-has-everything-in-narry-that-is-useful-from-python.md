---
title: The Python package has everything in narry that is useful from Python
domain: The design of the library
status: accepted
date: 2026-12-27
touches: what a user types
look: "Which things count as useful. The list below is ours, and Pietro has seen it."
---

## Context

Decision 0128 proposed a package with the names of the Array API standard and no others. Asked whether the first release should have only those, Pietro answered on 27 December 2026: "No add all that can be useful!"

## Decision

- **What narry has beyond the standard goes into the package too**, when a Python program can use it, before the first release. The list, which Pietro approved on the same day ("Ok list for Python"):
  - `xp.random`, the generator of decision 0041, with NumPy's names;
  - the drawings: `xp.draw`, `xp.draw_text`, and an array as a picture in a notebook;
  - `xp.linalg.solve_triangular` and `xp.linalg.cho_solve`;
  - `xp.block_at`, the strides of an array, and whether two arrays share memory;
  - arrays on a GPU, as an extra that is installed by who wants it, because WebGPU's library is many times larger than narry;
  - a function of one number over a whole array, when narry has it (the step `every-number`).
- **The programs of `examples/` stay out**: they are not part of narry, and scikit-learn and SciPy have them in Python.
- **A name beyond the standard is NumPy's or SciPy's where they have one**, in their spelling, and is said to be beyond the standard in its documentation.

This takes the place of the first point of decision 0128. Its other points, the errors, the one lock and the wheels, stay as proposed.

## Consequences

- Phase 6 has two steps more, `python-extras` and `python-gpu`, both before the complete release.
- A program that wants to work with any library of the standard has to know which names are only narry's. The page *narry in Python* lists them.
- From now on, a step that adds something to narry beyond the standard says whether Python gets it.
