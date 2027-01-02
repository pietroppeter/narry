## devlog: 26 Dec 2026 12:39 release.2 | narry 0.2: unboxing linear algebra and Fourier transforms | What happened in the nineteen hours after 0.1.2: linear algebra, Fourier transforms, shorter first lines, faster products, and nimarray became narry.
## kind: release
import std/[strutils, strformat, json, os]
import nimib
import ../blocks, ../benchmarks
import narry
import data/narry_0_2/[app, few]

nbInit
nb.usePost(toc = false)     # the figure comes first, then the contents

let release = parseFile(docsDir / "devlog" / "data" / "narry_0_2" / "at_release.json")
  ## what was true of 0.2.0, counted on its tag: a dated post does not follow the library
let before = release["before"]
let (done, wanted) = (release["done"].getInt, release["wanted"].getInt)
let (old, now) = (readBench(docsDir / "devlog" / "data" / "the_slow_loops" / "after.json"), readBench(docsDir / "devlog" / "data" / "narry_0_2" / "bench.json"))
proc thousands(n: int): string = insertSep($n, ',')
proc row(what, group, name: string; size: int): string =
  ## A line of the table of speeds: NumPy's time is 1, in both runs.
  &"| {what} | {short(old.ratio(group, name, size))} | {short(now.ratio(group, name, size))} |\n"
let gallery = parseFile(docsDir / "devlog" / "data" / "what_to_borrow_for_speed" / "gallery.json")
var decomposed, large = 0            # the tables that scikit-learn's examples take apart, and those over 200 columns and rows
for call in gallery["calls"]:
  decomposed += call[4].getInt
  if call[2].getInt > 200: large += call[4].getInt
let shortRows = parseFile(docsDir / "devlog" / "data" / "short_rows" / "measured.json")
proc behind(run: string): string =
  ## In a browser, the time of a product of `float32` tables beside one of `float64`.
  short(shortRows[run]["matmul float32"].getFloat / shortRows[run]["matmul float64"].getFloat)
proc slower(name: string): string = short(now.ratio("decompositions", name, 200))

nbInteractive("few", firstPanel(), """**One crystal, written twice with the same count of numbers.** Move the slider: on the left it is a sum of *parts*, each a column times a row, on the right a sum of *waves*. narry makes both sums again in your browser, on its processor, at every move. The word in the box chooses the crystal: type another, and another one grows.
Off by 0% would be the crystal itself. [How it works](#parts-and-waves)""")

nbText: &"""
[narry](../../) is an array library for [Nim](https://nim-lang.org) that follows the [Python array API standard](https://data-apis.org/array-api/latest/), so that the same functions, with NumPy's answers, are there on Nim 2, on Nimony (the new Nim compiler, still being built) and in a web page. What it is and why it exists is in
[the post on 0.1](../narry-0-1/). This one is about 0.2: what happened between 0.1.2 and 0.2.0, which came out on 26 December 2026.

```sh
nimble install narry
```

- **{done} of the {wanted} names of the standard**, most of them functions, are done, where 0.1 had {before["done"].getInt}. The new ones are linear algebra and the Fourier transforms.
- **Less to type**: `zeros([2, 3])` in place of `zeros(@[2, 3])`, and a plain number wherever the standard allows one.
- **Faster matrix products**, for the same answers to the last bit.
- **A new name.** nimarray is now narry.

It is still an experiment, and names and syntax can still move. One small release came after 0.2.0, and a program written for 0.2.0 needs no edit for it. It has its section at the end of the page:

- [0.2.1](#0-2-1-a-day-later-python-and-a-gpu), 27 December: narry for Python, and arrays on a GPU.

The whole list of what is new in 0.2.0 is in the [changelog](https://github.com/pietroppeter/narry/blob/02d7a6b91fd0594e83acca57fa616ad45abd33b1/CHANGELOG.md).

*Claude, Anthropic's AI model, wrote this page and the code. Pietro directs, decides and reviews.*
"""

nbToc("Contents", true)

nbText: """
## Parts and waves

The two largest boxes of 0.2 hold linear algebra and the Fourier transforms. Each has functions that do a similar thing: they take an array apart into simple pieces that add up to it again. If a few pieces are nearly enough, the rest can be left out.

The crystal in the figure is grown as in [the post on 0.1](../narry-0-1/#a-snowflake-line-by-line), on a smaller floor of six-sided cells: the word chooses the random weather in which it grows. It is an array of 61 by 61 numbers: how bright each cell is.

**A part is a column times a row.** Every row of a part is the same row, only brighter or darker. `svd` finds the parts, the heaviest first. This is the sum of the first `k`. `c` is a crystal already taken apart: `U`, `S` and `Vh` are what `svd` gave, the columns, the weights and the rows:

""" & codeOf("few.nim", "fromParts") & """

**A wave is a ripple across the whole floor**, in some direction and with some width. `rfftn` says how much of each wave the crystal has, and `irfftn` adds them up again. Here only the largest are kept. `bySize` has the sizes of the waves, the largest first, `wavesFor(k)` is how many waves cost as many numbers as `k` parts, and `side` is 61:

""" & codeOf("few.nim", "fromWaves")

let shown = crystal("narry")
proc percent(k: int; waves: bool): string = $int(shown.off(if waves: shown.fromWaves(k) else: shown.fromParts(k)) * 100 + 0.5) & "%"
nbText: &"""
To be fair to both, the two pictures are always made from the same count of numbers. A part costs {numbers(1)}, a column and a row. A wave costs three: two for how much of it there is, and one to say which wave it is.

For the crystal of *narry*:

| Numbers | Parts | off by | Waves | off by |
|---:|---:|---:|---:|---:|
| {numbers(2)} | 2 | {percent(2, false)} | {wavesFor(2)} | {percent(2, true)} |
| {numbers(4)} | 4 | {percent(4, false)} | {wavesFor(4)} | {percent(4, true)} |
| {numbers(12)} | 12 | {percent(12, false)} | {wavesFor(12)} | {percent(12, true)} |
| {thousands(numbers(30))} | 30 | {percent(30, false)} | {thousands(wavesFor(30))} | {percent(30, true)} |

*Off by* compares the size of what is missing or wrong with the size of the crystal.

**The waves win while numbers are few**, and the picture shows why. The floor is stored as a square, each row pushed half a cell sideways. Of the three lines on which the six arms lie, one runs along a row of the array and one along a column. A part can be bright in one row only, or in one column only, so a single part can draw either line.
The third line runs across rows and columns. It has a different cell in each row, while all the rows of a part are the same, so it takes many parts: as you move the slider, the left crystal gets its last two arms late. A wave has no favorite direction. (More on this in [Decomposing a picture](../a-picture-in-few-numbers/), where a white bar is turned.)

Neither is a good way to store a snowflake: {numbers(30)} numbers are close to the {thousands(side * side)} cells it has. The best one is five letters long, because the text grows the crystal again.
"""

nbHowMade """
The crystal is grown by the model of the post on 0.1, taken apart once in each way, and drawn as a dot for each cell in eight shades:
""" & codeOf("few.nim", "crystal", "off") & codeOf("app.nim", "drawing") & """

The model of the crystal is Clifford A. Reiter's, [*A Local Cellular Model for Snow Crystal Growth*](https://www.patarnott.com/pdf/SnowCrystalGrowth.pdf), 2005. That no other sum of `k` columns times rows comes closer than the first `k` parts is a theorem of Eckart and Young, 1936.
"""

nbText: """
## Linear algebra

All of the standard's linear algebra is here, in plain Nim, on every backend and in a browser. A system of equations:
"""

nbCode:
  let A = asarray([[3.0, 2.0], [1.0, 4.0]])
  let b = asarray([12.0, 14.0])
  echo solve(A, b)
  echo det(A)

nbText: &"""
The names are the standard's:

- **Equations**: `solve`, `inv`, `det`, `slogdet`, `cholesky`. They cut a table in halves until 16 columns are left. What one half changes in the other is then a single matrix product, which is much faster than going through the table once for each column ([Solving a system by halves](../solving-a-system-by-halves/)). Two more are not in the standard. `solveTriangular` is for a table with only zeros on one side of the diagonal, and `choSolve` solves again with a `cholesky` that was already computed.
- **Decompositions**, which take a table apart into simpler ones: `qr`, `svd`, `eigh` and `eig`. `svdvals`, `eigvalsh` and `eigvals` give the values without the vectors, and `pinv` and `matrixRank` are here too ([QR, eigenvalues and singular values](../qr-eigenvalues-and-singular-values/)).
- **Products, diagonals and norms**: `outer`, `cross`, `trace`, `diagonal`, `matrixPower` and the norms. Most need no decomposition; a negative power uses `inv`, and three of the norms of a table use its singular values ([Products, diagonals and norms](../products-diagonals-and-norms/)).

Two models of scikit-learn stand on them, as examples to read and copy: [a PCA and a linear regression](../a-pca-and-a-line/).

We expected to borrow somebody else's fast code for this, as NumPy does. First we asked who needs it, and what it would give. We ran the examples of scikit-learn: of the {thousands(decomposed)} tables they take apart, {large} have more than 200 rows and columns. So Pietro chose to borrow nothing for now, and to accept that large decompositions are slower than NumPy's ([What to borrow for speed](../what-to-borrow-for-speed/)).

### The answer that was wrong

`eig` and `eigvals` once lost eigenvalues, and said nothing. Asked for twenty numbers that should be 1, 2, 3, up to 20, `eigvals` gave eighteen zeros and 105 twice. The table holds very large numbers beside small ones, and the small ones were lost in the rounding. Our own tests let it through, because they allowed an error in proportion to the largest number of the table, and beside that a lost 1 is nothing.
A side quest (a small detour beside the main work, playful or historical) found it, a few hours before the release: [One tiny change, and ten roots fly away](../roots-that-fly/) looks for the roots of an equation, and finds them with `eigvals`. No release had the mistake: both the solver and the check are repaired, and [Eigenvalues that were lost](../eigenvalues-that-were-lost/) tells how.

## Fourier transforms

The fourteen names of the standard's `fft` extension, for any length and along any axes. Two pitches in one signal, and which they are:
"""

nbCode:
  let time = arange(1000) / 1000                      # one second, a thousand numbers
  let turn = 2 * 3.141592653589793 * time
  let sound = sin(50 * turn) + 0.5 * sin(120 * turn)
  let loud = abs(rfft(sound)) > 100
  echo rfftfreq(1000, d = 0.001)[loud]                # in hertz

nbText: &"""
[Fourier transforms](../fourier-transforms/) explains how they work, and [Recognizing a song, the way Shazam does](../name-that-tune/) uses them to recognize a song through noise.

## Less to type

The first lines somebody types were the clumsiest. These all work now:
"""

nbCode:
  let x = asarray([[1.0, 2.0], [3.0, 4.0]], dtFloat32)      # plain brackets, no @
  echo zeros([2, 2], like = x)                              # the dtype and the backend of x
  echo remainder(x, 3)                                      # a number where an array may stand
  echo reshape(x, [-1])

nbText: """
The old spelling with `@` still works. The reasons are in [The first lines a user types](../the-first-lines/) and [A plain number in every function](../a-number-in-every-function/).

## What is faster

How many times NumPy's time an operation takes, on a cloud machine with an Intel processor, one thread, Nim 2. Below 1, narry is faster:

| | 0.1.2 | 0.2 |
|---|---:|---:|
""" & row("a product of two tables, side 400", "product", "matmul(s, r)", 400) &
  row("the same with `float32`", "product", "float32: matmul(f, f)", 400) &
  row("a table times a vector, side 400", "product", "matmul(s, x)", 400) &
  row("the largest of each row of ten", "reductions", "max(t, axis = 1)", 1_000_000) & &"""

Not everything moved. On a million numbers the typical operation (a geometric mean over most of those we time) takes {short(now.typical(1_000_000))} times NumPy's time, and took {short(old.typical(1_000_000))}. The two runs were a day apart on two cloud machines, both with an Intel Xeon but not the same one. So we compare only the ratios with NumPy, which ran beside narry each time.

- **The product of two tables** goes in blocks, and its innermost loop now uses the processor's wide registers, so that one instruction works on several numbers. This is for Intel and AMD ([A product as wide as the processor](../a-product-as-wide-as-the-processor/)). A Mac, Nimony and a browser keep the loop they had.
- **The first build** of a small program with `-d:release` takes 16 seconds where it took 41, on four cores: narry's loops were in one large C file, and now they are in nine, which are compiled at the same time. The CPU backend can also be compiled once, as a library, and linked from Nim or from C: then that first build takes 2 seconds ([What a first build costs](../what-a-first-build-costs/)).
- **In a browser**, `float32` and whole numbers of up to 32 bits no longer fall far behind `float64` in products and sums. A product of two `float32` tables took {behind("js_before")} times as long as one of `float64`, and now takes {behind("js_after")} times ([Short rows](../short-rows/)).

## The new name

**nimarray is now narry**: an *n*, an *array*, and *nary a loop* (*nary* is an old dialect word for *not one*). [From nimarray to narry](../from-nimarray-to-narry/) has the whole story, and the other Narry: for fans of the band One Direction, it is Niall and Harry.

### What to change in a 0.1 program

- **The name**, wherever it is typed: `import narry`, `requires "narry"`, the switches (`-d:narryStop`). An old switch is not an error, it is simply not read any more.
- **A list that does not fit its dtype**: `asarray([1, 300], dtInt8)` now fails, as in NumPy 2, where it gave 1 and 44. For numbers that wrap around, use `astype`.

We ran the 78 examples of the user guide of 0.1.2 on 0.2.0 with only the name changed, and they all work.

## And play

Side quests of these nineteen hours, each explained from scratch:

| | |
|---|---|
| [You cannot hear the shape of a drum](../two-drums-that-sound-the-same/) | two shapes, one set of notes: eigenvalues you can hear |
| [A planet lost, and found with least squares](../a-planet-lost-and-found/) | how Gauss told astronomers where to look |
| [Recognizing a song, the way Shazam does](../name-that-tune/) | a song, much noise, and a guess |
| [One tiny change, and ten roots fly away](../roots-that-fly/) | change one number of an equation by less than a billionth of itself, and watch ten of its twenty roots fly off |
| [How snow crystals grow](../how-snow-crystals-grow/) | four hundred years of asking why six |
| [Growing a snowflake on a Playdate](../a-snowflake-with-a-crank/) | the crystal on a Playdate, a small game console, in black and white |

"""

nbText: &"""
## What it cannot do yet

- **Four names of the standard** (in 0.2.1, one). Three are for sharing an array's memory with another library, and one makes no sense in Nim.
- **Large decompositions quickly.** With 200 columns, `eigh` and `svd` take {slower("eigh(h)")} and {slower("svd(s)")} times as long as in NumPy, and `eig` {slower("eig(s)")} times.
- **Threads**: narry's own backend uses one.
- **Your own function** over a whole array: there is no `vectorize`, as NumPy has, to apply a function you wrote to every item.
- **A GPU, and Python**: both came [with 0.2.1](#0-2-1-a-day-later-python-and-a-gpu).

## In numbers

| | 0.1.2 | 0.2.0 |
|---|---:|---:|
| names of the standard | {before["done"].getInt} | {done} |
| calls compared with NumPy's answer | {before["cases"].getInt.thousands} | {release["cases"].getInt.thousands} |
| posts in the devlog | {before["posts"].getInt} | {release["posts"].getInt} |

In between lie {release["commits"].getInt} changes to `main`. A call is a function with its arguments, and we keep NumPy's answer to each. Of the calls, {release["loose"].getInt.thousands} may be a few roundings away from NumPy, because NumPy's own answer moves from one machine to another or because every number of the answer is a long sum, as in a Fourier transform. The others are the same to the last bit.
Decompositions are not in that count: they have more than one right answer, so they are [judged by what they must satisfy](../when-two-decompositions-are-the-same/).

What it took, in hours and in Pietro's own time, is in [What two releases took](../what-two-releases-took/).

## 0.2.1, a day later: Python and a GPU

The day after 0.2.0, 0.2.1 brought narry to Python, on Linux, macOS and Windows:

```sh
pip install narry
```

```python
import narry as ny

x = ny.asarray([[2.0, 1.0], [1.0, 3.0]])
b = ny.asarray([4.0, 7.0])
print(ny.linalg.solve(x, b))        # [1.0, 2.0]
```

The Python package has every name of the standard, takes arrays from NumPy and gives them back without a copy, and passes scikit-learn's own tests for array libraries other than NumPy ([narry in Python](../../in-python/), and [how it is made](../narry-in-python/)).

For Nim, 0.2.1 has:

- **A GPU as a backend**, for a program that asks, with numbers of 32 bits. A *backend* is the part of narry that holds the numbers and computes with them ([An array in a GPU's memory](../an-array-in-a-gpu/)).
- **Memory shared with other libraries** through DLPack, an agreement that NumPy and PyTorch follow too. That makes 225 names of 226. The last one, `__array_namespace__`, makes no sense in Nim: a Python program uses it to ask an array for its library ([The last names](../the-last-names/)).
- **Ready-made libraries**, for Linux, macOS and Windows: narry's CPU backend already compiled, for a program to link ([how](../../backends/)).
- **Some answers corrected**, in rare cases such as the sign of a NaN: the [changelog](https://github.com/pietroppeter/narry/blob/main/CHANGELOG.md) lists them.

A program written for 0.2.0 needs no change.

## Sources

- The [changelog](https://github.com/pietroppeter/narry/blob/02d7a6b91fd0594e83acca57fa616ad45abd33b1/CHANGELOG.md) of 0.2.0, and the [release](https://github.com/pietroppeter/narry/releases/tag/v0.2.0).
- The speeds: two runs of the [benchmark](../../benchmark/), {old.data["date"].getStr} and {now.data["date"].getStr}, both in the data of the posts.
- Carl Eckart and Gale Young, *The approximation of one matrix by another of lower rank*, Psychometrika 1, 1936: cited for the theorem, not read for this post.
- This repository: the posts linked above.
"""

nbAppScript "data/narry_0_2/app.nim"

nbSave
