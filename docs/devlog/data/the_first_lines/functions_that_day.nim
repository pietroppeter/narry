## Pieces of the library as they were on the day of the post: `gatherLists`, which `asarray` calls, and `zeros` with `like`, from src/narry/functions.nim at
## the commit cb90a63.

proc gatherLists[T](v: var Values; x: openArray[T]; axis: int) {.canFail, checkedLater.} =
  ## The numbers of a list, or of lists in it, one after the other, and the length of each axis.
  if axis == v.shape.len: v.shape.add x.len
  when T is float or T is int or T is bool or T is Complex[float]:
    putNumbers(v, x)
  else:
    if x.len == 0 and axis + 1 == v.shape.len:
      let none = default(T)               # no row to ask for its length: its type says how deep it is
      gatherLists(v, none, axis + 1)
    for k in 0 ..< x.len:
      if axis + 1 < v.shape.len and x[k].len != v.shape[axis + 1]:
        notARectangle(k, x[k].len, v.shape[axis + 1])
      gatherLists(v, x[k], axis + 1)

proc zeros*(n: int; like: Array): Array {.canFail.} =
  result = filled(dtype(like), @[n], scalar(0), backend(like))
