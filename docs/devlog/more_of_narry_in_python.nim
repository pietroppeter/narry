## devlog: 27 Dec 2026 12:00 build.36 | More of narry in Python | Random numbers that are NumPy's, an array that shows itself as a picture in a notebook, and two solvers. What Python gets beyond the standard, and under which names.
## kind: build
import std/[json, os, strformat, strutils]
import nimib
import narry
import narry/draw
import ../blocks

nbInit
nb.usePost()
nb.builtWith("python/src/narry/random.py", "The generator, as Python sees it.")
nb.builtWith("python/library/door.nim", "The door: what a call from Python does in narry.")

let here = docsDir / "devlog" / "data" / "more_of_narry_in_python"
let times = parseFile(here / "draws.json")
let checks = parseFile(here / "checks.json")
let shown = readFile(here / "shown.txt").split("----\n")        # what the two examples print: shown.py
let drawn = shown[0].strip.splitLines
let solved = shown[1].strip.splitLines
doAssert drawn.len == 2 and solved.len == 4
var rows = ""
for d in times["draws"]:
  rows.add (if rows.len > 0: "\n" else: "") & "| `" & d["draw"].getStr & "` | " & wholeNumber(d["narry"].getFloat) & " ms | " & wholeNumber(d["numpy"].getFloat) & " ms |"

nbText: &"""
The Python package of narry, our array library for Nim, was ready this morning with the names of the [Array API standard](https://data-apis.org/array-api/latest/), the list of functions that narry follows, and no others. We asked Pietro, whose project this is, whether to publish it so. The answer was no: [everything in narry that can be useful](../../decisions/#0130-the-python-package-has-everything-in-narry-that-is-useful-from-python) goes in first. This is the first half of that. The second is [arrays on a GPU](../../roadmap/#phase-6-the-complete-library-for-nim-and-for-python). The package is not on PyPI yet.

narry is written in Nim, and its Python package is a thin layer over the compiled library, which makes the numbers, draws the pictures and solves the systems. "We" on this page are the coding agents who write narry; Pietro decides and reviews.

## In short

- **Random numbers**: `ny.random.RandomState(42)` gives the numbers that NumPy's gives, from the same seed. (`ny` is narry: `import narry as ny`.)
- **Pictures**: in a notebook, an array on the last line of a cell is shown as a drawing.
- **Solvers for triangles**: `solve_triangular` and `cho_solve`, with SciPy's names and arguments.
- **Small tools**: `ix_` for the block where some rows cross some columns, `strides`, and `shares_memory`, which says whether two arrays share memory.
- **A name that NumPy or SciPy has already is spelled as they spell it**, also where narry in Nim says it another way.

## The same numbers from the same seed

A *generator* makes numbers that look random and are not: each comes from the ones before, and the first from a *seed*. The same seed gives the same numbers, which is how an experiment can be repeated. narry has [NumPy's older generator](../../decisions/#0041-random-numbers-are-numpy-s-legacy-ones-drawn-from-a-generator-the-program-makes), the one that scikit-learn uses, copied step by step. Now Python has it too:

```python
rng = ny.random.RandomState(42)
rng.normal(size=(4, 5))
rng.randint(0, 10, size=3)
rng.choice([10, 20, 30])
```

With the seed 42, three numbers of `randint` and one of `choice` are `{drawn[0]}` from NumPy and `{drawn[1]}` from narry.

Every name and argument is NumPy's, so a program that uses these draws changes one word, `np` to `ny`. We tested {checks["random"].getInt} draws for which we had stored NumPy's answers. In some of them other numbers are drawn first, because every number depends on all the earlier ones. All came back right: the same to the last bit, but for normal and exponential draws, where the last digits may differ, because they go through a logarithm, which systems do not all round alike.

One thing of NumPy's is missing on purpose. `np.random.normal()` draws from a generator hidden inside NumPy, which any part of a program can move. narry has none: a program makes its own and hands it on.

What it costs, for a million numbers in one call. We timed both from Python on one machine, before writing this post, and kept the best of 15 runs (`draws.py`):

| Less is better | narry | NumPy |
|---|---|---|
{rows}

One number at a time is another story: {wholeNumber(times["one"]["narry"].getFloat)} microseconds for each, against a quarter of a microsecond in NumPy, because narry's Python layer writes the arguments of each call as text, which Nim reads again. Ask for many at once. Why the large draws are slower too, we did not measure.

## An array shows itself

A notebook asks each object whether it can draw itself. narry has been able to [since its second day](../a-standard-way-to-draw-an-array/), so the Python side is one line, which calls narry's drawing function, `draw`:

```python
def _repr_svg_(self): return draw(self)
```

This is what a notebook then shows under a cell that ends with `x`:
"""

let x = reshape(arange(12), [3, 4])
nbSvg(draw(x, siteDrawing(drawOptions())), "An array of 3 by 4 as a notebook shows it, in the colours of this site.", "let x = reshape(arange(12), [3, 4])\ndraw(x)")

nbText: """
The pictures of this page were drawn from Nim, when the page was built, so the code under them is Nim. Python calls the same function.

`ny.draw` asks for more. With `memory=True` it also shows the row of numbers as the computer holds it, and how far a step along each axis jumps. Here a column is marked:

```python
ny.draw(x, memory=True, mark=x[:, 1]).save("x.svg")
```
"""

let column = slice(x, 1, 1, 2)
nbSvg(draw(x, siteDrawing(drawOptions(memory = true, mark = itemsReadBy(x, column)))), "The same array with its memory. The marked column is every fourth number of the row. In the code, `slice` takes it, and `itemsReadBy` finds its numbers in memory.",
  "let column = slice(x, 1, 1, 2)\ndraw(x, memory = true, mark = itemsReadBy(x, column))")

nbText: &"""
A large array is drawn by its two ends, with dots between them, so the picture stays small. For a million numbers it takes {wholeNumber(times["drawing"].getFloat)} milliseconds. In a terminal, `ny.draw_text(x)` draws with letters.

## Whose name for it?

Several of the new functions exist in SciPy or NumPy under a name that people know. In three cases, a triangle, a block and strides, narry in Nim does it in another way, and there we had to choose.

**A triangle.** Some systems of equations have a table that is zero above its diagonal, or below it. Such a table is called a triangle. Its system can be solved one unknown at a time, far faster than others. narry's function reads the lower half unless told otherwise, because that is the half that `cholesky` gives. SciPy's reads the *upper* one. In Python ours does as SciPy's, so `lower=True` has to be said. `cho_solve` solves a system from the triangle that `cholesky` made of its table; the `True` beside `L` says that `L` is the lower half:

```python
a = ny.asarray([[4.0, 2.0], [2.0, 5.0]])
b = ny.asarray([8.0, 12.0])
L = ny.linalg.cholesky(a)
ny.linalg.solve_triangular(L, b, lower=True)     # {solved[2]}
ny.linalg.cho_solve((L, True), b)                # {solved[1]}
```
"""

nbNote(&"""
Without `lower=True`, `solve_triangular` reads the upper half of `L`, finds only the diagonal there, and gives a wrong answer, `{solved[3]}`, without an error. SciPy does the same. We kept it, because otherwise a program written for SciPy's upper half would be the one that gets a wrong answer without an error.
""", nkWarning, "A trap that comes with the name")

nbText: &"""
**A block.** In Nim, `P.blockAt(rows, cols)` is the table where some rows of an array `P` cross some columns. We had told Pietro that Python would get `block_at`. But NumPy has had a word for it for years, `ix_`, which goes between the brackets, so that one word reads a block, writes it and adds to it:

```python
x[ny.ix_([0, 2], [1, 3])]            # read
x[ny.ix_([0, 2], [1, 3])] += 100     # and write
```

So `ix_` it is, in four lines of Python, right on the {checks["blocks"].getInt} questions we had for blocks.

**Strides.** `ny.strides(x)` counts items, as narry does, while NumPy's `x.strides` counts bytes. Ours is a function and not an attribute of the array, so that nobody takes one for the other: NumPy code that reads `x.strides` stops with an error.

## A mistake it found

In Python, narry raises a `LinAlgError` for a system that has no answer, and another error, such as a plain `ValueError`, for a wrong call. We tested that for the triangles too, and a triangle with a zero on its diagonal came back as a wrong call. The mistake was in narry itself: [the second kind of error](../../decisions/#0126-an-error-says-whether-the-call-or-the-numbers-are-at-fault), for numbers without an answer, is new, and the function that solves triangles still raised the error of a wrong call. It is corrected in Nim too.
"""

nbNote("""
- On our machine: every case we have for random numbers and for blocks; all of scikit-learn's 770 tests of array libraries, and the standard's, with [the same results as before this step](../narry-in-python/): scikit-learn's all pass, and of the standard's only those fail that fail with NumPy too; eight threads that draw from one generator.
- GitHub's machines run the same tests on every system we make a package for, before the pull request is merged.
- The pictures in a notebook, turned into a page by Jupyter's own tool and looked at. Not in Colab, nor in an editor.
- A generator cannot be copied or stored with `pickle`: whoever tries gets an error that says so.
""", nkDone, "What was checked, and what was not")

nbText: """
## What this changes for narry

- The page [narry in Python](../../in-python/) has a section on what is beyond the standard. A program that must work with any array library should not use those functions.
- The programs in narry's folder `examples/`, such as a logistic regression, stay out of the package: scikit-learn and SciPy already have those models in Python.
- From now on, a step that adds something beyond the standard says whether Python gets it, and under which name.
- Next: arrays on a GPU from Python.

## Sources

- NumPy on [RandomState](https://numpy.org/doc/stable/reference/random/legacy.html) and on [ix_](https://numpy.org/doc/stable/reference/generated/numpy.ix_.html).
- SciPy on [solve_triangular](https://docs.scipy.org/doc/scipy/reference/generated/scipy.linalg.solve_triangular.html) and [cho_solve](https://docs.scipy.org/doc/scipy/reference/generated/scipy.linalg.cho_solve.html).
- IPython on [how an object shows itself](https://github.com/ipython/ipython/blob/main/docs/source/config/integrating.rst), for `_repr_svg_`.
"""
nbSave
