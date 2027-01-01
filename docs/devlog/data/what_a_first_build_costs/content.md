<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# What a first build costs

```yaml
did:
  - {kind: faster, part: cpu, what: "A first release build takes 16 seconds in place of 41, with the loops in nine files"}
  - {kind: added, part: library-c, what: "The CPU backend as a static library with a C interface"}
```

## Point

The first release build of a five line program went from 41 to 16 seconds on four cores, by splitting one large C file into nine. narry's CPU backend can now also be a static library with a C interface: linked to it, the first build takes 2.3 seconds. (25 December 2026.)

## Facts

- Nim writes a C file for each module, and a C compiler works on a file with one core. The file with all the loops took gcc 38 seconds, so no build on that machine could be shorter. All files: 43 seconds before, 40 now, shared by four cores.
- About 21 of the 38 seconds are gcc making loops compute several numbers at a time. At `-O2` the file takes 13 seconds, but on arrays of a thousand items 80 of 176 operations are more than 15% slower, so `-O3` stays.
- First build without `-d:release`: 6.2 seconds before, 4.6 now. After an edit, with `-d:release`: 1.9 seconds before, 2.4 now; without it, 2.0 and 2.7. On Nimony: 17 before, 7.7 now, 4.4 with the library.
- A generic procedure is compiled in the file that calls it, so the files share only procedures that are not generic.
- The library: 14 seconds to build, 2.1 MB, 0.6 zipped. `nim r tools/library.nim`, then `-d:narryLibrary=<file>`. It serves Nim 2, Nimony and C, and passes the whole test suite.
- The C interface is one function for each request to a backend. The program holds handles, errors do not cross, and `ld -r` and `objcopy` hide the library's names.
- An array can borrow existing memory. For this a buffer on C is no longer a `seq`.
- A lock lets in one call at a time.
- Cost of a call through the library: about 81 ns more; 40 of them are C's `malloc`. Typical time beside a build from source: 1.41 times on ten items, 1.18 on a thousand, 1.01 on a million. `arange` is 3.7 times slower on a million.
- The split did not change the typical time in C. In JavaScript `a + b` went from 2 to 14 ns an item, because a new array was copied; repaired the same evening, and `tests/test_copies.nim` counts copies.
- Decision 0087, accepted by Pietro: from source stays the default until a release has libraries to download.

## Terms

- CPU backend: the part of narry that stores the arrays and computes with them.
- Static library: a file of machine code that the linker copies into a program.
- Bridge: the C interface between program and library.
- Nimony: a new Nim compiler.

## Not known

- macOS (not tried); Windows (unsupported).
- The times on other machines.

## Links

- `builds.json`, `bridge.json`, `levels.json`, `measure.py` and `bridge.py`, beside this file
- [Decisions](https://pietroppeter.github.io/narry/decisions/) 0003 and 0087
- [narry for Python](https://pietroppeter.github.io/narry/devlog/narry-for-python/)
