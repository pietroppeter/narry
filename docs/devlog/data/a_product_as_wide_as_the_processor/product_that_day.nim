## The procedure that chooses a loop for a product, and what it asks, as they were on 26 December 2026: a part of
## src/narry/backends/cpu/product.nim at commit f068aa2. The post shows them from here; nothing compiles this file.

const wideHere* = defined(amd64) and (defined(gcc) or defined(clang)) and not defined(js) and not defined(nimony) and
                 not defined(narryPlainProduct)
  ## Whether the product of two tables can go in blocks with a kernel as wide as the processor (`wide.nim`).

const wideFrom = 1728
  ## From this many multiplications on, a product of two tables goes in blocks (measured: the post A product as wide
  ## as the processor).

proc rowsMultiplied*[T: Plain](p: MatPlan; x, y, z: Row[T]; none: T) =
  ## The product of each matrix of the left stack with the one of the right stack, into `z`. Each item of the answer
  ## is a row of the left matrix times a column of the right one, its products added from the first to the last:
  ## every loop here keeps that order for each item, and so its bits. They differ in which items they take together,
  ## chosen by the shape and by how the left side lies in memory (the post A table times a vector).
  let m = p.m
  let few = m <= fewColumns and p.n >= enoughRows
  # In a browser only `float64` is a number of the engine's own, and for the other dtypes these loops were now faster,
  # now twice as slow, with the order the engine met them in. There they keep the two loops they had.
  const all = (when defined(js): T is float64 else: true)
  var t = 0
  while t < p.xs.len:
    if all and m == 1 and p.xr == 1 and p.n >= 8: sumsTogether(p, t, x, y, z, none)
    elif m == 1 or (all and few and p.xc == 1): sumsOfRows(p, t, x, y, z, none)
    elif all and few and p.xr == 1 and p.n >= 8: turned(p, t, x, y, z, none)
    else:
      when wideHere and (T is float64 or T is float32):
        if p.n >= wideTall() and p.k >= 2 and p.n * p.k * m >= wideFrom:
          wideProduct(p.n, p.k, m, x, p.xs[t], p.xr, p.xc, y, p.ys[t], p.yr, p.yc, z, t * p.n * m)
        else: rowsTogether(p, t, t * p.n * m, x, y, z, none)
      else: rowsTogether(p, t, t * p.n * m, x, y, z, none)
    t = t + 1
