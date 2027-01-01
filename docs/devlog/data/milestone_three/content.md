<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Milestone M3, and a look back at phase 2

```yaml
did:
  - {kind: added, part: functions, what: "183 of the 187 names of the standard's core, with NumPy's values"}
```

## Point

M3 is reached: narry has the core of the Array API standard, with NumPy's values on Nim, Nimony and JavaScript. Phase 2 kept its plan of 14 steps, in one night, and agents made most of the choices.

## Facts

- Of 187 core names, 183 are done. Three are DLPack's, which wait for the C ABI. `__array_namespace__` is left out, because Nim's compiler finds the functions of an array from its type (decision 0063).
- When the last build step was done, seven rows were still open, because no step had them. Six are done with this post: `dtype`, `shape`, `ndim`, `size`, `device`, `to_device`.
- The proof runs on the page: 19,356 calls to 182 functions on each of two backends, 417,716 numbers, none wrong.
- Speed on a million numbers, compiled to C (lower is better, NumPy in brackets): `a + b` 0.9 ns a number (0.9), `a[mask]` 2.0 (4.1), `argmax` 0.6 (0.3), `sort` 78 (61), `exp` 4.5 (0.8), `nonzero` 6.2 (0.7), `uniqueValues` 74 (6.8). For `exp` and the sort behind `uniqueValues` NumPy has vector code, worth borrowing. In a browser a few things became slower.
- The phase: 34 merges in three hours and a quarter, and 8 side quests beside the steps.
- Went well: the plan held; research came before the hard choices; NumPy's answers were in files before the code.
- Went badly: writing over an operand gave a wrong `maximum(t, t + a)` on Nim 2, a case that the research's thirteen did not include; two changes, right alone, broke the pages together; more than a third of the merges were claims.
- The agents made 30 choices. On 25 December Pietro answered the four that programs will rely on, and changed none: casts to the nearest integer, `-x ^ 2` as Nim reads it, public `pick` and `takeWhere`, `meshgrid` with a list.
- CI: 155 runs, 23 cancelled, 2 failed for a real reason. A push waits about two minutes.
- New rules: a phase's plan checks that all its milestone counts belongs to a step; research tries a design on the hardest cases, on each compiler; a proposed decision names the one thing to look at.
- Next is phase 3, using the library on scikit-learn and SciPy; linear algebra follows (decision 0066).

## Terms

- Core: the standard without its extensions, linear algebra and Fourier transforms.
- Coverage map: the page with a row for each name of the standard.
- `bkCpu` computes at once; `bkTape` records, and computes when a number is read.
- Claim: a merge that says on the roadmap whose a step is.

## Not known

- Pietro's view of the agents' other choices, on which later steps are built.

## Links

- [Every loop over plain rows](https://pietroppeter.github.io/narry/devlog/every-loop-over-plain-rows/)
- [An array nobody can name](https://pietroppeter.github.io/narry/devlog/an-array-nobody-can-name/)
- [Two ways from here](https://pietroppeter.github.io/narry/devlog/two-ways-from-here/)
