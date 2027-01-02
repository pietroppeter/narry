# Changelog

Every release of narry, newest first. A version is `MAJOR.MINOR.PATCH` and its tag is
`vMAJOR.MINOR.PATCH`; how the numbers move is decision 0077 (*Versions and releases*, on the
site's Decisions page).

## Unreleased

## 0.3.3 (2 January 2027)

A small release: narry is written in American spelling, its names too. A program written for 0.3.2 needs an edit only if it names the argument `colours` of `narry/picture`.

**Measured against:** the Array API standard 2025.12 and NumPy 2.5.5. **Compiles on:** Nim 2.4 or later, for C
and for a web page (`nim js`), and Nimony 6.0.0 (29 December 2026).

- **`colors = ...`** is how `picture` and `savePicture` name their list of colors. `colours = ...`, as in 0.3.2, no longer compiles: change the word.
- **New names for three things**: the list from black to white is `grays` (it was `greys`), and the two looks of a drawing are `lkGray` and `lkColor` (they were `lkGrey` and `lkColour`). The old names still work, and Nim 2
  says what to write in their place.
- **The documentation and the messages** are in American spelling too.
- **For Python**, nothing changes.

The known problem of 0.3.1 is still there: the GPU backend does not compile together with narry's ready-made library (`-d:narryLibrary`).

## 0.3.2 (1 January 2027)

A small release: an array can be saved as a picture, and two things that stopped agents new to narry are mended. A program written for 0.3.1 needs no edit.

**Measured against:** the Array API standard 2025.12 and NumPy 2.5.5. **Compiles on:** Nim 2.4 or later, for C
and for a web page (`nim js`), and Nimony 6.0.0 (29 December 2026).

- **An array can be saved as a picture**, a pixel for each number: `import narry/picture`, then `savePicture("waves.png", a)`. A table takes a list of colors, and an array with a
  third axis of length 3 is red, green and blue. `picture(a)` gives the same PNG without a file. It needs no other package.
- **`meshgrid(x, y)` and `meshgrid(x, y, z)` work**, as they are typed in NumPy. The list, `meshgrid([x, y])`, works as before.
- **The installed package has the README**, and `narry.nim` starts with links to the user guide and to what a coding agent reads.
- **For Python**, nothing changes.

The known problem of 0.3.1 is still there: the GPU backend does not compile together with narry's ready-made library (`-d:narryLibrary`).

## 0.3.1 (31 December 2026)

A small release: a tidier drawing, a faster Arraymancer backend, and a new Nimony. A program written for 0.3.0 needs no edit.

**Measured against:** the Array API standard 2025.12 and NumPy 2.5.5. **Compiles on:** Nim 2.4 or later, for C
and for a web page (`nim js`), and Nimony 6.0.0 (29 December 2026).

- **The Arraymancer backend is faster**, with the same answers: arrays are no longer copied between it and the CPU backend, a row beside a table takes a faster loop, and
  with `-d:openmp` a few numbers no longer start every thread. Fourteen programs took on average 1.6 times NumPy's time on one core, and now take 1.3 (the post *Is Arraymancer slower than NumPy?*).
- **`drawBeside` puts arrays and signs on one middle line**, with the same space on both sides of a sign, and no longer cuts the name of the axis over an array of one column.
- **Nimony 6.0.0**, its first stable release, in place of commit `fe50052`. The library needed no change for it. A program can now be built with `nimony n`, which
  needs no C compiler: it builds in less time, and usually takes about twice as long to run as with `nimony c -d:release`; a product of large tables takes 30 times as long or more.
- **For Python**, nothing changes but the words that say how to add the GPU: `uv add "narry[gpu]"`.

**A known problem**, older than this release: a program cannot use the GPU backend together with narry's ready-made library (`-d:narryLibrary`). It stops while it compiles. Leave the switch out, and the CPU's loops are compiled from the source.

## 0.3.0 (28 December 2026)

The complete library, for Nim and for Python. A program written for 0.2.1 needs no edit, unless it brings numbers over from a GPU in a
web page, which was an experiment there: `arrive` is now `fetch`.

**Measured against:** the Array API standard 2025.12 and NumPy 2.5.5. **Compiles on:** Nim 2.4 or later, for C
and for a web page (`nim js`), and Nimony at commit `fe50052` (26 December 2026).

### For Nim

- **`vectorize(f, x, y)`**: a function of your own that takes numbers, over whole arrays, as fast as a loop (decision 0132; the user guide).
- **In a web page, `await fetch(y)`** brings the numbers of an array over from the GPU while the page goes on (`narry/pages`, no longer an experiment; decision 0125).
- `full(5, 0.5)` makes a row, as `zeros(5)` does: one number in place of a shape.
- A program can open WebGPU's library while it runs in place of linking it (`-d:narryWgpuLater`, `gpuLibrary(path)`; the page *Switches*).

### For Python

- **Arrays on a GPU**: `pip install "narry[gpu]"`, then `ny.asarray(x, device="gpu")`, on a Mac, on Linux and on Windows (the page *narry in Python*; decision 0131). scikit-learn's array API tests
  pass there, but the 15 that ask for numbers of 64 bits and, on a Mac, two that stop in the last digits of 32.
- **narry in a web page**: the package is built for Pyodide too, the Python that PyScript runs, so a page asks for it with `"packages": ["narry"]` (the post *narry in PyScript*).
- **`ny.vectorize(f)(x, y)`**, at Python's speed, and **`ny.bincount`**, with NumPy's name and answers.

### For coding agents

- **A guide for agents that write programs with narry** (the page *For agents using narry*, which is also a skill an agent installs): how to work, what stops a program, and how to port one from NumPy.

### What is faster

The faster loops give the same answers as before, to the last bit. How narry stands beside NumPy, on each processor and in each browser, is in the post *How fast is narry?*.

- **The product of two tables is two to three times as fast on Nimony**, as on Nim 2, and up to 1.6 times on a Mac; twice for thin tables there.
- **`max` and `min` of `float32` are two to three times as fast** on long rows, and those of `float64` a little faster.
- **The arithmetic of `float32` is written as `float32`**, not as `float64` rounded at the end: about eight times fewer instructions with an older C compiler on a processor that has no `float64`, such as a Playdate's.

### Checked in more places

- **narry's tests pass in Chrome, Firefox and Safari**, and run there on every change.
- Before the release, the package was installed on five systems (Linux and macOS, each on two processors, and Windows), and the examples of the user guide ran on each.

### Corrected

- Seeds and the ends of `randint` have their full size where an `int` has 32 bits, in a browser: `randint` with a dtype takes its ends as `int64`, and `randomState` takes a list of `uint32`.

### What is not done

- Names and syntax can still change before 1.0, which comes at the end of the first months.
- On a GPU, numbers have 32 bits, and what has no kernel there is done by the processor.

## 0.2.1 (27 December 2026)

narry for Python, and arrays on a GPU for who asks. A program written for 0.2.0 needs no edit; a few answers in the corners are
corrected, and the last section says which.

**Measured against:** the Array API standard 2025.12 and NumPy 2.5.5. **Compiles on:** Nim 2.4 or later, for C
and for a web page (`nim js`), and Nimony at commit `fe50052` (26 December 2026).

### For Python

- **`pip install narry`**, for Linux, macOS and Windows and any Python from 3.10 on (the page *narry in Python*; decision 0128, proposed): every name of the Array API standard, `linalg` and `fft`
  included, and arrays shared with NumPy without a copy. scikit-learn's own array API tests pass on it, on five systems.
- **In Python, what narry has beyond the standard**: `ny.random.RandomState`, `ny.draw` and an array that shows itself in a notebook, `ny.linalg.solve_triangular` and `cho_solve`, `ny.ix_`,
  `ny.strides` and `ny.shares_memory`.

### For Nim

- **A GPU as a backend**, for a program that asks for it (`import narry/backends/gpu`, built with `tools/gpu.sh`; the page *Backends*; decision 0121): arrays in the GPU's memory, through WebGPU, on a Mac and on Linux, with Nim 2 and
  with Nimony. Numbers of 32 bits only. It pays on large arrays that stay there (the post *An array in a GPU's memory*). A formula such as
  `mean((x - y) ^ 2)` is joined into as few kernels as possible, with the same bits (decision 0122). A matrix product is made in blocks (decision 0123), and `to` between it and the CPU backend goes straight.
- **`gpuStrict(true)`** makes an operation that the GPU backend has no kernel for fail, with its name, where it is otherwise done by the processor without a word (decision 0121, accepted).
- **The same backend in a web page**, on the GPU of the reader (decision 0125, proposed; the post *A GPU in a page*): an experiment. How a program asks for it there is not settled, and will change.
- **Ready-made libraries in every release**, for Linux, macOS and Windows: `libnarry-<version>-<system>.tar.gz`, to link with `-d:narryLibrary` (the page *Backends*). An installed narry can build
  the library too, with `narry/buildlibrary.nim`.
- **narry works on Windows**: its tests pass there, from source and with the library.
- **DLPack** (`import narry/dlpack`, for programs in C): `toDlpack` hands an array to another library, and `fromDlpack` takes one, with no number copied; `dlpackDevice` says where the numbers are.
  They were the last three names of the standard still missing: 225 of its 226 are in, and the last makes no sense in Nim (the post *The last names*).
- **`NoAnswerError`, for numbers that have no answer**: a table with no inverse, or not positive. It is an `ArrayError` too, so programs that catch that one go on as they are (decision 0126). A triangle with a zero on its diagonal raises it too, in `solveTriangular` and `choSolve`.
- **`pinv` and `matrixRank` take a tolerance for each table of a stack**: `rtol` can be an array.
- **The backend that records (`bkTape`) can be written to**: `w -= step`, `a[0] = 1`, `a[@[2, 0]] = x`, and a write into a part of an array, which the array sees. A part that was read before a
  write sees it too, where it failed before. It also keeps the numbers of every array the program holds, so a loop that carries arrays computes each round once.
- **A backend can have fewer dtypes** (decision 0115), as a GPU does: it names them in one constant. What a program makes there without naming a dtype is `float32` or `int32`, and a dtype it names fails when
  the backend lacks it, with the ones it has. Nothing changes on the backends of the library.

### Corrected

- **The examples keep the dtype of their data**: a logistic regression or an optimizer given `float32` computes and answers in `float32`, where it turned everything into `float64`.
- **`signbit` and `copysign` read the sign of a NaN**, as NumPy does, except in JavaScript, which does not show it. A NaN counted as positive before.
- **`tanh` and `tan` of a complex number with a zero and an infinity or a NaN, and `acosh` of `0 + NaN j`**, keep the half of the answer that is known, as the standard asks. The zero in `tanh(∞ + 2j)` has the sign of the 2 (decision 0127).
- **An answer is never written over memory that was borrowed.** `f(x) + 1` could reuse the numbers of an array that C had lent through `narry_borrow`.
- **An operation that fails gives back all its memory on Nim 2.** One that a backend refused, such as `n ^ -1` with whole numbers, kept 32 bytes each time.
- **`acosh` of a number below -1 is NaN with every C library.** On Alpine Linux, whose C library is musl, it was a number.

## 0.2.0 (26 December 2026)

A new name, and nearly the whole standard: linear algebra and Fourier transforms are in. A program written for 0.1 changes the name
where it is typed, and little else: the two sections after this one say what.

**Measured against:** the Array API standard 2025.12 and NumPy 2.5.5. **Compiles on:** Nim 2.4 or later, for C
and for a web page (`nim js`), and Nimony at commit `fe50052` (26 December 2026).

### The new name

**nimarray is now called narry** (decision 0113; the post *From nimarray to narry*). In a program, `nimarray` becomes `narry` wherever it is
written: `import narry`, `import narry/draw`, the switches (`-d:narryStop`, `-d:narryBackends`), the module `narry_backends`. An old switch is
not read any more, and nothing says so. In a `.nimble` file, `requires "narry"`. Releases up to 0.1.2 are nimarray's.

### What a 0.1 program may have to change

- **`asarray` refuses a number the dtype cannot hold**, as NumPy 2 does: `asarray(@[1, 300], dtInt8)` was 1 and 44, and now it fails. For numbers that wrap around, use `astype`.

### What is new

- **222 of the 226 names of the standard**, where 0.1 had 185. Three of the others share memory with another library (DLPack), and one makes no sense in Nim.
- **All of linear algebra**, on every backend: `qr`, `eigh`, `eigvalsh`, `eig`, `eigvals`, `svd`, `svdvals`, `cholesky`, `pinv`, `matrixRank`, `solve`, `inv`, `det`, `slogdet`,
  `diagonal`, `trace`, `outer`, `cross`, `matrixPower`, `vectorNorm` and `matrixNorm`. They take real and complex tables, and stacks of them. The parts have the standard's names, capitals
  included: `svd(x).U`, `.S`, `.Vh`, `qr(x).Q`, `.R` (decision 0097). All of it is plain Nim, and borrows no library (the posts *Solving a system by halves* and *Eigenvalues that were lost*).
- **`solveTriangular(L, b)` and `choSolve(L, b)`**, which the standard does not have (decision 0111): a system whose table is a triangle, and one whose table's `cholesky` was kept. With 200 equations and one
  right side they take about a tenth and a sixth of the time of `solve`. They read the lower half unless `upper = true`.
- **A diagonal is a view that can be written**: `diagonal(A) += 0.1` changes `A`, where NumPy's is read-only (decision 0095).
- **The Fourier transforms**: all fourteen names of the standard's `fft` extension, for any length, along any axes, on every backend (decision 0103; the post *Fourier transforms*).
- **A list is written in plain brackets**: `asarray([[1.0, 2.0], [3.0, 4.0]])`, `zeros([2, 3])`, `reshape(a, [2, -1])`, `sum(a, axis = [0, 1])`,
  `rng.randn([2, 3])` (decision 0094). A seq works as before.
- **`like = x`** makes a new array with the dtype and the backend of `x`: `asarray`, `zeros`, `ones`, `empty`, `full`, `arange`, `linspace`, `eye`.
- **A backend may follow the data**, without a dtype before it: `asarray([1.0, 2.0], bkTape)`, `zeros(3, backend(x))`.
- **`asarray` converts a list to the dtype it is asked for**: `asarray(@[1, 2], dtFloat32)` failed, with a message about 0 floats.
- **A plain number in every function of two arrays** that the standard allows one: `remainder(x, 360)`, `add(1, x)`, `greater(x, 0.5)`, `logicalAnd(mask, true)`, `searchsorted(marks, 20)`,
  and any mix of bounds in `clip` (`clip(x, max = 2.5)`, `clip(x, 1, 2.5)`). An operator and its function accept the same things (the post *A plain number in every function*).
- **The CPU backend as a static library**, for a program that asks: `nim r tools/library.nim` in a checkout builds it, and `-d:narryLibrary=<the file>` links it, on Nim and on
  Nimony. C programs can use it too, with `narry.h`, also on memory that they already have (the page *Backends*; decision 0087).
- **Nimony moves** from `c50870a` to `fe50052`. The library needed no change for it. Two seqs of complex numbers can be compared there.

### What is faster

The faster products give the same answers as before, to the last bit.

- **A product of two tables of floats takes a third of the time**, on Nim 2 with gcc or clang, on a processor of Intel's or AMD's: the product goes in blocks, with a
  kernel as wide as the processor's registers, chosen when the program runs (decision 0096; the post *A product as wide as the processor*). `-d:narryPlainProduct` builds a
  program without it. JavaScript, Nimony and a Mac keep the loop they had.
- **A table times a vector is up to twelve times faster**, and a table times a few columns about twice: the products a fit asks for. A tall table on its
  side times a vector, `X.T ∙ g`, is level with NumPy's on one thread, and a fit of scikit-learn's on narry takes about half the time. In a browser
  the same products of `float64` take about half the time (the post *A table times a vector*).
- **The largest and the smallest of each short row** (`max(z, axis = 1)` with fewer than 32 numbers in a row) take a third of the time on C at ten numbers, and a ninth at two. In a browser `float32` and
  whole numbers no longer fall behind `float64`: a product of two `float32` tables takes an eighth of the time, a sum of an `int32` array a twentieth (the post *Short rows*).
- **A first release build in a third of the time.** The loops of the CPU backend are in nine files in place of one, which the C compiler takes several
  at a time (the post *What a first build costs*).
- **In a browser, `eigh` and `svd` take a third less time or better**, and `eig`, `eigvals`, `eigvalsh` and `svdvals` about a fifth less (the post *Whole numbers in a browser*).
- **In a browser, reading an array out and picking with a mask copy less**, complex arrays included.

### What is missing

- Speed in places: narry works on one thread, and large decompositions, a matrix product on a Mac and one on Nimony are slower than NumPy's.
- A way to apply your own function of one number to a whole array.
- Arrays on a GPU, and a Python package.

## 0.1.2 (25 December 2026)

A second backend that computes, for a program that asks for it. Nothing that a program types has changed, and no answer
has: a program written for 0.1.0 needs no edit.

**Measured against:** the Array API standard 2025.12 and NumPy 2.5.5. **Compiles on:** Nim 2.4 or later, for C
and for a web page (`nim js`), and Nimony at commit `c50870a` (25 December 2026).

- **Arraymancer as a backend**, for a program that has it: arrays whose numbers are Arraymancer's tensors, shared without a copy
  in both directions, and its matrix product (`import nimarray/backends/arraymancer`; the page *Backends*; decision 0084). Nim 2 on C only.
  nimarray itself still depends on nothing.
- **What it is fast at is the matrix product, on Intel and AMD.** At side 400, on an Intel machine and one thread, it is about 3 times faster than the CPU
  backend for `float64` and 1.5 times for `float32`. On other processors, such as Apple's, Arraymancer has no fast code for it, and the backend uses nimarray's own
  product. Most other functions are even or slower (the post *Arraymancer as a backend*).
- **Loops up to 26 times faster**, for the same answers to the last bit. On a million items, on a cloud machine with Nim 2: `round` 20 times, the matrix product of `float32` 26 times (side 400), `repeat` 9 times,
  `conj` and `copysign` 9 to 10 times, `ones` and `full` 7 times, a sum of `float32` 7 times, `any`, `all` and `countNonzero` 4 to 6 times, `arange` and `linspace` 4 times. The typical operation there
  takes 1.5 times NumPy's time, where it took 1.8 (the post *The slow loops, one reason each*).

## 0.1.1 (25 December 2026)

A faster matrix product in a web page, and a fresh Nimony. Nothing that a program types has changed, and no answer
has: a program written for 0.1.0 needs no edit.

**Measured against:** the Array API standard 2025.12 and NumPy 2.5.5. **Compiles on:** Nim 2.4 or later, for C
and for a web page (`nim js`), and Nimony at commit `c50870a` (25 December 2026).

- **The matrix product of `float64` arrays in JavaScript is three to ten times faster**, by the shapes (measured in Node). The browser's engine had stopped
  writing its innermost operation into the loop and called it each time; Nim now writes it there (the post *Where a fit
  spends its time*).
- **Nimony moves** from `26f2211` to `c50870a`. The library needed no change for it. From now on the commit is refreshed with every
  release (decision 0081).

## 0.1.0 (25 December 2026)

The first version: an array for Nim to try, and to argue about. It is an experiment, and names and syntax
can still change. The user guide on the site is where to start.

**Measured against:** the Array API standard 2025.12 and NumPy 2.5.5. **Compiles on:** Nim 2.4 or later, for C
and for a web page (`nim js`), and Nimony at commit `26f2211`.

### What is here

- **One array type**, `Array`, whose element type (bool, integers, floats, complex numbers) and backend are values.
- **185 of the 226 names of the standard**: creation, elementwise functions, broadcasting, reductions, sorting,
  sets, searching, shapes, the matrix product, casts and the limits of a dtype.
- **Operators and brackets**, as Nim writes them: `a[1 .. ^1, _]`, masks, lists of positions, writes in place. Views copy nothing.
- **`randomState`**: NumPy's random numbers, the same from the same seed.
- **`import nimarray/draw`**: an array as an SVG picture or as text, with its memory if you ask.
- **One loop for a whole formula**, on Nimony, experimental: a module that says `oneLoop()` gets one loop with no temporary
  arrays for each long formula, and the same answers to the last bit (`import nimarray/oneloop`; decision 0062).
- **Backends from outside**: a program can add its own when it is built.

### What is missing

- Linear algebra beyond products, and Fourier transforms.
- Speed: plain Nim on one thread, in most cases slower than NumPy on large arrays.
- A second backend that computes: beside the CPU one there is only a small one that records.
