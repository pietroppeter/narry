## devlog: 26 Dec 2026 23:30 side.33 | The game of life, on a GPU | Every cell asks its neighbours at the same moment. Draw on a board of 600,000 cells, see why the game needs two boards, and find out how large a board your device can play.
## kind: side
import std/[strutils, strformat, os, math]
import nimib
import narry
import ../blocks
import data/the_game_of_life_on_a_gpu/[ways, inplace, gates]
import data/what_is_a_shader/picture
from data/game_of_life_on_an_array/life import gliderGun

nbInit
nb.usePost()
nb.builtWith("docs/devlog/data/what_is_a_shader/picture.nim", "Draws the still picture under the first figure, from the post What is a shader?")

let here = docsDir / "devlog" / "data" / "the_game_of_life_on_a_gpu"

proc wgsl(file, first: string; after = ""): string =
  ## A piece of a file of WGSL as a fence, from one text to another.
  let source = readFile(here / file)
  let start = source.find(first)
  let stop = (if after == "": source.len else: source.find(after, start))
  doAssert start >= 0 and stop > start, file & " has no such piece"
  "```wgsl\n" & source[start ..< stop].strip & "\n```\n"

proc cut(file, first, after: string): string =
  ## The lines of a file from one text to another, without their indentation.
  let source = readFile(here / file)
  let start = source.find(first)
  let stop = source.find(after, start)
  doAssert start >= 0 and stop > start, file & " has no such lines"
  for line in source[start ..< stop].splitLines: result.add line.strip & "\n"
  result = result.strip

proc found(file, part: string; keys: varargs[string]): seq[string] =
  ## The line of a run (mac.txt, cloud.txt) that starts with `keys`, below the title that starts with `part`.
  var inside = part == ""
  for line in readFile(here / file).splitLines:
    if line.startsWith("#####"): inside = line[6 .. ^1].startsWith(part)
    let cells = line.split(" | ")
    if inside and cells.len > keys.len and cells[0 ..< keys.len] == @keys: return cells[keys.len .. ^1]
  doAssert false, file & " has no " & keys.join(" | ")

proc digits(x: float): string = formatFloat(x, ffDecimal, (if x < 0.0995: 3 elif x < 9.95: 2 else: 0)).strip(leading = false, chars = {'.'})
proc onC(where, way: string): float = parseFloat(found("mac.txt", "C", where, way)[0])
proc kernels(way: string): string = found("mac.txt", "C", "GPU", way)[1]
proc cloud(way: string): float = parseFloat(found("cloud.txt", "", "processor", way)[0])
proc page(who: string; side: int): float = parseFloat(found("mac.txt", "Chrome", who, $side)[0])
proc probe(who: string; together: int): seq[string] = found("mac.txt", "Chrome, one generation", who, $together)

proc machine(who: string): float = parseFloat(found("turing_mac.txt", "", who)[0]) / 1000    # seconds for a step of the Turing machine
proc golly(what: string): float = parseFloat(found("golly.txt", "", what)[0]) / 1000
proc largest(who: string): string =
  ## The largest side that a run could play at 60 generations a second, and "or more" when no larger one was tried.
  var fits, last = ""
  for line in readFile(here / "mac.txt").split("##### Chrome, one")[0].splitLines:
    let c = line.split(" | ")
    if c.len == 3 and c[0] == who:
      last = c[1]
      if parseFloat(c[2]) <= 1000.0 / 60.0: fits = c[1]
  insertSep(fits, ',') & (if fits == last: " or more" else: "")

const
  oneCell = "kernel, a cell in a number, GPU"
  manyCells = "kernel, 32 cells in a number, GPU"
  arrayOnGpu = "narry, a cell in a number, GPU"
  bitsOnGpu = "narry, 32 cells in a number, GPU"
  arrayOnCpu = "narry, a cell in a number, processor"
  bitsOnCpu = "narry, 32 cells in a number, processor"
  byHand = "a loop by hand, processor"

proc gunPicture(): string =
  ## The glider gun after 150 generations, with a trail of the cells that have died in the last dozen.
  const (rows, columns) = (80, 120)
  var cells: seq[seq[int]]
  for r in 0 ..< rows: cells.add newSeq[int](columns)
  for r, line in gliderGun:
    for c, x in line:
      if x == 'O': cells[r + 35][c + 42] = 1
  var board = asarray(cells, dtUint8)
  var trail = zeros([rows, columns])
  for k in 1 .. 150:
    board = bySums(board)
    trail = maximum(trail * 0.8, astype(board, dtFloat64))
  sheet([("generation 150", where(board == 1, onesLike(trail), -0.7 * trail))], rows, columns, 1, "A glider gun and its gliders")

let speedup = page(byHand, 1024) / page(oneCell, 1024)
let mostCells = 16384 * 16384

const
  pageKernel = "the kernel in a page, 32 cells in a number"
  tunedLoop = "a tuned loop on one core, 32 cells in a number"
  billion = 32768                    ## the side of the largest board that turing_page.nim played
  computer = (78_000.0, 51_000.0)    ## where the cells of Loizeau's computer are dense: the rest is gliders that got away
  instruction = 2_003_880.0          ## generations, from its document
  lispStep = 3_724_032_866_304 div 4425   ## generations of print.lisp, by the instructions it runs

let billionMs = parseFloat(found("turing_mac.txt", "", "a generation of 32768 by 32768 cells")[0])
let hours = computer[0] * computer[1] / float(billion * billion) * billionMs * instruction / 3.6e6    # worked out, not run
let screen = 960.0 * 640.0 / (1024.0 * 1024.0)       # the board of the first figure, beside one of 1,024 by 1,024

nbText: &"""
## The short version

- **On a GPU the game of life is one small function**, which looks at nine cells and writes one. The GPU calls it for all the cells of the board at once.
- **It needs two boards.** If a cell writes its new state over the old one, the neighbours that are worked out later count the new state, and the answer is wrong. So one board is read, the other is written, and then they change places.
- **Every way gives the same boards.** We played 100 generations in six ways: two kernels (programs for a GPU), with one cell or 32 in each number, and the arrays of narry, our array library for Nim, with one cell or 32, on the GPU and on the processor. Every cell was the same as with a plain loop.
- **The largest board is a matter of packing.** With one cell in each number, a Mac's GPU played {largest(oneCell).replace(" or more", "")} by {largest(oneCell).replace(" or more", "")} cells, 60 generations a second, in a browser. With 32 cells in each number it
  played {insertSep($mostCells, ',')} cells, and took {digits(page(manyCells, 16384))} milliseconds for a generation. Kernels that we wrote by hand did this, without narry. The Mac is one that GitHub lends, and this is one run on it.
- **What can we do now that we could not?** Watch, and touch, boards that were too large to move. In a page a plain loop on the processor keeps up with a board of 512 by 512 cells, 60 generations a second, and the GPU with one of
  {insertSep($billion, ',')} by {insertSep($billion, ',')}, over a billion. Nothing became possible that a processor cannot do more slowly. [More below](#what-can-we-do-now-that-we-could-not-before).
- **Does it run a computer?** Yes: people have built computers out of these cells, and one step of the oldest we found took {digits(machine(pageKernel))} seconds on the Mac's GPU. But the GPU is not what makes it possible. A method of 1984, HashLife, does it far better, because it remembers what it has worked out before. [Build a gate, and watch a computer run](#can-it-run-a-computer).
- The game showed one weak point of narry, the memory of arrays in a web page. It also answered an old question: a special operation that counts neighbours is **not** worth having in narry.

The figures and the tables were not all made in the same way:

| what | who computes it, and when |
| --- | --- |
| [The board to draw on](#figure-1) | your GPU, now, with a kernel and without narry |
| [The gate made of gliders](#figure-4) | a plain loop in Nim, compiled to JavaScript, in your browser |
| [How large a board your device can play](#figure-3) | your device, when you press: the kernels, narry's arrays and a loop |
| The times in the tables | measured before, almost all on GitHub's Mac |

## Play it

This board has 960 by 640 cells, and your GPU works out all of them for every generation. **Draw on it with a finger.** What you draw comes to life when you let go.
"""

nbInteractive("board", gunPicture(), "**The game of life on your GPU.** Purple cells are alive. Blue is the trail of those that have just died. *How close you look* enlarges the middle of the board, and the edges are joined: whoever leaves on the right comes back on the left.")

nbHowMade """
Two kernels and a shader run on the GPU. `life.wgsl` works out a generation, and it is explained below. `glow.wgsl` keeps the trail: a cell that is alive shines, and after its death it loses six hundredths of its light at each picture. The shader `show.wgsl` paints: for each pixel
it looks up the cell that lies there. The page only sends the cells that you draw. `boardFigure` is all of it, and `paintOn` is how a picture is asked for.

The still picture that stands here before the program starts is made by narry when the page is built, with `gunPicture`.
""" & codeOf("app.nim", "boardFigure") & codeOf("gpu.nim", "paintOn") & codeOf("", "gunPicture")

nbText: """
The rules are John Conway's, of 1970, and there are two. A dead cell with exactly **three** neighbours alive is born. A living cell with **two or three** stays alive. Everybody else is dead in the next generation. The older post [Game of Life on an array](../game-of-life-on-an-array/) tells their story.

Try *a long line*: 800 cells in a row and nothing else. Then press *five cells*, the R-pentomino, which takes 1,103 generations to settle, and play it at full speed, from further away.

## From a pixel to a cell

An earlier post, [What is a shader?](../what-is-a-shader/), ended with a function that is called once for each pixel, and a pixel there never needed to know what its neighbour does. That is why a GPU can do them all at the same time.

A cell of this game *does* need its neighbours. It still works, because it only asks what they were **in the generation before**, and that one is finished: nobody writes on it any more. So all the cells can ask at once, in any order.

A program that a GPU runs for each item of an array is called a **kernel**. This is the whole kernel of the board above, with one cell in each number, in WGSL, the language in which a web page writes programs for a GPU:

""" & wgsl("life.wgsl", "@group(0) @binding(0)") & """

- `at` says which cell this call is for. The GPU makes one call for each cell, in groups of 8 by 8.
- `cell` reads the board. A row past the last one is the first one, because of `%`, the rest of a division.
- The two loops add up **nine** cells and not eight: the cell itself is among them. That makes the rule shorter: alive if the nine are three, or if they are four and I am one of them.
- The last line writes one number, and it writes it on the **other** board.

## Why two boards?

Three cells in a row turn into three in a column. Work it out cell by cell, from the top left. Above, there is one board, and each answer is written over it. Below there are two.
"""

nbInteractive("places", boards(9), "**One board, and two.** Press *+*, or drag the slider. The blue frame is what the cell looks at, and the thick edge is the cell being written. Purple is alive.")

nbHowMade """
Both boards are worked out by the same few lines, with the rule above. The only difference is which board `around` looks at.
""" & codeOf("inplace.nim", "around", "lives", "after")

nbText: """
At the ninth cell the two disagree for the first time. The cell before it has just been born, on the one board, and is counted as if it had always been there. From there on the mistake spreads.

A loop on a processor at least makes the same mistake every time. On a GPU nobody says which cell goes first, so with one board the answer could change from one run to the next.

With two boards nothing is copied. After a generation the new board becomes the one that is read, and the old one is free to be written over. This is the Nim of the page, where `g` is the GPU and `life` is the kernel, compiled:

```nim
""" & cut("app.nim", "g.run(life, board, next", "\n    generations +=") & """

```

The pictures of the post about shaders do not need two boards, because no pixel there reads the picture before. Every program that goes on from its own answer does: a simulation, a filter used twice, a model that learns.

## The same game with arrays

narry has no kernel to write. You say what happens to the whole board, and the backend, the part of narry that keeps the arrays and computes with them, finds out how. This is the shortest way we know:
""" & codeOf("ways.nim", "bordered", "bySums", "rule") & """

`bordered` puts a copy of the opposite edge around the board. Then come two sums: first three neighbours in a row, then three of those sums in a column. That makes nine cells with four additions in place of eight.

This side quest, a small piece of work beside the plan of the project, had to find out which way is fastest. So we compared it with two others:

- **Rolls.** `roll` moves a whole array by one step, and what falls off one edge comes back at the other. Eight moved boards and the board itself are added.
- **Slices.** The nine views of a board with a border are added. No view copies anything. It is the way of the older post.
"""

nbFold "The code of rolls and slices":
  nbText codeOf("ways.nim", "byRolls", "bySlices")

nbText: &"""
Here are the three ways on a Mac that GitHub lends for tests, compiled with C, on narry's backend for the processor and on the one for the GPU. The board has 1,024 by 1,024 cells, and the numbers are **nanoseconds for one cell**, so less is better:

| | processor | GPU | kernels the GPU ran |
| --- | ---: | ---: | ---: |
| narry, rolls | {digits(onC("processor", "rolls"))} | {digits(onC("GPU", "rolls"))} | {kernels("rolls")} |
| narry, slices | {digits(onC("processor", "slices"))} | {digits(onC("GPU", "slices"))} | {kernels("slices")} |
| narry, sums of three | {digits(onC("processor", "sums"))} | {digits(onC("GPU", "sums"))} | {kernels("sums")} |
| a loop by hand | {digits(onC("processor", "loop"))} | | |
| a loop by hand, tuned for the compiler | {digits(onC("processor", "swift loop"))} | | |

**The arrays beat the plain loop.** That was not so two days ago, when the older post took almost twice as long as its loops. narry adds bytes many at a time now, and the compiler did not find out how to do that with our loop. It did once the loop handed it the addresses of the rows, with a promise that they do not overlap. That is the last line.

**The GPU does not win here.** This Mac is a virtual machine that reaches its GPU through another system, and a million cells is little work. It has one more handicap: it has no numbers of 8 bits, so each cell takes 32 there, and four times the memory has to be moved.

### Should narry count neighbours?

Pictures, heat, waves and this game all add up neighbours. So we had asked whether a backend should have a request of its own for it, that is, one more operation that narry can ask of it. The tuned loop is what such a request would be, and it is
{digits(onC("processor", "sums") / onC("processor", "swift loop"))} times as fast as the sums of three.

Our answer is no. The sums are two lines that anybody can read, and every backend would have to learn the request. It would also have to be more general than this game: a blur gives each neighbour a weight, and a wave looks further than one step. That is a
convolution, a function of its own, and it should come when a program needs one.

## Thirty-two cells in one number

A cell is alive or dead, which is one bit. On the GPU we gave it 32. What if a number held 32 cells?

Putting them in is easy. The hard part seems to be the counting, since the cells of one number cannot be added one by one. But look at how an addition works on paper, with bits. One and one is zero, carry one. The digit that stays is the `xor` of the two bits, and the one that is carried is their `and`. Those two work on all 32 bits of a number at once.
"""

nbCode:
  let left  = asarray([0b0011], dtUint32)
  let right = asarray([0b0101], dtUint32)
  echo "stays:   ", left xor right      # 0b0110: one of the two is alive
  echo "carried: ", left and right      # 0b0001: both are

nbText: &"""
So a count is kept in several numbers: one holds the ones of 32 counts, another their twos, another their fours. The rule only asks whether the count is three or four, and that is a question about those bits:
""" & codeOf("ways.nim", "alive") & &"""

The neighbours to the left and to the right of 32 cells are the same 32 bits moved by one place, and the bit that is missing at the end comes from the number beside it. This is a whole generation with arrays:
""" & codeOf("ways.nim", "byBits") & &"""

There are many more operations than before, on 32 times fewer numbers. On the Mac's processor a cell takes {digits(onC("processor", "bits"))} nanoseconds in place of {digits(onC("processor", "sums"))}, and on its GPU {digits(onC("GPU", "bits"))} in place of {digits(onC("GPU", "sums"))}.
On the Intel machine where we work it is {digits(cloud("bits"))} in place of {digits(cloud("sums"))}.

As a kernel, the same lines fit in two short functions. The GPU calls the kernel once for each number. For the row above, the cell's own row and the row below, `three` counts each of the 32 cells with its left and right neighbours; then the three counts are added and the rule is asked, all with bits. On the GPU the packing pays most: it reads and writes 32 times less memory.
"""

nbFold "The kernel with 32 cells in a number":
  nbText wgsl("bits.wgsl", "@group(0) @binding(0)")

nbText: """
## How large can the board be?

A screen shows 60 pictures a second, so a generation may take 16.7 milliseconds. This figure doubles the side of the board until that is no longer enough. First it plays 100 generations every way and compares all the boards, cell by cell.
"""

nbInteractive("sizes", "", "**How large a board your device can play.** Press the button and wait about a minute. *Copy the results* is there in case you want to tell us.")

proc row(name, who: string): string =
  &"| {name} | {digits(page(who, 1024))} | {largest(who)} |\n"

nbText: &"""
This is what GitHub's Mac said, in Chrome. The times are for one generation, so less is better:

| who computes | 1,024 by 1,024 cells, ms | largest side at 60 a second |
| --- | ---: | ---: |
""" & row("kernel, a cell in a number", oneCell) & row("kernel, 32 cells in a number", manyCells) & row("narry on the GPU, a cell in a number", arrayOnGpu) &
  row("narry on the GPU, 32 cells", bitsOnGpu) & row("narry on the processor, a cell in a number", arrayOnCpu) & row("narry on the processor, 32 cells", bitsOnCpu) &
  row("a loop by hand, in JavaScript", byHand) & &"""

All the boards were the same, with 6,378 cells alive at the end.

**The kernel is {int(round(speedup))} times as fast as a loop in the same page**, and with 32 cells in a number there is no contest at all. The figure tries no side larger than 16,384, and the GPU was still fast enough there. A larger board, played by another program, is in the next section. Each of those two boards takes 32 megabytes, and as single cells they would take a gigabyte each.

## What can we do now that we could not before?

Nothing that a processor cannot do more slowly: it gives the same cells, only later. What changes is which boards you can watch, and touch, while they live. That is a large change in a page, and a smaller one outside it.

**In a page.** The board of [the first figure](#figure-1) has 614,400 cells, and at its top speed it asks for 960 generations a second. On the Mac, the loop in JavaScript could give {int(1000.0 / (page(byHand, 1024) * screen))}, and the kernel over {int(1000.0 / (page(oneCell, 1024) * screen) / 1000.0)},000.
So there is time left for the trail, for the picture and for your finger. With 32 cells in a number the same GPU also played a board of {insertSep($billion, ',')} by {insertSep($billion, ',')} cells, over a billion, in {digits(billionMs)} milliseconds a generation. The loop in the page keeps up with {largest(byHand)} by {largest(byHand)}, four thousand times fewer.

**With narry's arrays, less.** Here we compare narry's arrays on the GPU with the same arrays on the processor. Compiled with C, on a board of a million cells the GPU backend is behind the CPU backend with one cell in a number, and about level with 32. On four million cells it is {digits(machine("narry on the processor, 32 cells in a number") / machine("narry on the GPU, 32 cells in a number"))} times as fast. So for this game the backend saves time, and it is the kernel written by hand that opens the door.
Where each number needs more arithmetic, the arrays gain more: [a model that learns from 100,000 rows and 8 classes](../a-model-that-learns-on-a-gpu/) takes about a quarter of the time on the GPU that it takes on narry's processor backend.

**Beside a good loop on the processor the gain is smaller still.** A loop in C with 32 cells in a number, tuned for the compiler, is only {digits(machine(tunedLoop) / machine(pageKernel))} times slower than the kernel on a board of 2,048 by 2,048, on one core.

## Can it run a computer?

Yes, and people have built several, out of nothing but living cells. This is how it starts: a clock, a bit, and a gate that answers a question about two bits. A bit is a **glider**, five cells that move one place diagonally every four generations: a glider that arrives is a 1, and none is a 0. The clock is a **gun**, a pattern that sends out a glider every 30 generations. Where a glider of A or of B meets one of the clock's at the right moment, both disappear. We looked for the places and the moments of this gate with a program of our own. **Press *A sends*** and watch what arrives at the end. Then choose *and*, where there are two bits.
"""

proc stillGate(): string =
  ## The gate, with all four pairs of bits on their way.
  var g = newGate(sAnd)
  for k in 0 ..< 13:
    for q in 1 .. beat: g.advance(k mod 4 >= 2, k mod 2 == 1)
  g.drawing

nbInteractive("gates", stillGate(), "**A gate made of gliders.** Purple is the clock, blue are the bits. Choose what to look at above the board, and what is sent below it.")

nbHowMade """
The clock is Gosper's gun, which nobody has to feed. **The gliders of A and B are put on the board by the page**, one at the start of each beat when the switch says 1. In a real machine they come out of another gate.

Two gliders that meet at a right angle can leave all sorts of rubbish behind. It depends on the moment and on the cell. `gates_search.nim` tried 9,000 ways to send A and B into the clock's line, and in 438 of them every answer was right and nothing was left over. This is one of those.
Then `gates.nim` sent a thousand pairs of bits through it, chosen by chance, and compared each answer with *and* and with *neither*.

A cell that is born takes the colour that most of its three parents have. This is only for us: the game does not know about colours.
""" & codeOf("gates.nim", "next", "advance", "newGate") & codeOf("app.nim", "gatesFigure")

nbText: """
### From one gate to a machine

In the purple stream that comes out at the end, a glider is a 1, and there is one only when **neither** A nor B sends a 1. This gate is called *nor*, and it is all you need: every other gate can be made of it. Here it is with narry, for whole arrays of bits:
"""

nbCode:
  var used = 0
  proc nor(a, b: Array): Array =
    inc used
    not (a or b)

  proc flip(a: Array): Array = nor(a, a)
  proc either(a, b: Array): Array = flip(nor(a, b))
  proc both(a, b: Array): Array = nor(flip(a), flip(b))
  proc differ(a, b: Array): Array = nor(nor(a, b), both(a, b))

nbText: """
`flip` is *not*, `either` is *or*, and `both` is *and*. `differ` is a 1 when exactly one of the two bits is, and `used` counts the gates.

**Adding** is done as on paper, from the right, with a carry. In a column of bits, the digit is 1 when an odd number of them is, and there is a carry when at least two are. So we can add two numbers of 8 bits with *nor* alone. An array lets us do it for all pairs of numbers at once, `a` down and `b` across. In the loop, `x` and `y` are bit `k` of each:
"""

nbCode:
  let a = reshape(arange(256), [256, 1])
  let b = reshape(arange(256), [1, 256])
  var total = zeros([256, 256], dtInt64)
  var carry = zeros([256, 256], dtBool)
  for k in 0 .. 7:
    let x = ((a shr k) and 1) == 1
    let y = ((b shr k) and 1) == 1
    let one = differ(x, y)
    total += astype(differ(one, carry), dtInt64) * (1 shl k)
    carry = either(both(x, y), both(one, carry))
  total += astype(carry, dtInt64) * 256
  echo "gates in the adder: ", used
  echo "wrong sums: ", sum(total != a + b), " of ", size(total)

nbText: """
**Remembering** takes two gates that listen to each other: the answer of each goes into the other. One says *it is on*, the other says *it is off*, and each keeps the other quiet. A signal can turn them over, and when the signal stops they stay as they are. The inner loop works out both gates twice. The first time, the signal to turn on changes only `off`, the gate that comes second. The second time `on` sees that change, and then both are steady:
"""

nbCode:
  proc nor(a, b: bool): bool = not (a or b)

  var on, off = false
  for what in ["turn it off", "nothing", "turn it on", "nothing", "turn it off", "nothing"]:
    let turnOn = what == "turn it on"
    let turnOff = what == "turn it off"
    for k in 1 .. 2:
      on = nor(turnOff, off)
      off = nor(turnOn, on)
    echo what, " -> remembers ", int(on)

nbText: """
A bit is kept that way in Loizeau's computer. In Rendell's machine, gliders that run round in a loop do it.

With a clock, an adder and a memory we have the parts. What remains is to join many of them, so that the machine reads its instructions one after the other. This is how Loizeau's computer goes round, once for each instruction:
"""

nbMermaid("""flowchart TD
  L[Which line are we at?] --> P[The program: 32 lines of 21 bits]
  P --> C{The control: what does the line ask for?}
  C -->|two addresses| M[The memory: 8 numbers of 8 bits]
  M -->|two numbers| A[The unit that computes: add, and, or, xor, not]
  A -->|the answer| M
  C -->|the next line, or a jump| L""", "One instruction of Loizeau's computer. Every arrow is a bundle of glider streams.")

nbText: &"""
Each box is made of gates like the one above. What makes it hard is the order: the bits of two streams have to arrive at a crossing at the right moment, so many detours are there only to lose time.

### Watch one run

- **On a phone, start here:** [Rendell's Turing machine in the browser](https://copy.sh/life/?pattern=turingmachine), in Fabian Hemmer's program. Press *Run*, then *»* six times to go 64 times as fast. One step of the machine is 11,040 generations, and *Gen* at the bottom counts them. Look for the two long arms, which are its tape, and for the square of nine cells of memory, which are its program.
- **On a computer:** [Lisp in Life](https://woodrush.github.io/lisp-in-life/), the whole Lisp machine, 118 billion living cells. Look first and run it later: it opens on a small screen too, but every picture took our browser more than a second. Its author also [filmed it](https://www.youtube.com/watch?v=foAJTAu_gyE).
- **To read, with pictures of every part:** [Nicolas Loizeau's page](https://www.nicolasloizeau.com/gol-computer), with a film of his computer. It shows the gates, the adder, the memory and a program that finds the greatest common divisor.
- **To build with:** [Golly](http://golly.sourceforge.net/), the free program that players of this game use. Rendell's machine is among its patterns.

### How fast is that here?

| who built it | the board, in cells | generations for one step |
| --- | ---: | ---: |
| Paul Rendell, 2000: a Turing machine, the simplest computer there is | 1,714 by 1,647 | 11,040 |
| Nicolas Loizeau, 2016: 8 bits, with a memory and a program to write | about 78,000 by 51,000 | 2,003,880 |
| Hikaru Ikuta, 2022: runs Lisp, on a computer that grew out of one made for Tetris | 1,982,464 by 86,740,992 | about {lispStep div 1_000_000} million |

We ran the oldest. One step of it, with narry and with the kernel, leaves 36,658 cells alive, and Golly, the program that people use for this game, says the same number. HashLife, in the last line, is one of Golly's ways to play, and it is explained under the table.

| one step of the Turing machine | seconds |
| --- | ---: |
| narry on the processor, 32 cells in a number, C | {digits(machine("narry on the processor, 32 cells in a number"))} |
| narry on the GPU, 32 cells in a number, C | {digits(machine("narry on the GPU, 32 cells in a number"))} |
| a tuned loop on one core, C | {digits(machine(tunedLoop))} |
| the kernel, in a page | {digits(machine(pageKernel))} |
| Golly's HashLife, on one core of another machine | {digits(golly("Turing machine, 1 step, HashLife"))} |

**So it is doable here, and it is not the GPU that unlocks it.** Rendell's machine ran on the processors of 2000. What the GPU adds is the machine in a page, at a speed where you can watch it work: with a loop in JavaScript a step would take about {int(round(page(byHand, 1024) * 4 * 11040 / 60000))} minutes.

**The last line of that table is a better idea, not a better chip.** Bill Gosper published HashLife in 1984. It cuts the board into squares, and remembers for every square it has met what becomes of its middle. When the same square turns up again, anywhere and at any time, the answer is already there. A computer made of cells repeats itself all day.
So a hundred steps take Golly {digits(golly("Turing machine, 100 steps, HashLife"))} seconds, hardly more than one.

With Loizeau's computer the gap is enormous. Our kernel would need about {int(round(hours))} hours for one instruction, which we worked out from the board of a billion cells and did not run. Golly took {int(round(golly("the computer, 1 instruction, HashLife")))} seconds. The Lisp computer is out of reach for a kernel that visits every cell, and even Golly took over six hours, on the author's own machine, to print 3 times 14.

HashLife has nothing to remember where nothing repeats, such as a board of random cells or one that you draw on. There the GPU is at home.

## Why arrays are slow in a page

One line of the table in [How large can the board be?](#how-large-can-the-board-be) is strange. On 1,024 by 1,024 cells, with a cell in a number, narry on the GPU takes {digits(page(arrayOnGpu, 1024))} milliseconds in the page. Compiled with C, on the same GPU and with the same kernels, it takes {digits(onC("GPU", "sums") * 1.048576)}.

It is not the kernels, so we counted the pieces of memory. narry makes a new array for each step, and forgets the old ones. On C the memory of a forgotten array is used again at once. In a page the browser looks for forgotten things when it likes, and only while the program pauses: here, when it stops to wait for a number from the GPU, and the browser can do other work. Until then every array needs a new piece:

| a generation, 1,024 by 1,024 cells, one in a number | new pieces of memory | ms |
| --- | ---: | ---: |
| narry, a pause after each generation | {probe("a cell in a number", 1)[1]} | {probe("a cell in a number", 1)[0]} |
| narry, a pause after 5 | {probe("a cell in a number", 5)[1]} | {probe("a cell in a number", 5)[0]} |
| narry, a pause after 20 | {probe("a cell in a number", 20)[1]} | {probe("a cell in a number", 20)[0]} |
| the kernel, two boards for ever | {probe("the kernel, two rooms", 5)[1]} | {probe("the kernel, two rooms", 5)[0]} |
| the kernel, a new board each time | {probe("the kernel, a new room each time", 5)[1]} | {probe("the kernel, a new room each time", 5)[0]} |

The last two lines are the proof: the same kernel takes {digits(parseFloat(probe("the kernel, a new room each time", 5)[0]) / parseFloat(probe("the kernel, two rooms", 5)[0]))} times as long when it gets a new board each time. A piece is 4 megabytes, and a browser hands it over full of zeros, so that no page can read what another left there.

So with a cell in a number **pausing more often made the arrays faster**, about three times. But new memory does not explain everything: with a pause after each generation there is hardly any new memory, and it still takes eleven times what C does. A pause itself is {probe("a wait", 1)[0]} milliseconds of that. We do not know yet where the rest goes.

With 32 cells in a number, pausing more often made the arrays slower: a generation took {probe("32 cells in a number", 1)[0]} milliseconds with a pause after each, and {probe("32 cells in a number", 20)[0]} with a pause after 20. There the pauses saved no memory: a generation made about {int(parseFloat(probe("32 cells in a number", 1)[1]))} new pieces, each 32 times smaller, however often the program paused. So pausing more often could only cost time there.
"""

nbNote("""
**Checked:** the ways of narry against a plain loop, 60 generations of a random board, on Nim 2 with C and with JavaScript, on Nimony, and on the GPU backend. The kernels against the same loop in a browser, on a Mac's GPU and, on our own machine, which has no GPU, on SwiftShader, a program that does a GPU's work on the processor. The GPU backend may hand an operation to the processor when it has no kernel for it, and that did not happen here.

**Also checked:** a step of the Turing machine, by the number of cells alive, on narry with both backends, in a tuned loop and in the kernel, against Golly. Its 11,040 generations are the number in Rendell's paper. The gate, with a thousand pairs of bits.

**Of the pages to watch**, we opened the first three in a browser with the screen of a phone, and ran the Turing machine and the Lisp computer there. We did not watch the films.

**Not checked:** a phone, Safari and Firefox. The times come from one run on a shared Mac, and an earlier run was often half as fast or slower. The least steady was narry on the GPU in the page: with a side of 512 it took ten times as long. So read them as rough sizes, not as records.
""", nkDone, "What was checked, and what was not")

nbText: &"""
## What this taught narry

- **No request for neighbours.** Sums of three are two lines. A request would be about three times as fast on a Mac's processor, for this one job.
- **In a page, new memory is a large part of what an array costs.** The [roadmap](../../roadmap/) has a new step for it, *Memory used again in a page*: a function of the library knows which of its inner arrays nobody will see again, and could give their memory back itself.
- **One generation is {kernels("sums")} kernels, and one would do.** The GPU backend turns a formula, several operations on items in the same place, into one kernel. A `concat` needs a kernel of its own, so each one in `bordered` ends a formula and starts another. If the GPU backend read a rolled array as it reads a slice, with a rule for the index, the whole generation could be one kernel. That is the new step *A roll inside a kernel*.
- **The GPU backend was ready.** Slices, sums, comparisons and bits all had a kernel, and the program is the same text on the processor and on the GPU.

No new side quest is proposed.

## Sources

- The [WebGPU Shading Language](https://www.w3.org/TR/WGSL/) and [WebGPU](https://www.w3.org/TR/webgpu/), W3C.
- The rules, the glider gun and the five cells: Martin Gardner, [*Mathematical Games*](https://www.ibiblio.org/lifepatterns/october1970.html), October 1970, and the sources of [Game of Life on an array](../game-of-life-on-an-array/).
- Counting many cells at once with the bits of a number is an old trick of programs for this game. We worked out these lines ourselves, and did not look for who had it first.
- Paul Rendell, [*A Turing Machine in Conway's Game Life*](https://www.cs.unibo.it/~babaoglu/courses/cas00-01/papers/Cellular_Automata/Turing-Machine-Life.pdf), 2001: the tape, the memory of gliders in a loop, and the 11,040 generations. The pattern comes with [Golly](http://golly.sourceforge.net/).
- Nicolas Loizeau, [*A computer in Conway's game of life*](https://github.com/nicolasloizeau/gol-computer): the pattern, and the document that explains the gates and the clock. Also [his page](https://www.nicolasloizeau.com/gol-computer), which the diagram follows. His streams have a glider every 60 generations, so that two of them can also cross without touching.
- Hikaru Ikuta, [*Lisp in Conway's Game of Life*](https://github.com/woodrush/lisp-in-life), with its running times, and [The Quest for Tetris](https://github.com/QuestForTetris/QFT), where that computer began. We measured the boards on the patterns.
- Bill Gosper, [*Exploiting regularities in large cellular spaces*](https://gwern.net/doc/cs/cellular-automaton/1984-gosper.pdf), Physica 10D, 1984: HashLife.
- `turing_mac.txt` and `turing_cloud.txt` are the runs of the Turing machine (`turing.sh`), and `golly.txt` those of Golly (`golly.sh`). The patterns are fetched by the scripts and not kept here.
- `mac.txt` is the run of GitHub's Mac (`measure.sh`), `cloud.txt` the one of our own machine, `browser.txt` what the figures said in the browser we test with, and `targets.txt` what the check printed.
"""

nbAppScript "data/the_game_of_life_on_a_gpu/app.nim"

nbSave
