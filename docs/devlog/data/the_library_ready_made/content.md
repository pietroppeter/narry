<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The library, ready made

```yaml
did:
  - {kind: added, part: ci, what: "Each release carries the CPU loops already compiled, for five systems"}
  - {kind: fixed, part: library-c, what: "The library works with Nim programs on Windows"}
```

## Point

narry is an array library for Nim. Its CPU loops are most of what a first build compiles. From 0.3.0 on, each release will carry them already compiled, as a static library for five systems. Making that library for Windows uncovered a fault in linking, which is repaired.

## Facts

- Five systems: Linux and Mac on both kinds of processor, and Windows. The file is about two thirds of a megabyte, less on a Mac.
- A small program built with `-d:release`, on the machine in the cloud: first build 15.4 s from source and 2.6 s with the library; after a line has changed, 2.8 s and 1.2 s; size 1847 kB and 2007 kB.
- A program uses it with `-d:narryLibrary=<the file>`. There is no release with it yet, and an installed narry can build it with `narry/buildlibrary.nim`.
- On Windows a C program worked, and every program in Nim stopped at its first call into the library, without a message. Cause: gcc reads a variable of another file through a small piece that holds its address, `.refptr.<name>`, and the linker keeps one piece for each name. The library and the program both contain Nim's runtime, with the same names. So the program's pieces stayed, the library's were thrown away, and the library read an address that was never filled in.
- Shown without narry by a library and a program in C, three lines altogether, that both have a variable `count`.
- Repair: the library is compiled with `-mcmodel=small`, which makes no such pieces. All 44 files of narry's tests then pass on Windows.
- A program still builds from source unless it names a library: nothing to download, it works on every system and for web pages, and answers on small arrays come a little sooner. The first build is the price, paid once for each program and set of options. Pietro accepted this on 27 December 2026 (decision 0129).
- Checked on each system: a C program with four threads, and narry's tests linked to the library. On Alpine, the C program.

## Terms

- Static library: a file of machine code that is copied into a program when it is built.
- Runtime: the part of Nim that every program carries, which counts who holds a piece of memory and remembers errors.
- Linker: the program that joins compiled files into one.

## Not known

- Windows on ARM, and C compilers on Windows other than MinGW's gcc, were not checked.
- Attaching the files to a release had not run yet.

## Links

- [Backends](https://pietroppeter.github.io/narry/backends/#the-cpu-backend-as-a-library)
- [What a first build costs](https://pietroppeter.github.io/narry/devlog/what-a-first-build-costs/)
- Decisions 0003, 0087 and 0129
- `src/narry/buildlibrary.nim`, `.github/workflows/libraries.yml`, `whose.sh` and `builds.sh` in this folder
