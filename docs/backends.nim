## Backends, docs/backends/index.html: the backends there are, what each can do, and how a
## program adds its own (decision 0037). Kept up to date: the tables are read from the library
## and from src/narry/concepts.nim when the page is built, and the example is the backend
## the tests run with (tests/outside/).
import std/[os, strutils, strformat]
import nimib
import tabelline, tabelline/nimib
import blocks
import narry

let root = docsDir.parentDir
let conceptsSource = readFile(root / "src" / "narry" / "concepts.nim")
let tallySource = readFile(root / "tests" / "outside" / "tally.nim")
let listSource = readFile(root / "tests" / "outside" / "narry_backends.nim")

type ConceptRow = object
  name, requests: string

proc conceptRows(): seq[ConceptRow] =
  ## Each concept of concepts.nim with the names of its requirements, read from the source.
  for line in conceptsSource.splitLines:
    let s = line.strip
    if s.endsWith("* = concept"):
      result.add ConceptRow(name: s.split('*')[0])
    elif s.startsWith("proc ") and result.len > 0 and line.startsWith("    "):
      let name = "`" & s[5 ..< s.find('(')] & "`"
      if name notin result[^1].requests:
        result[^1].requests.add (if result[^1].requests.len > 0: ", " else: "") & name
  for r in result.mitems:
    if r.name == "Arranged": r.requests.add ", `join`"

const conceptOf = [capElementwise: "Elementwise", capIndexed: "Indexed", capViews: "Viewed", capShaped: "Shaped",
                   capReduced: "Reduced", capArranged: "Arranged", capMultiplied: "Multiplied", capMasked: "Masked",
                   capReused: "Reused"]
let concepts = conceptRows()
doAssert concepts.len == 10, "concepts.nim has " & $concepts.len & " concepts: this page names 10"

nbInit
nb.doc.filename = docsDir / "backends" / "index.html"
nb.usePage(section = "Backends", title = "Backends · narry", homeHref = "../",
           description = "The backends of narry, what each can do, and how a program adds its own when it is built.")

nbTitle "", "Backends", """
An array says what it holds, its dtype, and where its numbers live, its backend. Both are
values. This page lists the backends, says what a backend has to be able to do, and shows how
a program adds one of its own.
"""

nbToc

# the type below is what the macro writes: this stops the page when the macro writes another
doAssert "Array* = ref object\\n    case bk: Backend" in readFile(root / "src" / "narry" / "compat" / "backendsbody.nim")

nbText: """
## One type for every array

Every array of narry has the type `Array`, whatever it holds and wherever its numbers live. This is its
definition, in a program that adds no backend of its own:

```nim
type
  Backend* = enum
    bkCpu, bkTape

  Array* = ref object
    case bk: Backend
    of bkCpu: cpu: CpuArray
    of bkTape: tape: TapeArray
```

An object with a `case` inside is what Nim calls a variant: which fields it has depends on a value it carries. Here
the value is the backend, `bk`, and the one other field is that backend's own array, which keeps the numbers, the dtype and
the shape. A program never reads these fields: it asks `backend(a)`, `dtype(a)` and `shape(a)`.

### Why one type

The type could have said more, and each time there was a choice, with a price:

- **The dtype is a value.** The other way is `Array[float]`, as Arraymancer's `Tensor[float]`. But a program that opens a
  file learns what is in it only when it runs, and the standard treats a dtype as a value too. The price: an array
  with the wrong dtype is noticed when the program runs, not when it compiles, and a type of your own cannot be what an array
  holds ([decision 0011](../decisions/#0011-the-element-type-of-an-array-is-a-value-its-dtype-not-a-part-of-its-type)).
- **The backend is a value.** The first plan was to write every function for any type that has the right operations (in Nim, a generic function over a
  *concept*), so the backend would have been in the type of every array. The compiler then makes a copy of each
  function for each backend. Burn, a library for Rust, was built that way and changed: it reports
  rebuilds up to 15 times faster since. The price: two arrays on two backends in one call fail when the program runs
  ([decision 0015](../decisions/#0015-the-backend-is-chosen-at-run-time-from-a-closed-set-reached-directly)).
- **The concepts stayed, inside the library.** They check that a backend has everything it says it has
  ([decision 0018](../decisions/#0018-one-array-type-over-a-closed-set-of-backends-the-concepts-check-the-backends)).
- **The list of backends is fixed when a program is built.** A list that grows while the program runs needs a table of
  functions, and a slower call for each operation. With a fixed list, a `case` is enough
  ([decision 0037](../decisions/#0037-the-set-of-backends-is-closed-when-a-program-is-built-not-when-narry-is-written)).
- **An `Array` is a reference.** At first it was a plain object, and in JavaScript Nim copied its shape and
  strides each time a function returned it. As a reference, adding two arrays of four numbers went from 4.7 to 1.6
  microseconds there. The price: an `Array` that was never given a value is `nil`, and using it stops the program
  ([decision 0023](../decisions/#0023-an-array-is-a-reference)).

The whole discussion, with the code and the measurements, is in three posts:
[How other languages do arrays](../devlog/how-other-languages-do-arrays/#burn-a-backend-trait-and-what-happened-to-it) has Burn's story,
[One array, two backends](../devlog/one-array-two-backends/) built the type and timed the other ways, and
[An open set of backends](../devlog/an-open-set-of-backends/) let a program add its own.
[Tensors and arrays in Nim](../devlog/tensors-and-arrays-in-nim/#should-the-element-type-be-in-the-type) has what
Arraymancer's author came to think of the dtype in the type.
"""

nbText: &"""
## The backends there are

The library has {ord(high(Backend)) + 1} of its own. A function that makes an array takes the backend as
its last argument, and `bkCpu` is the default; every other function works on the backend of
the array it is given.
"""

nbCode:
  let a = asarray([1.0, 2.0, 3.0])   # on bkCpu
  let b = asarray([1.0, 2.0, 3.0], dtFloat64, bkTape)
  echo backend(a + a), " ", backend(b + b)
  echo b + b
  # two backends in one call fail: move one
  echo fails(a + b), " ", a + to(b, bkCpu)

block:
  type Row = object
    backend, what: string
  var rows: seq[Row]
  for bk in Backend:
    var lacks = ""
    for c in Capability:
      if not has(bk, c): lacks.add (if lacks.len > 0: ", " else: "") & "`" & conceptOf[c] & "`"
    rows.add Row(backend: "`" & $bk & "`",
                 what: (if bk == bkCpu: "The reference implementation: it computes, on the CPU, when it is asked."
                        elif bk == bkTape: "A toy that records each request, with the dtype and the shape of its answer, and computes when the numbers are read. It is how a backend that sends work elsewhere looks from the library."
                        else: "Added by this build.") &
                       "<br>*What it cannot do:* " & (if lacks.len == 0: "nothing" else: lacks))
  let t = tabella(rows):
    colsLabel {"backend": "backend", "what": "what it is"}
    fmtMarkdown "backend"
    fmtMarkdown "what"
    colsWidth {"backend": "5em"}
    optCssTheme()
  nbTable t

nbText: """
`has(backend, capability)` answers before a call that would fail:
"""

nbCode:
  echo has(bkCpu, capIndexed)
  echo has(bkTape, capIndexed)
  # the tape has no memory of its own to describe: no strides
  echo has(bkTape, capViews), " ", fails(strides(b))
  # but it records a write, and the array and all its parts are what the write made of them
  let c = copy(b)
  let last = c[1 .. 2]
  c[c > 2.0] = 0
  echo c, " ", last

nbText: &"""
## What a backend has to do

A backend is a module with one type, its own array, and a few procedures on it: the
requests. The library groups the requests in {concepts.len} concepts, and a backend says which it
satisfies. `Stored` is the one every backend has. Every function of the standard is written
once, in the library, with these requests: a backend does not write `mean` or `stack`.
"""

block:
  let t = tabella(concepts):
    colsLabel {"name": "concept", "requests": "the requests it asks for"}
    fmtMarkdown "requests"
    colsWidth {"name": "7.5em"}
    optCssTheme()
  nbTable t

nbNote("""
The concepts are in `src/narry/concepts.nim`, each with the whole signature of its
requests. A backend that says it has a capability and lacks one of its requests does not
compile, on Nim and on Nimony. Neither compiler names the request that is missing, so test
a new backend one concept at a time (`tests/test_backends.nim` shows how).
""", nkNim, "Checked when the program is compiled")

nbText: """
## Adding your own

A program adds a backend when it is built. Three things: the backend's module, a module
that lists it, and a switch.

**1. The backend's module.** Everything follows from the backend's name. For a backend named
`tally`:

| The library looks for | which is |
| --- | --- |
| `TallyArray` | the backend's own array type |
| `emptyTallyArray()` | an array with no item, to load values into |
| `tallyCapabilities` | a set of `Capability`: the concepts it says it satisfies |
| `tallyDTypes` | only if it lacks some dtypes: the set of the ones it has |
| `tallyToCpu(a)`, `tallyFromCpu(c)` | only if it has a quick way to and from a `CpuArray`: `to` uses the two, both or neither, and otherwise goes through `values` and `load` |
| the requests | the procedures of those concepts, on `TallyArray` |

The module imports the library's modules it needs (`narry/dtypes`, `narry/values`,
`narry/concepts` and so on), and never `narry` itself, which is compiled after it. It
may compute with the CPU backend (`narry/backends/cpu`), as the tape does. The one the
tests of narry run with is `tally`: it computes with the CPU backend and keeps, with each
array, the tally of the requests that made it. It has every dtype, so it has no `tallyDTypes`.
"""

nbFold "tests/outside/tally.nim, whole":
  nbText: "```nim\n" & tallySource.strip & "\n```"

nbText: """
**2. A module that lists it.** The program has a module named `narry_backends` on its path.
It imports and exports the module of each backend:
"""

nbText: "```nim\n" & listSource.strip & "\n```"

nbText: """
**3. The switch.** The program is built with the names, with commas between them:

```sh
nim c -d:narryBackends=tally myprogram.nim
```

The backend is then one of the backends: `bkTally` is in the enum `Backend`, after the
library's own, and every function of the library works on its arrays.

```nim
import narry
import tally

let t = asarray([1.0, 2.0, 3.0], dtFloat64, bkTally)
echo mean(t * 2)                         # 4.0
echo own(mean(t * 2), TallyArray).asked  # what only this backend knows
```

`own(a, TallyArray)` is the array as its backend keeps it, and `asarray(own)` is the way
back. It fails on an array of another backend.
"""

nbText: """
### A backend that lacks some dtypes

Most GPUs have no `float64`, and through WebGPU no number of 64 bits at all. A backend says which dtypes it has in one constant, a set of `DType`:

```nim
const halfDTypes* = {dtBool, dtInt32, dtUint32, dtFloat32}
```

Without the constant it has all of them. With it, narry does the rest ([decision 0115](../decisions/#0115-a-backend-without-64-bits-makes-float32-when-no-dtype-is-asked-for)):

- Where nobody named a dtype, the backend's own is used: `zeros(3, backend = bkHalf)` is `float32`, `arange(3, backend = bkHalf)` is `int32`, and so are the positions `argsort` answers.
- A dtype that the program names is never changed. `zeros(3, dtFloat64, bkHalf)` fails: *the backend half has no float64. It holds bool, int32, uint32, float32*.
- `arrayNamespaceInfo().dtypes(backend)` and `defaultDtypes(backend)` say it to a program.
- An array of `float64` does not move there by itself: `to(astype(a, dtFloat32), bkHalf)`.

The backend must keep its word: an answer it computes has one of its dtypes, also where the CPU backend answers with 64 bits, as for a count. The one the tests run with is `half`,
the CPU backend with those four dtypes.
"""

nbNote("""
- The list is closed when the program is compiled. A backend cannot be added while the
  program runs, or just by importing a package: the build names it.
- Two packages that each bring a backend are both named by the program that uses them.
- A backend's name is letters only, and starts with a small letter.
- On Nimony the module `narry_backends` and the switch work the same way.
""", nkWarning, "What it does not do")

nbText: """
## How a backend is reached

Directly. When the library is compiled, a macro writes, for each request, a procedure with one
branch per backend of the list, the program's own included. A call on an array goes to its
backend through that branch: there is no table of functions and no indirect call, for the
library's backends and for the others alike. The post
[An open set of backends](../devlog/an-open-set-of-backends/) shows the macro and what a call
costs before and after, and [decision 0037](../decisions/) is the choice.

## The CPU backend as a library

The loops of the CPU backend are most of what a first build compiles. They can be compiled once, into a static library with a C
interface, and linked into every program after that. There are two ways to have the file, `libnarry.a`:

- **Download it.** From version 0.2.1 on, [each release](https://github.com/pietroppeter/narry/releases) has one for each system, `libnarry-<version>-<system>.tar.gz`, with `narry.h`
  beside it: Linux and macOS on Intel's processors and on ARM, Windows on Intel's. Take the one of the narry you have installed.
- **Build it**, in a quarter of a minute, with the narry that nimble installed or in a checkout:

```sh
nim r "$(nimble path narry)/narry/buildlibrary.nim"      # writes libnarry.a and narry.h in this folder
nim r tools/library.nim                                  # in a checkout: writes them in build/
```

Then a program names the file, on the command line or once for all in its `config.nims`:

```sh
nim c -r -d:narryLibrary=$PWD/libnarry.a myprogram.nim
```

Nothing in the program changes, and the same file serves Nim 2 and Nimony. When to use it:

- **While you write a program**, if first builds are what you wait for: the post [What a first build costs](../devlog/what-a-first-build-costs/) has the times.
- **Not for the program you ship**, by default. From source, the answers come a little sooner on small arrays, since a call into the library
  costs more than a call inside the program. On large arrays the difference is mostly in how memory is asked for.
- **From C**, or from any language that calls C: `narry.h` says what each function does, who gives what back, and what is promised about change. An
  array can stand on memory that you already have, without a copy. `tests/library/client.c` uses all of it.

[Decision 0087](../decisions/) has the choices behind the interface, and [decision 0129](../decisions/) why a program builds from source when it names no library. Each release's files are
tested on their own system before they are attached, with a C program and with narry's own tests, and on Linux the same file serves Alpine too (the post [The library, ready made](../devlog/the-library-ready-made/)).


## Arraymancer's tensors, as a backend

[Arraymancer](https://github.com/mratsim/Arraymancer) is the tensor library Nim users know. For a program that has it, narry has a
backend whose arrays *are* its tensors: `src/narry/backends/arraymancer.nim`, on Nim 2 for C. The library does not import it
and does not depend on Arraymancer ([decision 0084](../decisions/)).

It is added as any other. The module that lists it is two lines:

```nim
import narry/backends/arraymancer
export arraymancer
```

The program is built with `-d:narryBackends=arraymancer` and a few flags for the C compiler, which are in `tools/arraymancer.sh`:
Arraymancer keeps them in a file that a program using it does not read. In a checkout of narry the script does all of it:

```sh
sh tools/arraymancer.sh c -d:danger -d:openmp myprogram.nim
```

An array and a tensor share their numbers, in both directions:

```nim
import narry
import narry/backends/arraymancer
import arraymancer/tensor

var t = [[1.0, 2.0], [3.0, 4.0]].toTensor()
let a = asarray(fromTensor(t))                    # a narry array on the tensor's numbers
a[0, 0] = 10.0
echo t[0, 0]                                      # 10.0
let u = asTensor(own(a.T, ArraymancerArray), float64)   # and a tensor on the array's
```

What to know before choosing it:

- Arraymancer does the operations that go number by number, and the products of tables. For the rest, such as sums, sorting and systems of equations, the backend calls narry's own code, on the tensors' memory.
- So choose it for programs that multiply tables, or that work number by number on large arrays with several cores. With arrays of a few numbers `bkCpu` is faster. Arraymancer used without narry
  can do more, because a program can then write one loop for a whole formula, and because its product of tables then uses OpenBLAS. The backend could use OpenBLAS too: we chose Arraymancer's slower product in Nim,
  so that there is nothing else to install (the post [Is Arraymancer slower than NumPy?](../devlog/is-arraymancer-slower-than-numpy/)).
- `-d:avx512` adds Arraymancer's fastest matrix product. Give it only for a program that stays on processors with AVX-512: on another it stops with an illegal instruction.
- On an Intel or AMD processor its matrix product is faster than `bkCpu`'s: about 3 times for `float64` and 1.5 times for `float32`, at side 400 on one thread. `-d:openmp` spreads it over
  the cores. The page [Benchmark](../benchmark/) has the times.
- On another processor, such as Apple's, Arraymancer has no fast code for the product, and the backend uses narry's own. Apple's C compiler has no OpenMP either.
- `-d:openmp` needs `-d:danger`: with Nim's checks on, the C that Arraymancer gives does not compile.
- A tensor has at most 6 axes. `-d:LASER_MAXRANK=8` allows more.
- It does not run on Nimony or in a browser, because Arraymancer does not.

## A GPU, as a backend

`src/narry/backends/gpu.nim` keeps its arrays in the memory of the machine's GPU and computes there, on Nim 2 and on Nimony, for C. It goes through WebGPU: the same program
uses Metal on a Mac and Vulkan on Linux. The library does not import it ([decision 0121](../decisions/#0121-a-gpu-is-a-backend-that-a-program-asks-for-and-only-reading-waits)). The module that lists it:

```nim
import narry/backends/gpu
export gpu
```

In a checkout of narry a script fetches wgpu-native, the C library of WebGPU, and gives the flags. On a Linux with no GPU, Mesa plays one with the processor (`apt install mesa-vulkan-drivers`):

```sh
sh tools/gpu.sh c -d:danger -r myprogram.nim
```

```nim
import narry
from narry/backends/gpu import gpuName, gpuCounts

echo gpuName()
let x = linspace(0.0, 1.0, 10_000_000, backend = bkGpu)
let y = sqrt(mean(sin(x) ^ 2))      # written down: nothing waits
echo y                              # reading a number computes the formula, and waits
echo gpuCounts()                    # kernels, lists, waits, and what the processor had to answer
```

What to know before choosing it:

- **It has numbers of 32 bits only**: `bool`, `int32`, `uint32` and `float32`. A program that names no dtype gets those; one that names `float64` fails ([decision 0115](../decisions/#0115-a-backend-without-64-bits-makes-float32-when-no-dtype-is-asked-for)).
- **It pays on large arrays whose numbers stay there.** Moving numbers in and out costs more than most operations; the post [An array in a GPU's memory](../devlog/an-array-in-a-gpu/) has the size where each one wins.
- **A formula becomes one kernel** when it goes item by item, with the sum at its end, and gives the same bits as one operation after the other ([decision 0122](../decisions/#0122-on-a-gpu-a-formula-is-one-kernel-with-the-bits-of-its-steps); the post [One kernel for a whole formula](../devlog/one-kernel-for-a-whole-formula/)). `gpuTogether(1)` turns it off.
- Item by item operations, sums, the largest and the smallest, the matrix product, `concat`, every view and every write are done by the GPU. `sort`, `argsort`, `take`, `argmax`, `cumulativeSum` and a few more
  go back to the processor, and `gpuCounts().byProcessor` counts them. After `gpuStrict(true)` each of them fails instead and says which it was, so that you find the slow line.
- The matrix product is made in blocks, and a long one with a small answer in pieces ([decision 0123](../decisions/#0123-on-a-gpu-a-product-is-made-in-blocks-and-a-long-one-in-pieces); the post [A matrix product in blocks](../devlog/a-product-in-blocks/)). `gpuPlainProducts(true)` gives each number of the answer a worker of its own again.
- A program that looks at a number after every step waits after every step. The logistic regression of `examples/` keeps its rows on the GPU and its optimiser on `bkCpu`, and waits once for each step (the post [A model that learns on a GPU](../devlog/a-model-that-learns-on-a-gpu/)).
- A long sum, or a long product, may differ from NumPy's in its last digit, because the GPU adds in another order.
- Windows is written for (DirectX), and only its functions were tried there.

### The same backend in a web page

A program compiled with `nim js` gets the same `bkGpu`, on the GPU of whoever reads the page, with no library to fetch
([decision 0125](../decisions/#0125-in-a-page-the-gpu-is-the-same-backend-and-numbers-come-at-once-or-later)). A page asks for the GPU once, and may let the numbers come while it goes on:

```nim
import narry, narry/pages

proc main() {.async.} =
  await gpuReady()                  # fails when the browser has no GPU
  let y = exp(-(linspace(-3.0, 3.0, 1_000_000, backend = bkGpu) ^ 2))
  await fetch(y)                    # without it the next line stops the page until the numbers are there
  echo y

discard main()
```

- A browser may take the GPU back. Reading an array that was on it then fails; `await gpuReady()` asks again, and the arrays are made again.
- In a long loop, pause now and then with `fetch`: only then does the browser find the arrays that nobody uses, and their memory.
- The post [A GPU in a page](../devlog/a-gpu-in-a-page/) has it running, and what it costs.

## A library of JavaScript, as a backend

The side quest [numpy-ts as a backend for narry](../devlog/a-backend-in-webassembly/) wraps
[numpy-ts](https://github.com/dupontcyborg/numpy-ts) for programs built with `nim js`. Its file is in the post's data
folder and not in the package: it is an example of a backend whose numbers do not live in Nim's memory, and
of one that gives narry's own loops what the library behind it answers differently from NumPy.

## Checking a backend

A backend is in when it passes the conformance test: every case NumPy answered, computed on
that backend through the one array type, with the same bits. The tests of this repository
run on every backend of the build, so the same commands check a new one:

```sh
nim r --path:tests/outside -d:narryBackends=tally,half tests/all.nim
nim js -d:nodejs --path:tests/outside -d:narryBackends=tally,half -r tests/all.nim
NIMONY_FLAGS="--path:$PWD/tests/outside -d:narryBackends=tally,half" sh tools/nimonytest.sh
```

A case that needs a capability or a dtype the backend lacks is counted apart, not failed. The
[coverage map](../coverage/) says which functions have cases.
"""

nbSave
