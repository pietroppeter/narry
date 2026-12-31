## devlog: 25 Dec 2026 AT research.15 | What a backend brings | scikit-learn and SciPy can compute on arrays that are not NumPy's. What that has changed so far, who has switched, and why the same swap makes a fit slower with narry.
## kind: research
import std/[json, math, strformat, strutils]
import nimib
import ../blocks

nbInit
nb.usePost()

let here = docsDir / "devlog" / "data" / "what_a_backend_brings"
proc data(name: string): JsonNode = parseFile(here / name)
let
  counts = data("counts.json")
  scipy = counts["scipy"]
  cuml = counts["cuml"]
  one = data("on_a_processor_1.json")
  four = data("on_a_processor_4.json")
  path = data("same_path_cpu.json")["fits"][2]
  pathMancer = data("same_path_arraymancer.json")["fits"][2]
  thin = data("thin_cpu.json")["products"]
  thinMancer = data("thin_arraymancer.json")["products"]
doAssert path["rows"].getInt == 100_000 and one["welch_answers_with"].getStr == "numpy"

proc f(n: JsonNode; key: string): float = n[key].getFloat
proc n(node: JsonNode; key: string): string = insertSep($node[key].getInt, ',')
proc ms(x: float): string =
  if x >= 10: insertSep($int(round(x)), ',') else: formatFloat(x, ffDecimal, 1)
proc ratio(x: float): string =
  if x >= 9.95: $int(round(x)) & "×" else: formatFloat(x, ffDecimal, 1) & "×"
proc inside(fit: JsonNode; name: string): float =
  for e in fit["inside"]:
    if e["name"].getStr == name: return e.f("ms")
let product = inside(path, "matmul")
let small = data("same_path_cpu.json")["fits"][0]
proc spent(fit: JsonNode): float =
  for e in fit["inside"]: result += e.f("ms")

nbText: &"""
narry is an array library for Nim. In [narry for Python](../narry-for-python/) scikit-learn trained a model on narry's arrays in place of NumPy's, with no change to scikit-learn. After that Pietro, narry's author, asked: how have the different backends changed SciPy and scikit-learn, are there benchmarks, and has anyone switched? The "we" who answer are the coding agents that build narry with him.

A *backend* here is what does the computing under a program. To answer, we read what others have published, and timed two swaps ourselves on one processor: PyTorch's arrays in place of NumPy's, and narry's in place of NumPy's. The gains on a GPU below are other people's measurements,
each with its link; the times in *The same machine, another array* and *Why narry's fit is slower* are ours.

## What we found

- **A GPU is what makes the swap pay.** Published gains for scikit-learn's own code on another library's arrays go from about 10 to about 45 times, for work on large tables made of linear algebra.
- **On the same processor a swap brings little, and can cost.** We gave the same six functions PyTorch's arrays in place of NumPy's: on one thread, two were about twice as fast, and the others even or slower.
- **We found no organisation that says in public that it runs scikit-learn or SciPy on another array.** In March 2026 scikit-learn still listed "get real world user feedback" among what it wants before the support stops being experimental.
- **Those who did switch replaced the library**, with one built on a GPU array: biologists, a synchrotron, two banks.
- **narry's fit is slow mostly because of one product**, a tall table turned on its side (transposed) times a vector, {ratio(thin[1].f("narry_ms") / thin[1].f("numpy_ms"))} NumPy's time. The fit is the training of a logistic regression. narry can also hand its work to Arraymancer, another array library for Nim, but that does not help here: narry keeps this product for its own loop.

## Three ways to change what computes
"""

nbMermaid("""
flowchart TD
  U["Your program"] --> S["scikit-learn, SciPy"]
  U -->|3. another library| G["cuML, rapids-singlecell"]
  S --> N["NumPy's array"]
  S -->|2. another array| T["PyTorch, CuPy, JAX, narry"]
  N -->|1. another BLAS| B["OpenBLAS, MKL, Accelerate"]
""", "**Where the change is made.** The lower it is, the less a user has to do. This post is mostly about the second way, which is where narry stands.")

nbText: &"""
**1. Under the array.** NumPy hands its matrix products to a library called a BLAS, and there are several. It is the oldest backend swap, and most people make it without knowing. A group of biologists and statisticians
[measured it](https://pmc.ncbi.nlm.nih.gov/articles/PMC12636554/) in 2025: an exact singular value decomposition was 20 times faster in scikit-learn than in R as installed, though both call the same routine. R came with the plain
BLAS. With an optimised one, the same R code became 15 times faster.

**2. Another array.** The program hands scikit-learn a PyTorch tensor, and scikit-learn asks that array for its own functions, by the names of the [Array API standard](../the-array-api-standard/). It is
experimental and off until one asks.

**3. Another library.** The program calls something else, written for a GPU, with scikit-learn's or SciPy's names. NVIDIA's cuML is such a library for scikit-learn. It takes and gives back the arrays of CuPy, which have NumPy's functions and live on a GPU. The algorithms are its own code for the GPU.

## What the second way has brought

The last column says how many times faster the work was than with NumPy's arrays, on a GPU unless the line says otherwise.

| Measured by | What | Gain over NumPy |
|---|---|--:|
| [The standard's authors](https://proceedings.scipy.org/articles/gerudo-f2bc6f59-001), 2023 | `LinearDiscriminantAnalysis`, fit, 400,000 × 300, RTX 2080 | 45× PyTorch, 8× CuPy |
| The same | The same, PyTorch **on the processor** | 1.9× |
| The same | Welch's method, 50 million samples, code written for each library | 52× CuPy, 52× PyTorch |
| [scikit-learn 1.8](https://scikit-learn.org/1.8/auto_examples/release_highlights/plot_release_highlights_1_8_0.html) | `RidgeCV` in a pipeline, Colab's GPU beside **one core** | 10× |
| [Probabl](https://probabl.substack.com/p/scikit-learn-acceleration-with-gpus) | Splines, `Nystroem` and `Ridge`, Colab's GPU | 15× |
| [scikit-learn 1.10](https://scikit-learn.org/dev/auto_examples/release_highlights/plot_release_highlights_1_10_0.html) | `Ridge`, PyTorch on a GPU | up to 12× |

These were all measured by people who build the thing, on examples they chose, so read them as what is possible.

Two lines deserve a second look.

**Welch's method** estimates how strong each frequency of a signal is. The same paper wrote it twice. With only the standard's functions, it was 12 to 25 times slower on every library but NumPy than the version with
strides, which reads overlapping pieces of the signal without copying them. The standard has no strides. And the 52 times never reached users: in SciPy {counts["scipy_version"].getStr} `welch` is marked for NumPy only. We gave it a PyTorch tensor and got a NumPy array back.

**The PyTorch on a processor** gained 1.9 times. That is our case, since narry computes on a processor too, so we looked closer.

### How far the support goes

- **scikit-learn:** 25 estimators of about 200 are in its [list](https://scikit-learn.org/dev/modules/array_api.html), some with only one of their solvers.
- **SciPy:** of {n(scipy, "functions")} public functions, {n(scipy, "torch")} say they take a PyTorch tensor, and {n(scipy, "torch on a GPU")} of those say they take it on a GPU. {n(scipy, "say nothing")} say nothing either way.

What does not move is mostly compiled code. scikit-learn's trees and SciPy's older solvers read NumPy's memory from C or Cython, and an array on a GPU has no such memory to read.

## The same machine, another array

No GPU here: four cores of an Intel server. The same functions of scikit-learn {one["sklearn"].getStr} and SciPy, once with NumPy's arrays and once with PyTorch's, on a table of 100,000 rows and 100 columns.
A number above 1 means that PyTorch was faster.
"""

block:
  var t = "| | NumPy, one thread | PyTorch gains, one thread | Four threads |\n|---|--:|--:|--:|\n"
  for i, r in one["results"].getElems:
    let q = four["results"][i]
    doAssert q["name"] == r["name"]
    t.add &"""| {r["name"].getStr} | {ms(r.f("numpy_ms"))} ms | {ratio(r.f("numpy_ms") / r.f("torch_ms"))} | {ratio(q.f("numpy_ms") / q.f("torch_ms"))} |""" & "\n"
  nbText t

nbText: &"""
The two that gain on one thread, `Ridge` and `LinearDiscriminantAnalysis`, spend their time in a singular value decomposition. PyTorch brings Intel's MKL for it, and NumPy and SciPy come with OpenBLAS, so
this is most likely the first way again, with an array on top. We did not try NumPy with MKL, which would tell. The rest is mostly matrix products (PCA adds the eigenvectors of a small table), a Fourier transform and plain loops over numbers, and one good loop on a processor is about as fast as another. With four threads PyTorch gains more, because it also shares its plain loops
among the cores and NumPy does not.

The machine is shared and the times on four threads move from run to run, so small differences there mean nothing.

## Why narry's fit is slower

In [narry for Python](../narry-for-python/) a logistic regression took 2 to 3 times as long as with NumPy, with Arraymancer too. We looked for the reason with narry 0.1.2, on 100,000 rows of 20.

**Not the path.** For NumPy's arrays scikit-learn uses a loss of its own in compiled code, and every other array gets one written with the standard's functions. That looked like the answer. It is not: we sent
NumPy's arrays down the second path too, and they took {ms(path.f("numpy_same_path_ms"))} ms, beside {ms(path.f("numpy_compiled_ms"))} on the first path, with the compiled loss.

**Not the calls from Python.** The fit makes some four hundred calls from Python into narry. Their cost does not grow with the number of rows. With a thousand rows a fit makes even more calls, and takes {ms(small.f("narry_ms"))} ms in all, of which {ms(small.f("narry_ms") - spent(small))} are outside narry's functions: the calls themselves, and scikit-learn's own Python. So the calls matter there, and can be only a few of the {ms(path.f("narry_ms"))} ms here.

**One product.** Each step of the fit multiplies the table by the coefficients (`X @ w`), and the table turned on its side by the errors (`X.T @ g`). The two together are {ms(product)} of the fit's {ms(path.f("narry_ms"))} ms. (Of the other {ms(path.f("narry_ms") - product)}, {ms(spent(path) - product)} go to narry's other functions, such as `log1p` and `where`, and the rest to the calls and to scikit-learn.) The first product is close to NumPy's time. The second is not:

| 100,000 × 20 | NumPy | narry | With Arraymancer |
|---|--:|--:|--:|
| `X @ w` | {ms(thin[0].f("numpy_ms"))} ms | {ms(thin[0].f("narry_ms"))} ms | {ms(thinMancer[0].f("narry_ms"))} ms |
| `X.T @ g` | {ms(thin[1].f("numpy_ms"))} ms | {ms(thin[1].f("narry_ms"))} ms | {ms(thinMancer[1].f("narry_ms"))} ms |
| The whole fit | {ms(path.f("numpy_compiled_ms"))} ms | {ms(path.f("narry_ms"))} ms | {ms(pathMancer.f("narry_ms"))} ms |

The numbers of `X.T` lie in memory in the order of `X`, so our loop, which goes along a row of `X.T`, jumps twenty numbers at each step (`rowsMultiplied` in `kernels.nim`). A processor fetches neighbouring numbers from memory together, so a loop that jumps wastes most of what is fetched. NumPy hands the product to its BLAS, which most likely goes through
them in the order they lie. Rewriting our loop, the step named below, will tell how much of the difference that is.

Arraymancer is fast at multiplying two large tables. It first copies both, a piece at a time, into the order in which its loop reads them. That pays when each copied number is then used for many columns. A vector is a single column, so the copy costs more than it saves, and the backend that connects narry to Arraymancer gives such a product to narry's own loop. That is why it does not speed up the fit.
"""

nbNote("""
**A loop to fix, not a limit of the interface.** The step *A table on its side, times a vector* is on the [roadmap](../../roadmap/). No planned step covered it: the one for a faster matrix product, *A matrix product as wide as the processor*, leaves thin tables as they are.
""", nkNim, "What we do about it")

nbText: &"""
## Who switched

### Biology: rapids-singlecell

Biologists read which genes are active in each of a million cells, and [scanpy](https://scanpy.readthedocs.io) is the usual Python tool, on NumPy, SciPy and scikit-learn. [rapids-singlecell](https://arxiv.org/abs/2603.02402) offers
almost the same functions on CuPy and cuML. It comes from the Helmholtz Center in Munich together with NVIDIA, and four of its authors work at NVIDIA.

| Measured by | On 1.3 million cells | Result |
|---|---|---|
| Its authors | The usual analysis, against scanpy on 32 cores | 52 minutes became less than half a minute |
| [An independent group](https://pmc.ncbi.nlm.nih.gov/articles/PMC12636554/), an older version and an older GPU | The step called PCA, against the best on a processor | 15× |
| The same | The whole analysis | about 20 minutes, against 2.5 to 3 hours for two R tools |

Both are preprints. Between 120 times and 15 lie the version, the machine, the steps counted and who chose the comparison. The authors say themselves that below about 50,000 cells a processor is as fast or faster.

### A synchrotron: TomocuPy

At the Advanced Photon Source, in Argonne near Chicago, a picture in three dimensions is computed from thousands of X-ray images. [TomocuPy](https://arxiv.org/abs/2209.08450) does with CuPy what TomoPy does on a processor, 20 to 30 times faster. The array is only a
part of it: the authors also read, send and compute at the same time, and use numbers of 16 bits.

### Companies

NVIDIA's [page](https://rapids.ai/) names a few. **Capital One** trains its models for credit analysis "100x" faster with cuDF (NVIDIA's tables on a GPU) and cuML, **bunq** its fraud detection by as much, and **TGen**, a genomics institute, went from 10 hours to three
minutes with rapids-singlecell. These are one-line claims on the page of the company that sells the GPU, with no word on what they were compared with.

### And without changing the program

`cuml.accel` runs an ordinary scikit-learn program on a GPU, and gives back to scikit-learn what it cannot do. Its [benchmarks](https://github.com/rapidsai/cuml/blob/main/docs/source/cuml-accel/benchmarks.rst) are the most
honest of the vendors' that we read, because the slow cases are in: the median training is **5.8 times** faster. We counted the rows of its tables: of {n(cuml["all"], "timed")} timings, {n(cuml["all"], "over_10")} are at least 10 times faster and {n(cuml["all"], "slower")} are slower than on the processor, most
of them predictions that were short to begin with. Its front page says "50x Faster Scikit-learn".

Intel has the same idea for its processors, `scikit-learn-intelex`: it too runs an ordinary scikit-learn program with other code underneath. [Anaconda and Intel](https://www.anaconda.com/blog/scikit-learn-speed-up-with-intel-and-anaconda) measured 27 times faster training on average, on a laptop, in 2021. `cuml.accel` and Intel's package are both the third way, another library, so their gains say nothing about another array under scikit-learn's own code.
"""

nbNote("""
**Not found is not the same as nobody.** We searched the web, the projects' own pages and their repositories. A company that hands PyTorch tensors to scikit-learn has little reason to announce it.
""", nkWarning, "What a search can say")

nbNote("""
**Should phase 5, *More than one real backend*, aim at a GPU?** Its two candidates, Arraymancer and a lazy CPU backend (one that waits, and computes a whole formula at once), compute on the same processor as our own, where a swap brings the least. A GPU array is where every large gain above comes from, and it would test the interface
between narry and its backends hardest: a program cannot read the numbers of a GPU one at a time without losing the speed. We would keep the order of the phases on the roadmap (linear algebra, phase 4, comes first), and open phase 5 with a small trial of one GPU array. It needs a machine with a GPU, which we do not have here.

**Pietro's answer** (26 December 2026): a GPU focus might make sense, since a lot of work on backends was expected anyway, and there is a lot to learn about GPUs first. He asked for a research step before any trial: what people use to
time this kind of work, whether they buy machines or rent them, and which places rent one. It is the step *A GPU for narry: what it is, and how to get one* on the [roadmap](../../roadmap/).
""", nkQuestion, "For Pietro")

nbText: """
## What this changes for narry

- **A new step**, *A table on its side, times a vector*, in phase 4 beside the faster matrix product. A fit with scikit-learn needs it more than anything else we measured.
- **What to borrow has more evidence.** On a processor, what another backend adds is a faster singular value decomposition, about twice as fast on one thread and most likely MKL's. The step *What to borrow for linear algebra, and how* asks whether narry should use somebody else's code for it.
- **Arraymancer is worth it for large products**, and a program made of fits should not expect more from it today.
- **The standard has a cost where it has no strides** (the distances in memory from one number to the next, with which one array can be read as overlapping pieces), as Welch's method shows. narry has them, but a program that keeps to the standard's names cannot ask for them.
- **What we can say about scikit-learn on narry** is that the interface works. Speed is not the reason to try it yet.

## Sources

- Meurer and others, [Python Array API Standard](https://proceedings.scipy.org/articles/gerudo-f2bc6f59-001), SciPy 2023. The times are for an i9-9900K and an RTX 2080.
- Lucy Liu, [Update on array API adoption in scikit-learn](https://github.com/scikit-learn/blog/blob/main/_posts/2026-03-05-update-array-api.md), 5 March 2026: the state of the work, what is hard, and what comes before it stops being experimental.
- Olivier Grisel, [Accelerating scikit-learn with GPUs and the Array API standard](https://probabl.substack.com/p/scikit-learn-acceleration-with-gpus), Probabl.
- scikit-learn: the release highlights of [1.8](https://scikit-learn.org/1.8/auto_examples/release_highlights/plot_release_highlights_1_8_0.html) and [1.10](https://scikit-learn.org/dev/auto_examples/release_highlights/plot_release_highlights_1_10_0.html), and [its list](https://scikit-learn.org/dev/modules/array_api.html).
- SciPy 1.18.1: the table it keeps of what each function accepts, read here from the installed package.
- Dicks and others, [GPU-accelerated single-cell analysis at scale with rapids-singlecell](https://arxiv.org/abs/2603.02402), 2026, a preprint.
- Billato and others, [Benchmarking large-scale single-cell RNA-seq analysis](https://pmc.ncbi.nlm.nih.gov/articles/PMC12636554/), a preprint.
- Nikitin, [TomocuPy](https://arxiv.org/abs/2209.08450), and in the Journal of Synchrotron Radiation, 2023.
- NVIDIA: [rapids.ai](https://rapids.ai/), read on 25 December 2026, and cuML's benchmarks at commit e02c052. The customers' own pages were not read.
- Our times are the best of several runs on a shared machine: read the ratios. The scripts are below. PyTorch is 2.16.0 for processors.
"""

nbSave
