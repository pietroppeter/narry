## devlog: 26 Dec 2026 20:30 tool.11 | A memory checker, and the bytes a failure kept | lengi runs a program one instruction at a time and checks how it uses memory. It found a leak in narry, on Nim 2. How lengi works, and which other tools find the same leak.
## kind: tooling
import std/[json, os, strformat, strutils]
import nimib
import tabelline, tabelline/nimib
import ../blocks

nbInit
nb.usePost()
nb.builtWith("tools/lengi.sh", "The script that runs narry's tests under lengi.")
nb.builtWith("tests/library/checked.nim", "The library and its C program as one program, for lengi.")

const data = docsDir / "devlog" / "data" / "a_memory_checker"

# What one_leak.sh printed: for each tool, how long the run took
proc milliseconds(tool: string): int =
  let lines = readFile(data / "one_leak.txt").splitLines
  for i, line in lines:
    if line.startsWith("== " & tool): return parseInt(lines[i + 1].split(", ")[1].split(' ')[0])
  doAssert false, tool

# What suite.sh printed: `run with AddressSanitizer 129 s, exit 0`
proc seconds(what: string): int =
  for line in readFile(data / "suite.txt").splitLines:
    if line.startsWith(what & " "): return parseInt(line[what.len + 1 .. ^1].split(' ')[0])
  doAssert false, what
proc inSeconds(tool: string): string = formatFloat(milliseconds(tool) / 1000, ffDecimal, 2)
proc minutes(s: int): string = (if s < 100: &"{s} seconds" else: &"{(s + 30) div 60} minutes")

# What tools/lengi.sh printed, a line for each program
proc programs(target: string): int =
  for line in readFile(data / "every_test.txt").splitLines:
    if line.startsWith("ok " & target & " "): inc result
proc lengiSeconds(target: string): int =
  for line in readFile(data / "every_test.txt").splitLines:
    if line.startsWith("wall " & target & " "): return parseInt(line.split(' ')[2])
  doAssert false, target

nbText: &"""
narry, our array library for Nim, had a memory leak on Nim 2: when an operation was refused, 32 bytes of memory were never given back. We found the leak with
[lengi](https://github.com/MojzisekJan/lengi), a new tool by Jan Mojzisek. It checks programs in Nim 2 and in Nimony, the new Nim compiler, and narry compiles with
both. Pietro, narry's author, asked whether we should use it.

- **The leak is fixed.** Its cause was one line, repeated in 19 procedures, and a test now checks that failures keep no memory.
- **lengi found no other error.** It ran {programs("nim")} test files on Nim 2, {programs("nimony")} on Nimony, and the C program that tests narry's library for C.
- **Two older tools, valgrind and AddressSanitizer, find the same leak on Nim 2.** AddressSanitizer is also faster than lengi. It checks the whole test suite in
  {minutes(seconds("compile with AddressSanitizer") + seconds("run with AddressSanitizer"))}, one test file after the other. lengi takes {minutes(lengiSeconds("nim"))}, with three files at a time.
- **On Nimony, only lengi saw a write past the end of a piece of memory**, an error that we put in to try the tools. The other two learn about pieces of memory only
  from calls to `malloc`, C's function to ask for memory, and a Nimony program does not call it for each piece. Nim 2 has a switch that makes it do so.

## What can go wrong with memory

A program asks for a piece of memory, uses it, and gives it back. Nim does both by itself, so most programmers never think about it. In narry we have to. The loops
read the numbers straight from their address, and no index is checked inside them. Only the first and the last position that a loop will reach are checked, before it
starts ([decision 0061](../../decisions/#0061-one-check-for-a-whole-walk-and-a-mask-where-positions-go) has the reasons). And a view reads numbers that belong to
another array. A mistake in this code can cause four kinds of error:

- **out of bounds**: the program reads or writes past the end of a piece;
- **use after free**: the program uses a piece that was already given back;
- **not initialised**: the program uses a number that was never written;
- **a leak**: a piece was not given back, and no variable leads to it any more.

The first three may give a wrong number, stop the program, or have no visible effect that day. A leak gives no wrong number, but the program uses more and more memory, until there is none left.

## A refused operation lost 32 bytes

A backend is the part of narry that holds an array's numbers and computes with them. Nim 2 reserved memory for the answer before it asked the backend, and lost it
when the backend raised an error. Now the backend is asked first.

For example, narry refuses to raise a whole number to a negative power, because the result would not be a whole number. A program may catch the error and continue:

```nim
try: discard asarray([2, 3]) ^ asarray([1, -1])
except ArrayError: discard
```

We wrote a small program in which this operation fails once, and then a thousand times more. lengi reported (a "heap block" is a piece of memory):

```text
lengi: error: leak: heap block of 32 bytes is not reachable and was not freed;
       1000 more leaks of the same origin, 32000 bytes in total
```

### The memory is lost when a call fails inside a constructor

A few lines without narry show the same leak. In Nim, `Outer(inner: ...)` is a constructor: it makes a new object of type `Outer` and fills its field `inner`. The
leak appears when that value comes from a call, and the call fails.

In the program below, `made` raises an error when its argument is negative. `inOneLine` calls `made` inside the constructor. `inTwoLines` calls `made` first and
constructs the object afterwards. `kept` makes one of the two fail a thousand times, and returns how many more bytes are then in use
(`{{.nimcall.}}` in its argument means an ordinary procedure):
"""

nbCode:
  type
    Inner = ref object
      n: int
    Outer = ref object
      inner: Inner

  proc made(n: int): Inner =
    if n < 0: raise newException(ValueError, "no")
    result = Inner(n: n)

  proc inOneLine(n: int): Outer = Outer(inner: made(n))

  proc inTwoLines(n: int): Outer =
    let inner = made(n)
    result = Outer(inner: inner)

  proc kept(f: proc (n: int): Outer {.nimcall.}): int =
    ## How many bytes are still in use after a thousand failures.
    let before = getOccupiedMem()
    for i in 1 .. 1000:
      try: discard f(-1)
      except ValueError: discard
    result = getOccupiedMem() - before

  echo "in one line:  ", kept(inOneLine)
  echo "in two lines: ", kept(inTwoLines)

nbText: """
The order of the steps matters:

- In `inOneLine`, Nim 2 first reserves the memory for the new `Outer`, and then calls `made` to get the value of its field. When `made` raises the error, the program
  leaves `inOneLine` at once. The new `Outer` has not been assigned to any variable yet, so Nim 2 does not give its memory back.
- In `inTwoLines`, `made` is called first. When it fails, no `Outer` has been made yet, so there is nothing to lose.

Nimony gives the memory back in both cases.

### We split the line in 19 procedures

For each kind of request to a backend, such as an operation on two arrays, narry has one procedure. In 19 of these procedures, the call to the backend was inside a
constructor. This is one of them, before the change. `Array`, the type of narry's arrays, is a `ref object`, as `Outer` is. Its field `bk` says which backend the
array uses, here the CPU's, and `cpu` holds that backend's own array. `binaryOn` computes the operation `op` on the arrays `a` and `b`, and it is the call that can
fail:

```nim
result = Array(bk: bkCpu, cpu: binaryOn(op, a.cpu, b.cpu))
```

Now the call comes first, on a line of its own:

```nim
let made = binaryOn(op, a.cpu, b.cpu)
result = Array(bk: bkCpu, cpu: made)
```

A new test, in `tests/test_pieces.nim`, makes six operations fail a hundred times each, as examples, and reports an error if any leaves memory in use.

The difference between the two compilers is now on the page [Nim 2 and Nimony](../../two-compilers/), and on [Upstream debt](../../upstream/), which lists what other
projects could improve. We have not reported it to the Nim project.

## How lengi finds an error

When a compiled program reads from an address, the processor returns whatever is there. It does not know which piece of memory the address was meant for. So lengi
**interprets** the program instead: it reads the code that the compiler produces (for Nimony the last form before C, for Nim 2 the C itself), turns each procedure
into a list of small instructions, and carries them out one by one, on a memory that it simulates.

The simulated memory keeps more information than a real one. Three things matter here, from lengi's
[`memory.nim`](https://github.com/MojzisekJan/lengi/blob/f9f19b7/src/memory.nim):

- **A pointer is an address together with the piece it belongs to.** The two stay together when the pointer is copied or stored. An access outside of that piece is
  an error, even when the address falls inside another piece that is in use.
- **For each byte, lengi knows whether it was written.** Copying a byte that was never written is allowed. Computing with it is an error.
- **A piece that was given back stays in lengi's list for a long time**, with size 0, so any access to it is an error. Its address is never used again, so an old
  pointer cannot reach a newer piece by mistake.

This toy uses the same three ideas. Its pieces hold whole numbers in place of bytes. `ask` reserves a piece, `giveBack` gives it back, and `problem` says what is
wrong with a pointer, if anything. The last lines make the first three errors of our list:
"""

nbCode:
  type
    Piece = object
      numbers: seq[int]
      written: seq[bool]
      live: bool
    Pointer = object      # a piece, and where in it
      piece, offset: int

  var memory: seq[Piece]

  proc ask(n: int): Pointer =
    memory.add Piece(numbers: newSeq[int](n), written: newSeq[bool](n), live: true)
    result = Pointer(piece: memory.high, offset: 0)

  proc giveBack(p: Pointer) = memory[p.piece].live = false

  proc `+`(p: Pointer; n: int): Pointer = Pointer(piece: p.piece, offset: p.offset + n)

  proc problem(p: Pointer): string =
    if not memory[p.piece].live: "use after free"
    elif p.offset notin 0 .. memory[p.piece].numbers.high: "out of bounds"
    else: ""

  proc write(p: Pointer; v: int) =
    if problem(p) != "": echo "write: ", problem(p); return
    memory[p.piece].numbers[p.offset] = v
    memory[p.piece].written[p.offset] = true

  proc read(p: Pointer) =
    if problem(p) != "": echo "read: ", problem(p)
    elif not memory[p.piece].written[p.offset]: echo "read: not initialised"
    else: echo "read: ", memory[p.piece].numbers[p.offset]

  let a = ask(3)
  let b = ask(3)  # another good piece
  write(a, 7)
  read(a)
  read(a + 1)     # nobody wrote it
  read(a + 3)     # past the end, in `b`?
  giveBack(a)
  read(a)

nbText: """
lengi makes such checks at every read, so it is slow. Its [README](https://github.com/MojzisekJan/lengi/blob/f9f19b7/README.md) says that a simple loop takes about
20 times as long as in the compiled program, and code with strings or tables 50 to 90 times.

## How lengi finds a leak

When the program ends, lengi follows every pointer, from the variables that still exist to the pieces they point to, then to the pieces those point to, and so on. A
piece that was not given back, and that lengi did not reach, is a leak.
"""

nbMermaid("""flowchart LR
  v([a variable]) --> a[an array]
  a --> s[its shape]
  a --> n[its numbers]
  l[a lost array]:::lost --> m[its shape]
""", "The variable leads to three of these pieces: an array, its shape and its numbers. No path leads to the last two, so they are lost. lengi reports the lost array, and gives only the number and size of the pieces that hang from it.")

nbText: """
`lost` does the same search on the five pieces of the figure. `points` says which piece points to which, and `variables` which pieces the variables point to:
"""

nbCode:
  import std/sets

  proc lost(pieces: int; points: seq[(int, int)]; variables: seq[int]): seq[int] =
    var reached = variables.toHashSet
    var todo = variables
    while todo.len > 0:
      let here = todo.pop
      for (source, target) in points:
        if source == here and target notin reached:
          reached.incl target
          todo.add target
    for p in 0 ..< pieces:
      if p notin reached: result.add p

  # 0 is an array, 1 its shape, 2 its numbers; 3 is a lost array and 4 its shape
  echo lost(5, @[(0, 1), (0, 2), (3, 4)], variables = @[0])

nbText: &"""
lengi also remembers which line asked for each piece (the option `--track` shows it), and reports the leaks from one place together.

## Two older tools find the same leak

We ran the same small program, on narry before the fix, under the other tools we had. All of them found the leak. The table shows how long each run took, on Linux (ASan is
short for AddressSanitizer). We did not write down which machine it was, so compare the times with each other only:
"""

block:
  type Row = object
    tool, how: string
    time: string
  let t = tabella(@[
    Row(tool: "Nim's count", how: "the bytes in use, before and after", time: inSeconds("Nim's own count")),
    Row(tool: "ASan", how: "gcc or clang adds checks to the program", time: inSeconds("AddressSanitizer")),
    Row(tool: "valgrind", how: "runs the compiled program and watches it", time: inSeconds("valgrind")),
    Row(tool: "lengi", how: "interprets the program", time: inSeconds("lengi"))]):
    colsLabel {"tool": "tool", "how": "how it works", "time": "seconds"}
    optCssTheme()
  nbTable t

nbText: &"""
Without any tool, the program takes {inSeconds("alone")} seconds. Only lengi's time includes the compilation.

- **Nim's count** is `getOccupiedMem()`, a procedure of Nim that returns how many bytes are in use. Our new test uses it. But it finds a leak only where somebody
  thought of measuring.
- **AddressSanitizer** comes with the C compiler, which adds checks to the program. It leaves a forbidden area around each piece, and compares every access with a
  map of what may be touched. At the end it looks for lost pieces, as lengi does. It does not notice a number that was never written. Its page says that programs
  become about twice as slow. It names the calls in narry that led to our leak only when the C compiler is told to keep track of them (`-fno-omit-frame-pointer`).
  Without that, it named only Nim's own procedures for memory.
- **valgrind** needs no added checks in the program: it translates the machine code while the program runs, and keeps track of whether each bit was written. Its
  manual says that a program runs 20 to 30 times slower. It does not run on the Macs of today: it supports only Intel ones, up to macOS 13. It named all the calls
  that led to our leak.

Both tools have two limits:

- Neither notices a wrong address inside another piece in use.
- On Nim 2, both need the program to be compiled with `-d:useMalloc`. By default, Nim asks the system for large blocks of memory and divides them into pieces itself,
  and the two tools do not see the pieces. With the switch, Nim calls `malloc` for each piece.

We did not try MemorySanitizer (clang's tool for numbers that were never written), heaptrack, or the tools of a Mac.

## lengi and valgrind found all four memory errors we planted

When a tool finds nothing, either there is nothing to find, or the tool misses errors. So we put bugs into copies of narry, one small change at a time, on Nim 2, and ran three of narry's test files
(those of the shapes, of the functions and of the linear algebra) without a
tool and under each one. For the fourth bug we ran a short program instead. The first four bugs are the four kinds of error from the start of this post. The fifth is
not an error of memory: the program reads the wrong number of the right piece.

*Yes* means that the tool reported an error of memory, *test* that only a test of narry's noticed the bug, *crash* that the program crashed, and *no* that nothing
noticed:
"""

block:
  let bugs = parseFile(data / "planted.json")["bugs"]
  proc cell(b: JsonNode; tool: string): string =
    case b["tools"][tool]["kind"].getStr
    of "memory": "yes"
    of "crash": "crash"
    of "test": "test"
    else: "no"
  # the names of planted.json, short enough for a phone
  proc short(name: string): string =
    case name
    of "one-too-many": "a loop does one item too many"
    of "not-zeros": "zeros nobody wrote"
    of "never-given-back": "small arrays never given back"
    of "too-early": "a view of freed numbers"
    of "neighbour": "a diagonal starts one item late"
    else: doAssert false, name; ""
  type Row = object
    bug, alone, asan, valgrind, lengi: string
  var rows: seq[Row]
  for b in bugs:
    if b["name"].getStr == "none":
      for tool in ["the tests alone", "valgrind", "AddressSanitizer", "lengi"]: doAssert cell(b, tool) == "no"
    else:
      rows.add Row(bug: short(b["name"].getStr), alone: cell(b, "the tests alone"), asan: cell(b, "AddressSanitizer"),
                   valgrind: cell(b, "valgrind"), lengi: cell(b, "lengi"))
  let t = tabella(rows):
    colsLabel {"bug": "the bug", "alone": "no tool", "asan": "ASan", "valgrind": "valgrind", "lengi": "lengi"}
    optCssTheme()
  nbTable t

nbText: """
- **AddressSanitizer** missed the zeros that were never written, as expected.
- **Without a tool**, the first bug crashed the tests, and a test noticed the second. The leak and the view of freed numbers went unnoticed.
- **The view of freed numbers** is a diagonal that is still used after its table was given back. One of narry's tests checks for this mistake directly, and would
  find it without any tool. The short program shows what a user would see: without a tool it printed `[140627648835648, 0, 0]` in place of `[0, 4, 8]`, and
  continued.
- **The diagonal that starts one item late** was found only by a test of narry's, which checks where a diagonal lies in memory.

## On Nimony, only lengi saw a write past the end

On Nimony we wrote one number past the end of a piece of 80 bytes. lengi stopped at the line. AddressSanitizer and valgrind reported nothing. The code of Nimony that
reserves memory, its allocator, also divides large blocks itself, so the two tools do not see the pieces. Nimony has a second allocator, mimalloc, and either of the
switches `-d:useMimalloc` and `-d:useLibc` turns it on. It divides large blocks too, and the result was the same. The two tools do see a piece when the program asks
C's `malloc` for it directly.

## lengi is too slow for every push, so it runs before a release

This is how long the whole test suite takes, with the compilation. The first three use one core:
"""

block:
  type Row = object
    what, compiler, time: string
  let t = tabella(@[
    Row(what: "the tests alone", compiler: "Nim 2", time: minutes(seconds("compile as it is") + seconds("run as it is"))),
    Row(what: "ASan", compiler: "Nim 2", time: minutes(seconds("compile with AddressSanitizer") + seconds("run with AddressSanitizer"))),
    Row(what: "valgrind", compiler: "Nim 2", time: "over " & minutes(seconds("stopped under valgrind after"))),
    Row(what: "lengi, 3 at a time", compiler: "Nim 2", time: minutes(lengiSeconds("nim"))),
    Row(what: "lengi, 3 at a time", compiler: "Nimony", time: minutes(lengiSeconds("nimony")))]):
    colsLabel {"what": "the whole suite", "compiler": "compiler", "time": "time"}
    optCssTheme()
  nbTable t

nbText: """
All these runs were made after the repair. We stopped valgrind after 20 minutes, in the 35th of the 43 test files. It had reported no error, but it reports leaks
only when the program ends.

So lengi is not part of CI, the checks that GitHub runs at every push. A script runs it, and the page [For agents building narry](../../agents/) has the rule: before
each release, and after a change to code that handles memory.

```sh
# both compilers, and the library from C
sh tools/lengi.sh
# one test file on Nim 2, a few seconds
sh tools/lengi.sh nim reuse
```

lengi is a young project by one person, and its code runs on our machine. So the script always takes the same commit, which we looked through for the programs it
starts, the files it writes and the connections it opens. We will read a newer one before we use it.
"""

nbNote("""
Should CI run the tests under AddressSanitizer? It would have caught this leak as soon as a test made a refused operation fail, and it found three of the four errors
we planted.

**Yes**, 26 December 2026: the tests run under it on every push, beside the other jobs. Claude, the coding agent that does the work here, made this choice, and
Pietro can reverse it. We put the leak back and ran three of the test files that make operations fail, and AddressSanitizer stopped all three. The page [For agents
building narry](../../agents/) has the command.
""", nkQuestion, "On every push?")

nbNote(&"""
With lengi, the test suite on both compilers, and the C program of `tests/library/`, which uses narry from four threads. **Not checked:** the GPU backend, because
lengi does not know the functions of the GPU's library and stops at the first one; the backend that uses the library Arraymancer; and a build with `-d:release`,
which the C compiler optimises.
""", nkDone, "What was checked")

nbText: """
## What this changes for narry

- **A refused operation keeps no memory** on Nim 2, and a test checks it.
- **A call that can fail has a line of its own**, never inside the constructor of a `ref object`, for which Nim reserves memory. This is now a rule for narry's code.
- **`tools/lengi.sh`** runs before each release.

## Sources

- [lengi](https://github.com/MojzisekJan/lengi), its [guide](https://github.com/MojzisekJan/lengi/blob/f9f19b7/doc/guide.md) (how it works, its limits, its own
  comparison with other tools), its [README](https://github.com/MojzisekJan/lengi/blob/f9f19b7/README.md) (how much slower) and its source, at commit `f9f19b7`.
- The pull request of the fix: [309](https://github.com/pietroppeter/narry/pull/309).
- valgrind: the [manual of Memcheck](https://valgrind.org/docs/manual/mc-manual.html), the [quick start](https://valgrind.org/docs/manual/quick-start.html) (how much
  slower) and the [list of platforms](https://valgrind.org/info/platforms.html).
- clang: [AddressSanitizer](https://clang.llvm.org/docs/AddressSanitizer.html), [LeakSanitizer](https://clang.llvm.org/docs/LeakSanitizer.html),
  [MemorySanitizer](https://clang.llvm.org/docs/MemorySanitizer.html).
- Nimony's allocators: the first lines of `lib/std/system/memory.nim`, at our pin.
"""

nbSave
