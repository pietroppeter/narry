<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The reference CPU backend

```yaml
did:
  - {kind: added, part: cpu, what: "The CPU backend: shared numbers, views that copy nothing, and a loop chosen once for each call"}
```

## Point

On 24 December 2026 a real CPU backend replaced narry's toy one. An array is a shape, strides and an offset over a shared buffer of numbers, so views copy nothing, and a loop is chosen once per call and not once per number.

## Facts

- A buffer is a `seq` of the dtype's own type, because the code must run in a browser too, without pointers.
- It agrees with NumPy on 632 cases of the referee and on the layout of 1,096 chains of views, on Nim 2, Nimony and JavaScript. The tape backend, which had no views that day, passed 455.
- Templates write one loop for each dtype and operation. Two arrays are walked in as few straight runs as possible. A broadcast axis has a stride of 0.
- Adding `float64` arrays, nanoseconds per number, lower is better, by hand, new backend, toy:
  - a million, C: 1.4, 2.0, 5.6; JavaScript: 14.4, 12.7, 38.0
  - ten thousand, C: 0.5, 1.6, 1.5
- On C much of the gap to the loop by hand is Nim's checks: 3.2 times with them, 1.3 without.
- Adding two arrays of 4 numbers takes 157 ns on C and 1.6 microseconds on JavaScript, because each array is several pieces of memory.
- `int8` on JavaScript is slower than the toy: 85 against 64 ns. The likely cause is 64-bit integers, not profiled.
- Views cost within 10% of plain blocks on C. On JavaScript reversed and broadcast arrays cost about a third more.
- Reading one number as a `Scalar`: 7.3 ns on C against 31 for the toy; slower than the toy on JavaScript.
- One loop for `x * y + z` would be 3.9 times faster on C at a million. What prevents it is that each operator computes at once, not the choice of the backend at run time.
- Decisions: read-only is a mark on the numbers, for good (0020); strides count items, not bytes (0021); one element is a `Scalar` (0022); `Array` is a reference (0023). Pietro accepted the last three that day.

## Terms

- **View**: an array that reads another's buffer.
- **Strides**: how many items to step in the buffer along each axis.
- **Variant**: an object whose fields depend on a value.
- **Values**: the library's exchange format, 64 bits a number.
- **Tape**: the backend that writes operations down and computes later.

## Not known

- Why the toy is slower at a million numbers.
- Speed in a real browser (Node was used) and on another machine.
- Whether a typed array becomes the buffer in a browser: faster for large answers, slower for small ones.

## Links

- [One array, two backends](https://pietroppeter.github.io/narry/devlog/one-array-two-backends/), [Pictures of an array](https://pietroppeter.github.io/narry/devlog/pictures-of-an-array/)
- `measured.json`, `once.json`, `measure.nim`, `typed.nim`
- NumPy's `shape.c`, for the reshape without a copy
