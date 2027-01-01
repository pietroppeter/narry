<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Are smaller strides faster?

```yaml
did:
  - {kind: found, part: cpu, what: "Summing by columns is slower than by rows once the array is large, and a side of 1,024 is ten times slower than one of 1,000"}
```

## Point

Summing an array of float64 by columns is slower than by rows once the array is big, and costs about the same while it is small. The stride is not the whole reason: by columns, a side of 1024 is ten times slower than one of 1000. The question is Pauli Virtanen's.

## Facts

Times are nanoseconds per item, lower is faster, on one virtual machine with caches of 48 KB, 2 MB and a very large third one.

- Plain loops on C, by rows and by columns: side 250, 0.6 and 0.6; side 1000, 0.7 and 1.1; side 4000, 1.1 and 8.9 (7.8 times). In a browser on a `Float64Array` at 4000: 3.0 and 10 (3.4 times).
- By columns, side 1024 costs 11 and side 1000 costs 1.1. A column of 1024 rows uses 16 of the 2048 shelves of the second cache, which hold 256 lines; a column of 1000 uses 1000 shelves.
- Cachegrind, which simulates the caches and counts, confirms it. By columns, reads of a hundred that go past the second cache: 12 at side 1000, 100 at side 1024.
- A line is fetched whole: over 128 MB, reading every eighth item takes 12 ms and every second one 14 ms.
- 20 000 items at a stride of 32 cost 11 each, at a stride of 33, 0.8. Virtanen's 67 costs 1.3.
- narry's `sum` of a transposed array costs what the sum of the array costs, because it adds in NumPy's order, the smallest stride in the inner loop.
- narry's `aT + aT` takes 4.2 times `a + a` at side 4000 and 7.5 times at 1024, because `+` walks its answer row by row. NumPy takes 1.2 times and the same, because it walks the operands as they lie.
- `a + aT` is slow in both: 11 in narry, 7.5 in NumPy, at side 4000.
- That, and the sum down the columns (3.4 times the sum along the rows), went to the roadmap step *Faster loops, and what is left*.
- A benchmark should time sizes that are powers of two and sizes that are not.

## Terms

- **Stride**: how far apart in memory two neighbours of an array are.
- **Line**: the 64 bytes, 8 float64, that a processor fetches at once.
- **Shelves** (*sets*): the parts of a cache; the place of a line in memory decides its shelf. A shelf holds a few lines (*ways*).

## Not known

- Why the sides 2000 and 4000 are so much slower by columns than 1000: by the toy's count their lines stay in the second cache. The processor's table of memory pages may be too small; not checked.
- Why narry's sum down the columns is slower than along the rows.

## Links

- Advanced NumPy: https://github.com/scipy-lectures/scientific-python-lectures/blob/main/advanced/advanced_numpy/index.md
- Cachegrind: https://valgrind.org/
