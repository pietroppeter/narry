## devlog: 25 Dec 2026 AW build.18 | The first lines a user types | Plain brackets for every list, a new array made like another one, and nothing of ours to include. Seven awkward lines, how others write them, and what each became.
## kind: build
import std/[json, strformat, strutils]
import nimib
import narry
import ../blocks

nbInit
nb.usePost()
nb.builtWith("tests/test_first_lines.nim", "Every line of this post and more, on Nim, Nimony and JavaScript.")
nb.builtWith("docs/decisions/0094-the-first-lines.md", "The proposed record.")

const here = docsDir / "devlog" / "data" / "the_first_lines"
let calls = parseFile(here / "calls.json")["libraries"]
proc count(library, which: string; besides: openArray[string] = []): int =
  ## Calls of a kind, for every maker but these.
  for maker, n in calls[library][which]:
    if maker notin besides: result += n.getInt
proc placed(library: string; besides: openArray[string] = []): int = count(library, "both", besides) + count(library, "device", besides)
const plain = ["asarray", "arange"]

nbNote("""
- **A list is written in plain brackets everywhere**: `asarray([1.0, 2.0])`, `reshape(a, [2, 2])`, `sum(a, axis = [0, 1])`. Before, each wanted an `@`.
- **`like = x` makes a new array to use with `x`**, with its dtype and on its backend: `zeros(3, like = x)`, `asarray(0.5, like = x)`.
- **A backend can follow the data**: `asarray([1.0, 2.0], bkTape)`.
- **A program for Nimony, the new Nim compiler, needs no `include` of a file of ours.** It never had to: our examples did it, and looked as if everybody must.
- **Two lines stay as they are, on purpose**: a function of the user's that wants an array does not take a plain number, and narry has nothing like Python's `None` for an array argument that is left out.
- **We found a fault on the way, and corrected it**: `asarray(@[1, 2], dtFloat32)` failed.
- Programs written for version 0.1 compile as they are. Of the eight calls we timed, none became a tenth slower: the most is `zeros`, 209 ns instead of 193.
""", nkDone, "What we found")

nbText: """
narry is an array library for Nim that follows the Array API standard, the list of functions that Python's array libraries share, and gives NumPy's answers. The programs we wrote with it, a piece of SciPy and a logistic regression, left a [list of six awkward lines](../milestone-four/), and [the plan for linear algebra](../the-plan-for-linear-algebra/) added a seventh. They are
the lines of a first program, so everybody meets them. They are cheap to change now, while few programs exist. This changes what a user types, so
the decision waits for Pietro, narry's author. This post gives him what he needs to decide: each line before, after, and what others do. The code is Nim, unless it says Python. Where a result stands under a program, it was computed when the page was built.

## All seven, before and after

| | Before | After |
|---|---|---|
| 1 | `asarray(@[1.0, 2.0])` | `asarray([1.0, 2.0])` |
| 2 | `reshape(a, @[2, 2])` | `reshape(a, [2, 2])` |
| 3 | `asarray(@[1.0], dtFloat64, bkTape)` | `asarray([1.0], bkTape)` |
| 4 | `zeros(@[k], dtype(x), backend(x))` | `zeros(k, like = x)` |
| 5 | `f(x, asarray(0.5, dtype(x), backend(x)))` | `f(x, asarray(0.5, like = x))` |
| 6 | an array argument left out: a NaN stands for it | the same, or an overload |
| 7 | `include narry/compat/canfail` | nothing |

`bkTape` is one of narry's two backends, the parts that store the arrays and compute with them; the other, `bkCpu`, is the default. `k` is a length, and `f` a function of the user's.
The `@` still works, so no program has to change.

## Plain brackets

In Nim, `[1.0, 2.0]` is an array of fixed length and `@[1.0, 2.0]` a `seq`, a list that can grow. Our functions asked for a `seq`, though they never grow it.
Nim has a type for *either*, `openArray`, and other libraries use it or something like it:

| Library | Numbers | A shape |
|---|---|---|
| NumPy | `np.asarray([1.0, 2.0])` | `np.zeros((2, 3))` |
| Arraymancer (Nim) | `[1.0, 2.0].toTensor` | `zeros[float](2, 3)` |
| ndarray (Rust) | `array![1.0, 2.0]` | `Array::zeros((2, 3))` |
| MLX (Swift) | `MLXArray([1.0, 2.0])` | `MLXArray.zeros([2, 3])` |
| narry, now | `asarray([1.0, 2.0])` | `zeros([2, 3])` |

Nobody asks for a mark in front of the bracket. Arraymancer also takes the lengths of a shape one after the other. We do not, because what follows a shape here
is a value to fill it with, a dtype or a backend, and `full(2, 3, 7)` would be read in two ways.
"""

nbCode:
  echo asarray([[1.0, 2.0], [3.0, 4.0]])
  let a = reshape(arange(6), [2, -1])
  echo sum(a, axis = [0, 1]), " ", a[[1, 0]]
  echo asarray(@[@[1, 2], @[3, 4]])         # a seq from another part of a program

nbText: """
`asarray` was fifteen procedures, one for each kind of number and each depth of nesting. It is now one, which goes down into the lists until it finds numbers. This is the part that does. `v` collects the numbers and the shape, and `axis` says how deep we are. `putNumbers` adds a list of plain numbers to `v`, and `notARectangle` fails, because two rows have different lengths. The words between `{.` and `.}` are notes for the two compilers:
"""
nbText: codeOf("functions_that_day.nim", "gatherLists")
nbText: """
Nim takes the kind of a list from its first number: `[1.0, 2]` is floats, and `[1, 2.5]` does not compile. A list with rows of different lengths can only
be typed with `@`, and fails when the program runs.

### The fault behind it

A list of whole numbers could not be asked for as floats. The old library said:

```text
asarray(@[1, 2], dtFloat32)    fails: values of 0 floats for the shape (2)
asarray(@[1, 300], dtInt8)     gives [1, 44]
```

The old `asarray` kept whole numbers as whole numbers, also when floats were asked for, and did not look whether they fit. The first is a line many people type. The second hides a mistake, because an `int8` cannot hold 300, and NumPy 2 refuses it. Now a list follows the rule that a single number already had: its numbers are turned into the dtype, or, when one does not fit, the call fails.
"""
nbCode:
  echo asarray([1, 2], dtFloat32)
  try: echo asarray([1, 300], dtInt8)
  except ArrayError as problem: echo problem.msg

nbText: &"""
## An array like another one

This is the line that matters most once a program is more than a page. A function is given an `x`. It needs a zero, a column of ones, a constant. The
new array has to live where `x` lives, on the same backend, or the next operation fails. And it should hold what `x` holds, the same dtype: `zeros(3)` is `float64`, and one of those beside a
`float32` array makes everything after it `float64`. Nothing fails, the program is only slower and uses twice the memory.

scikit-learn and SciPy are written to run on many array libraries, so they have the same line to type. In Python it is

```python
xp.asarray(1.0 / n_samples, dtype=X.dtype, device=array_device(X))
```

Here `xp` is the array library that `X` belongs to, and the *device* is where the array lives, such as a GPU: what the backend is for us. We counted the calls of `xp` that make an array, and which of them name the dtype and the device ([`calls.py`](https://github.com/pietroppeter/narry/blob/main/docs/devlog/data/the_first_lines/calls.py), on scikit-learn 1.10.0, SciPy 1.18.1, tests left out):

| Calls that name a device | scikit-learn | SciPy |
|---|---:|---:|
| all | {placed("scikit-learn")} | {placed("SciPy")} |
| of them, name the dtype too | {count("scikit-learn", "both")} | {count("SciPy", "both")} |
| only `zeros`, `ones`, `empty`, `full`, `eye`, `linspace` | {placed("scikit-learn", plain)} | {placed("SciPy", plain)} |
| of them, name the dtype too | {count("scikit-learn", "both", plain)} | {count("SciPy", "both", plain)} |

The last two rows are the calls that make a new array from a shape or a range, not from numbers that are there already. When such a call names the device, it nearly always names the dtype too. `like = x` gives both in one word. (Not every dtype in the count is that of the same array. We
did not follow each variable to where it comes from.)
"""
nbCode:
  let x = asarray([0.5, 1.5], dtFloat32, bkTape)
  let ones2 = ones(2, like = x)
  echo dtype(ones2), " ", backend(ones2)
  echo dtype(x * asarray(0.5, like = x))

nbText: """
`like` does not take the shape of `x`: for that there is `zerosLike(x)`. Inside, it is one more overload of each function that makes an array, two lines each:
""" & codeOf("functions_that_day.nim", "zeros") & """

Others have it under several names:

- **PyTorch**: `x.new_zeros(3)`, with the dtype and the device of `x`.
- **NumPy**: `np.zeros_like(x)` has the dtype of `x`, and its shape too. `np.zeros(3, like=x)` exists since NumPy 1.20, of January 2021, and means less than ours: it picks the *library* that makes the array, and the dtype stays `float64`.
- **MLX**: `zeros(like: x)`, dtype and shape.
- **The Array API standard**: only `dtype=` and `device=`. It says its choice is the most explicit one, "with its only downside being verbosity".

When the place matters and the dtype does not, give the backend. Positions are whole numbers whatever `x` holds: `arange(n, backend(x))`.

Our collection of formulas from real programs got shorter, and one got better. It turned `float32` into `float64` before. (`x[ellipsis, newaxis]` is `x` with one more axis at the end, as in NumPy.)

```nim
result = x[ellipsis, newaxis] * asarray(@[1.0, 10.0], backend = backend(x))   # before
result = x[ellipsis, newaxis] * asarray([1.0, 10.0], like = x)                # after
```

In the logistic regression, `lbfgs` is the search for the best coefficients, which starts from zeros. `X` has a row for each sample, `rows` is `X` with its numbers as floats, and `k * p` is how many coefficients there are:

```nim
var w = lbfgs(zeros(@[k * p], backend = backend(X)), ...)   # before
var w = lbfgs(zeros(k * p, like = rows), ...)               # after
```
"""
nbNote("""
Should `like` mean *the dtype and the backend*, although NumPy's `like=` leaves the dtype alone? A NumPy user who knows it may expect `float64`. We recommend it: the word already means this in
`zerosLike`, and few people know NumPy's. The other ways are another word for it, or `like` for the backend alone.

**Pietro's answer**, 25 December 2026: as built. [Decision 0094](../../decisions/#0094-the-first-lines-a-user-types) is accepted, and [the user guide](../../guide/) says how to use it.
""", nkQuestion, "For Pietro")

nbText: """
## A number where a function wants an array

`x * 0.5` works, because our operators know about plain numbers. A function of your own does not: `scaled(x, 0.5)` fails to compile when `scaled` takes two arrays.
Nim can be told to turn one into the other, with a *converter*. We tried:

```nim
converter toArray(x: float): Array = asarray(x)
proc scaled(x, by: Array): Array = x * by

let x = asarray([1.0, 2.0], dtFloat32)
echo dtype(x * 0.5)            # dtFloat32
echo dtype(scaled(x, 0.5))     # dtFloat64
```

It compiles, and it is wrong in silence: the converter sees the number and not the `x` beside it. On another backend it fails when the program runs. JAX has an answer, an array that remembers it came from a
plain number, and gives way to the array beside it when both hold the same kind of number. Every backend would have to store that mark and look at it in each operation, and NumPy does without. So the line stays explicit, and `like` makes it short: `scaled(x, asarray(0.5, like = x))`.

## An argument left out

Python has `None` for an argument that the caller leaves out. In our piece of SciPy, `bracketMinimum`, which looks for three places around a minimum where a search can start, has five arrays that may be left out, such as the two ends that it must not pass. Our version uses a NaN for each, as SciPy uses a NaN inside. We looked for something better to offer:

- **`Option[Array]`**, from Nim's standard library, works on Nim 2. The caller has to write `some(w)`. On the version of Nimony that we use it does not compile: an empty `Option` there still has to hold some `Array`, and in Nimony an `Array` is a reference that always points to something, so there is no empty one to put in.
- **A special array that says *not given***: every function would have to look for it, or would compute with it by mistake.
- **An overload**, a second version of the function without the argument, as `diff` has. For one or two arguments it is the best, for the caller too. For five it would take one for every combination, so there the NaN stays.

One program needed it so far, so the library adds nothing. If a second one does, we will know what to write.

## Nothing to include

On Nimony a procedure that can fail must say so. The library says it with a word of its own, `canFail`, from the file `compat/canfail`, and our examples included that file because the library does. A user has no need of it. This is
plain Nim, and compiles on both compilers, with and without `-d:narryStop`, the switch that makes a failure stop the program. (`logsumexp` is a function of SciPy's, the logarithm of a sum of exponentials.)

```nim
proc logsumexp(x: Array): Array {.raises: ArrayError.} = ...
```

All four example programs are written so now. One thing got stricter on Nim 2, where `canFail` says nothing, because Nim 2 lets every procedure fail: a function handed to `findRoot`, our search for a root, may now fail only with an `ArrayError`,
as it already had to on Nimony. In one of our posts such a function raised a `ValueError`, and we corrected it.

## What it cost

We timed eight calls with the old library and with the new one, twice each, on a machine of the cloud, with Nim 2 and gcc.
"""
nbFold "Before and after, in nanoseconds":
  nbText: "```text\n" & readFile(here / "making.txt").strip & "\n```"
nbText: """
A list costs what it cost, to within the noise for the large ones. A shape is copied once more than before when it is given as a seq: `zeros(@[2, 3])` takes 209 ns instead of 193. The functions that make a view (an array that shares the numbers of another), such as `reshape`, copied it too at first. The library makes views all the time. One of our tests counts how many pieces of memory an operation asks for; it caught the copy, and we took it out.

**Nimony stopped, with a fault of its own.** Compiling `zeros([2], backend = b)` ended in *[Bug] addArgsInstConverters*. We read the source of the compiler to find out why. A list in brackets needs a conversion, so Nimony tries every overload a second time, and lays out the arguments
in the order each one wants. Then it builds the call with the layout of the *last one it tried*, not of the one it chose. If the last has no argument called `backend`, the layout is empty, and the compiler stops. A last overload with every name gives a good layout to any call, and the call still goes to the overload that was chosen. So
on Nimony we add a last overload of `zeros` that has every argument name there is. Nobody can call it, because its arguments are of a type, `Nothing`, that only this file of the library can make. `ones`, `empty` and `full` have one too:
"""
nbText: "```nim\n" & readFile(here / "lastnames_that_day.nim").split("\n\n")[^1].strip & "\n```"
nbText: """
The fault is on the page [Upstream debt](../../upstream/), which lists what other projects could change for us, with a program of six lines that shows it. When we move to a newer Nimony, that program will say whether the extra overloads can go.

## What was checked, and what not

- The whole test suite passes on Nim, on JavaScript and on Nimony. A new test types every line of this post, and each argument by place and by name, on two backends.
- The signatures of Arraymancer (`544515d`), ndarray (`53df84a`) and MLX (`7dae910`) were read in their sources, and we did not run them. PyTorch's and JAX's behaviour is from their documentation.
- A list of `float32` or `uint8` *Nim* numbers, such as `@[1'f32, 2'f32]`, is still refused, with a message that says what is taken: Nim's `float`, `int`, `bool` and complex numbers.

## What this changes for narry

- The [user guide](../../guide/), the Reference, the formulas and the examples are typed the new way.
- [Decision 0094](../../decisions/#0094-the-first-lines-a-user-types) has the seven answers.
- A new function that takes a list takes it in plain brackets, and one that makes an array from nothing has a `like`. Both are in the notes for agents.

## Sources

- [The look back at using the library](../milestone-four/), for the list of six; [The plan for linear algebra](../the-plan-for-linear-algebra/), the seventh line.
- scikit-learn 1.10.0 and SciPy 1.18.1, their sources, counted by the script below.
- [NEP 35](https://numpy.org/neps/nep-0035-array-creation-dispatch-with-array-function.html), NumPy's `like=`.
- [Device support](https://data-apis.org/array-api/latest/design_topics/device_support.html) in the Array API standard.
- PyTorch, [`Tensor.new_zeros`](https://docs.pytorch.org/docs/2.16/generated/torch.Tensor.new_zeros.html); JAX, [type promotion](https://docs.jax.dev/en/latest/101/type_promotion.html).
- [Arraymancer](https://github.com/mratsim/Arraymancer), [ndarray](https://github.com/rust-ndarray/ndarray), [MLX Swift](https://github.com/ml-explore/mlx-swift).
"""
nbSave
