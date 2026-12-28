## devlog: 28 Dec 2026 06:15 perf.20 | Is Arraymancer slower than NumPy? | Our home page said that programs with Arraymancer's tensors take 1.6 times NumPy's time, and people expect Arraymancer to be the faster one. Most of that time was spent in our own code. Used by itself, it keeps up with NumPy, and often wins.
## kind: performance
import std/[algorithm, json, math, sequtils, strformat, strutils]
import nimib
import ../blocks, ../benchmarks

nbInit
nb.usePost()
nb.builtWith("tools/bench/programs.nim", "The fourteen programs, with narry.")
nb.builtWith("tools/bench/programs.py", "The same with NumPy.")
nb.builtWith("tools/arraymancer.sh", "The flags the backend is built with, after this step.")

const here = docsDir / "devlog" / "data" / "is_arraymancer_slower_than_numpy"
let
  timed = parseFile(here / "ways.json")["times"]
  ops = parseFile(here / "claims.json")["times"]
  run = (block:
    # the shape of a run of tools/bench/whole.py, which the drawing reads
    var times = newJObject()
    for way, its in timed:
      var by = newJObject()
      for program, passes in its:
        # the middle pass, not the best: the processor has fast moments, and the best is whoever met one
        var each = passes.mapIt(it.getFloat)
        sort(each)
        by[program] = %*[[(each[(each.len - 1) div 2] + each[each.len div 2]) / 2]]
      times[way] = %*{"float64": by}
    Bench(data: %*{"times": times}))
const tripled = "\"\"\""
let twelve = (block:
  # without the two programs that are not written with Arraymancer alone, so that every column has the same ones
  var times = parseJson($run.data)
  for way, by in times["times"]:
    for program in ["spectrogram", "fit"]:
      if by["float64"].hasKey(program): by["float64"].delete(program)
  Bench(data: times))
proc way(name, title, under: string): Way = (name, "float64", "numpy", title, under)
proc ratio(name, program: string): float = run.wholeRatio(program, way(name, "", ""))
proc x(name, program: string): string = short(ratio(name, program))
proc ms(name, program: string): string = short(run.ms(name, "float64", program))
proc typical(name: string; without: openArray[string] = []): string =
  ## The geometric mean over the programs a way has, but for some.
  var logs, n = 0.0
  for (p, _) in programs:
    if p notin without and run.hasWhole(name, "float64", p): (logs += ln(ratio(name, p)); n += 1)
  short(exp(logs / n))
proc op(name, way: string): string = short(ops[name][way].getFloat)
proc times(name, slow, fast: string): string = short(ops[name][slow].getFloat / ops[name][fast].getFloat)

let shares = parseFile(here / "share.json")["share"]
proc part(program, whose: string): int = int(round(100 * shares[program][whose].getFloat))

nbNote &"""
Pietro asked whether narry's interface is at fault, or the benchmark, because he expected Arraymancer to be the faster one. In short:

1. **By itself, Arraymancer keeps up with NumPy, except in two of our programs.** We wrote twelve of our fourteen programs again with Arraymancer and without narry. On one core the typical one takes {typical("plain")} times NumPy's time when it is written as in NumPy,
{typical("plain fused")} when it is written as Arraymancer's documentation advises, {typical("plain four fused")} if it may also use four cores, and {typical("four fused")} with faster flags on top. The two are a sort and a game of life.
2. **Our benchmark was not fair to it.** The 1.6 on our home page was the time of narry with Arraymancer inside, and in most of those programs the work is done by narry's own code. Only in two of the fourteen does Arraymancer do nearly all of it. Our pages now show only those two under its name.
3. **Our interface was at fault too.** It copied arrays for no reason, used a slow loop, and started threads for ten numbers. This is mended: the typical program with narry's Arraymancer backend went from {typical("bridge")} times NumPy's time to {typical("bridge mended")} on one core, and from {typical("bridge four")} to {typical("bridge mended four")} on four.
4. **The claims are true for what they measured**: threads, whole formulas in one loop, and products of whole numbers, in 2020 and before. Since then NumPy has got new code for `exp`, `tanh`, sorting and more.
""", nkDone, "What we found"

nbText: """
## The words, and the numbers

[Arraymancer](https://github.com/mratsim/Arraymancer) is the best known array library of Nim. narry can keep its arrays in Arraymancer's tensors: this is the *Arraymancer backend*. A program written with narry then runs on it without an edit.

The home page of narry shows fourteen small programs, each timed beside the same program in NumPy: a game of life, a sort, a step of k-means, a formula over a million numbers. For *the typical program* we divide our time by NumPy's, for
each program, and take the mean of the ratios (the geometric mean, in which twice as fast and twice as slow cancel out). Below 1, we are faster. On the home page this number was 1.6 with the Arraymancer backend on one core, and 1.25 without it. So Pietro asked why.

Everything here was timed on one machine in the cloud with an Intel processor of 2023 and four cores, with NumPy 2.5.5. Each time is the middle one of three passes, and of twelve for the matrix product, in which the ways to run took turns. Two passes can differ by a tenth or two, so small
differences below mean nothing.

## Arraymancer by itself

A benchmark of Arraymancer has to run Arraymancer. So we wrote twelve of the programs again without narry, in two ways. (It has no Fourier transform for the spectrogram, and we did not write the optimiser of the fourteenth.)

The first way is the one of NumPy, one operation after another:

```nim
mean(exp(-0.5 * square((x -. 0.1) / 0.7)) / 1.7546)
```

Each operation reads a million numbers and writes a million new ones, then the next one starts. The second way is the one that Arraymancer's documentation advises: say what happens to one number, and go over the array once.

```nim
mean(x.map_inline(exp(-0.5 * square((x - 0.1) / 0.7)) / 1.7546))
```

Now one array is written in place of six. Its author calls it *You Only Loop Once*.
"""
nbSvg(twelve.board([way("plain", "Plain", "1 core"), way("plain fused", "One loop", "1 core"), way("plain four fused", "One loop", "4 cores"), way("four fused", "+ Flags", "4 cores"), way("numpy four", "NumPy", "4 cores")]),
  "Arraymancer without narry, beside NumPy on one core: ↑2 is twice as fast, ↓2 takes twice as long, = is within a quarter. *Plain*: one operation after another, as in NumPy. *One loop*: a loop for each whole formula. *+ Flags*: also with -march=native and -ffast-math. The last column is NumPy allowed four cores.")
nbHowMade: """
The programs are in `native.nim`. `build.sh` builds each way, and `ways.py` runs them in turns and stops if two answers differ. The drawing is the one of the page *Benchmark*, on the times in `ways.json`.
""" & codeOf("native.nim", "bellFused") & codeOf("docs/benchmarks.nim", "board")

nbText: &"""
On one core Arraymancer and NumPy are close in most programs. Two are far off, and both have a clear reason:

- **The sort** takes {x("plain", "orders")} times as long. Arraymancer calls the sort of Nim's standard library, which compares two numbers at a time. NumPy sorts eight at a time on this processor. narry has the same trouble ({x("narry", "orders")} times).
- **The game of life** takes {x("plain", "life")} times as long. It shifts a board by one place, twice in each direction, and we wrote that with Arraymancer's `roll`, which cuts the board in slices and puts them together again. Somebody who knows Arraymancer well may write it another way.

Without these two, the typical program takes {typical("plain", ["orders", "life", "spectrogram", "fit"])} times NumPy's time as it is, {typical("plain fused", ["orders", "life"])} in one loop, and {typical("plain four fused", ["orders", "life"])} on four cores. NumPy uses more than one core only for products of tables and
what is built on them, and Arraymancer for every large loop. So Pietro's expectation is right for much of what people do with arrays, if they write it Arraymancer's way.

## What our benchmark measured

With narry's backend it is another story. The backend gives Arraymancer the operations that go number by number and the products of tables. For the rest it calls narry's own code: sorting, sums, shifting, systems of equations, Fourier transforms, whole numbers of 32 bits. Arraymancer lacks some of these, and others it does
in a way that gives other digits than NumPy. We put a stopwatch around each side, and this is who did the work:

| Program | Arraymancer's code | narry's code, called by the backend |
|---|---:|---:|
""" & (block:
  var order: seq[(int, string, string)]
  for (p, title) in programs: order.add (part(p, "arraymancer"), title, p)
  order.sort(proc (a, b: auto): int = cmp(b[0], a[0]))
  var rows = ""
  for (share, title, p) in order: rows.add &"| {title} | {share}% | {part(p, \"narry\")}% |\n"
  rows) & &"""

What is missing to a hundred is the way from one operation to the next, which is most of the time when the arrays hold ten numbers, and work that narry does on plain numbers without asking the backend, as for the 500 equations.

So the 1.6 was mostly about narry. In two programs Arraymancer does more than nine tenths of the work, and only for those does it make sense to put its name on a time. Here they are, in milliseconds, and beside them Arraymancer without narry, with one loop for the formula:

| | NumPy, 1 core | through narry, 1 core | through narry, 4 cores | alone, 1 core | alone, 4 cores |
|---|---:|---:|---:|---:|---:|
| One long formula | {ms("numpy", "bell")} | {ms("bridge mended", "bell")} | {ms("bridge mended four", "bell")} | {ms("plain fused", "bell")} | {ms("plain four fused", "bell")} |
| Matrix product | {ms("numpy", "product")} | {ms("bridge mended", "product")} | {ms("bridge mended four", "product")} | {ms("plain fused", "product")} | {ms("plain four fused", "product")} |

So even here Arraymancer can do more alone. Three things are not available to our backend:

- **The one loop.** A program that uses narry says `exp(a) / b`, and each operation is asked for by itself. narry has an experiment that joins them, `oneLoop()`, but only on Nimony, where Arraymancer does not run.
- **The flags.** `-ffast-math` lets the C compiler change the order of additions, use an `exp` that is less exact, and forget that some results are not numbers. narry does not allow it, because it promises NumPy's answers. This flag is most of the difference for the formula when it is in one loop: {ms("native fused", "bell")} ms without, {ms("fast fused", "bell")} with it.
- **OpenBLAS**, a library in assembly for tables of numbers, which NumPy brings along. Above we gave it to Arraymancer, as it expects. The backend does without, so that there is nothing to install, and uses the product that Arraymancer has in Nim.

## What was wrong in our interface

Looking for the reasons we found three mistakes, all of them ours to avoid. The times are those of narry's programs on this backend.

**Arrays were copied on the way.** Arraymancer does not do all that narry needs, or does it with other answers than NumPy's, so the backend hands some requests to narry's own CPU backend: sorting, shifting, whole numbers of 32 bits, and more. It copied each array into the memory of the
CPU backend, and the answer back into a tensor. Now the CPU backend reads the tensor where it is, and the tensor takes over the memory of the answer. Nothing is copied. The game of life is made of such requests, and went from {ms("bridge", "life")} ms to {ms("bridge mended", "life")}.

For the second half, the memory has to be where Arraymancer wants it. Its loops assume that numbers start at an address that is a multiple of 64, because a processor reads those faster. So in a program with this backend, narry's own arrays start there too.

**One of the loops is slow, and we used it.** To take the mean of each column away from a table, a row has to stand beside every row of the table. Arraymancer's loop for arrays that do not lie in memory one number after the other finds the place of each number by itself, and takes four times as long as narry's. The backend
now uses narry's loop there. The program that standardises a table went from {ms("bridge", "standardise")} ms to {ms("bridge mended", "standardise")}, and the k-means step from {ms("bridge", "clusters")} to {ms("bridge mended", "clusters")}.

**Threads were started for nothing.** Starting work on four threads takes longer than adding ten numbers. So Arraymancer has a threshold: with few numbers, one thread does all. But in one of its two kinds of loop the threshold does not work, and here is why:

```nim
template omp_parallel_if*(condition: bool, body: untyped) =
  let predicate = condition
  {{.emit: [{tripled}

  #pragma omp parallel if (", predicate, "){tripled}].}}
  block: body
```

The template writes a line of C. The author wanted three pieces, a text, the value of `predicate`, and a closing bracket. But the text starts with three quotation marks, and in Nim such a text ends only at the next three. So all of it is one text, and the C compiler gets this:

```c
#pragma omp parallel if (", predicate, ")
```

The condition is now a piece of text in quotation marks. In C a text counts as true, so all threads start, always. We found this line in the C file of our own program. It cannot give a wrong answer, only a slow one. Our backend asked for an empty tensor each time a number stood beside an array, and each of those started four
threads. The program with five planets, whose arrays hold ten numbers, took {ms("bridge four", "planets")} ms on four cores and {ms("bridge", "planets")} on one. Now it takes {ms("bridge mended four", "planets")} on four: below 8,192 numbers the backend stays away from those loops.

**One more flag would help, and we left it out.** Arraymancer has a matrix product for processors whose registers hold eight numbers (AVX-512). It is built in only with the flag `-d:avx512`, and with it our product goes from {ms("bridge mended", "product")} ms to {ms("bridge wide", "product")}. We first added the flag for everybody,
because the program asks the processor before it uses that product. Then the checks of our pull request ran on a processor without such registers, and the program stopped with *illegal instruction*. The flag also reaches the C compiler for all other files, which then uses the wide registers without asking. So it is for programs that stay on a machine that has them.

## What people say, and when they said it

[Arraymancer's page on speed](https://mratsim.github.io/Arraymancer/uth.speed.html) gives four reasons to expect it to be faster: threads, one loop for a formula, fewer copies, and a fast product for whole numbers. It has one measurement with a date, a product of two tables of 1,500 by 1,500 whole numbers, from January 2020, on 18
cores: 0.14 seconds for Arraymancer, 5.69 for NumPy. That is 40 times faster. We timed it again on our four cores:

| ms | NumPy 2.5.5 | Arraymancer, 1 core | 4 cores |
|---|---:|---:|---:|
| product of whole numbers | {op("integers", "numpy")} | {op("integers", "plain")} | {op("integers", "four")} |

**Still true**: {times("integers", "numpy", "plain")} times faster on one core and {times("integers", "numpy", "four")} times on four. OpenBLAS has no code for whole numbers, so NumPy uses a simple loop. (With Nim 2.4 Arraymancer's product of whole numbers does not compile. We changed two lines of it that compute nothing, in a copy; `integers.sh` says which.)

The same page says that for tables of *floats* the libraries are equally fast, because all of them call the same kind of library. That is what we see too: {ms("numpy", "product")} ms and {ms("plain", "product")}.

On the [Nim forum](https://forum.nim-lang.org/t/4832) its author, Mamy Ratsimbazafy, answered in 2019 to somebody who found a sum in Nim twice as slow as in NumPy: a sum in the plain order waits for itself, and `-ffast-math` lets the compiler do several at once. In a [later list](https://forum.nim-lang.org/t/10818) of what he
would improve, the first lines are the slow `exp`, `log`, `sin` and `tanh`. So he knew both of the things that we ran into.

## NumPy did not stand still

We ran the same programs on NumPy as it was in those years.
"""
nbSvg(run.board([way("numpy 1.17.3", "1.17", "2019"), way("numpy 1.19.5", "1.19", "2021"), way("numpy 1.22.4", "1.22", "2022"), way("numpy 1.25.2", "1.25", "2023"), way("numpy 2.0.2", "2.0", "2024")]),
  "Older versions of NumPy beside today's, all on one core of the same machine. ↓5 means that the old one takes five times as long. The program with principal components also needs scikit-learn, and was not run.")

nbText: &"""
Much of the board is even: adding and multiplying were already fast in 2019. The formula and the sort were not. For single operations on a million numbers, in milliseconds:

| | NumPy 1.17 (2019) | NumPy 1.22 (2022) | NumPy 2.5 (today) | Arraymancer | with faster flags |
|---|---:|---:|---:|---:|---:|
""" & (block:
  var rows = ""
  for name in ["a + b", "exp(a)", "tanh(a)", "sin(a)", "sum(a)", "max(a)", "sort(a)"]:
    rows.add &"| `{name}` | " & op(name, "numpy 1.17.3") & " | " & op(name, "numpy 1.22.4") & " | " & op(name, "numpy") & " | " & op(name, "plain") & " | " & op(name, "fast") & " |\n"
  rows) & &"""

In 2019 NumPy asked the C library for `exp`, one number at a time, as Arraymancer and narry do today. Arraymancer's was the faster of the two. Then NumPy took in code that works on eight numbers at once: for `exp` in version 1.19, for most other functions in 1.22 (Intel gave the code), for sorting in 1.25. `exp` became
{times("exp(a)", "numpy 1.17.3", "numpy")} times faster and sorting {times("sort(a)", "numpy 1.17.3", "numpy")} times. This holds for processors with AVX-512, such as this one. NumPy has other code for others, and there the distance is smaller.

`sin` went back to what it was. The fast one was a little less exact, programs that relied on it broke, and the people of NumPy [discussed it](https://mail.python.org/archives/list/numpy-discussion@python.org/thread/C6EYZZSR4EWGVKHAZXLE7IBILRMNVK7L) and chose the exact one.

On the eleven programs that all of them can run, Arraymancer by itself, on one core and written as in NumPy, takes {typical("plain", ["pca"])} times the time of today's NumPy. NumPy 1.17 takes {typical("numpy 1.17.3")} times. With one loop for a formula Arraymancer takes {typical("plain fused", ["pca"])}.

## Four ways to get it wrong

We made most of these mistakes on the way.

- **OpenBLAS and OpenMP each have their own threads.** With both in one program, those of one wait in a busy loop while the others want to work. The learning program took 80 ms on four cores in place of {ms("four", "learn")}. `OMP_WAIT_POLICY=passive` makes the idle ones sleep. The times of Arraymancer on four cores are with it.
- **With threads, Arraymancer's one-loop templates need a procedure around them.** At the top level of a module the variables of a loop are shared by the threads. Two of eight runs gave a wrong answer, 1356 in place of 1598. Inside a procedure ten of ten were right.
- **An old NumPy does not know a new processor.** The OpenBLAS inside it took ours for one of 2004, and its product of tables was three times slower than it would have been on a machine of its time. We told it which code to use (`OPENBLAS_CORETYPE`).
- **We first compared the new backend with itself.** We built the old version in a folder inside the new one. Nim also reads the settings of the folders above, and those led it to the new code. The old version looked nearly as fast as the new one, and that is how we saw it.

## What this changes for narry

- The Arraymancer backend is faster, with the same answers: every test passes on it, on one thread and on several, and a checker of memory finds nothing. A program needs no edit and no new flag.
- **Under Arraymancer's name our pages show only what Arraymancer computes.** The page [Benchmark](../../benchmark/), the home page and the post [How fast is narry?](../how-fast-is-narry/) had a column for the backend with all fourteen programs, and it is gone.
- The [page on backends](../../backends/) says when to choose it, and how much of the work stays narry's.
- The line with the quotation marks is on the page [Upstream debt](../../upstream/), with the flag for wide registers and the product of whole numbers. We sent nothing: that is Pietro's choice.
- What would bring narry closer to NumPy, with or without Arraymancer, is now clear: a sort and an `exp` that take several numbers at a time.

Not checked: other processors. On an Apple one Arraymancer has no fast product, and NumPy uses other code, so the pictures would look different.

## Sources

- Arraymancer's [page on speed](https://mratsim.github.io/Arraymancer/uth.speed.html) and its [source](https://github.com/mratsim/Arraymancer), version 0.7.33; the template is in `src/arraymancer/laser/openmp.nim`.
- The Nim forum: [a sum beside NumPy's](https://forum.nim-lang.org/t/4832) (2019), and [Arraymancer's plans](https://forum.nim-lang.org/t/10818) (December 2023).
- NumPy's release notes: [1.19](https://numpy.org/doc/stable/release/1.19.0-notes.html), [1.22](https://numpy.org/doc/stable/release/1.22.0-notes.html), [1.25](https://numpy.org/doc/stable/release/1.25.0-notes.html) and [2.0](https://numpy.org/doc/stable/release/2.0.0-notes.html), and the discussion about `sin` on its mailing list (2023), linked above.
- The posts [Arraymancer as a backend](../arraymancer-as-a-backend/) and [How fast is narry?](../how-fast-is-narry/).
- Not read: an article by Arraymancer's author on Medium, which does not let programs in.
"""
nbSave
