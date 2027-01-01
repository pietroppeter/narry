<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A memory checker, and the bytes a failure kept

```yaml
did:
  - {kind: fixed, part: requests, what: "A refused operation gives its memory back on Nim 2"}
  - {kind: added, part: tests, what: "tools/lengi.sh runs the tests under a memory checker"}
  - {kind: rule, part: rules, what: "A call that can fail has a line of its own, never inside a constructor"}
```

## Point

narry was checked with lengi, an interpreter that watches every access to memory. It found one leak, on Nim 2 only. It is fixed. AddressSanitizer now runs on every push, lengi before each release.

## Facts

- The leak: 32 bytes for each operation that a backend refused, such as a whole number to a negative power. 1001 failures lost 32,032 bytes.
- The cause: in `Outer(inner: made())`, with `Outer` a `ref object`, Nim 2 reserves the new object before it calls `made`. If `made` raises, no variable holds the object, and it is never given back. Nimony gives it back.
- The fix: in 19 procedures, one for each kind of request to a backend, the call now has a line of its own before the constructor. `tests/test_pieces.nim` makes six operations fail 100 times each, as examples.
- No other error: 43 test files on Nim 2, 43 on Nimony, and the C program that uses the library.
- How lengi works: it interprets the program on a simulated memory. A pointer keeps the piece it belongs to, each byte knows whether it was written, and no address is used again. At the end, a piece that no variable leads to is a leak.
- The same leak under other tools, in seconds: Nim's `getOccupiedMem()` 0.01, AddressSanitizer 0.23, valgrind 0.79, lengi 4.25 (with the compilation, the others without).
- Bugs planted on Nim 2: lengi and valgrind found all four errors of memory. AddressSanitizer found three: it does not see numbers that were never written. Without a tool, a leak and a view of freed numbers went unnoticed. A diagonal that starts one item late is no error of memory: only a test noticed it.
- On Nim 2, valgrind and AddressSanitizer need `-d:useMalloc`: otherwise Nim divides large blocks itself, and they see only the blocks.
- On Nimony, one write past the end of a piece was seen by lengi alone, with both of Nimony's allocators (default and mimalloc), for the same reason.
- The whole suite, with compilation (lower is better): no tool 51 seconds, AddressSanitizer 3 minutes, one file after the other; lengi 6 on Nim 2 and 14 on Nimony, three files at a time; valgrind stopped after 20, in file 35 of 43.
- `tools/lengi.sh` takes a fixed commit of lengi (`f9f19b7`).

## Terms

- Leak: memory that was not given back and that no variable leads to.
- Backend: the part of narry that holds an array's numbers and computes with them.
- Allocator: the code that reserves memory for a program.

## Not known

- Not checked under lengi: the GPU backend, the Arraymancer backend, a `-d:release` build.
- Not tried: MemorySanitizer, heaptrack, the tools of a Mac.
- The fault was not reported to the Nim project.

## Links

- [lengi](https://github.com/MojzisekJan/lengi)
- [The fix, pull request 309](https://github.com/pietroppeter/narry/pull/309)
- `tools/lengi.sh`, `tools/asan.sh`, `reference/differences/constructor_that_fails.nim`
- [Nim 2 and Nimony](https://pietroppeter.github.io/narry/two-compilers/), [Upstream debt](https://pietroppeter.github.io/narry/upstream/)
