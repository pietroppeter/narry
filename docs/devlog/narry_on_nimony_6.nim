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
let speedFile = parseFile(data / "speed.json")
let speed = speedFile["rows"]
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
narry is an array library for the language Nim, with functions like those of NumPy. The same source compiles with two compilers: Nim 2, and [Nimony](https://github.com/nim-lang/nimony), the new one from which Nim 3 will come. Nimony had
no stable release until now, so we tested narry with one fixed commit of it, which we call the pin. On 29 December 2026 the Nimony project published
[Nimony 6.0.0](https://nimony.org/version_6_0_0.html), "our first stable version", and Pietro, the author of narry, asked to move narry to it before the next release.

- **No line of the library changed.** All of narry's tests pass on Nimony 6.0.0, and the answers are the same.
- **narry can be built without a C compiler.** Nimony usually writes C, which a C compiler turns into a program. It can also write the machine code itself, and with 6.0.0 this works for narry. Building the tests from nothing takes
  {seconds("tests", "build n")} seconds this way, and {seconds("tests", "build c")} through C. The programs are slower in most cases.
- **WebAssembly is close.** {passInPage} of narry's {web.len} test files pass when Nimony compiles them to WebAssembly, the compact code that browsers run. This was a trial in a copy of narry: one macro of narry's stops the compilation there, so we first put the code that it writes in its place.
- **The speed is the same** as with the pin before, when narry is built through C.
- **We can remove none of the code that works around a difference between Nim 2 and Nimony.** We keep {programs} small programs, and each shows one such difference. On 6.0.0 every difference is still there.
- **Nimony now takes two seconds to install**, because the project publishes finished compilers. We built it from the source before, which took minutes.

## What "stable" means

Until 6.0.0, any commit of Nimony could refuse a program that the commit before accepted. The
[announcement](https://nimony.org/version_6_0_0.html) now promises: "Code that compiles with 6.0.0 keeps compiling with the releases of the 6 line." A release is planned
about every three months. Nimony still accepts some programs by mistake. When a correction makes it refuse such a program, the project will first give warnings and time to change the code.

For narry this changes what the pin is. Until now we moved the pin to the newest commit that worked, with every release of narry and at the start of each large part of the work. From now on the pin is a release of Nimony, and it moves when Nimony has a new release, or sooner if narry waits for a correction
([decision 0137](../../decisions/), which Pietro accepted on 2 January 2027). Somebody who reads that narry was tested with Nimony 6.0.0 can download the same compiler.

We do not read the promise as covering the inside of the compiler, and narry relies on it in two places. The first is the count of the variables that refer to an array. When nothing else needs an array, narry can write a result over its numbers in place of asking for new memory, and the count is a part of how it decides. Nimony has no public procedure for
this, so narry reads the count from memory. The second is narry's plugins, small programs that Nimony runs while it compiles: they use the compiler's own modules. Both the place of the count and those modules can still change, so we run all the tests again at each release of Nimony.

## What became stricter

The [list of changes](https://nimony.org/version_6_0_0-changelog.html) names fourteen changes in the language that can make Nimony refuse a program it accepted before. The list starts from
version 0.6.4, of 29 November 2026. narry's first line was written on 23 December, so it was written with many of them from the start. The old pin, of 26 December, was 77 commits before
6.0.0.

The table has the three of them that are closest to what narry does, and a fourth change, from another part of the list. None of the four asked for a change in narry.
"""

block:
  type Row = object
    change, narry: string
  let t = tabella(@[
    Row(change: "A parameter of type `openArray`, which accepts a list of any length, can be read and not written. A procedure that writes to the list declares it `var openArray`.",
        narry: "narry reads its `openArray` parameters and never writes to them."),
    Row(change: "A local variable that nothing uses is an error.", narry: "There is none in what the tests compile."),
    Row(change: "Several procedures can have the same name, and the compiler chooses one by the arguments. The choice no longer depends on the order in which they are declared, so some calls are ambiguous now, which is an error.",
        narry: "No call of narry's became ambiguous, although `+` on arrays alone is eight procedures."),
    Row(change: "Nimony refuses a call in which one argument changes what another argument is still reading. It now finds more of these calls.",
        narry: "It found none in narry.")]):
    colsLabel {"change": "In Nimony 6.0.0", "narry": "In narry"}
    fmtMarkdown "change"
    fmtMarkdown "narry"
    optCssTheme()
  nbTable t

nbText: """
Nimony 6.0.0 also corrects many errors: the announcement counts over 600 bugs fixed in the month since 0.6.4. Most were found by language models and by fuzzers, which are programs that try a compiler on generated code. The announcement says that language models usually write the corrections too, and that a person reviews every line.

## The differences are all still there

`reference/differences/` holds small programs, each of which shows one place where Nim 2 and Nimony do not do the same. `tools/differences.nim` runs them with both compilers and compares what they
print, or the error, with the answer noted at the top of each program (the post [A fresh Nimony, and fifty questions for two compilers](../a-fresh-nimony/) tells why). On 6.0.0 it found two answers changed, and in both only a line number in an error message had moved. One of the programs whose answer did not change, for example, prints `1/3` as a `float`: Nim 2 gives 0.3333333333333333, and
Nimony gives 0.3333333432674408, because it divides in 32 bits.

So the code that narry has because of these differences stays. The page [Upstream debt](../../upstream/) lists what Nimony and other projects could change to let us remove each piece.

## No C compiler

Nim 2 writes C, and a C compiler makes the program from it. The command `nimony c` works the same way. The command `nimony n` writes the machine code itself, and the announcement presents it as one of the main
features of Nimony. With the old pin it could not build narry: Nimony's assembler stopped with an error on one of narry's procedures, `rowsScattered`, which writes numbers at a list of positions. With 6.0.0 it builds
narry, and all the tests pass. This command builds and runs a program of yours, here called `hello.nim`, that uses narry from the folder `narry`:

```sh
nimony n -r --path:narry/src hello.nim
```

The table compares the two ways on narry's tests and on a small program, in seconds, so lower is better. Nothing was compiled before, so each build includes Nimony's own library. We measured each time once, without `-d:release`, the option for a faster program. Except for GitHub's machines, all the times of this post were taken before the page was built, on one machine:
""" & speedFile["machine"].getStr & ".\n"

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
The programs that `nimony n` makes are slower in most cases. We compared them with the ones that go through C, both built with `-d:release`, on the cases of narry's [benchmark](../../benchmark/), which times one operation or a short formula in each case.
In the middle case, the median, an operation takes {middle(10, 5, 4)} times as long without C on arrays of ten items, {middle(1000, 5, 4)} times on a thousand and {middle(1_000_000, 5, 4)} times on a million.
A few cases are faster: rounding a million numbers down with `floor` takes about a third of the time. A few lose much more. The matrix product takes {ratio(400, "matmul(s, r)")} times as long for tables of 400 by 400, because the fast version of narry's product is written in C. `nimony n` cannot use C, so narry computes the product with its plain version in Nim there. The largest loss is in the sum of a million bools, {ratio(1_000_000, "bool: sum(m)")} times as long.

So `nimony n` is for trying a change, and for a machine that has no C compiler. For work on large arrays, `nimony c -d:release` is still the one to use.

GitHub's machines now also run narry's tests with `nimony n` at each change of narry's code, so we will know if a change stops this way of building. It adds about a minute to one of the machines. They work at the same time, and others take longer, so nobody waits for it.

## WebAssembly, nearly

Most pages of this site that run narry run it as JavaScript, which Nim 2 writes. Nimony can write JavaScript too (`nimony j`), and [WebAssembly](https://webassembly.org) (`nimony w`), a compact code that every browser runs.
WebAssembly has integers of 64 bits and floats of 32 bits. The ordinary numbers of JavaScript are all floats of 64 bits, so narry has extra code to give the right answers for the other types.

Nimony cannot compile narry to either of the two as it is. On Nimony narry calls one macro, code that writes code while the program is compiled. It writes the procedures that choose between narry's backends, the parts that hold the numbers and compute. For that it imports the module `std/macros`. Only the compiler needs that module, but Nimony compiles it for the web page as well, and stops there, because the module uses
functions of an operating system that a web page does not have. A program with `import std/macros` as its only line shows the error.

To see whether the rest of narry works, we took a copy of narry and put the code that the macro writes in the place of its call. Then {passInPage} of the {web.len} test files compile and pass, the same ones in Nimony's WebAssembly and in Nimony's JavaScript. They ran in Node, not in a browser.
With {stopped} other files `jorogumo`, the tool of Nimony that writes the WebAssembly and the JavaScript, stops with an internal error, and we do not have a small program that shows this error yet. The last file compiles, and its program stops when it calls a function through a variable.

We did not go further, and nothing of this trial is in the library. The page [Ideas](../../ideas/) has the reasons for it and against it. We did not measure how fast narry is in WebAssembly.

## The speed, through C

narry built with 6.0.0 is as fast as narry built with the old pin. We built the benchmark with each of them, through C, and let the programs take turns, five times, keeping the fastest time of each case. In the middle case 6.0.0 takes {middle(10, 4, 3)} times as long on ten
items, {middle(1000, 4, 3)} on a thousand and {middle(1_000_000, 4, 3)} on a million: no difference. Single cases moved both ways, from {formatFloat(min(ratios(1000, 4, 3)), ffDecimal, 2)} to {formatFloat(max(ratios(1000, 4, 3)), ffDecimal, 2)} times
the old time at a thousand items. We did not look for the cause of each. The machine is shared, and [we have seen](../the-slow-loops/) the time of a loop change by a third only because the same machine code was at another address in memory.

## A compiler in two seconds

To test narry on Nimony, a new machine first had to build Nimony from its source, in five to ten minutes. GitHub's machines kept the result until the pin moved. The Nimony project now has
[finished compilers](https://nimony.org/download.html) for Linux, for a Mac with Apple's processor and for Windows. The one for Linux is a download of {int(builds["nimony"]["megabytes"].getFloat + 0.5)} MB. `tools/nimony.sh` downloads the one named in `reference/PIN`, the file that holds the pin, and checks that the download says it was
built from the commit we expect. Where the script finds no such download for the machine, it builds that commit from the source.

## What this changes for narry

- `reference/PIN` names Nimony 6.0.0 (commit `a02d1c5`), and the release of narry after 0.3.0 will come out with it.
- The pin is a release of Nimony from now on. This is decision 0137, which Pietro accepted on 2 January 2027.
- GitHub's machines run the tests without a C compiler too, at each change of the library: `NIMONY_COMMAND=n sh tools/nimonytest.sh`.
- The page [Nim 2 and Nimony](../../two-compilers/), which lists the differences, has a new row on building without a C compiler, and a corrected one on Nimony's JavaScript and WebAssembly. The page [Upstream debt](../../upstream/) has a new line on the macro that stops Nimony when it compiles for a web page.
- `tools/nimony.sh` puts the pinned Nimony on a machine in seconds.
- Two things we did not test on our machine. One is the part of narry that computes on a GPU, which GitHub's machines test with 6.0.0, on a GPU that the processor simulates. The other is `nimony l`, which builds a program through LLVM, the compiler library behind clang. Our machine has clang 18, and it does not accept what Nimony writes, not even for a program of one line.

## Sources

- [Nimony 6.0.0: Speedrunning Nimony's development](https://nimony.org/version_6_0_0.html), by planetis and Andreas Rumpf, 29 December 2026, and its [changelog](https://nimony.org/version_6_0_0-changelog.html).
- [The commits between the two pins](https://github.com/nim-lang/nimony/compare/fe50052...v6.0.0).
- [Nimony's downloads](https://nimony.org/download.html).
- The measurements: `speed.json`, `builds.json` and `web.json`, in the fold below with the programs that took them.
"""

nbSave
