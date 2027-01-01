<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The price of a small array

```yaml
did:
  - {kind: found, part: cpu, what: "Adding ten numbers takes 234 ns, and three needless copies are a good part of it"}
```

## Point

Adding ten numbers to ten numbers takes the loop 3.2 ns and narry's `a + b` 234 ns, compiled to C. The post times each part of that price. Three needless copies and one object account for much of it, and a patch of about twenty lines removes the copies and stops making the object twice.

## Facts

- For ten float64, in nanoseconds (lower is better): Eigen 14, xtensor 22, Julia 35, xtensor's `xarray` 44, narry 225, NumPy called from Python 342. Half of it is arithmetic only at about 337 items.
- The faster libraries know the dtype, and most of them the number of axes, before the program runs. narry finds the dtype, the shape and the backend while it runs, by choice.
- An array is six pieces of memory: `Array`, `CpuArray`, shape, strides, `Buffer`, numbers. Our notes had said four. `a + b` asks for nine: three are copies of the shape and of two strides.
- What each part adds on C: new numbers 15 ns, the dtype 8, shape and strides 39, the backend 16, the three copies 40, the walk 52, the rest of the library 60 (not split further).
- The copies came with the step that stores an answer in the memory order of its arguments. A small addition went from 169 to 235 ns (two more steps are in the difference). No test looks at time.
- In a browser `a + b` takes 1,051 ns, and 69% of it is the object `Walk`, which Nim's JavaScript copies field by field.
- `a + 1.0` makes a whole array for the number: 20 pieces, 1.8 times `a + b`. NumPy is clearly faster on `a[2 .. 5]`, `a[3]` and `t += a`.
- The patch, tried on a copy: 1,078 to 198 ns in a browser, 235 to 173 on C, 34% less on Nimony, six pieces instead of nine. All tests pass. It is left to the step *Faster loops*.
- Toys with the shape and the strides inside the array take 48 ns on C, against 82 as today, and 41 with one object less. In a browser they are slower than today's.

## Terms

- Piece of memory: one request to the memory allocator.
- Walk: the visit to the items one after the other.
- Backend: the part of narry that stores the numbers and computes.

## Not known

- How much the patch helps with two axes: it was not timed.
- Why the toy arrays are slower in a browser: probably a small fixed array inside an object is copied too.
- The machine is not quiet: distrust differences under a tenth.

## Links

- `ladder.nim`, `bench.nim`, `versions.nim`, `cheaper.patch`, `measured.json`, beside this file
- [What does `a + b * c` cost?](https://pietroppeter.github.io/narry/devlog/what-does-a-plus-b-times-c-cost/)
- [What the formulas waited for](https://pietroppeter.github.io/narry/devlog/what-the-formulas-waited-for/)
