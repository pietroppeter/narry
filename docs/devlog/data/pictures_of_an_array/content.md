<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Pictures of an array

```yaml
did:
  - {kind: found, part: posts, what: "Five ways in which people draw an array's memory, and a picture that shows a stride as a jump"}
```

## Point

How people have drawn an array's memory, strides and broadcasting, and the same pictures made in Nim. The main one draws a stride as a jump between two tiles of memory, for every axis of any array, and the reader can press it. narry had no array yet, so the post has a toy array of its own.

## Facts

- Five ways of drawing keep coming back:
  - memory with a header (NumPy's reference; the 2020 NumPy paper adds a stride as an arrow, for one axis)
  - the table beside its row in memory (Rougier, *From Python to NumPy*, 2017)
  - colour that follows the item (Alammar, 2019)
  - ghost cells for broadcasting (NumPy's guide; VanderPlas, 2016)
  - the array shown as an image (the einops tutorial, 2018; Tensor Puzzles, 2022)
- The toy is a buffer, a shape, strides and an offset. An item is at the offset plus the sum of each index times its stride.
- Transpose, slice, broadcast and sliding windows change only shape, strides and offset. Nothing is copied.
- This post's drawing code later became narry's `draw`.
- Broadcasting is a stride of 0: the same item is read again.
- `np.arange(12).reshape(3, 4).T.reshape(12)` has to copy, because no single stride reads the memory in that order. `np.arange(12)[::2].reshape(2, 3)` is still a view.
- NumPy's rule for a reshape without a copy pairs runs of old and new axes that hold the same number of items, and asks that each old run be one even walk.
- The toy gives NumPy 2.5.5's answer on all 1096 chains of up to three operations from `np.arange(12)`.
- A picture of a fish, 12 by 16 tiles: a reshape to other row lengths tears it, a transpose turns it.
- Kensuke Koike's pasta machine collage (2018) is a slice with a step: `dog[:, 0::2]` and `dog[:, 1::2]`, then the same across. The four small dogs are views of one array.
- For narry: strides in items or bytes is a choice to make and document; the reshape rule is ported; Nimony wants proof that a variable was given a value; a page can hold a program compiled with `nim js`; a side quest can come early with its own toy.

## Terms

- **Stride**: how far one step along an axis goes in memory, here in items; NumPy counts bytes.
- **View**: an array that reads another array's memory.
- **Ghost cell**: a cell that is drawn but is not in memory.

## Not known

- Two web searches found no page where a reader presses an operation and sees the memory. That does not prove there is none.
- Not tried: empty arrays, Fortran order, more than three axes, browsers other than Chromium.

## Links

- Code: `toy.nim`, `reshape_rule.nim`, `explorer.nim`, `numpy_cases.py` in this folder
- [NumPy's figure](https://numpy.org/doc/stable/reference/arrays.html), [the 2020 paper](https://www.nature.com/articles/s41586-020-2649-2), [Rougier](https://www.labri.fr/perso/nrougier/from-python-to-numpy/)
