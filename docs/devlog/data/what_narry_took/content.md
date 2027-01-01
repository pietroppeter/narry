<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# What narry took

```yaml
did:
  - {kind: found, part: records, what: "97 hours, 108 threads, about 2,349 dollars at list price"}
  - {kind: open, part: rules, what: "The working rules grew to 19,708 words, and should be shorter"}
```

## Point

Building narry took 97 hours, 108 threads of Claude and tokens worth about $2,349 at list price, from 23 December to 27 December 2026, 19:40 UTC. It was about twice the lines we had guessed, in fewer days of work.

## Facts

- 390 pull requests merged, 150 posts, 225 of the 226 names of the Array API standard.
- Seven phases. The densest is phase 3 (using the library, 4.2 hours, $216). The longest and most expensive is phase 4 (linear algebra and much else, 25.6 hours, $654). Phase 6 was still open.
- Cost by kind: side quests 25%, build threads 19%, the main line 17%, research 14%, tools and site 12%, coordination 9%, releases 5%.
- 27,962 lines of Nim in the library, 6,825 in its tests, 105,440 under `docs/`.
- 96% of the tokens are the same text read again, which is cheap. Writing is 19% of the cost.
- The working rules grew from 3,092 words to 19,708.
- Pietro: at least 442 messages, 365 decisions on record, 34 of them corrections. His attention: 10 to 20 hours by his own estimate; ours was 21, the least 10, the most 47.
- Estimate for the array library with a binding to BLAS and LAPACK: 15,000 to 23,000 lines and 8 to 13 thread-days. It took 34,787 lines and 6.6. More lines, because of a GPU, a library for C, a recording backend and our own solvers.
- His review was mostly not the bottleneck: a thread merges its own work when the tests pass, half of the pull requests within 7 minutes.
- Still ahead: 335,000 to 405,000 lines, by the estimate.
- Otherwise: plan the phases on the first day; let a newcomer try the library earlier; benchmark earlier, and run all of it; claim a step without a pull request (62 commits only claimed); shorter rules; fewer side quests at once.

## Terms

- Thread: one conversation with Claude that has a goal.
- Main line: the thread that planned the phases and built many steps.
- Thread-day: one thread at work for a day, tests included. The 6.6 counts the main line and the threads that built, from first sign to last, waiting included; all threads together give 33.0.
- Side quest: a small project that uses the library for something playful, or tells a piece of its history.

## Not known

- What was paid.
- His hours were not measured, and his messages are a minimum.
- The cost of each phase is worked out from the commits, not read.

## Links

- `usage.json`, `phases.json`, `repo.json`, `prs.json`, `said.json`, `attention.json`, `estimate.json`, beside this file
- [What two releases took](https://pietroppeter.github.io/narry/devlog/what-two-releases-took/)
- [The estimate](https://pietroppeter.github.io/claude-artifacts/scipy-sklearn-nim/)
- [Human decisions](https://pietroppeter.github.io/narry/human-decisions/)
