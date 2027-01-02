## devlog: 26 Dec 2026 12:50 build.28 | A recording that remembers | A model that took three quarters of a second to learn takes eight thousandths. The backend that records had been computing its whole past, again and again.
## kind: build
import std/[strutils, strformat, os, tables]
import nimib
import narry
import ../blocks

nbInit
nb.usePost()
nb.builtWith("tests/test_tape.nim", "The tests of the tape: programs made by chance, on both backends.")

let here = docsDir / "devlog" / "data" / "a_recording_that_remembers"
proc read(file: string): Table[(string, int), (float, float)] =
  ## What speed.nim printed: microseconds on the CPU backend and on the tape.
  for line in lines(here / file):
    let p = line.split(" | ")
    if p.len == 4: result[(p[0], parseInt(p[1]))] = (parseFloat(p[2]), parseFloat(p[3]))
let (now, js, before) = (read("c.txt"), read("js.txt"), read("before.txt"))

proc ms(micro: float): string =
  if micro < 10: &"{micro / 1000:.4f}"
  elif micro < 1000: &"{micro / 1000:.2f}"
  elif micro < 10_000: &"{micro / 1000:.1f}"
  else: insertSep(wholeNumber(micro / 1000), ',')

const (fit, step, formula, down, life) = ("a logistic regression", "a step of the optimizer", "a formula and its sum", "a step down, in place", "a round of life")

nbText: &"""
narry is an array library for Nim that follows NumPy. This is the first building step of [the GPU phase](../the-plan-for-a-gpu/), the part of the work that is to end with narry computing on a GPU, and there is no GPU in it yet. A *backend* is the part of narry that holds the numbers of an array and computes with them. A GPU backend will write down what a program asks, and compute later. narry has a small backend that does this on the processor, `bkTape`, *the tape*. It is there to try the idea, and not because a program would run faster on it. What is wrong
with the tape would be wrong on a GPU, where it is harder to see. The code on this page is Nim.

## In short

- **The tape forgot.** It kept the numbers of the array you read, and threw away what it had computed for the others. Now it keeps the numbers of every array your program still holds. A logistic regression on 10,000 rows took {ms(before[(fit, 10000)][1])} ms on it, and
  takes {ms(now[(fit, 10000)][1])}, on one core of a shared machine in the cloud.
- **It can be written to.** `w -= step`, `a[0] = 1` and a write into a slice failed there. Now they do what they do on the CPU backend, narry's usual one, which computes at once. 1,368 more of our cases from NumPy, calls stored with the answer NumPy gave, run on the tape. All pass.
- **No program needs a new word.** The one we feared, *compute this now*, is not there. It would have been needed to stop a loop from computing its past again, and now the tape keeps what it computed by itself.
- **As a way to be faster on the processor, recording does not pay.** It wins with one long formula on large arrays, and loses with a model.

## What the tape does

Nothing is computed until a number is needed:
"""

nbCode:
  let x = asarray([1.0, 2.0, 3.0], backend = bkTape)
  let y = x * 10.0          # written down
  let z = y + 1.0           # written down
  echo z                    # now both run

nbText: """
Each operation is a **step**: what to do, and which steps it reads. An array is a name for a step. To read `z`, the tape goes back from its step to all the steps that lead there, and runs them in order.

## Keep what somebody holds

Here is a loop that learns, as an optimizer does. It is shorter than the optimizer that we timed, which had the same problem:

```nim
for round in 1 .. 40:
  let slope = w - aim
  speed = speed * 0.5 + slope
  w = w - speed * 0.1
  echo sum(slope * slope)       # a number is read
```

`w` is what the loop learns, `aim` is where it should arrive, and `speed` carries a part of the earlier rounds along. In every round the number that is read needs `w`, `w` needs the `speed` of the round before, and that needs the one before it. The old tape kept only the sum. So round 40 computed 40 rounds.

When the tape runs, it knows how many steps on the tape read each step. After the last of these has used the numbers of a step, one question is left: **does the program still hold that step**, in a variable for example? Nim can answer, because it counts the references to an object. `alone` asks for that count: it says whether there is only one reference to a step, the one in the tape's own list. In this code `t` is the tape, `r` is the place of a step on the tape,
`left[r]` how many times it is still to be read, and `done[r]` its numbers. A step marked `skHeld` has its numbers already:

```nim
template readOnce(r: int) =
  left[r] = left[r] - 1
  if left[r] == 0:
    if t.steps[r].kind != skHeld and not alone(t.steps[r]):
      keep(t.steps[r], done[r])
    done[r] = none
```

If the program holds it, the step gets its numbers and forgets what it was made from (`keep`). If nobody does, the memory goes.

For the count to be right, a step has to stop referring to the steps it reads as soon as it runs. Otherwise a later step of the tape would count as one more reference, and `alone` would answer no when no variable holds the step. Two problems were left, and both were found by looking for them.

**A run that fails.** When a program picks items by an array of positions, a position out of range is found only when the tape runs. By then some steps had forgotten what they read, and the next time the program read an array, what led to it was gone. Now, before a failure is reported, every step that has no numbers yet gets back the list of the steps it reads (`giveBack`):

```nim
try: runAll(t)
except ArrayError as e:
  giveBack(t)
  fail(e.msg)
```

**Large arrays still forgot.** Before this step, [the plan of the phase](../the-plan-for-a-gpu/) had tried a first version of this change on an optimizer with 650 numbers to learn, and it was fast. With 10,000 the optimizer was slow again. Above a certain size the tape runs several operations together: it takes one block of items through all of them, then the next block, so that the results in between never leave the processor's fast
memory. Only the last result was written out as a whole array. The results in between were not, even when the program held them, so they had to be computed again. Now the tape asks before it starts which of the steps in between are held, and writes those out as well.
"""

block:
  var t = "| | The tape before | The tape now | The CPU backend |\n| --- | ---: | ---: | ---: |\n"
  for (name, n, label) in [(step, 100, "Optimizer, a step, 100 numbers"), (step, 1000, "The same, 1,000"), (step, 10000, "The same, 10,000"),
                           (fit, 100, "Logistic regression, 100 rows"), (fit, 10000, "The same, 10,000")]:
    t.add &"| {label} | {ms(before[(name, n)][1])} | {ms(now[(name, n)][1])} | {ms(now[(name, n)][0])} |\n"
  nbText: &"""
{t}
Milliseconds, so less is better. The optimizer is L-BFGS, a known method that carries what it saw in its last ten steps along. [Ours](../an-optimiser-beside-scipys/) is one of narry's examples, programs written with the library. It takes 30 steps, and the table has the average of one. Before this change every further step cost more than the last. The logistic regression, another example, learns with the same optimizer. The table has a whole fit, on 10 columns: 9 steps with 100 rows, and 15 with 10,000.

In a browser nobody counts who holds an object, so `alone` always answers no. There every step keeps the numbers it has computed, as if the program held it, and JavaScript frees them later, when no array refers to the step any more. It runs one operation at a time, since each one's numbers are wanted. We timed this in Node, which runs JavaScript outside a browser: a step of the optimizer on
10,000 numbers takes {ms(js[(step, 10000)][1])} ms on the tape, and {ms(js[(step, 10000)][0])} on the CPU backend.

## A write is recorded as a new array

On the CPU backend a slice is a **view**: it shares the numbers of its array, so a write into one is seen by the other. The tape has no numbers to share. How can it do the same?
"""

nbCode:
  let w = asarray([[1, 2, 3], [4, 5, 6]], backend = bkTape)
  let row = w[1]            # a part of w
  let column = w[_, 0]      # another
  let sum1 = sum(w)         # computed from w as it is here
  row[0] = 40               # a write into a part
  w -= 1                    # a write into the whole
  echo w
  echo row, " ", column, " ", sum1

nbText: """
Steps never change. **A write is a new step, which makes the whole array again with the write in it.** What changes is which step the name `w` stands for.
"""

nbMermaid("""
flowchart TD
  A["w, as it was given"] --> S["sum1 = sum(w)"]
  A --> B["w with 40 written in row 1"]
  B --> C["w - 1"]
  C --> R["row: row 1 of it"]
  C --> K["column: column 0 of it"]
""", "**The program above, on the tape.** Each box is a step, and an arrow goes to a step that reads it. The name `w` stood for the first box, then for the second, then for the third. `sum1` still reads the first one, which nobody has changed. The two parts are read from the last.")

nbText: """
So the tape needs to know two things about an array: which step it stands for now, and, for a part, how it is read from the whole. They are in a `Place`:

```nim
Place = ref object
  step: Step          # what computes it now
  writes: int         # how many writes so far
  locked: bool        # read-only
  # for a part of another array:
  whole: seq[Place]   # the array it is a part of
  path: seq[Reading]  # a slice, a transpose, ...
  strides: seq[int]
  stretched: bool     # broadcast: read-only
  seen: int           # the writes it knows of
```

Two names of one array have the same `Place`. That is why, after `let b = a`, a write into `a` is seen in `b`.

A part of a part has a longer path, and always the same whole. Before a part is used, it compares `seen` with the `writes` of the whole. If there were more, it is read again, by the same path.

And when a write runs? The path is walked on the CPU backend's array, where each reading is a real view, and the last view is written into. In this code `s` is the step of the write, and `x` holds the arrays it reads: first the whole, then where to write (a mask or a list of positions, if there is one) and the numbers to write:

```nim
var part = result            # the whole, or a copy of it
for way in path:
  part = read(part, way.call, way.ints)
case s.call
of cWrite: write(part, x[1])
of cWriteWhere: writeWhere(part, x[1], x[2])
else: scatter(part, x[1], s.ints[0], s.ints[1], x[2])
```

The copy is needed only when somebody else can see the old numbers, such as `sum1` before it has run. And `w -= 1` needs neither the path nor a copy. It replaces every number of `w`, so the tape records the ordinary step `w - 1`, and the name `w` stands for that step from then on.
"""

nbNote("""
PyTorch has the same idea, and calls it [functionalization](https://docs.pytorch.org/docs/stable/generated/torch.func.functionalize.html): a program with writes becomes one without, for compilers that want none. In JAX the user writes the program without writes by hand: [`x.at[0].set(1)`](https://docs.jax.dev/en/latest/_autosummary/jax.numpy.ndarray.at.html)
gives a new array, and `x[0] = 1` is an error.
""", nkReference, "How others do it")

nbText: """
### Is it right?

Writes and parts can meet in more ways than one thinks of. So a test lets chance decide. It takes a table of 24 numbers on both backends, and 40 times over it slices, transposes, flips, reshapes, writes into a part, or computes something new from it. After that every name must hold the same numbers on the
two. 60 such programs run with the tests, and we ran 3,000 once.

The 61st found a difference. Take a table `m`, and `t = m.T * 2`. On the CPU backend `t` lies in memory column by column, as `m.T` does. To reshape `t` into one row the backend has to copy it, so a write into that row is not seen in `t`. The tape does not know how numbers will lie in memory. It takes them to be row by row, and then
the row is a part of `t`, so the same write is seen in `t`. The Array API standard, which narry follows, lets a library choose whether a reshape copies. We leave it as it is, and [say so](../../decisions/#0116-a-backend-that-records-remembers-what-it-computed-and-records-every-write): a program that needs a copy writes `copy = true`. With that said in the test, all 3,000 agree.

The cases from NumPy tell the same story. The tape had to leave out 1,368 of 19,356, because they write. Now it runs them all.

## Is it worth recording on the processor?

The tape sees the whole formula before it computes. On a GPU that will be worth a lot. Is it also on a processor, so that narry should always record?
"""

block:
  var t = "| | Items | CPU backend | Tape | Tape beside it |\n| --- | ---: | ---: | ---: | ---: |\n"
  for (name, n, label) in [(formula, 1000, "A formula and its sum"), (formula, 100000, ""), (formula, 1000000, ""), (step, 1000, "A step of the optimizer"), (step, 100000, ""), (step, 1000000, ""),
                           (fit, 100, "A logistic regression, rows"), (fit, 10000, ""), (fit, 100000, ""), (life, 1024, "A round of the game of life, cells"), (life, 1048576, "")]:
    let (cpu, tape) = now[(name, n)]
    t.add &"| {label} | {insertSep($n, ',')} | {ms(cpu)} | {ms(tape)} | {tape / cpu:.1f} |\n"
  let (cpu, tape) = now[(formula, 1000000)]
  let (cpu5, tape5) = now[(formula, 100000)]
  nbText: &"""
{t}
Milliseconds, and in the last column how many times as long the tape takes: below 1 the tape is faster. The formula is `sum((a * b + 1) * (a - b) / (b * b + 2))`.

**It wins with the formula, on large arrays.** With a million numbers the formula takes {ms(tape)} ms in place of {ms(cpu)}, because blocks of 8,192 stay in fast memory. With 100,000 it takes {ms(tape5)} in place of {ms(cpu5)}. Blocks were of 1,024 until today; larger ones cost less to manage, and were as fast or faster at most sizes.

**Everywhere else it is slower or the same.** Small arrays pay for writing steps down. Large ones, in a model, spend their time in matrix products, exponentials and sums, which a tape does not make faster. So the answer to the question on the roadmap, whether the CPU backend should record too, is no: it goes on computing when it is asked. For a
long formula there is [`oneLoop()`](../a-plugin-that-knows-arrays/), which makes one loop of the whole formula. It works only on Nimony, the new Nim compiler, because it is built as a *plugin*, a small program to which Nimony hands the code of a module while it compiles.

A tape has a bad side too. Write one number, read one number, and so on, in an array of 1,000: {now[("a number written, then read", 1000)][1]:.1f} µs a round, where the CPU backend takes {now[("a number written, then read", 1000)][0]:.1f}, because each write copies the array. On a GPU it will be worse.

## What this changes for narry

- The tape can do everything a backend can be asked for but two things: it has no strides to show (the distances in memory from one item to the next, which an array has only when its numbers lie in memory), and the library cannot ask it to write an answer over an operand. When it runs, it does that by itself, where nobody needs the operand's numbers any more. A backend on a GPU can start from it.
- [Decision 0116](../../decisions/#0116-a-backend-that-records-remembers-what-it-computed-and-records-every-write) is the record of these choices. It replaces what two earlier records said about the tape: 0053, that it refuses most writes, and 0058, that it keeps only the array that was read.
- The examples may write `w -= step` again. They had to write `w = w - step`, to run on a backend that records too, and that rule is gone from [the page for agents](../../agents/), the working rules for the coding agents that build narry.
- The next step of the phase that waits for nobody is *What is a right answer in float32?*

## Sources

- The code is `src/narry/backends/tape.nim`, and the tests are below.
- The times are from `speed.nim` and `measure.sh`, below: the best of a few runs, on 26 December 2026. *Before* is the library at commit `5d80d780`, built and run in the same minutes. Read the ratios.
- Not measured: the memory that the kept arrays take. A program that holds many arrays holds their numbers too, as on the CPU backend.
- Decisions [0053, 0054 and 0058](../../decisions/) for what the tape did until today.
"""

nbSave
