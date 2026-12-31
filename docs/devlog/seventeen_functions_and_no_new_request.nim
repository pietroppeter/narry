## devlog: 25 Dec 2026 E build.12 | Seventeen functions and no new request | Rolling, tiling, sets, a place for each row, products over any axes: all written with what a backend could already do, and one old mistake found on the way.
## kind: build
import std/[strutils, strformat]
import nimib
import ../blocks
import narry, narry/draw

nbInit
nb.usePost()
nb.builtWith("src/narry/functions.nim", "The functions of the standard, whole, as they are today (the post quotes them as they were on 25 December 2026).")
nb.builtWith("tools/reference.py", "Asks NumPy for the reference values: `build_shapes` is this step's part.")
nb.builtWith("tests/test_shapes.nim", "The tests of this step beside the referee.")
nb.builtWith("tools/orders.py", "Asks NumPy in which order 700 answers lie in memory, and writes reference/orders.nim.")

# what the referee printed before and after this step
let refereeText = readFile(docsDir / "devlog" / "data" / "seventeen_functions_and_no_new_request" / "referee.txt")
proc number(part, word: string; backend = "cpu"): int =
  ## The number before `word` in a backend's line, before or after the step.
  let line = refereeText.split("# " & part & "\n")[1].split("conformance " & backend & ": ")[1].splitLines[0]
  result = parseInt(line.split(" " & word)[0].splitWhitespace[^1])
let newCases = number("after", "cases") - number("before", "cases")
let newValues = number("after", "values") - number("before", "values")

nbText: &"""
This step finishes the part of the Array API standard where an array is made, rearranged,
searched, or treated as a set. Seventeen functions are new, and four that were there take what
the standard allows them to take: `asarray`, `flip`, `diff` and `where`. narry is an array library for Nim: its functions are the standard's, and
NumPy says which values are right.

The code here is Nim. A block with something printed under it ran on narry when this page was built, and the blocks without are pieces of the library itself. (`@[1, 2]` is
a Nim list, where NumPy has `[1, 2]`.)

## The findings, first

- **No backend had to learn anything.** A backend, the part of narry that stores the arrays and computes with them, answers a short list of requests: compute item by item, change the dtype, copy, fill, choose between two arrays
  with a mask, reduce, scan (a running sum), join, take, sort, argsort, search, multiply two tables, read or write a part, and read an array in another way (reshape, permute the axes, slice, broadcast). All seventeen functions are written
  with those, so they run on every backend there is, and on one added tomorrow.
- **`concat`, an older function, wrote its answer in the wrong order in memory.** The numbers of a joined array were right, but
  their order in memory was not NumPy's when the parts were transposed. `roll`, which joins, brought
  it to light. It is corrected.
- **{insertSep($newCases, ',')} new cases** from NumPy, {insertSep($newValues, ',')} values, pass on Nim, on Nimony (the new Nim compiler) and in
  JavaScript. The referee, our tool that compares narry's answers with NumPy's, checks them on both backends: the CPU backend, and the tape, which records the requests and runs them when the numbers are read. Only `tensordot` and `vecdot`, which multiply and add floats, have a
  tolerance, the same that `matmul` already had.
- **NumPy's `unique_values` is not sorted.** It answers in the order of a hash table. narry's
  four `unique` functions all answer sorted.

What can be typed now that could not this morning:
"""

nbCode:
  let marks = asarray(@[@[4, 9, 6], @[8, 5, 7]])
  echo where(marks < 6, 0, marks)
  echo takeAlongAxis(marks, argmax(marks, axis = 1, keepdims = true), axis = 1)
  let (values, counts) = uniqueCounts(asarray(@[3, 1, 3, 2, 3, 1]))
  echo values, " ", counts
  echo roll(arange(7), 2), " ", tile(asarray(@[1, 0]), 3)
  echo eye(2), " ", vecdot(marks, marks)

nbText: """
## The seventeen, and what each is made of

| Function | What it does | Made of |
|---|---|---|
| `eye` | ones on a diagonal | a comparison of row and column numbers |
| `tril`, `triu` | a table with one side of the diagonal emptied | the same comparison, then a choice |
| `meshgrid` | the two coordinates of every point of a grid | a stretch, then a copy |
| `broadcastShapes`, `broadcastArrays` | the shape several arrays share, and the arrays in it | the rule alone; a stretch |
| `moveaxis` | an axis put in another place | a permutation of the axes |
| `unstack` | the rows, one by one | an index for each |
| `roll` | items moved round, the ends joined | two slices and a join |
| `tile` | the whole array repeated | a stretch between two reshapes |
| `uniqueAll`, `uniqueCounts`, `uniqueInverse` | which values there are, where, how often | a sort, then one walk |
| `isin` | which items are in another array | a sort and a search |
| `takeAlongAxis` | each row read at its own places | sums of places, then a take |
| `tensordot`, `vecdot` | products added over chosen axes | a matrix product |

Five of them have a trick worth seeing.

### Tile: stretch first, write once

The obvious way to repeat an array is to join it to itself. For a table repeated 2 times down and
3 across, that is two joins, and the first one's answer is thrown away. There is a way with one
pass. Take a row of three numbers, put an axis of length 1 in front of it, and *stretch* that axis: broadcasting repeats
without writing, because a stride of 0 reads the same numbers again.
"""

nbFigure "Three numbers in memory, read as two rows. The first stride is 0: to go down a row, move by nothing.":
  let floor = asarray(@[7, 8, 9])
  let stretched = broadcastTo(reshape(floor, @[1, 3]), @[2, 3])
  draw(stretched, memory = true)

nbText: """
Read those two rows as one, and the tiles are written:
"""

nbCode:
  let floor = asarray(@[7, 8, 9])
  echo reshape(broadcastTo(reshape(floor, @[1, 3]), @[2, 3]), @[6])
  echo tile(floor, 2)

nbText: """
`tile` does that for every axis at once. An axis of length n becomes two, 1 and n; the 1 is
stretched to the number of repetitions; then each pair is read as one axis again.

```nim
result = reshape(broadcastTo(reshape(x, pairs), stretched), target, copy = true)
```

For the table repeated 2 by 3, `pairs` is `1, rows, 1, columns`, `stretched` is
`2, rows, 3, columns`, and `target` multiplies them two by two.

### A place for each row

`take(a, @[0, 2], axis = 1)` reads columns 0 and 2 of every row. `argsort` and `argmax` give
something else: different places for each row. `takeAlongAxis` reads those.

The backend's `take` cannot do it, but it can read any places of an array laid out as one
row. So the question is only: where is row r, column c, in that row? At `r * columns + c`, which
is a sum of two arrays that broadcast:
"""

nbCode:
  let a = asarray(@[@[30, 10, 20], @[5, 6, 4]])
  let columns = argsort(a, axis = 1)
  let rows = asarray(@[@[0], @[1]])
  let places = rows * 3 + columns
  echo columns, " ", places
  echo take(reshape(a, @[6]), places)
  echo takeAlongAxis(a, columns, axis = 1)

nbText: """
With more axes the sum has one term for each axis: the index along it, times how many items of the row one step along it skips. A wrong column would still be a place
somewhere in the row of six, and give a wrong number without an error. So the function first takes
the columns from the list 0, 1, 2, ..., as long as the axis is. That gives back the
same columns, counts the negative ones from the end, and refuses the ones that are too large. In the code, `s[at]` is the length of the axis, `on`
the backend, and `steps[at]` how many items one step along the axis skips; `filled` makes an array of that one number:

```nim
var place = multiply(take(arange(s[at], backend = on), indices, 0), filled(dtInt64, @[], scalar(steps[at]), on))
```

### Is it in there?

`isin` could compare every item with every item. It sorts the second array instead, and asks where
each item *would go* among the sorted ones (`searchsorted`). If the item is there at all, it is at
that place. In the code, `a` is the first array, `x2` the second, `t` the dtype they share, and `search` is the request under `searchsorted` (its `false` asks for the first place among equal items):

```nim
let pool = sort(reshape(astype(x2, t, copy = false), @[-1]))
let last = filled(dtInt64, @[], scalar(size(x2) - 1), on)
let at = minimum(search(pool, a, false), last)
result = equal(take(pool, at, 0), a)
```

`minimum` is there for an item larger than all of them: its place is one past the end. A NaN comes
out right with no line of its own. It is equal to nothing, so it is in nothing, and NumPy says so too.

### Four answers from one walk

A sort brings equal items side by side. One walk over the sorted items then sees where a new
value starts, counts how many there are, and notes for each item which value it is. That is
all of `uniqueAll`; the others keep a part of it. The walk is a plain loop in Nim, on numbers read out of the backend. `v` holds the items, `order` is their `argsort`, and `differ` says whether two items differ:

```nim
while k < order.len:
  if k == 0 or differ(v, order[k], order[k - 1]):
    first.add order[k]
    counts.add 0
  counts[counts.len - 1] = counts[counts.len - 1] + 1
  inverse[order[k]] = counts.len - 1
  k = k + 1
```
"""

nbCode:
  let u = uniqueAll(asarray(@[30, 10, 30, 20, 10, 30]))
  echo "values         ", u.values
  echo "first place    ", u.indices
  echo "how many       ", u.counts
  echo "which value    ", u.inverseIndices
  echo "put back       ", take(u.values, u.inverseIndices)

nbText: """
The sort has to be *stable*, which means that equal items stay in the order they had: otherwise
the "first place" would be any place. The one in the CPU backend is a merge sort, which is.

How long these answers are depends on the numbers. A backend that records its work instead of
doing it must know the shape of every answer, and the loop needs the numbers, so it has to run what it recorded here. `nonzero` already did the same.

### Any product is a matrix product

`tensordot` multiplies two arrays and adds over the axes you name. It sounds like a new kind of
loop, and it is a table times a table. Move the axes to be added to the end of the first array and
to the front of the second, read each array as a table, multiply, and give the answer its shape:

```nim
let left = reshape(permuteDims(x1, order1), @[rows, middle])
let right = reshape(permuteDims(x2, order2), @[middle, columns])
result = reshape(matmul(left, right), answer)
```

NumPy does it this way too. The day `matmul` becomes fast, `tensordot` and `vecdot` are fast.

## The mistake that rolling found

`roll` moves items round, and those that fall off one end come back at the other. It is the last
part of the array joined to the first:
"""

nbCode:
  let week = arange(7)
  echo week[5 .. _], " and ", week[0 .. 4], " is ", concat([week[5 .. _], week[0 .. 4]])
  echo roll(week, 2)

nbText: """
The referee was happy with it, because the numbers were right. But [an earlier
step](../what-the-formulas-waited-for/) had learned that a new array in NumPy lies in memory in
the order of its arguments, and that it matters: floats are added in the order they lie, so
another order can change the last digit of a sum. That step corrected the elementwise operations (such as `a + b`) and
the reductions (such as a sum along an axis), and compared the strides of 500 answers with NumPy's. A stride is how far to move in memory for one step along an axis, so the strides tell the order. Joining was not among them.

I added 200 random joins and rolls to that list, and not all of them matched: a joined array was always written row by
row. Now two transposed tables give a transposed table:
"""

nbFigure "Two tables joined, each the transpose of a table of two rows and three columns. In memory the columns come first: the strides are 1 and 6.":
  let t = reshape(arange(6), @[2, 3]).T
  draw(concat([t, t]), memory = true)

nbText: """
My first correction was to reuse the rule of the elementwise operations. One of the 200 still
differed. Both sort the axes by their strides, comparing two axes at a time, the largest stride outermost. When the parts disagree about their order, NumPy decides in two ways: an elementwise
operation starts these comparisons from the innermost axis, and `concat` from the outermost, and now and then the two
end with different orders. So joining has a small rule of its own in the CPU backend, `joinedOrder`, and all
700 match.

The order in memory also explains a line in `roll` that looks like a slip. `n` is the length of the axis `at`, `s` how far it is rolled, and `slice(x, at, 0, n - s)` is what NumPy writes `x[0:n-s]` along that axis:

```nim
result = join([slice(x, at, n - s), slice(x, at, 0, n - s), slice(x, at, 0, 0)], at)
```

The third part is empty. An axis of length 1 says nothing about the order in memory: nobody ever steps along it, so its stride could be anything, and the rule skips it. So when an axis of length
two is rolled by one, neither part can say how `x` lay. The rule does not skip an axis of length 0. The empty slice still can, and costs
nothing.

## How they are spelled

Python has two habits that needed a translation: a function that takes any number of arrays,
and one that answers with a named tuple.
"""

nbCode:
  let grid = meshgrid([arange(3), asarray(@[10, 20])])
  echo grid[0], " ", grid[1]
  echo uniqueInverse(asarray(@[50, 7, 50])).inverseIndices
  echo diff(asarray(@[3, 4, 8]), prepend = asarray(0))

nbNote("""
- **Several arrays go in as a list**, `meshgrid([x, y])`, because `concat([a, b])` and
  `stack([a, b])` already do, in Python too.
- **Several arrays come back as a seq**, and answers of different kinds as a **tuple with the
  standard's names**, in camelCase. Nim's tuples have names already, so nothing had to be made.
- **`asarray(a)` of an array is that array**, not a copy, unless `copy = true`.
- **`where` takes a number on either side**, or on both, as in `where(marks < 6, 0, marks)`. The program of [Game of
  Life on an array](../game-of-life-on-an-array/) had needed it.
""", nkNim, "In Nim")

nbNote("""
Is `meshgrid([x, y])` right, or should it be `meshgrid(x, y)` as in Python? The brackets are the
same as in `concat` and `stack`. Without them it reads better, and the functions that take several arrays
would come in two spellings. [Decision 0051](../../decisions/) has this and six smaller
choices. The coding agents that write narry took them while Pietro, its author, was away.

**Pietro's answer**, 25 December 2026: the brackets, which are easier for him to read; and Nim lets him leave the parentheses out, `meshgrid [x, y]`.
""", nkQuestion, "For Pietro, no hurry")

nbNote(&"""
The referee compares {number("after", "functions compared")} functions with NumPy's values, in
{number("after", "cases")} cases ({number("before", "cases")} before this step), on Nim 2, Nimony and
JavaScript, on the CPU backend. The tape is asked {number("after", "cases") - number("after", "need", "tape")} of them, because the others write into an array in place, which it cannot do. All new cases are the same bits, except some of `tensordot` (at
most 2 units in the last place away) and of `vecdot` (1). The tests also run with a backend that
lives outside the library. The strides of 700 answers are NumPy's.

Not checked: how fast any of it is. `isin` and the `unique` functions sort, and
`takeAlongAxis` writes an array of places first. They are on the list of the step *Faster loops*.
""", nkDone, "What was checked")

nbText: """
## What this changes for narry

- On the [coverage map](../../coverage/), the page that lists every function of the standard and whether narry has it, these groups are done: creation, manipulation, sets, searching, indexing, and linear algebra
  without its optional extension. Only `from_dlpack` is missing, which takes an array from another library's memory: it waits for narry's C interface.
- A joined array lies in memory as NumPy's does.
- The [user guide](../../guide/) has four new examples: tables with a pattern, choosing by row,
  sets, and moving items.
- An earlier post, [The first thirty functions](../the-first-thirty-functions/), set a rule: before adding a request, try to write the function with the ones there are. It has now held for seventeen more.

## Sources

- The Array API standard, [2025.12](https://data-apis.org/array-api/2025.12/), sections *Creation*,
  *Manipulation*, *Set*, *Searching*, *Indexing* and *Linear Algebra Functions*.
- NumPy 2.5.5, asked for every value and every stride here.
- The two rules for the order in memory are not in NumPy's documentation as far as I looked: they were written here
  and checked against its strides.
"""

nbSave
