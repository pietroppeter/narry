<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# One array, two backends

```yaml
did:
  - {kind: added, part: words, what: "One array type, whose dtype and backend are values read when the program runs"}
  - {kind: added, part: requests, what: "Concepts that check what a backend can do"}
```

## Point

narry is an array library for Nim. Its first array is one type, `Array`, that carries its dtype and its backend as values read when the program runs. Concepts check the backends inside the library. On C the choice costs a few nanoseconds per call on arrays of four numbers. True of 24 December 2026.

## Facts

- `Array` is a variant object over a closed enum of backends. One module, `backend.nim`, reaches each with a `case`. Functions of the standard are written once above it.
- Two toy backends: `toy` computes at once; `tape` records operations and runs them when the numbers are read. The tape shows that a backend may lack a capability (it has no indexing) and that dtype and shape must be known without computing.
- Three concepts, nine procedures: `Stored`, `Elementwise`, `Indexed`. Elementwise operations are two enums.
- `Values` (a dtype, a shape, three wide seqs) carries numbers in and out of a backend.
- Promotion follows NumPy, except `uint64` with a signed integer, which is refused. It agrees on 161 pairs of dtypes; 8 are refused.
- Each backend passed the conformance test against NumPy's stored answers that day: 165 cases, 16,404 values, on Nim 2, Nimony and JavaScript.
- Adding two arrays of 4 numbers on C (less is better): 31 ns with nothing chosen, 37 with dtype and backend chosen, 41 through a table of functions, 240 on the toy. On 10,000 numbers the direct way and the table take the same time.
- On JavaScript, with 10,000 numbers, choosing the dtype makes the call 1.7 times slower, and choosing the backend 1.8 times more. The second is Nim copying an object that is returned inside another; the cause of the first was not looked at separately.
- 300 small functions generic over the backend take 17% longer to compile on Nim 2 and 30% on Nimony than with one type.
- A failure raises `ArrayError` on both compilers; `-d:narryStop` stops the program instead. On Nimony whatever can raise is marked.
- A prototype opens the set of backends: a macro writes the `case`s from a list given at build time.
- Pietro accepted decisions 0018 (the concepts) and 0019 (failures), and left the open set to a later step.

## Terms

- Backend: what holds an array's numbers and computes with them.
- Concept: a list of procedures that a type must have.
- Referee: NumPy's stored answers, which narry is compared with.

## Not known

- Why the third backend made the prototype faster; why choosing the dtype costs 1.3 times on 10,000 numbers on Nim 2.
- Not checked: a browser, Nimony's JavaScript, a backend behind a C interface.

## Links

- `measurements.json`, `ladder.nim.in`, `measure.py` and `open/`, beside this file
- [The reference CPU backend](https://pietroppeter.github.io/narry/devlog/the-reference-cpu-backend/)
- [Decisions](https://pietroppeter.github.io/narry/decisions/) 0011, 0012, 0014 to 0016, 0018, 0019
