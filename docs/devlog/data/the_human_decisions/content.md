<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The human decisions

```yaml
did:
  - {kind: added, part: records, what: "A short record of what Pietro decides, apart from the decision records"}
```

## Point

narry, an array library for Nim, is written by coding agents, and one person, Pietro, decides. This step made a short record of what he decides, in YAML, apart from the decision records. It filled the record for phases 0 and 1, to try its classes on real decisions and see where they fail. The agent that wrote the post wrote and classed the entries. narry computes nothing here.

## Facts

- 106 decisions in about 22 hours, 23 and 24 December 2026. 70 (66%) were his own, 29 an ok to what an agent recommended or had built. 49 ended in a decision record.
- He leads on the work: 19 of 23 rules and 19 of 19 requests for something new are his own. Of 40 decisions about the design of the library, 19 are.
- He sent something back 15 times, 9 of them something he could see. He reversed himself 3 times, always on the same day. 12 times he asked a question first, and 4 of these ended in an ok.
- An entry has the time, phase, subject, context, decision (a summary, not his words), kind and weight. When they apply it also has a direction, what he asked, what he reversed, what he sent back, and the decision records.
- Kinds: start, steer, design, rule, review, grant. Weights: own, chose, ok, handed. The weight is there because he said that picking the recommended option is not a real decision by him.
- yammy reads the files. The classes are enums, so an unknown word stops the reading. `tools/humandecisions.nim` checks the rest, in CI.
- Five decisions were hard to classify: one made over several messages, a question that started work, a leaning, a goal said in passing, and grants, which say little about his judgment.
- The most frequent directions are how the work is run (18 entries) and showing the code and the picture (11). These directions are the agent's reading, not Pietro's.
- Where Nim already has a syntax, Nim seems to win; elsewhere NumPy does.
- The rule: the thread that hears a decision records it in its next pull request, in a file of its own.
- Pietro accepted the classes on 24 December and the rule on 25 December 2026.

## Terms

- Thread: the conversation of one agent.
- Card: a question with a few options, answered with a tap.
- Weight: how much of a decision was his.

## Not known

- The threads' own conversations were not read one by one. A remark made only there is missing; the reviews of pages are the likeliest gap.
- Whether an option had been recommended was not checked on every card. One reader gave the classes, once.

## Links

- [Human decisions](https://pietroppeter.github.io/narry/human-decisions/), the whole record
- [Decisions](https://pietroppeter.github.io/narry/decisions/): 0044
- `docs/data/human_decisions/`, `tools/humandecisions.nim`
- [yammy](https://github.com/pietroppeter/yammy), the YAML library
