## devlog: 31 Dec 2026 05:00 tool.25 | narry on Nimony 6 | Nimony, the new compiler for Nim, has its first stable release. narry passes its tests on it with no change, and can now be built without a C compiler.
## kind: tooling
import std/[algorithm, json, os, strformat, strutils]
import nimib
import tabelline, tabelline/nimib
import ../blocks

nbInit
nb.usePost()
nb.builtWith("tools/nimony.sh", "The script that downloads the pinned Nimony, or builds it.")

let data = docsDir / "devlog" / "data" / "narry_on_nimony_6"
let speed = parseFile(data / "speed.json")["rows"]
proc ratios(size, now, before: int): seq[float] =
  ## For each case at this size: its time in column `now` as a multiple of its time in column `before`.
  for r in speed:
    if r[0].getInt == size: result.add r[now].getFloat / r[before].getFloat
  result.sort
proc middle(size, now, before: int): string =
  let r = ratios(size, now, before)
  formatFloat(r[r.len div 2], ffDecimal, 2)
proc ratio(size: int; name: string): string =
  for r in speed:
    if r[0].getInt == size and r[2].getStr == name: return $int(r[5].getFloat / r[4].getFloat + 0.5)
  doAssert false, name
let builds = parseFile(data / "builds.json")
proc seconds(what, which: string): string = $int(builds[what][which].getFloat + 0.5)
var programs: int
for path in walkFiles(docsDir.parentDir / "reference" / "differences" / "*.nim"): inc programs
let web = parseFile(data / "web.json")["rows"]
var passInPage, stopped: int
for r in web:
  doAssert (r[1].getStr == "passes") == (r[2].getStr == "passes")
  if r[1].getStr == "passes": inc passInPage
  elif "temporary plan mismatch" in r[1].getStr: inc stopped
doAssert web.len - passInPage - stopped == 1

nbText: &"""
narry is one source for two compilers: Nim 2, and [Nimony](https://github.com/nim-lang/nimony), the new one from which Nim 3 will come. Nimony had
no stable release until now, so we tested narry with one fixed commit of it, which we call the pin. On 29 December 2026 the Nimony project published
[Nimony 6.0.0](https://nimony.org/version_6_0_0.html), "our first stable version", and Pietro asked to move narry to it before the next release.

- **No line of the library changed.** All of narry's tests pass on Nimony 6.0.0, and the answers are the same.
- **narry can be built without a C compiler.** Nimony can write machine code itself, and with 6.0.0 this works for narry. Building the tests from nothing takes
  {seconds("tests", "build n")} seconds in place of {seconds("tests", "build c")}. The program that comes out is slower.
- **WebAssembly is close.** {passInPage} of narry's {web.len} test files pass when Nimony compiles them for a web page, once one macro is out of the way.
- **The speed is the same** as with the pin before, through C.
- **None of our workarounds can go.** The {programs} small programs that show where Nim 2 and Nimony differ give the same answers as before.
- **Nimony now takes two seconds to install**, because the project publishes finished compilers. We built it from the source before, which took minutes.

## What "stable" means

Until 6.0.0, any commit of Nimony could refuse a program that the commit before accepted. The
[announcement](https://nimony.org/version_6_0_0.html) now promises: "Code that compiles with 6.0.0 keeps compiling with the releases of the 6 line." A release is planned
about every three months, and where the project must still close a hole, it gives warnings first.

For narry this changes what the pin is. We moved it with every release of narry, to the newest commit that worked. The pin is now a release, and it moves when Nimony has a new one
([decision 0137](../../decisions/), which waits for Pietro). Somebody who reads that narry was tested with Nimony 6.0.0 can download the same compiler.

The promise covers programs, and narry goes further in two places. It asks how many owners an array has by reading the count from memory, because Nimony has no public name for that
question. And its plugins, small programs that Nimony runs while it compiles, use the compiler's own modules. Both can still change, so we run all the tests again at each release.

## What became stricter

The [list of changes](https://nimony.org/version_6_0_0-changelog.html) names fourteen changes in the language that can make Nimony refuse a program it accepted before. They are counted from
version 0.6.4, of 29 November 2026. narry's first line was written on 23 December, so it met many of them from the start. The old pin, of 26 December, was 77 commits before
6.0.0.

These are the ones closest to what narry does:
"""

block:
  type Row = object
    change, narry: string
  let t = tabella(@[
    Row(change: "A parameter of type `openArray` can be read and not written. `var openArray` is the one to write to.",
        narry: "narry reads its `openArray` parameters and never writes to them."),
    Row(change: "A local variable that nothing uses is an error.", narry: "There is none in what the tests compile."),
    Row(change: "Which overload a call takes no longer depends on the order of the declarations. Some calls are ambiguous now.",
        narry: "No call of narry's became ambiguous, although `+` alone has five forms."),
    Row(change: "More programs are refused because an argument changes what another argument is still reading.",
        narry: "No call of narry's does it.")]):
    colsLabel {"change": "In Nimony 6.0.0", "narry": "In narry"}
    fmtMarkdown "change"
    fmtMarkdown "narry"
    optCssTheme()
  nbTable t

nbText: """
Behind the version there is also a month of corrections: the announcement counts over 600 bugs fixed since 0.6.4, most of them found and corrected with language models, and says that a person reviews every line.

## The differences are all still there

`reference/differences/` holds small programs, each of which shows one place where Nim 2 and Nimony do not do the same. `tools/differences.nim` runs them with both compilers and compares the
answers with the ones written in the programs ([how it began](../a-fresh-nimony/)). On 6.0.0 it found two answers changed, and in both only a line number in an error message had moved.

So the code that narry has because of these differences stays: the page [Upstream debt](../../upstream/) lists what would let us remove each piece.
A promise of stability also works in this direction. For example, `1/3` has 32 bits on Nimony, where it has 64 on Nim 2, and a program that relies on it
can now expect it to stay.

## No C compiler

Nim 2 writes C, and a C compiler makes the program from it. So does `nimony c`. The command `nimony n` writes the machine code itself, and the announcement presents it as one of the main
features of Nimony. With the old pin it could not build narry: one of its tools stopped with an error on the procedure that writes numbers at a list of positions. With 6.0.0 it builds
narry, and all the tests pass:

```sh
nimony n -r --path:narry/src hello.nim
```

The table has seconds for narry's tests, from nothing, Nimony's own library included. Lower is better.
"""

block:
  type Row = object
    what, c, n: string
  let t = tabella(@[
    Row(what: "Build all the tests", c: seconds("tests", "build c"), n: seconds("tests", "build n")),
    Row(what: "Run them", c: seconds("tests", "run c"), n: seconds("tests", "run n")),
    Row(what: "Build a program of a few lines", c: seconds("small program", "build c"), n: seconds("small program", "build n"))]):
    colsLabel {"what": "Seconds", "c": "through C", "n": "without C"}
    optCssTheme()
  nbTable t

nbText: &"""
The programs it makes are slower. We compared them with the ones that go through C, both built with `-d:release`, on the cases of narry's [benchmark](../../benchmark/).
In the middle case an operation takes {middle(10, 5, 4)} times as long on arrays of ten items, {middle(1000, 5, 4)} times on a thousand and {middle(1_000_000, 5, 4)} times on a million.
The matrix product is the worst of the large ones: {ratio(400, "matmul(s, r)")} times as long for tables of 400 by 400. The fast version of narry's product is written in C, and `nimony n` cannot use it, so narry takes its plain one there.

So `nimony n` is for trying a change, and for a machine that has no C compiler. For work on large arrays, `nimony c -d:release` is still the one to use.

GitHub now runs narry's tests this way too at each change of the library. It adds about a minute, on a machine that works beside the others, and it would tell us if a change of narry stops this way of building.

## WebAssembly, nearly

A page of this site runs narry as JavaScript, which Nim 2 writes. Nimony writes JavaScript too (`nimony j`), and [WebAssembly](https://webassembly.org) (`nimony w`), a compact code that every browser runs.
WebAssembly has whole numbers of 64 bits and fractions of 32, which JavaScript lacks, and narry has extra code because it lacks them.

narry does not compile there as it is. It calls one macro, code that writes code while the program is compiled, and a program that calls a macro imports `std/macros`. Nimony compiles
that module for the web page as well, and it does not compile there: it reaches for functions of an operating system. A program with `import std/macros` as its only line shows it.

To see what comes after, we took a copy of narry and put the text that the macro writes in the place of its call. Then {passInPage} of the {web.len} test files compile and pass, the same ones in WebAssembly and in JavaScript.
{stopped} others stop `jorogumo`, the tool of Nimony that writes the page's code, with an internal error, and we have no small program that shows it yet. The last one compiles, and stops when it calls a function through a variable.

We did not go further, and nothing of this is in the library. It is on the page [Ideas](../../ideas/), with what speaks for it and against it. We measured no speed there.

## The speed, through C

We built the benchmark with the old pin and with 6.0.0, and let the two programs take turns, five times, keeping the fastest time of each case. In the middle case 6.0.0 takes {middle(10, 4, 3)} times as long on ten
items, {middle(1000, 4, 3)} on a thousand and {middle(1_000_000, 4, 3)} on a million: no difference. Single cases moved both ways, from {formatFloat(min(ratios(1000, 4, 3)), ffDecimal, 2)} to {formatFloat(max(ratios(1000, 4, 3)), ffDecimal, 2)} times
at a thousand items. We did not look for the cause of each: the machine is shared, and on it the same loop can move by a third only because its code lies at another address.

## A compiler in two seconds

To test narry on Nimony, every new machine first had to build Nimony from its source, in five to ten minutes. The Nimony project now has
[finished compilers](https://nimony.org/download.html) for Linux, for a Mac and for Windows, {formatFloat(builds["nimony"]["megabytes"].getFloat, ffDecimal, 0)} MB each. `tools/nimony.sh` downloads the one named in `reference/PIN`, checks that it says it was
built from the commit we expect, and builds that commit from the source where there is no download for the machine.

## What this changes for narry

- `reference/PIN` names Nimony 6.0.0 (commit `a02d1c5`), and the release of narry after 0.3.0 will come out with it.
- The pin is a release of Nimony from now on: decision 0137, proposed.
- The tests run without a C compiler too, at each change of the library: `NIMONY_COMMAND=n sh tools/nimonytest.sh`.
- [Nim 2 and Nimony](../../two-compilers/) has a new row on this, and a corrected one on web pages. [Upstream debt](../../upstream/) has the macro in a web page.
- `tools/nimony.sh` puts the pinned Nimony on a machine in seconds.
- Not tried here: the GPU backend with 6.0.0, which GitHub's machines test, and `nimony l`, the way through LLVM, for which the clang of our machine (18) is not enough: it does not accept what Nimony writes, not even for a program of one line.

## Sources

- [Nimony 6.0.0: Speedrunning Nimony's development](https://nimony.org/version_6_0_0.html), by planetis and Andreas Rumpf, 29 December 2026, and its [changelog](https://nimony.org/version_6_0_0-changelog.html).
- [The commits between the two pins](https://github.com/nim-lang/nimony/compare/fe50052...v6.0.0).
- [Nimony's downloads](https://nimony.org/download.html).
- The measurements: `speed.json`, `builds.json` and `web.json`, in the fold below with the programs that took them.
"""

nbSave
