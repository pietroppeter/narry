## devlog: 27 Dec 2026 11:00 tool.12 | The library, ready made | Each release will carry narry's loops already compiled, for five systems. On Windows every program in Nim stopped at its first call into the library, because the linker had thrown away a piece of it.
## kind: tooling
import std/[os, strformat, strutils]
import nimib
import ../blocks

nbInit
nb.usePost()
nb.builtWith("src/narry/buildlibrary.nim", "Builds the library. An installed narry has it too.")
nb.builtWith(".github/workflows/libraries.yml", "Builds and tests the library on each system.")

let here = docsDir / "devlog" / "data" / "the_library_ready_made"
type Build = object
  first, again, size: string
proc build(way, kind: string): Build =
  for line in lines(here / "builds.txt"):
    let w = line.splitWhitespace
    if w[0] == way and w[1] == kind: return Build(first: w[2], again: w[3], size: w[4])
  doAssert false, way & kind
let (source, linked) = (build("source", "release"), build("library", "release"))

nbText: &"""
narry is an array library for Nim. Most of what a first build of a program with narry compiles is narry's loops, the code that computes with the numbers: there is one for every kind of number and every operation, and there are thousands. [Two days ago](../what-a-first-build-costs/) they became a library that can be compiled once and linked after that. But everyone still had to build it, from a copy of narry's repository. This step puts it in the releases.

## In short

- **From 0.3.0 on, a release has the library for five systems**: Linux and Mac, on Intel's or AMD's processors and on ARM, and Windows on Intel's or AMD's. The file is about two thirds of a megabyte, less on a Mac.
- **A program then builds in {linked.first} seconds the first time**, and not in {source.first}.
- **narry now works on Windows**, with the whole suite of its tests, from source and with the library. Nobody had tried before.
- **Without a library named, a program still builds from source**: it compiles the loops itself. We looked at this again, and propose to leave it so.

## How to use one

A *static library* is a file of machine code that is copied into a program when it is built. Take the one for your system from the [releases](https://github.com/pietroppeter/narry/releases), and name it:

```sh
nim c -d:release -d:narryLibrary=$PWD/libnarry.a program.nim
```

There is no release with it yet, so until then the narry that nimble installed can make it:

```sh
nim r "$(nimble path narry)/narry/buildlibrary.nim"
```

Nothing in the program changes. This is how long a small program takes to build, and how large it is. The program is three lines of Nim that solve two equations and print the answer and a sum. "We" are Pietro, who decides, and the coding agents who write narry, and the machine is the one in the cloud where the agents work:

| | The first build | After a line has changed | Size of the program |
| --- | ---: | ---: | ---: |
| from source | {source.first} s | {source.again} s | {source.size} kB |
| with the library | {linked.first} s | {linked.again} s | {linked.size} kB |

Both with `-d:release`. The page [Backends](../../backends/#the-cpu-backend-as-a-library) says when it is worth it. A library works with the narry of its own release: a program checks that when it starts.

## The piece that was thrown away

The library is made by Nim, and so is the program. Each carries its own small *runtime*, the part of Nim that every program needs: it counts who holds a piece of memory, and it remembers whether an error has been raised. Both runtimes have the same names inside, because they are the same code.

Two things with one name cannot be linked. So the library's names are made private when it is built, all but the ones that a program calls. On Linux and on a Mac that is enough. On Windows a program in C worked too, and every program in Nim stopped at its first call into the library, without a message.

The reason is in how gcc, the C compiler, reads a variable there. On Windows a variable may live in another file, a DLL (a library that is loaded beside the program), as far away as memory goes, and an instruction can only reach so far. So gcc does not read such a variable directly. It makes a small piece that holds the address of the variable, and reads the variable through it. In the diagram the variable is called `count`, and `.refptr.count` is the piece:
"""

nbMermaid("""flowchart TD
  P["the program's code"] --> R[".refptr.count"]
  R --> V["the program's count"]
  L["the library's code"] --> N["nothing"]
  T[".refptr.count, thrown away"] --> W["the library's count"]""", "What the linker made of a program and a library that both have a variable called count.")

nbText: """
The piece is called `.refptr.` and the name of the variable. Many files of a program make the same piece, so the linker, which joins the files, keeps the first of each name and throws the others away. That is right when all of them lead to the same variable. Here the program and the library had pieces with the same names, which led to different variables. The linker kept the program's piece and threw the library's away. Making the library's names private had not prevented that, but it did mean that the library's code could not use the program's piece in place of its own. Its own was gone, so the instruction that reads it was left with an address that nobody had filled in. A program in C has no Nim inside, so there was nothing with the same name, and nothing was thrown away.

To show it without narry, we wrote a library and a program in C, three lines altogether, and gave both a variable called `count` on purpose. This is the library's function that reads `count`, as machine instructions in the finished program. The first instruction should take the address from the piece, and the second reads the number at that address:

```text
mov  0x0(%rip),%rax      # the address was never filled in
mov  (%rax),%eax
```

One option of gcc makes the pieces go away, and `buildlibrary.nim`, the program that builds the library, now passes it on Windows. It tells gcc that everything is near, which is true for a library that ends up inside the program. This is the line, in Nim; `--passC` hands an option to the C compiler:

```nim
const onWindows = (if defined(windows): "--passC:-mcmodel=small " else: "")
```

The same function then reads its own `count` directly:

```text
mov  0x1b8a(%rip),%eax   # <count>, the library's
```

With this option all 44 files of narry's tests pass on Windows, where before they stopped at the first call. The script that builds the three lines both ways, and what it printed, are at the foot of this page.

## Should the library be the default?

[Decision 0003](../../decisions/), of the first day, says that a program links a library unless it asks for the source. Until now there was none to download, so it was the other way round. Now that there will be one, we asked again.

The reason for it is the shorter first build. The reasons against it: narry would have to download a file while your program compiles, and find the right one for your system. Building from source needs nothing but Nim, works on every system and for web pages, and its answers on small arrays come a little sooner, because each call into the library goes through its C interface, which costs [about 80 billionths of a second](../what-a-first-build-costs/). The wait for the first build has also become shorter since that first day, and it comes once for each program and each set of options.

"""

nbNote("""
[Decision 0129](../../decisions/#0129-a-program-builds-the-cpu-backend-from-source-unless-it-names-a-library) is proposed: a program builds from source unless it names a library, and narry never downloads anything while a program compiles. It takes the place of one line of decision 0003, which you accepted. Is that right?

**Pietro's answer**, 27 December 2026: from source, with the library as an option. His first thought was the library, and the reasons for and against turned it round. It is in [decision 0129](../../decisions/#0129-a-program-builds-the-cpu-backend-from-source-unless-it-names-a-library).
""", nkQuestion, "For Pietro")

nbNote("""
- On each of the five systems: a C program that uses all of the library, with four threads, and the 44 files of narry's tests linked to it, NumPy's values among them.
- On Alpine, a Linux with another C library, the C program with the same Linux file.
- narry installed with nimble in an empty folder builds the library.
- On Windows `exp`, `log1p` and `pow` come from another C library, which rounds the last digits in its own way, as on a Mac. So where our tests compare an answer with NumPy's, they allow two things there, as on a Mac. The answer of `logaddexp` may be much smaller than its arguments, so its error may be a few units in the last digit of the larger argument, and not of the answer. And where NumPy's answer is just below the largest number that a float can hold, infinity is right too.
- Not checked: Windows on ARM, for which there is no file, and other C compilers on Windows than MinGW's gcc.
- Attaching the files to a release has not run: that needs a release.
""", nkDone, "What was checked, and what was not")

nbText: """
## What this changes for narry

- A release brings its libraries by itself, a few minutes after it is published.
- narry can say that it works on Windows. Its tests run there at every release, and when the C interface, what builds or tests the library, or the workflow (the job on GitHub that builds the five files) changes. The tests of narry's Python package run there with every change to the library.
- Pietro has asked for more in [the Python package](../narry-in-python/): everything in narry that is useful there. That comes next, in two steps on the [roadmap](../../roadmap/#phase-6-the-complete-library-for-nim-and-for-python).

## Sources

- The manual of GCC, [the options for x86](https://github.com/gcc-mirror/gcc/blob/master/gcc/doc/invoke.texi), for `-mcmodel`.
- `whose.sh`, below, for what gcc and the linker do with the pieces: it was found by looking at a finished program, and not in a manual.
- [nanuq](https://github.com/pietroppeter/nanuq), another project of Pietro's, whose releases carry a ready-made library and whose workflow we read first.
"""

nbSave
