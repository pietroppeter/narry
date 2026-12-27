---
title: A program builds the CPU backend from source unless it names a library
domain: The design of the library
status: accepted
date: 2026-12-27
---

## Context

Decision 0003 has a static library as the default, and source as the option. Decision 0087 kept source as the default until a release had ready-made libraries. Now one has, or will at the next release, so the question is open again. Measured on 27 December 2026, a small program built with `-d:release`:

| | The first build | After a line has changed |
| --- | ---: | ---: |
| from source | 15 s | 2.8 s |
| with the library | 2.6 s | 1.2 s |

When decision 0003 was made, a first build took much longer, and nobody had tried to split the loops into files.

## Decision

- **Without a switch, a program builds from source**, as today. It works on every system that Nim knows, on JavaScript too, and asks the network for nothing.
- **`-d:narryLibrary=<the file>` links the library instead**, one from a release or one built with `narry/buildlibrary.nim`, which an installed narry has.
- narry never downloads anything while a program compiles.

This takes the place of the second point of decision 0003 ("by default a backend is a static library"). The rest of it stays: the C interface, and both ways tested.

## Consequences

- The 15 seconds are paid once for each program and each set of options.
- Who works on many programs, or teaches a class, downloads one file and names it in `config.nims`.
- A release's library works with the narry of that release: a program checks the number of the interface when it starts.
- **Pietro accepted it on 27 December 2026.** The first thought was the library, and the reasons for and against, side by side, turned it round. The seconds that a side quest would gain while it is written were weighed too, and are not a big deal: so the library is an option, and we start from source.
