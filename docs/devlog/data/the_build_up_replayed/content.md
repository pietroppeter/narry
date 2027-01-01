<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The build-up, replayed

```yaml
did:
  - {kind: added, part: posts, what: "A slider over the history of the roadmap and of the functions"}
  - {kind: found, part: records, what: "Half of the steps were done within five hours of being written down"}
```

## Point

A slider goes from the first commit of narry (23 December 2026, 18:51 UTC) to just after the release of 0.3.0 (28 December, 05:24 UTC). It shows the steps of the roadmap and the functions of the Array API standard as they were written down, started and done. Most of the plan was written while the work went on.

## Facts

- The data is git's history: every version of `docs/data/roadmap.json` and `docs/data/coverage.json`, read by `history.py` in half a minute.
- On the first evening the roadmap had 13 of its 127 steps (side quests not counted). Half of the steps that are done were done within about 5 hours of being written down.
- Phases 4 to 7 had a few tiles on the 24th. Phase 5, arrays on a GPU, had none before the 26th.
- 225 functions are done: half of them 28 hours after the first commit, 179 on the 24th alone. A function is a few lines once a backend answers a few basic requests: `mean` is a sum and a division.
- The first research, the tests against NumPy and the first backend came before nearly all the functions. Work on speed and on wrong answers came after.
- The library had 21,193 lines at the end of the 25th and 27,965 at the end of the history. There are 150 posts, 45 of them on the 26th, the most of any day.

| December | steps | side quests | functions | posts | lines at the end |
|---|---|---|---|---|---|
| 23 | 6 | 0 | 0 | 6 | 11 |
| 24 | 26 | 11 | 179 | 37 | 14,896 |
| 25 | 31 | 10 | 24 | 37 | 21,193 |
| 26 | 32 | 15 | 19 | 45 | 27,300 |
| 27 | 18 | 6 | 3 | 24 | 27,965 |
| 28, to 05:24 | 1 | 0 | 0 | 1 | 27,965 |

- A replay needs a roadmap that is data, in git, with a name for each step that never changes.

## Terms

- Step: one well defined piece of work on the roadmap. A tile is hidden before it is written down, then empty, half full while an agent works on it, and full when done.
- Done: the pull request was merged, a little after the work itself.
- Backend: the part of narry that stores the arrays and computes with them.

## Not known

The figure does not show the 34 steps and side quests that were merged into another or dropped, the phase a step was in before it moved (phases 3 and 4 swapped numbers on the third day), or who decided.

## Links

- [Roadmap](https://pietroppeter.github.io/narry/roadmap/), [Human decisions](https://pietroppeter.github.io/narry/human-decisions/)
- [Eigenvalues that were lost](https://pietroppeter.github.io/narry/devlog/eigenvalues-that-were-lost/), [What two releases took](https://pietroppeter.github.io/narry/devlog/what-two-releases-took/)
