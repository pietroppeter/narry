## devlog: 28 Dec 2026 03:08 release.3 | narry 0.3: the complete library | What happened in the day and a half after 0.2: the whole standard, one version for Nim and for Python, a GPU, functions of your own, and a snow globe to shake.
## kind: release
import std/[algorithm, json, math, os, sequtils, strformat, strutils]
import nimib
import ../blocks, ../benchmarks
import narry except round, sort
import tabelline, tabelline/nimib
import narry/[draw, picture]

nbInit
nb.usePost(toc = false)     # the introduction comes first, then the contents
nb.builtWith("docs/devlog/data/a_town_of_arrays/town.nim", "The town in the globe, of the post A 3D town made only with arrays.")
nb.builtWith("docs/devlog/data/what_happens_in_a_snow_globe/globe.nim", "The water and the flakes, of the post What happens in a snow globe.")
nb.builtWith("docs/devlog/data/what_is_the_sound_of_snow/snow.nim", "The steps, of the post What is the sound of snow?")

let release = parseFile(docsDir / "devlog" / "data" / "narry_0_3" / "at_release.json")
  ## what was true of 0.3.0, counted on its tree: a dated post does not follow the library
let before = release["before"]

# the words in American and in British spelling, for 0.3.3: counted by spelling.py
let spelling = parseFile(docsDir / "devlog" / "data" / "narry_0_3" / "spelling.json")
func american(row: JsonNode; more = %*{"american": 0, "british": 0}): float =
  let n = row["american"].getFloat + more["american"].getFloat
  n / (n + row["british"].getFloat + more["british"].getFloat)
type Spelled = object
  name, american, british, share: string
let counted = spelling["libraries"].getElems.sortedByIt(-it.american)
let spellings = counted.mapIt(Spelled(name: it["name"].getStr, american: insertSep($it["american"].getInt, ','), british: insertSep($it["british"].getInt, ','),
                                      share: wholeNumber(100 * it.american) & "%"))
let inAmerican = counted.countIt(it.american > 0.9)
doAssert counted.len == 12 and inAmerican == 10 and counted[10 .. 11].mapIt(it["name"].getStr) == ["ggplot2", "colour"]
let withBooks = (let a = counted.filterIt(it["name"].getStr == "Arraymancer")[0]; a.american(a["elsewhere"]))
let (done, wanted) = (release["done"].getInt, release["wanted"].getInt)
const speeds = docsDir / "devlog" / "data" / "how_fast_is_narry"
let (cloud, mac) = (readBench(speeds / "whole_cloud.json"), readBench(speeds / "whole_mac.json"))
let gpuTimes = parseFile(docsDir / "devlog" / "data" / "arrays_on_a_gpu_from_python" / "mac.json")["ms"]
proc gpuMs(where, what: string): string = wholeNumber(gpuTimes[where][what].getFloat)
let arraymancer = parseFile(docsDir / "devlog" / "data" / "is_arraymancer_slower_than_numpy" / "ways.json")["times"]
proc viaNarry(way: string): string =
  ## The geometric mean, over the programs of that post, of the time of `way` divided by NumPy's on one core: the medians of the passes.
  proc median(name, program: string): float =
    var passes = arraymancer[name][program].to(seq[float])
    passes.sort
    (passes[(passes.len - 1) div 2] + passes[passes.len div 2]) / 2
  var logs = 0.0
  doAssert arraymancer[way].len == 14
  for program in arraymancer[way].keys: logs += ln(median(way, program) / median("numpy", program))
  short(exp(logs / float(arraymancer[way].len)))
proc typical(b: Bench; way: string; dtype = "float64"): string = short(b.wholeTypical((way, dtype, "numpy", "", "")))

nbText: &"""
[narry](../../) is an array library for [Nim](https://nim-lang.org), and now for Python, that follows the [Python array API standard](https://data-apis.org/array-api/latest/) and gives NumPy's answers. Why it exists is in [the post on 0.1](../narry-0-1/). This one is about 0.3: what happened between [0.2](../narry-0-2/) and 0.3.0, which came out on 28 December 2026. It is updated when a small release follows, and the newest is 0.3.3.

```sh
nimble install narry
```

```sh
uv add narry
```

- **It is complete**: {done} of the {wanted} names of the standard, linear algebra and Fourier transforms included. The last one, `__array_namespace__`, makes no sense in Nim: a Python program uses it to ask an array for its library.
- **One release for Nim and for Python**, with one number, tried before it came out on five systems: Linux and macOS, each on Intel and on ARM processors, and Windows. The machine learning library scikit-learn has {release["learn"].getInt} tests with arrays that are not NumPy's, and they pass with narry's.
- **Arrays on a GPU**, from Nim, from Python and in a web page.
- **Your own function** of one number, for every number of an array: `vectorize`.
- **Nothing to change** in a program written for 0.2.
- **A snow globe** with a town in it, [to shake](#a-town-to-shake).

Three small releases came after 0.3.0. A program written for 0.3.0 needs no edit for any of them, and each has its section at the end of the page:

- [0.3.1](#0-3-1-three-days-later-a-tidier-picture-and-less-time-with-arraymancer), 31 December: a tidier picture of arrays side by side, and programs that use Arraymancer inside narry are faster on average.
- [0.3.2](#0-3-2-four-days-later-an-array-saved-as-a-picture), 1 January: an array can be saved as a picture, and `meshgrid(x, y)` compiles.
- [0.3.3](#0-3-3-five-days-later-american-spelling), 2 January: American spelling, also in the names that a program types.

The whole list of what is new in 0.3.0 is in the [changelog](https://github.com/pietroppeter/narry/blob/95206246439f9bbe4e0869c01b65203f3af73766/CHANGELOG.md).

*Claude, Anthropic's AI model, wrote this page and the code. Pietro directs, decides and reviews.*
"""

nbToc("Contents", true)

nbText: &"""
## Complete

*Complete* means two things here. Every function of the standard is there, and anybody can install narry with one command, for Nim or for Python, and use it without knowing how it is made.

It does not mean finished. Names can still change until 1.0: a new 0.x may ask for an edit in your program, and its changelog says which. What changes from now on depends first on what the people who use narry tell us. The post [Complete, for Nim and for Python](../milestone-seven/) has the proof: narry installed on Linux, macOS and Windows machines that had no copy of it.

## Python

```python
import narry as ny

x = ny.asarray([[2.0, 1.0], [1.0, 3.0]])
b = ny.asarray([4.0, 7.0])
print(ny.linalg.solve(x, b))        # [1.0, 2.0]
```

It is the same library behind it, compiled from Nim. The Python package came with [0.2.1](../narry-0-2/#0-2-1-a-day-later-python-and-a-gpu), a day after 0.2. What there is for Python now:

- **More than the standard**: 0.2.1 already had random numbers that are NumPy's for the same seed, `ny.draw`, which makes a picture of an array, and two solvers for systems of equations, `solve_triangular` and `cho_solve` ([More of narry in Python](../more-of-narry-in-python/)). New in 0.3 is `ny.bincount`, which counts how many times each whole number comes.
- **It runs in a web page**, new in 0.3, in [PyScript](https://pyscript.net/), which runs Python in the browser. The page asks for narry with `"packages": ["narry"]` ([narry in PyScript](../narry-in-pyscript/)).
- **A [playground](../../playground/)**, new in 0.3: seven short programs to change and run, with nothing to install.

[narry in Python](../../in-python/) has the rest.

## A GPU

A *GPU* is the chip that draws the screen, and it is good at doing one small thing to millions of numbers at once. An array goes there by saying so:

```python
x = ny.asarray(table, device="gpu", dtype=ny.float32)
```

This needs `pip install "narry[gpu]"`. After that, scikit-learn can learn from arrays that never leave the GPU ([Arrays on a GPU, from Python](../arrays-on-a-gpu-from-python/)). In Nim, a program built with the GPU backend ([how to build one](../../backends/#a-gpu-as-a-backend)) chooses it with `backend = bkGpu`: a *backend* is the part of narry that holds the numbers and computes with them ([An array in a GPU's memory](../an-array-in-a-gpu/)). In a web page it is the reader's own GPU, and in Nim `await fetch(y)` brings the numbers back while the page goes on
([A GPU in a page](../a-gpu-in-a-page/)).

The GPU is worth it for products of large tables: on a Mac, the product of two tables of 1,500 by 1,500 takes {gpuMs("gpu", "product")} ms on the GPU and {gpuMs("cpu", "product")} on the processor. It also helps with long formulas on large arrays. With small arrays it is slower than the processor, because the program waits for the GPU each time it reads an answer. Its numbers have 32 bits.

## Your own function

A taxi takes 4 to start, 1.5 for each of the first ten kilometers, and 1.1 for each one after. For one trip it is three lines. For an array of trips it is now the same three lines, and a word. This is Nim, in a program that starts with `import narry`:
"""

nbCode:
  proc fare(km: float): float =
    if km <= 0: 0.0
    elif km <= 10: 4 + 1.5 * km
    else: 19 + 1.1 * (km - 10)

  echo vectorize(fare, asarray([0.0, 2.0, 10.0, 30.0]))

nbText: &"""
It is as fast as a loop typed by hand, on Nim 2, on Nimony (the new Nim compiler) and in a browser ([Every number](../every-number/)). Python has it too, as `ny.vectorize`, at Python's speed.

## How fast it is

We wrote fourteen small programs that do what people do with arrays, and ran each on every way to run narry. For each program we divided narry's time by NumPy's on one thread. The table has the geometric mean of these ratios, so below 1 narry is faster. All use `float64` but the GPU, which has only `float32`. It also lacks complex numbers, so it ran thirteen programs. The machine in the cloud has an Intel Xeon processor, and the Mac an {mac.data["cpu"].getStr}:

| | In the cloud | On a Mac |
|---|---:|---:|
| Nim 2 | {cloud.typical("nim")} | {mac.typical("nim")} |
| Nimony | {cloud.typical("nimony")} | {mac.typical("nimony")} |
| Python | {cloud.typical("python")} | {mac.typical("python")} |
| a browser | {cloud.typical("js")} | {mac.typical("js")} |
| the Mac's GPU, beside NumPy in `float32` | | {mac.typical("gpu", "float32")} |

Compiled with Nim, narry is faster than NumPy on small arrays. It loses most when it sorts a large array and, on the Mac, when it multiplies two tables, which NumPy hands to Apple's own library. From Python small arrays are slow, because each call has to cross from Python to Nim. [How fast is narry?](../how-fast-is-narry/) has every program, and why.

Two things became faster since 0.2:

- **The product of two large tables** is two to three times as fast with Nimony on an Intel processor. With Nim 2 on a Mac it is up to 1.6 times as fast, and 2.4 times for a tall table with few columns ([The wide product, elsewhere](../the-wide-product-elsewhere/)).
- **The largest number** of a long row of `float32` is found two to three times as fast ([The largest number](../the-largest-number/)).

## What to change in a 0.2 program

**Nothing that we know of.** We ran the {release["old_examples"].getInt} examples of the user guide of 0.2.0 on this version, compiled to C and to JavaScript, and they print what they printed.

One line that used to fail works now. `zeros(5)` already made a row of five zeros, but `full` wanted a list, `full([5], 0.5)`. Now a plain 5 will do:
"""

nbCode:
  echo full(5, 0.5)

nbText: &"""
Who tried the GPU in a web page with 0.2.1 writes `fetch` where it was `arrive`.

## For who does not follow the work

- **[For agents using narry](../../for-agents/)**: much code is typed by a coding agent now. This is the short page one should read first, and it can be installed as a skill ([A guide for agents](../a-guide-for-agents/)).
- **[Ready-made libraries](../../backends/)**: narry's loops already compiled, for five systems, to link from Nim or from C ([The library, ready made](../the-library-ready-made/)).
- **[The build-up, replayed](../the-build-up-replayed/)**: four days in half a minute, on a slider. The steps of the plan appear in the order in which they were made.
- **[What narry took](../what-narry-took/)**: the hours and the tokens of the whole work, beside what we had guessed.

## And play

A side quest is a small project, made for fun, that uses narry for something. These are the ones since 0.2. Most of them answer a finger:

| | |
|---|---|
| [What is the sound of snow?](../what-is-the-sound-of-snow/) | it squeaks, it rings, and it hushes |
| [A 3D town made only with arrays](../a-town-of-arrays/) | seven operations on arrays build a town, with no 3D engine |
| [Drawing with distances](../drawing-with-distances/) | a snowy valley, and no model of it anywhere |
| [What happens in a snow globe](../what-happens-in-a-snow-globe/) | why you shake a globe from the wrist |
| [Rays through a glass ball](../rays-through-a-glass-ball/) | why a ball of glass turns the world upside down |
| [What is a shader?](../what-is-a-shader/) | a small function that is asked for the color of every point |
| [Recreating the sound of a walk in the snow](../a-walk-made-from-numbers/) | the sound of a walk, made from 130 numbers: can you tell it from a real recording? |
| [Not a number, a biography](../not-a-number-a-biography/) | the number that is not equal to itself |
| [The Game of Life on a GPU](../the-game-of-life-on-a-gpu/) | 600,000 cells to draw on |
| [A rainbow from one drop](../a-rainbow-from-one-drop/) | bend every ray, and count where they land |
| [A playground in Python](../a-playground-in-python/) | what we made, in short programs to change |
| [Guess the digit you draw](../guess-the-digit-you-draw/) | a model says which digit it is, and which strokes convinced it |
| [Type a formula, see its landscape](../type-a-formula/) | hills and seas from a line of text |
| [A map of Julia sets](../a-map-of-julia-sets/) | a zoom that goes on where a `float64` runs out of digits, because one point is followed with many more |

## What it cannot do yet

- **Threads.** narry's own backend uses one, on purpose.
- **Large decompositions and large sorts quickly.** A decomposition takes a table apart into simpler ones. NumPy hands that work to LAPACK, a library with decades of work in it, and narry's versions are plain Nim.
- **64 bits on a GPU.** We reach the GPU through WebGPU, the way browsers do, and WebGPU has no numbers of 64 bits.
- **Labels** (names for rows and columns) and **sparse tables** (which keep only the numbers that are not zero): not planned as part of the array.
- **Newcomers' eyes.** This is about the documentation. The pages were read by the people and the programs that made them. What the pages leave out, only somebody new can say.

## In numbers

| | 0.2.0 | 0.3.0 |
|---|---:|---:|
| names of the standard | {before["done"].getInt} | {done} |
| Python | no | yes |
| systems it is tried on | 1 | 5 |
| posts in the devlog | {before["posts"].getInt} | {release["posts"].getInt} |

Between the two releases lie {release["commits"].getInt} commits. NumPy is still the judge: narry's tests compare {insertSep($release["cases"].getInt, ',')} calls with NumPy's answers. Each backend, narry's own or the GPU's for example, is tried on all the calls that it supports.

## A town to shake

Three of the side quests about snow are here in one glass: [the town](../a-town-of-arrays/), [the water](../what-happens-in-a-snow-globe/) and [the steps](../what-is-the-sound-of-snow/). Your browser computes all three on this page, on the processor and not on the GPU.

The globe uses three parts of narry. The town is plain array arithmetic. Its hills and the sound of the steps come from Fourier transforms. The water comes from linear algebra: its movement is a sum of fifty swirls, which are found as the eigenvectors of a table. How the flakes pile up, and the painting on the screen, are done without narry.
"""

nbInteractive("snowtown", """<p class="app-note">This figure needs JavaScript.</p>""", """**Shake it.** On a phone, press *Feel my phone* and allow it: then the phone is the glass. The snow you see falling is the snow on the roofs. The slider moves the evening on, and the later it is, the colder. *Walk in the snow* plays steps at that temperature: colder snow squeaks more.""")

nbHowMade """
All of it is computed in your browser, by narry and by some plain loops in Nim for the flakes: the town, which grows from one number, the water, 1,600 flakes, and the sound of the steps. Nothing is a recording.

**The snow finds the roofs.** The land and what stands on it become one table of heights. After each step of the water, a flake that is lower than the table says is inside the ground or a house. It is moved out by the shortest way, and friction holds it there:
""" & codeOf("plate.nim", "catch") & """

**The town is painted twice**, bare and under snow, because ten thousand faces are too many to paint for each picture. The more flakes lie still, the more the white picture covers the bare one. A flake at rest fades, because by then it is part of the white.

**The steps** are random clicks, filtered so that each pitch is as loud as in a real step. We measured that in two recordings, one at −20 degrees and one at 0, and for the temperatures in between we mix the two. That evenings get 2.5 degrees colder each hour is made up.

**What is not true**: the water does not know that the town is there, and flows through the houses.
"""

nbText: &"""
## 0.3.1, three days later: a tidier picture, and less time with Arraymancer

No name changed in 0.3.1.

**Arrays side by side stand on one line.** narry can draw arrays, and `drawBeside` makes one picture of several, with signs between them, such as *a column + a row = a table*. In 0.3.0 the signs stood too near the array on their right, a low array hung from the top of the picture, and the name of the axis over an array of one column was cut. Now each array and each sign is in the middle of the line, with the same space on both sides of a sign:
"""

nbFigure "A column of three numbers plus a row of three is a table of three by three. The faint tiles are numbers that narry repeats without storing them again.":
  let column = reshape(asarray([0, 10, 20]), [3, 1])
  let row = asarray([1, 2, 3])
  drawBeside(@[strided(broadcastTo(column, [3, 3])), strided(broadcastTo(row, [3, 3])),
               strided(column + row)], @["+", "="], drawOptions())

nbText: &"""
**Programs that use Arraymancer inside narry are faster on average, with the same answers.** [Arraymancer](https://github.com/mratsim/Arraymancer) is Nim's best known array library, and a program can ask narry to keep its arrays there. For what Arraymancer does not do, narry uses its own code, and 0.3.0 copied the arrays between the two for no reason. It also used a slow loop to add a row to a table. A program built to use several cores started all of them even for ten numbers. The three are corrected. We timed the same fourteen programs as [above](#how-fast-it-is). On one core they took, on average, {viaNarry("bridge")} times as long as NumPy, and now take {viaNarry("bridge mended")} times as long. When Arraymancer may use four cores, and NumPy one, they went from {viaNarry("bridge four")} to {viaNarry("bridge mended four")}. Not every program gained, and one is slower on four cores. The details are in [Is Arraymancer slower than NumPy?](../is-arraymancer-slower-than-numpy/).

**narry is tested on Nimony 6.0.0.** Nimony is the new compiler from which Nim 3 will come, and 6.0.0 is its first stable release. narry works with it and with Nim 2, so you need only one of them. The library needed no change. With this Nimony, a program can also be built without a C compiler, by the command `nimony n`. Building takes less time, but the program usually takes about twice as long to run, and a product of large tables 30 times as long or more ([narry on Nimony 6](../narry-on-nimony-6/)).

**One thing does not work, and did not in 0.3.0.** narry's loops can be compiled with your program, which is what happens by default, or come from a file that is already compiled, the [ready-made library](../../backends/). A Nim program that uses the GPU does not compile with that file. Without it, it does. Python is not affected.
"""

nbText: &"""
## 0.3.2, four days later: an array saved as a picture

0.3.2 came out of an experiment. We asked four AI agents that had never seen narry to make something with it, and looked at what got in their way ([Four agents who had never seen narry](../four-agents-who-had-never-seen-narry/)). Three things are new, all for Nim:

- **An array can be saved as a picture**, a pixel for each number. Each of the agents had written its own code for that.
- **`meshgrid(x, y)` compiles**, as it is typed in NumPy. The list, `meshgrid([x, y])`, works as before.
- **The installed package has a README**, with links to the user guide and to the guide for agents.

Here are two ripples that meet, in an array of 160 by 320 numbers. The picture is made by `picture`, from the new module, which a program brings in with `import narry/picture`. The user guide says [how to use it](../../guide/#looking-at-an-array):
"""

nbPicture("The height of the water at each point: dark purple is the lowest, yellow the highest. `savePicture(\"ripples.png\", height)` would save the same picture as a file.", 480):
  let y = reshape(linspace(-4.0, 4.0, 160), [160, 1])
  let x = reshape(linspace(-8.0, 8.0, 320), [1, 320])
  let height = cos(6.0 * hypot(x - 3.0, y)) + cos(6.0 * hypot(x + 3.0, y))
  picture(height)

nbText: &"""
## 0.3.3, five days later: American spelling

In 0.3.3 narry is written in American spelling: *color*, *neighbor*, *gray*. A few names that a program types change with it. `narry/picture`, a module that saves an array as a picture, has an argument and a list of colors. `narry/draw`, a module that draws an array as a diagram, has two ways to color it:

| in | before | from 0.3.3 | does the old one still work? |
|---|---|---|---|
| `narry/picture` | `colours = ...` | `colors = ...` | no: change the word |
| `narry/picture` | `greys` | `grays` | yes |
| `narry/draw` | `lkGrey`, `lkColour` | `lkGray`, `lkColor` | yes |

When a program uses an old name that still works, the Nim 2 compiler warns and gives the new one. `narry/picture` came with 0.3.2, one day earlier. So the one edit, `colours` to `colors`, concerns only programs written for 0.3.2. For Python nothing changes.

If nimble installed an older version for you, ask for the new one by its number: `nimble install narry@0.3.3`. nimble keeps what it downloaded before, so without the number it can give you the old one again. It did so when we tried, with nimble 0.28.1.

Pietro, whose project narry is, chose American spelling because it is more international, and asked whether other libraries use it too. Most do. We counted {spelling["words"].len} words that are spelled in two ways, such as *color*, *behavior* and *optimize*, in the code, the comments and the documentation of twelve open source projects, most of them libraries for Python. In ten of the twelve, the American spelling is used more than 90% of the time:
"""

block:
  let t = tabella(spellings):
    tabHeader "How often each spelling is written", "Share is the American part, in percent. Counted on 2 January 2027"
    colsLabel {"name": "", "american": "American", "british": "British", "share": "Share"}
    colsAlign alRight, cols("american", "british", "share")
    optCssTheme()
  nbTable t

nbText: &"""
The two British ones are [ggplot2](https://ggplot2.tidyverse.org), which draws charts in the language R and accepts `color` and `colour`, and [colour](https://www.colour-science.org), a Python package for the science of color, which has the British word in its name.

It is a rough count: a script looks for the words in every text file, also inside names such as `NearestNeighbors`. Our first count found only {wholeNumber(100 * withBooks)}% of American words in Arraymancer, an array library for Nim. The reason was *Pride and Prejudice* and a file of Shakespeare's plays, which are in its repository because one of its examples trains a small language model on them. The table leaves them out, and also the code of HiGHS, a solver by other authors that SciPy carries with it.
"""

nbText: """
## Sources

- The [changelog](https://github.com/pietroppeter/narry/blob/95206246439f9bbe4e0869c01b65203f3af73766/CHANGELOG.md), and the posts linked above.
- The speeds: the runs of [How fast is narry?](../how-fast-is-narry/), of 27 December 2026.
- What was tried on five systems: [Milestone M7](../milestone-seven/).
- The recordings behind the steps, and who made them: [What is the sound of snow?](../what-is-the-sound-of-snow/#sources).
"""

nbAppScript "data/narry_0_3/app.nim"

nbSave
