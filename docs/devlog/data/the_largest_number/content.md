<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The largest number

```yaml
did:
  - {kind: faster, part: cpu, what: "max on a million float32 takes half the time or less, on Linux and on a Mac"}
```

## Point

`max` on a million `float32` took up to 5.4 times NumPy's time, because the loop asked at every number whether it had met a NaN. The new loop keeps the largest in one list of 32 notes and a NaN in another, so the two questions do not wait for each other. One loop is fast with gcc and clang.

## Facts

Nanoseconds a number for a million numbers, lower is better: before, now, NumPy.

- `max`, `float32`: Linux on Intel 0.34, 0.16, 0.12; Linux on AMD 0.35, 0.13, 0.07; a Mac's M1 0.28, 0.09, 0.06.
- `max`, `float64`: 0.37, 0.33, 0.26; 0.39, 0.29, 0.14; 0.30, 0.24, 0.14. The gain is smaller, probably because one instruction compares two `float64` and four `float32`; not measured.
- `min` has the same loop and was timed only for `float64`.
- A row with a NaN has NaN as its largest, in NumPy and in narry. So keeping the larger of two takes two questions: `if a > b or a != a: a else: b`.
- If the second list ends with a NaN, the old loop goes over the row again: such rows take longer than before.
- Tried in C (`tries.c`), a million `float32`, gcc on Linux and clang on a Mac: before 0.31 and 0.26; two lists of 8 notes 0.46 and 0.17; of 32 notes 0.13 and 0.09.
- Finding a NaN by a sum of `x * 0` was as fast. It was left out because infinity times 0 is a NaN too.
- Not used in WebAssembly: Emscripten's clang (23) stops with an error of its own on the loop. clang 18 takes a small version in C.
- Rows shorter than 128 (there the new loop is slower: 0.68 against 0.49 for 100 `float32` in C with gcc), whole numbers, JavaScript, `argmax` and `argmin` keep the old loops.
- Checked: a NaN and an infinity in seven places of rows of 127 to 300 numbers, `float64` and `float32`, every backend, Nim 2 and Nimony.
- When the largest is zero and the row has `0.0` and `-0.0`, another of the two may come back than before.
- NumPy uses, on a Mac, an instruction that keeps a NaN by itself, and on Intel and AMD registers two or four times as wide. narry does that only for the matrix product (decision 0096).

## Terms

- NaN: "not a number", what `0/0` gives.
- Notes: the running answers, one for each place in a group of 32 numbers.

## Not known

- Why gcc needs 32 notes: the guess is that it takes a list of 8 apart into single numbers. We did not read the compiler.
- Times on a laptop: this Mac is one of GitHub's.

## Links

- [The slow loops, one reason each](https://pietroppeter.github.io/narry/devlog/the-slow-loops/)
- [Upstream debt](https://pietroppeter.github.io/narry/upstream/)
- `tries.c`, `measured.json`, `tests/test_short_rows.nim`
