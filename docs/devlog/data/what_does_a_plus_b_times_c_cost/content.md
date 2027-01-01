<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# What does `a + b * c` cost?

```yaml
did:
  - {kind: found, part: typed, what: "Writing a sum over a temporary array removes most of what the temporary costs"}
```

## Point

An array library computes `b * c` into a whole temporary array, then adds `a`. On a million float64 this takes 1.7 times the one loop a programmer would write. Writing over the temporary removes most of the cost; working in blocks of 1024 items, or joining the loops at compile time, removes all of it on C.

## Facts

Times are nanoseconds per item on a million float64, on C, on one virtual machine; lower is faster.

- By hand: one loop 1.6, two loops with a temporary 2.6. In a browser 3.5 and 6.1.
- A new array of a million floats costs about 0.4, the second walk through memory about 0.7.
- The sum written over the temporary: 1.8. Two loops, 1024 items at a time: 1.6.
- narry's `a + b * c`: 3.5. NumPy's: 1.5, because (as we read it) NumPy since 1.13 writes over a temporary that nobody else holds.
- narry's `t += a` is slower than the expression (4.7): it computes a new array and copies it.
- Ten items, whole expression: 16 nanoseconds by hand, 308 in narry, 563 in NumPy. One more operation of narry adds about 142, almost none of it arithmetic. An array is six pieces of memory.
- Toys that get the loop back: joined by a macro 1.5, recorded and run in blocks 1.5, recorded and run item by item 9.2. In a browser the blocks take 8.2, more than two loops by hand.
- Nimony's plugin `avoidtemps` rewrites `a*b + c - d` as one copy and three operations in place: 4.0 becomes 2.3. It leaves `a + b * c` alone, because it starts from the leftmost operand.
- It cannot go on narry's `Array`: it needs `x = a` to copy, and arrays share. On a toy type that holds a reference it overwrote an operand without an error.
- With `nim js`, `result = newSeq[T](n)` copies the seq it has just made; `newSeq(result, n)` does not.
- For the roadmap, best gain for the work first: write over temporaries, `+=` in place, blocks for the recording backend, one loop at compile time.

## Terms

- **Temporary**: the array of `b * c`, which only the sum reads.
- **Tape**: narry's backend that records operations and runs them when the numbers are read.
- **Type plugin**: a program that Nimony's compiler runs on every module that uses a type.

## Not known

- Why narry's expression costs more than twice one operation.
- Why the blocks gain less in a browser.
- Why the plugin leaves a reference type alone.
- narry was not timed on Nimony, nor views, broadcasting or mixed dtypes.

## Links

- avoidtemps: https://github.com/nim-lang/nimony/blob/26f2211905e14a2dd85bf632e31a509c88907201/lib/std/deps/avoidtemps.nim
- NumPy 1.13.0 notes: https://numpy.org/doc/stable/release/1.13.0-notes.html
- NumExpr: https://github.com/pydata/numexpr
