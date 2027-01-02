---
name: narry
description: Writes programs with narry, the array library for Nim with NumPy's functions (arrays, broadcasting, linear algebra, Fourier transforms, random numbers), and ports NumPy code to it. Read it before writing any code whenever a task names narry, asks for arrays, tables of numbers or numerical code in Nim or Nimony, or ports a NumPy, SciPy or scikit-learn program to Nim, even if the user never says "narry".
---

# narry

[narry](https://github.com/pietroppeter/narry) is NumPy's array for Nim: the functions of the Python Array API standard with
NumPy's values, on Nim 2.4 or later, on Nimony and in a browser. This is for **0.3**. It holds what the docs do not: how
to work, how to turn a NumPy program into a narry one, and what stops a program from compiling. Look names up there.

## Where the docs are

- [llms.txt](https://pietroppeter.github.io/narry/llms.txt): what differs from NumPy, in a page, and the map of the rest. Read its first list before you write code.
- [api/index.md](https://pietroppeter.github.io/narry/api/index.md): one line for each name. To find NumPy's `cumulative_sum`, search for
  `cumulativeSum`: names are the standard's in camelCase, so it is `concat` and not `concatenate`, `permuteDims` and not `transpose`.
- `api/narry-functions.md` and the other files of the index: each name with its signatures and an example that runs. Do not print one whole: search it for `` `argsort` `` and read from there.
- [guide/index.md](https://pietroppeter.github.io/narry/guide/index.md): the user guide, with a table *Coming from NumPy* near its end.
- Without a network the same text is in the source, in the comment under each `proc` (`nimble path narry`).

## Install and run

```sh
nimble install narry                     # Nim 2.4 or later. `vectorize` came with 0.3: before that, "https://github.com/pietroppeter/narry@#head"
nim r -d:release program.nim             # without -d:release it is several times slower
nim js -d:release -o:page.js program.nim # for a page
```

Nimony does not look where nimble installs. Give it the source:

```sh
nimony c -r --path:"$(nimble path narry | tail -n 1)" program.nim
```

If that folder has a `src` inside, the path is the `src`.

## The shape of a program

This compiles on Nim and on Nimony. On Nim 2 alone the lines marked `Nimony` can go, and the code can stand at the top level.

```nim
import std/math                                    # exp(0.5), sqrt(2.0) and PI, of plain numbers
import narry
when defined(nimony): import std/syncio            # Nimony: `echo` is there

proc ranks(links: Array; damping = 0.85): Array {.raises: ArrayError.} =   # Nimony: whoever can fail says so
  let n = links.shape[0]
  let step = links / sum(links, axis = 1, keepdims = true)       # every row adds up to 1
  result = full([n], 1.0 / n.float)
  for time in 1 .. 100:
    let next = (1 - damping) / n.float + damping * (step.T ∙ result)      # `∙` is Python's `@`; so is matmul(a, b)
    let still = toBool(max(abs(next - result)) < 1e-9)
    result = next
    if still: break

proc main() {.raises: ArrayError.} =
  let links = asarray([[0.0, 1, 1, 0], [0.0, 0, 1, 0], [1.0, 0, 0, 0], [0.0, 0, 1, 0]])   # who links to whom
  let rank = ranks(links)
  echo round(rank * 1000) / 1000
  echo argsort(rank, descending = true)[0 .. 1], " ", toFloat(max(rank)) > 0.3

try: main()
except ArrayError as e: echo "failed: ", e.msg
```

```text
[0.373, 0.196, 0.394, 0.038]
[2, 0] true
```

## Work like this

1. Port a function at a time, and print a shape or a sum after each: `echo x.shape, " ", x.dtype, " ", sum(x)`. Compare with NumPy's.
2. Keep the arrays. Take numbers out only at the end, or where a program must choose. A loop over `x[i, j]` makes an array for every number, and is hundreds of times slower than an operator.
3. A formula with an `if` or a `while` in it goes in a function of plain numbers, called with `vectorize(f, x)`, or `vectorize(f, x, y)` and `vectorize(f, x, y, z)` when it takes two or three. A plain number can stand for any of the arrays.
4. If the program is to run on Nimony, compile it there from the first function on, not at the end.
5. Time it with `-d:release` before making anything faster.

## A number is an array too

`sum(x)`, `max(x)` and `x[0]` give arrays with no axes. They print as numbers and compute as numbers. They are not a `bool`, a
`float` or an `int`: most programs that do not compile the first time stop here.

| You want | Write |
|---|---|
| `if x.max() < 1:` | `if toBool(max(x) < 1):` |
| `float(x.sum())`, `int(x.argmax())` | `toFloat(sum(x))`, `toInt(argmax(x))` |
| `x.tolist()` of one axis | `toFloats(x)`, `toInts(x)`: a `seq`, for Nim's own modules |
| `for v in x:` | `for v in toFloats(x):` |
| `len(x)`, `x.shape[0]` | `x.shape[0]`, an `int` |
| `f"{x.mean():.2f}"` | `formatFloat(toFloat(mean(x)), ffDecimal, 2)`, from `std/strutils` |
| `np.round(x, 2)` | `round(x * 100) / 100`, for one number too |

## The spellings a port needs first

| NumPy | narry |
|---|---|
| `a @ b`, `a ** 2`, `a.T` | `a ∙ b`, `a ^ 2`, `a.T` |
| `x[1:3]`, `x[1:]`, `x[:-1]`, `x[-1]` | `x[1 ..< 3]`, `x[1 .. _]`, `x[_ .. ^2]`, `x[^1]` |
| `x[::10]`, `X[:, 0]`, `x[:, None]` | `x[_ \| 10]`, `X[_, 0]`, `x[_, newaxis]` |
| `x[i:i + 9]`, past the end | `x[i ..< min(i + 9, x.shape[0])]`: a range that leaves the axis fails |
| `x[mask] = 0`, `np.where(c, 1, x)` | `x[mask] = 0`, `where(c, 1, x)` |
| `linalg.solve`, `fft.rfft`, `fft.rfftfreq(n, d)` | `solve`, `rfft`, `rfftfreq(n, d = d)`: no prefix |
| `except np.linalg.LinAlgError` | `except NoAnswerError`, which is an `ArrayError` too |
| `np.zeros((2, 3))`, `np.zeros(n, dtype=int)`, `np.full(n, 0.5)` | `zeros([2, 3])`, `zeros(n, dtInt64)`, `full([n], 0.5)` |
| a list of arrays, then `np.array` | a `seq[Array]`, then `stack` |
| `np.random.RandomState(0).randn(3)` | `randomState(0).randn(3)`, the same numbers |
| `plt.imsave("a.png", a)`, with `cmap="gray", vmin=0, vmax=1` | `savePicture("a.png", a)`, with `grays, low = 0.0, high = 1.0`, after `import narry/picture` (from 0.3.3; 0.3.2 spells the list with an e) |

## NumPy has it, narry does not

narry has the standard's functions, not all of NumPy's. These are the ones ports ask for most:

```nim
import std/[algorithm, math]
import narry

let x = asarray([4.0, 1.0, 3.0, 2.0])
let X = asarray([[1.0, 2.0], [3.0, 5.0], [6.0, 7.0]])
let rows = arange(3)

echo mean(sort(x)[1 .. 2])                                      # median, of an even count
echo toFloats(x).sorted(Descending)[0]                          # a list, for what Nim's modules do
echo stack([x, onesLike(x)], axis = 1).shape                    # column_stack; hstack and vstack are concat
echo X.pointsAt(rows, argmax(X, axis = 1))                      # X[np.arange(3), X.argmax(axis=1)]
echo sum(X * asarray([0.25, 0.75]), axis = 1)                   # average with weights that add up to 1
let centered = X - mean(X, axis = 0)
echo round((centered.T ∙ centered) / 2 * 100) / 100              # cov, of three rows, to two decimals
let total = cumulativeSum(x, includeInitial = true)
echo (total[2 .. _] - total[_ .. ^3]) / 2                       # convolve with ones(2) / 2, valid
echo reshape(X, [-1])                                           # ravel, flatten
echo toBool(all(abs(x - x) < 1e-9))                             # allclose
echo sum(where(isnan(x), 0, x))                                 # nansum
let labels = asarray([2, 0, 2])
echo sum(labels[_, newaxis] == arange(4), axis = 0)               # bincount, with minlength 4
let n = 5
echo round((0.5 - 0.5 * cos(2 * PI * arange(n) / float(n - 1))) * 100) / 100   # hanning(5)
echo concat([zeros(1), x, zeros(2)])                            # pad
```

```text
2.5
4.0
@[4, 2]
[2.0, 5.0, 7.0]
[1.75, 4.5, 6.75]
[[6.33, 6.17], [6.17, 6.33]]
[2.5, 2.0, 2.5]
[1.0, 2.0, 3.0, 5.0, 6.0, 7.0]
true
10.0
[1, 0, 2, 0]
[0.0, 0.5, 1.0, 0.5, 0.0]
[0.0, 4.0, 1.0, 3.0, 2.0, 0.0, 0.0]
```

SciPy's triangles and Cholesky solve are in the library (`solveTriangular`, `choSolve`). An optimizer, a logistic regression, a PCA and a root finder, written with narry
and tested against SciPy and scikit-learn, are in [examples/](https://github.com/pietroppeter/narry/tree/main/examples): copy the file and what it imports.

## A page with nimib

[nimib](https://github.com/pietroppeter/nimib) makes a page of text, code and what the code prints. Before you write one, read [its skill](https://raw.githubusercontent.com/pietroppeter/skills/main/plugins/nimib/skills/nimib/SKILL.md). What agents got wrong with narry:

- **Write Markdown in `nbText`**, and use nimib's own blocks. What you need twice becomes a block of yours (`newNbBlock`). `nbRawHtml` is the last resort.
- **An array as a picture** goes in with `nbImage("data:image/png;base64," & encode(picture(a)), caption = "...")`: `picture` is in `narry/picture`, `encode` in `std/base64`. It needs no HTML and no file.
  In a template around it, do not call a parameter `low`, `high`, `zoom` or `caption`: Nim puts the value in place of the name of the argument too, and says `identifier expected`. Call them `tlow`, `tcaption`.
- **Equations** need `nb.useLatex` after `nbInit`. Without it the page shows `$$` and the LaTeX as they are typed. Markdown takes one backslash away before a sign: type `\\\\` for a new line of an equation, and `\\,` for a small space. Letters are safe (`\nabla`).

## What stops a program

- **`expected 'bool'`, `got 'Array'`**: the section above. `toBool` asks for one number: say `any(...)` or `all(...)` of many.
- **`sqrt is not here for int64`**: functions that give floats take floats. Start from `asarray([1.0, 2.0])`, or `astype(n, dtFloat64)`.
- **A list that starts with a whole number holds whole numbers**: `asarray([1, 2.5])` does not compile, `asarray([1.0, 2.5])` does. Likewise `var s = 0.0` and then `s += x[0]`: write `s += toFloat(x[0])`.
- **`index -1`**: the last is `x[^1]`. A range with `..` includes its end.
- **The mean of nothing is NaN**, as in NumPy: before `mean(X[mine], axis = 0)`, ask `if toBool(any(mine))`.
- **Two names for one array**: `let b = a` and `let row = a[0]` read the same numbers, so writing into one changes the other. Say `copy(a)` before you write into what you were given.
- **`vectorize` cannot tell which function**, when several share its name and take something else than floats: give it a procedure with a name of its own.

On Nimony besides:

- **`cannot call a routine marked as .raises`**: the procedure that calls narry is not marked `{.raises: ArrayError.}`, or the call is at the top level. Put the program in `main` and call it inside a `try`.
- **`cannot prove that result has been initialized`**: start the procedure with `result = 0.0`, also before a `while true`.
- **`undeclared identifier: echo`**: `import std/syncio`.
- **`1/3` is a `float32`** there, without a word, and its digits are wrong from the eighth on: write `1.0/3.0`.

On both, an error that makes no sense (`undefined reference to` something you never call): two programs with the same file name are being compiled at the same time, or an old
build is in the way. Compile with a folder of its own: `--nimcache:nc`.
