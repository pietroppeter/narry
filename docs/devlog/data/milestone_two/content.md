<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Milestone M2, and a look back at phase 1

```yaml
did:
  - {kind: added, part: functions, what: "The formulas of a logistic regression give NumPy's values on the three targets"}
  - {kind: rule, part: rules, what: "Five rules about how the work is planned and split"}
```

## Point

The formulas of a logistic regression, typed as a user types them, give NumPy's values on Nim, on Nimony and on JavaScript, and a seed gives NumPy's random numbers (24 December 2026). Phase 1 reached this milestone, but it was messy, and five rules follow from that. The split into phases holds.

## Facts

- Proof on the page: five formulas (linear predictor, sigmoid, loss, gradient, one step of gradient descent) on both backends, at most 2 units in the last place from NumPy. Up to 4 are allowed with a matrix product, an `exp` or a `log`.
- Random numbers: uniform floats, whole numbers, shuffles and choices are NumPy's bits on the three targets. Normal and exponential draws go through a logarithm: the same bits compiled to C on Linux. About 3 in 100 normal draws and 7 in 100 exponential ones differ on JavaScript and on Nimony, by at most 3 units.
- Built by then: 54 of the 187 names of the standard's core, 56 more started; 31 posts, 36 decision records.
- What went well: NumPy's answers were stored before the first function was written; every step had its post; two side quests gave measurements that phase 2 uses; CI takes about a minute.
- What was messy:
  - The phase started with 5 steps and held 19 at most: new steps went into it because the later phases were only outlines. 8 were moved out on its last day.
  - `@` was proposed for the matrix product before the research on other libraries, which led to `∙`.
  - One step collected all the leftovers.
  - Threads edited the same roadmap file.
  - No step owned the milestone.
- Rules: a new step goes to the phase it belongs to; research comes before a proposal on syntax; a phase opens with a plan and ends with its milestone; no step collects leftovers (new); numbers and letters are given with the task (new).
- Pietro took 70 decisions in the phase, 46 of them his own.
- Question for Pietro: use the library before building linear algebra? His answer, 25 December 2026: "using" (decision 0066).

## Terms

- Target: C, JavaScript (both through Nim 2) or Nimony, the new Nim compiler.
- Backend: the part of narry that stores the numbers and computes with them. `bkCpu` computes at once, `bkTape` records and runs later.
- Unit in the last place: the distance from a float to the next one.
- Referee: the program that compares narry with NumPy's stored answers.

## Not known

- How many merges had a conflict.
- That scikit-learn's optimiser (L-BFGS-B) needs no decomposition was not checked.

## Links

- Data: `history.json`, `history.py`, beside this file
- [The plan for phase 2](https://pietroppeter.github.io/narry/devlog/the-plan-for-phase-2/)
- [How array formulas are written](https://pietroppeter.github.io/narry/devlog/how-array-formulas-are-written/)
- [The same random numbers](https://pietroppeter.github.io/narry/devlog/the-same-random-numbers/)
