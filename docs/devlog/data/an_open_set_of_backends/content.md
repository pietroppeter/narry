<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# An open set of backends

```yaml
did:
  - {kind: added, part: requests, what: "A program can add a backend of its own when it is built"}
  - {kind: added, part: tests, what: "tally, a backend that lives outside the library"}
```

## Point

A program can add a backend of its own when it is built, and narry calls it as directly as `cpu` and `tape`. A macro writes the branches from a list. True of 24 December 2026.

## Facts

- `-d:narryBackends=tally` adds the backend `tally`, which becomes `bkTally`. The program has a module `narry_backends` that imports and exports it.
- Decision 0015 had chosen a `case` with a branch per backend over a table of functions, to avoid an indirect call. The branches were in the source, so another package could not add one.
- The macro `declareBackends` writes the enum `Backend`, the type `Array`, and for each of the 33 requests a procedure with a branch per backend.
- Everything follows from the name: `TallyArray`, `emptyTallyArray()`, `tallyCapabilities`. A registration call would come too late, because narry is compiled before the modules that import it.
- A backend says what it can do in a set, because neither compiler names the missing requirement of a concept. One that says `capIndexed` and lacks a request does not compile.
- `tally` lives in `tests/outside/`, computes with the CPU backend and counts requests. `mean(t * 2)` takes 3. It passes 6,020 of 6,020 cases on Nim 2, JavaScript and Nimony: NumPy's bits, or a few units in the last place away for `exp`, `log`, `sin`, `cos`, `matmul`.
- A call takes as long as before: the fastest of five runs moved up by at most 5%, while two runs of the same build differ by up to 103%, on a shared machine.
- `tally` is slower than `cpu` mostly on JavaScript (adding 4 numbers: 1,727 ns against 1,156), because of the object around its answer.
- On Nimony a macro is a program of its own: its body has only strings and integers, it reads the switch itself, and an `import` it writes is not found. A type it declares is unknown further down the same module, so the macro is called in `dispatch.nim` and `backend.nim` imports it.
- The Reference documents names that a macro writes where `backend.nim` exports them again.
- CI runs the tests three more times: 6, 5 and 13 seconds.
- Pietro accepted decision 0037. The argument against it: two libraries cannot register their backends themselves; the program names both in its build.

## Terms

- Backend: what holds an array's numbers and computes with them.
- Request: one of the operations the library asks of a backend.
- Capability: a set of requests a backend says it answers, checked by a concept.

## Not known

- Two backends from outside in one build, one that lacks a capability, an installed package, one behind C.

## Links

- `measured.json`, `written.txt`, `demo.nim` and `conformance.txt`, beside this file
- [Backends](https://pietroppeter.github.io/narry/backends/), how to add one
- [One array, two backends](https://pietroppeter.github.io/narry/devlog/one-array-two-backends/), with the prototype
- [Decisions](https://pietroppeter.github.io/narry/decisions/) 0015 and 0037
