## devlog: 27 Dec 2026 11:15 build.37 | Arrays on a GPU, from Python | One word moves an array to the graphics card, and scikit-learn follows it there. How a package of one megabyte gets to a GPU, and what a number of 64 bits means on a chip that has none.
## kind: build
import std/[json, os, strformat, strutils]
import nimib
import ../blocks

nbInit
nb.usePost()
nb.builtWith("python/suites/gpu.sh", "scikit-learn's tests, with every array on the GPU.")
nb.builtWith("python/tests/test_gpu.py", "Our own tests of the GPU from Python.")
nb.builtWith("src/narry/backends/gpu/device.nim", "How the backend finds WebGPU's library: linked, or opened later.")

let here = docsDir / "devlog" / "data" / "arrays_on_a_gpu_from_python"
let mac = parseFile(here / "mac.json")
let checks = parseFile(here / "checks.json")
proc ms(where, what: string): string =
  let t = mac["ms"][where][what].getFloat
  if t >= 10: wholeNumber(t) else: t.formatFloat(ffDecimal, if t >= 1: 1 elif t >= 0.01: 2 else: 3)
var rows: seq[string]
for (what, name) in {"small": "Add 1 to ten numbers, and sum them", "formula": "The mean of `exp(-a) * (a - 0.5) ** 2`, 4 million numbers",
                     "columns": "The sum of the squares of each column, 100,000 by 100", "product": "A product of two tables, 1,500 by 1,500",
                     "logistic": "`LogisticRegression().fit`, 100,000 rows by 100", "pca": "`PCA(5).fit`, the same table"}:
  rows.add &"| {name} | " & ms("numpy", what) & " | " & ms("cpu", what) & " | " & ms("gpu", what) & " |"
let timed = rows.join("\n")
proc times(slow, fast, what: string): string = (mac["ms"][slow][what].getFloat / mac["ms"][fast][what].getFloat).formatFloat(ffDecimal, 1)

nbText: &"""
A *GPU*, the chip that draws a computer's screen, is also good at doing one small thing to millions of numbers. narry, an array library for Nim, has had [arrays that live in a GPU's memory](../an-array-in-a-gpu/) since yesterday. This step brings them to Python. It is the second of two steps that bring there what is useful in narry (one thing is still to come), as [Pietro asked](../../decisions/#0130-the-python-package-has-everything-in-narry-that-is-useful-from-python), who leads the project. The first was [More of narry in Python](../more-of-narry-in-python/).

## In short

```python
import narry as ny
x = ny.asarray(table, dtype=ny.float32, device="gpu")
```

- **It is an extra**, a part that is installed only when asked for: `pip install "narry[gpu]"`, from version 0.3.0 on. Who does not ask for it gets the same small package as before.
- **scikit-learn follows**: a model that is given arrays on the GPU learns there. {checks["passed"].getInt} of its {checks["passed"].getInt + checks["wide"].getInt + checks["last"].getInt} tests of array libraries pass on a Mac's GPU.
- **Numbers have 32 bits there**, and what that means for a program that says `int64` needed [a decision](../../decisions/#0131-from-python-a-whole-number-on-a-gpu-has-32-bits-and-float64-is-an-error), which Pietro accepted on the same day.
- **It pays on large products and long formulas**. On small arrays it costs, and a regression on 100,000 rows learns faster on the processor.

## How a small package gets to a GPU

A program does not talk to a graphics card by itself. Between them stands a library: narry uses *WebGPU*, the way browsers do it, through [wgpu-native](https://github.com/gfx-rs/wgpu-native), which speaks to every maker's card. narry writes the small programs that the GPU runs, its *kernels*, and hands them to that library. A formula such as `exp(-a) * (a - 0.5) ** 2` [becomes one kernel](../one-kernel-for-a-whole-formula/), which runs when somebody needs the numbers. That library is several times as large as narry for Python. If it were inside, everybody would download it, and few would use it.

A Python package may name *extras*: other packages to install only if asked. And somebody already puts wgpu-native on PyPI, for Linux, macOS and Windows: the package [wgpu](https://pypi.org/project/wgpu/), whose version 0.33 carries the very version our backend is written for. So the extra is one line, and we build nothing.
"""

nbMermaid("""flowchart TD
  P["your program"] --> N["narry: arrays, and the text of each kernel"]
  N -->|"device='cpu'"| C["the processor"]
  N -->|"device='gpu', opened the first time"| W["wgpu-native, from the package wgpu"]
  W --> G["Metal, Vulkan or DirectX, then the GPU"]""", "Who calls whom. The large part, wgpu-native, is there only if somebody installed it, and is opened only when the first array asks for the GPU.")

nbText: """
One thing had to change in Nim. A compiled program normally *links* a library: it says at its birth which ones it needs, and does not start when one is missing. narry must start without. So the package is built with a new switch, `-d:narryWgpuLater`: it keeps an empty list of the functions it will want from wgpu-native, and fills it when the first array goes to the GPU, from the file it finds in the package `wgpu`. If there is no such package, or no GPU, the array is not made, and the error says which of the two it was. A Nim program can use the switch too.

The backend itself, the part of narry that keeps arrays on the GPU and computes there, is compiled into every package. It made the one for Linux a tenth larger, from 1.0 to 1.1 megabytes.

## What `int64` means where there is none

WebGPU's chips count in 32 bits. A whole number there goes up to 2,147,483,647, and a fraction has about seven digits, where Python and NumPy have 64 bits for both by default.

In Nim, narry says that [asking a device for a dtype it lacks is an error](../../decisions/#0115-a-backend-without-64-bits-makes-float32-when-no-dtype-is-asked-for). We began with that rule in Python too, ran scikit-learn's tests, and 502 of 770 failed, nearly all on the same thing: `dtype=ny.int64`. Nobody there needs large numbers. They count labels and rows, and `int64` is simply the word for *whole number*.

So whole numbers and fractions now go separate ways:

| A program writes, with `device="gpu"` | It gets | Why |
|---|---|---|
| `ny.zeros(3)` | `float32` | it did not say |
| `ny.zeros(3, dtype=ny.int64)` | `int32` | labels and counts fit |
| `ny.asarray([2**40]).to_device("gpu")` | `OverflowError` | this one does not fit |
| `ny.zeros(3, dtype=ny.float64)` | `ValueError` | digits would be lost without a word |
| `ny.zeros(3, dtype=ny.float32)` | `float32` | it said so |

A whole number that fits loses nothing in 32 bits. Most fractions lose digits, so there the program has to say it. A sum of whole numbers can still pass two billion on the GPU, and then it wraps around, as it does in Nim. PyTorch, on a Mac, [refuses `float64` too](https://docs.pytorch.org/docs/main/notes/mps.html). JAX turns [everything into 32 bits](https://docs.jax.dev/en/latest/101/default_dtypes.html), fractions included, with a warning when a program named a dtype of 64 bits.
"""

nbNote("""
Should `int64` on a GPU mean `int32`, as above, or be an error like `float64`? With the error a program always gets the dtype it named, and scikit-learn mostly does not work there. We propose the first, in [decision 0131](../../decisions/#0131-from-python-a-whole-number-on-a-gpu-has-32-bits-and-float64-is-an-error).

**Pietro's answer**, 27 December 2026: yes, `int32`. It is built that way, and the decision is accepted.
""", nkQuestion, "Asked, and answered")

nbText: &"""
## scikit-learn on the GPU

scikit-learn does not know narry. It asks an array which functions go with it, and calls those: that is what the [Array API standard](https://data-apis.org/array-api/latest/) is for. So nothing in this program is about a GPU but one word (`X` is a NumPy table, and `y` has a label for each row):

```python
import narry as ny, sklearn
from sklearn.linear_model import LogisticRegression

sklearn.set_config(array_api_dispatch=True)     # and SCIPY_ARRAY_API=1 in the environment
Xg = ny.asarray(X, dtype=ny.float32, device="gpu")
yg = ny.asarray(y, dtype=ny.float32, device="gpu")
model = LogisticRegression().fit(Xg, yg)
model.coef_.device                              # 'gpu'
```

We ran its own tests with every array on the GPU of a Mac at GitHub. {checks["passed"].getInt} pass, and {checks["linux"].getInt} on Linux. {checks["wide"].getInt} stop because they need a dtype that our GPU backend does not have: 12 in functions that make a table on the processor and hand it back as `float64` (`confusion_matrix`, and the scores that start from it), 3 because they want complex numbers. For the 12, scikit-learn does look for a device without `float64`, but by name: it asks whether the device is called `mps`, PyTorch's word for a Mac's GPU, and only then makes the table in `float32`. That is now a line in our [upstream debt](../../upstream/#scikit-learn), the list of what could be changed in other projects.

The last {checks["last"].getInt}, on the Mac only, stop for another reason. An optimizer walks downhill until the slope is nearly flat. With seven digits there comes a point where a step changes the loss by less than its last digit, and the optimizer cannot tell whether it went down. It gives up with a warning, which the test takes as a failure. The last digits of a GPU are [a little different from a processor's](../../decisions/#0121-a-gpu-is-a-backend-that-a-program-asks-for-and-only-reading-waits), so it happens on one machine and not on another. A comment in that test says that it is very sensitive there.

One function was missing for a good many tests, and it is not in the standard: `bincount`, which counts how many times each whole number comes. scikit-learn carries the numbers to NumPy and back unless the library has one, and what came back was `float64`, which is what NumPy's gives when each number has a weight. narry's package has it now, with NumPy's name and answers.

## What it costs, and when it pays

On GitHub's Mac, {mac["cores"].getInt} cores and a virtual GPU, the middle of five runs in milliseconds, so less is better (of fifty runs for the ten numbers, and of three for the two models of scikit-learn). The program is `time.py`, at the end of the page. A run on the GPU ends when a number of the answer is back in Python. All are `float32`.

| | NumPy | narry | narry on the GPU |
|---|---:|---:|---:|
{timed}

**A product of two large tables is what a GPU is for**: {times("cpu", "gpu", "product")} times as fast as narry on the processor, and a little faster than NumPy, whose products on a Mac go to Apple's own library and a part of the chip made for them. narry's own [fast product](../a-product-as-wide-as-the-processor/) was for Intel's and AMD's processors that day, so on this Mac the plain loops did the work. A formula over 4 million numbers gains less: {ms("gpu", "formula")} ms, where narry on the processor takes {ms("cpu", "formula")} and NumPy {ms("numpy", "formula")}. A sum of ten numbers takes {ms("gpu", "small")} ms, because the program sends the work, waits, and gets one number back, and that wait costs the same for ten numbers as for a million.

**The regression learns more slowly on the GPU**, {times("gpu", "cpu", "logistic")} times as slowly as on the processor. The reason is that wait. The optimizer is SciPy's, and it works on the processor: at each of its {mac["ms"]["gpu"]["steps"].getInt} steps it asks for the loss and the slopes, hands back new coefficients, and the numbers travel each time. We counted 98 trips in one fit. Between two trips there is a table times a vector, 10 million products, too little to pay for them. In Nim, [our own logistic regression](../a-model-that-learns-on-a-gpu/) is slower on the GPU for small tables too, and its post shows from which size the GPU wins: with two classes and 32 columns, somewhere between a hundred thousand rows and a million.

So the GPU is worth asking for when each step is heavy: products of tables, or long formulas over millions of numbers. For a model like this one, on a table like this one, the processor is the better place.
"""

nbNote(&"""
- Our tests of the GPU, and scikit-learn's {checks["passed"].getInt + checks["wide"].getInt + checks["last"].getInt}, on two of GitHub's machines: a Mac, and a Linux machine that has no GPU, where the processor plays one. They run on every pull request from now on.
- Without `wgpu`, or without a GPU, the error says so. The first is tested where the packages for the other systems are built.
- The regression predicts the same part of the rows right with NumPy, with narry on the processor and with narry on the GPU: {checks["score"].getStr}.
- Our 17 tests of the GPU pass on GitHub's Windows machine too, which has no GPU either: there Windows does a GPU's work on the processor. The backend had never been tried on Windows. scikit-learn's tests were not run on the GPU there.
- Not checked: a card of NVIDIA's or AMD's, and a Mac with an Intel processor.
""", nkDone, "What was checked, and what was not")

nbText: """
## What this changes for narry

- The Python package now has everything on [the list that Pietro approved](../../decisions/#0130-the-python-package-has-everything-in-narry-that-is-useful-from-python) of what is useful from Python but one: your own function over a whole array, which comes with its own step, for Nim and Python together.
- The page [narry in Python](../../in-python/#arrays-on-a-gpu) has a section on the GPU.
- Every call from Python that takes a dtype now asks the device what it has.
- The version of the package `wgpu` and that of the backend move together. A test fails when they do not.

## Sources

- The package [wgpu](https://pypi.org/project/wgpu/) (wgpu-py), and [wgpu-native](https://github.com/gfx-rs/wgpu-native).
- PyTorch on [a Mac's GPU](https://docs.pytorch.org/docs/main/notes/mps.html), and JAX on [default dtypes](https://docs.jax.dev/en/latest/101/default_dtypes.html).
- scikit-learn on [the array API](https://scikit-learn.org/stable/modules/array_api.html), and [`_array_api.py`](https://github.com/scikit-learn/scikit-learn/blob/1.10.0/sklearn/utils/_array_api.py) and [`_classification.py`](https://github.com/scikit-learn/scikit-learn/blob/1.10.0/sklearn/metrics/_classification.py) of version 1.10.0.
"""
nbSave
