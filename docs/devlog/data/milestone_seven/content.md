<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Milestone M7: complete, for Nim and for Python

```yaml
did:
  - {kind: added, part: ci, what: "Installs of the package and of the library for C are tried on five systems before a release"}
  - {kind: fixed, part: functions, what: "full(5, 0.5) compiles"}
  - {kind: rule, part: rules, what: "A reason against an option is tried, or marked not tried"}
  - {kind: faster, part: ci, what: "A change to the site alone skips the library's jobs"}
```

## Point

Everything that narry 0.3.0 needs is built (27 December 2026); the new home page, the version and the release's post are left. Before the release, the Nim package, the Python package and the library for C were tried on five systems. The post also looks back at phase 6.

## Facts

- Complete means: every function of the Array API standard with its two extensions, and installation with nimble or pip.
- Five systems: Linux on Intel and ARM, Mac on Apple and Intel processors, Windows. On each: the 101 examples of the user guide on C and on JavaScript, our 202 tests on three Pythons (on Linux with two C libraries), scikit-learn's 770 tests, 1,467 or 1,468 of the standard's, and the library for C. No test failed with narry alone.
- Speed: a typical program takes 1.2 times NumPy's time in the cloud, 1.4 on a Mac, so NumPy is faster.
- Found by the rehearsal: the library for C was not tried on all five systems before a release (CI tests it on Linux). Now it is.
- Changed before the release: `full(5, 0.5)` did not compile (found while the guide for agents was written).
- The phase took less than a day: 18 steps, two of them finished before it opened, and 5 side quests. 62 commits, 13 of which change the library.
- What went well: version 0.2.1 tried the release process early, and other people's tests found cases ours missed.
- What went badly: a wrong reason given to Pietro (a second type of error does work on Nimony); all the tests ran for changes that could not break the library; the rules for agents reached almost 20,000 words; the guide for agents was tried only by agents that could read the project's rules; the stage has made no real second library.
- CI: 202 runs, 9 failed, none on `main`. A change to the site alone now skips the library's jobs: 7 minutes of machine time, not 38.
- New rule: a reason against an option is tried with a small program first, or marked *not tried*.
- Next is phase 7, *The first months*: 11 steps, 7 of them put off from phase 6, and milestone M8: version 1.0, names that stop changing.
- Pietro's answers: the release first, the Nim forum a day or two later; all 43 planned side quests stay.

## Terms

- Rehearsal: everything the release does, except publishing.
- Stage: the command that writes a new repository with our rules, tools and site.
- Nimony: the new Nim compiler.

## Not known

- Not tried: Windows on ARM, a GPU from NVIDIA or AMD, a real phone.
- The guide with agents that know nothing of narry.

## Links

- Data: `rehearsal.json`, `ci.json`, `history.json`, `phase.json`, beside this file
- [What narry took](https://pietroppeter.github.io/narry/devlog/what-narry-took/)
- [Roadmap](https://pietroppeter.github.io/narry/roadmap/)
