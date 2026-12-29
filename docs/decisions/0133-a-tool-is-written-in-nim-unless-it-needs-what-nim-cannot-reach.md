---
title: A tool is written in Nim, unless it needs something that Nim cannot reach
domain: How we work
status: accepted
date: 2026-12-29
touches: how we work
look: "Whether a small tool may still be in Python. The other way is to allow it, because agents write it easily and it starts without compiling."
---

## Context

narry has 56 programs in `tools/`, and 18 are in Python. Ten need it: they ask NumPy, SciPy or scikit-learn, or read the standard, which is Python code. The other eight only read files, start other programs and write JSON. No rule said which language to take. Pietro noticed it on 29 December 2026, would rather have small tools in Nim if that is as good, and asked for a rule.

Two of the eight were tried in Nim (the post *Which tools should be in Nim*). Both gave the same output, in about as many lines. The first run compiles, which took one second for the smaller one and fourteen for the one that uses narry.

## Decision

- **A tool is written in Nim, unless it needs something that Nim cannot reach.**
- **Python**, when it asks a Python library for something, or reads Python code.
- **JavaScript**, when it works inside a browser.
- **Shell**, when it only starts other programs, or has to run before Nim is installed.
- **A tool that is not in Nim says why in its first comment.**
- **A tool that the rule would put in Nim moves when it next needs a real change**, and the old one goes only when both give the same output.
- The rule is for `tools/`. A script in a post's data folder can be in any language.

## Consequences

- Eight Python tools move in time. The step `tools-to-nim` has the first four.
- The pages, which are Nim programs, can import what a tool knows, as *Human decisions* does today.
- A check waits about a second more the first time it runs on a machine.
- The machine still needs Python for the ten that stay.
