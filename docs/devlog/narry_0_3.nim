## devlog: 27 Dec 2026 23:00 release.3 | narry 0.3: the complete library | What happened in the day and a half after 0.2: the whole standard, one version for Nim and for Python, a GPU, functions of your own, and a snow globe to shake.
## kind: release
import std/[json, math, os, strformat, strutils]
import nimib
import ../blocks, ../benchmarks
import narry except round

nbInit
nb.usePost(toc = false)     # what is new comes first, then the contents
nb.builtWith("docs/devlog/data/a_town_of_arrays/town.nim", "The town in the globe, of the post A town of arrays.")
nb.builtWith("docs/devlog/data/what_happens_in_a_snow_globe/globe.nim", "The water and the flakes, of the post What happens in a snow globe.")
nb.builtWith("docs/devlog/data/what_is_the_sound_of_snow/snow.nim", "The steps, of the post What is the sound of snow?")

let release = parseFile(docsDir / "devlog" / "data" / "narry_0_3" / "at_release.json")
  ## what was true of 0.3.0, counted on its tree: a dated post does not follow the library
let before = release["before"]
let (done, wanted) = (release["done"].getInt, release["wanted"].getInt)
const speeds = docsDir / "devlog" / "data" / "how_fast_is_narry"
let (cloud, mac) = (readBench(speeds / "whole_cloud.json"), readBench(speeds / "whole_mac.json"))
proc typical(b: Bench; way: string; dtype = "float64"): string = short(b.wholeTypical((way, dtype, "numpy", "", "")))

nbText: &"""
[narry](../../) is an array library for [Nim](https://nim-lang.org), and now for Python, that follows the [Python array API standard](https://data-apis.org/array-api/latest/) and gives NumPy's answers. Why it exists is in [the post on 0.1](../narry-0-1/). This one says what happened since [0.2](../narry-0-2/).

```sh
nimble install narry
```

```sh
pip install narry
```

- **It is complete**: {done} of the {wanted} names of the standard, linear algebra and Fourier transforms included. The last one makes no sense in Nim.
- **One version for Nim and for Python**, tried on five systems before it was released. scikit-learn's {release["learn"].getInt} tests for arrays that are not NumPy's pass on it.
- **Arrays on a GPU**, from Nim, from Python and in a web page.
- **Your own function** of one number, for every number of an array: `vectorize`.
- **Nothing to change** in a program written for 0.2.
- **A snow globe** with a town in it, [at the end](#a-town-to-shake).

The whole list is in the [changelog](https://github.com/pietroppeter/narry/blob/0845be655bb5cfc2c15700817dea9bec4c4b190c/CHANGELOG.md).

*Claude, Anthropic's AI model, wrote this page and the code. Pietro directs, decides and reviews.*
"""

nbToc("Contents", true)

nbText: &"""
## Complete

*Complete* means two things here. Every function of the standard is there, and somebody who wants an array can have it without knowing how narry is made.

It does not mean finished. Names can still change until 1.0, and what changes them now is what people say who use it. The milestone's post, [Complete, for Nim and for Python](../milestone-seven/), has the proof: narry installed from nothing on Linux, macOS and Windows.

## Python

```python
import narry as ny

x = ny.asarray([[2.0, 1.0], [1.0, 3.0]])
b = ny.asarray([4.0, 7.0])
print(ny.linalg.solve(x, b))        # [1.0, 2.0]
```

It is the same library behind it, compiled from Nim, and it came with [0.2.1](../narry-0-2/#0-2-1-a-day-later-python-and-a-gpu). New since then:

- **More than the standard**: random numbers that are NumPy's for the same seed, `ny.draw`, two solvers for triangles, `ny.bincount` ([More of narry in Python](../more-of-narry-in-python/)).
- **It runs in a web page**, in [PyScript](https://pyscript.net/), with `"packages": ["narry"]` ([narry in PyScript](../narry-in-pyscript/)).
- **A [playground](../../playground/)**: seven short programs to change and run, with nothing to install.

[narry in Python](../../in-python/) has the rest.

## A GPU

A *GPU* is the chip that draws the screen, and it is good at doing one small thing to millions of numbers at once. An array goes there by saying so:

```python
x = ny.asarray(table, device="gpu", dtype=ny.float32)
```

This needs `pip install "narry[gpu]"`. After that, scikit-learn can learn from arrays that never leave the GPU ([Arrays on a GPU, from Python](../arrays-on-a-gpu-from-python/)). In Nim it is the backend `bkGpu` ([An array in a GPU's memory](../an-array-in-a-gpu/)). In a web page it is the reader's own GPU, and `await fetch(y)` brings the numbers back while the page goes on
([A GPU in a page](../a-gpu-in-a-page/)).

It pays for large arrays and costs for small ones, and its numbers have 32 bits.

## Your own function

A taxi takes 4 to start, 1.5 for each of the first ten kilometres, and 1.1 for each one after. For one trip it is three lines. For an array of trips it is now the same three lines, and a word:
"""

nbCode:
  proc fare(km: float): float =
    if km <= 0: 0.0
    elif km <= 10: 4 + 1.5 * km
    else: 19 + 1.1 * (km - 10)

  echo vectorize(fare, asarray([0.0, 2.0, 10.0, 30.0]))

nbText: &"""
It is as fast as a loop typed by hand, on Nim 2, on Nimony and in a browser ([Every number](../every-number/)). Python has it too, as `ny.vectorize`, at Python's speed.

## How fast it is

We wrote fourteen small programs that do what people do with arrays, and ran each on every way to run narry. This is the time of the typical one, when NumPy on one thread takes 1:

| | In the cloud | On a Mac |
|---|---:|---:|
| Nim 2 | {cloud.typical("nim")} | {mac.typical("nim")} |
| Nimony | {cloud.typical("nimony")} | {mac.typical("nimony")} |
| Python | {cloud.typical("python")} | {mac.typical("python")} |
| a browser | {cloud.typical("js")} | {mac.typical("js")} |
| the Mac's GPU, beside NumPy in `float32` | | {mac.typical("gpu", "float32")} |

Small arrays are where narry wins, and large sorts are where it loses most. [How fast is narry?](../how-fast-is-narry/) has every program, and why.

Two things became faster since 0.2:

- **The product of two tables** is two to three times as fast with Nimony, and up to 1.6 times on a Mac ([The wide product, elsewhere](../the-wide-product-elsewhere/)).
- **The largest number** of a long row of `float32` is found two to three times as fast ([The largest number](../the-largest-number/)).

## What to change in a 0.2 program

**Nothing that we know of.** We ran the {release["old_examples"].getInt} examples of the user guide of 0.2.0 on this version, compiled to C and to JavaScript, and they print what they printed.

One line that used to fail works now. `zeros(5)` made a row of five, and `full` wanted a list:
"""

nbCode:
  echo full(5, 0.5)

nbText: &"""
Who tried the GPU in a web page with 0.2.1 writes `fetch` where it was `arrive`.

## For who does not follow the work

- **[For agents using narry](../../for-agents/)**: much code is typed by a coding agent now. This is the short page one should read first, and it can be installed as a skill ([A guide for agents](../a-guide-for-agents/)).
- **[Ready-made libraries](../../backends/)** to link, for five systems, from Nim or from C ([The library, ready made](../the-library-ready-made/)).
- **[The build-up, replayed](../the-build-up-replayed/)**: four days in half a minute, on a slider.
- **[What narry took](../what-narry-took/)**: the hours and the tokens, beside what we had guessed.

## And play

Side quests since 0.2. Most of them answer a finger:

| | |
|---|---|
| [What is the sound of snow?](../what-is-the-sound-of-snow/) | it squeaks, it rings, and it hushes |
| [A town of arrays](../a-town-of-arrays/) | seven trades build a town from one number |
| [Drawing with distances](../drawing-with-distances/) | a snowy valley, and no model of it anywhere |
| [What happens in a snow globe](../what-happens-in-a-snow-globe/) | why you shake a globe from the wrist |
| [Rays through a glass ball](../rays-through-a-glass-ball/) | why a ball of glass turns the world upside down |
| [What is a shader?](../what-is-a-shader/) | a small function that is asked for the colour of every point |
| [A walk in the snow, made from numbers](../a-walk-made-from-numbers/) | steps in the snow from 130 numbers, and a real one among them: can you tell? |
| [Not a number, a biography](../not-a-number-a-biography/) | the number that is not equal to itself |
| [The game of life, on a GPU](../the-game-of-life-on-a-gpu/) | 600,000 cells to draw on |
| [A rainbow from one drop](../a-rainbow-from-one-drop/) | bend every ray, and count where they land |
| [A playground in Python](../a-playground-in-python/) | what we made, in short programs to change |
| [Guess the digit you draw](../guess-the-digit-you-draw/) | and which strokes convinced it |
| [Type a formula, see its landscape](../type-a-formula/) | hills and seas from a line of text |
| [A map of Julia sets](../a-map-of-julia-sets/) | an explorer that goes on when the digits run out |

## What it cannot do yet

- **Threads.** narry's own backend uses one.
- **Large decompositions and large sorts quickly.** NumPy borrows decades of fast code for the first, and we do not.
- **64 bits on a GPU.** The chips we reach have none.
- **Labels, and sparse tables**: not planned as part of the array.
- **Newcomers' eyes.** The pages were read by the people and the programs that made them. What they leave out, only somebody new can say.

## In numbers

| | 0.2.0 | 0.3.0 |
|---|---:|---:|
| names of the standard | {before["done"].getInt} | {done} |
| Python | no | yes |
| systems it is tried on | 1 | 5 |
| posts in the devlog | {before["posts"].getInt} | {release["posts"].getInt} |

In between lie {release["commits"].getInt} changes to `main`. NumPy is still the judge: {insertSep($release["cases"].getInt, ',')} calls are compared with its answers, on every backend.

## A town to shake

Three of the side quests are about snow, and here they are in one glass: [the town](../a-town-of-arrays/), [the water](../what-happens-in-a-snow-globe/) and [the steps](../what-is-the-sound-of-snow/).
"""

nbInteractive("snowtown", """<p class="app-note">This figure needs JavaScript.</p>""", """**Shake it.** On a phone, press *Feel my phone* and allow it: then the phone is the glass. The snow you see falling is the snow on the roofs. The slider makes it later and colder, and *Walk in the snow* lets you hear how cold it is.""")

nbHowMade """
All of it is computed in your browser by narry: the town from one number, the water, 1,600 flakes, and the sound of the steps. Nothing is a recording.

**The snow finds the roofs.** The land and what stands on it become one table of heights. After each step of the water, a flake that is lower than the table says comes out by the shortest way, and friction holds it there:
""" & codeOf("plate.nim", "catch") & """

**The town is painted twice**, bare and under snow, because ten thousand faces are too many to paint for each picture. The more flakes lie still, the more of the white one shows. A flake at rest fades into it.

**The steps** are random clicks, coloured with the loudness of each pitch that was measured in two real recordings, one at −20 degrees and one at 0. In between we mix the two. That evenings get 2.5 degrees colder each hour is made up.

**What is not true**: the water does not know that the town is there, and flows through the houses.
"""

nbText: """
Behind it are the three parts of the library, one for each side quest: plain array arithmetic for the town, a Fourier transform for its hills and for the steps, and linear algebra for the water, whose fifty swirls are the eigenvectors of a table.

## Sources

- The [changelog](https://github.com/pietroppeter/narry/blob/0845be655bb5cfc2c15700817dea9bec4c4b190c/CHANGELOG.md), and the posts linked above.
- The speeds: the runs of [How fast is narry?](../how-fast-is-narry/), of 27 December 2026.
- What was tried on five systems: [Milestone M7](../milestone-seven/).
- The recordings behind the steps, and who made them: [What is the sound of snow?](../what-is-the-sound-of-snow/#sources).
"""

nbAppScript "data/narry_0_3/app.nim"

nbSave
