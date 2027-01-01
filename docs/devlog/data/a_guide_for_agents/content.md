<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A guide for agents

```yaml
did:
  - {kind: added, part: guide, what: "A guide for coding agents that write programs with narry, which Claude Code can install"}
  - {kind: added, part: checks, what: "The programs of the guide for agents run on every change"}
  - {kind: open, part: guide, what: "How much the guide helps is not measured"}
```

## Point

narry has a short guide that a coding agent reads before it writes a program with narry. It holds only what the documentation does not say. Three helpers, agents started by the one that builds narry, each ported a NumPy program with it, and each first version printed NumPy's numbers on Nim 2 and on Nimony. This does not measure what the guide is worth: no helper worked without it.

## Facts

- An agent knows NumPy and not narry, so it goes wrong where the two differ. The Reference is long, and little of it is about what stops a program.
- Before the guide, the agent that builds narry ported three small programs: k-means, the two tones in a noisy signal, a line that one far point cannot pull.
- What stopped it most: `max(x) < 1` is an array with one value, not a `bool`. Write `toBool(max(x) < 1)`; likewise `toFloat(sum(x))`.
- NumPy accepts `x[-1]`, `x[1:3]`, `zeros((2, 3))`, `asarray([1, 2.5])` and `sqrt` of whole numbers; narry refuses all five. The guide has a line for each.
- The guide is a page, and also a skill that Claude Code can install from the repository.
- Its two blocks of Nim are whole programs. A check runs both on Nim 2, and the first on Nimony too, on every change (about 20 seconds).
- The first plan was separate Claude processes in empty folders. Claude Code is not signed in on the cloud machine, so helpers did it instead.
- narry does the array work of the ports; the loops, a function of one number and the printing are plain Nim.
- The helpers saw the project's rules, and the guide's example was k-means, one of the three tasks. The example now ranks web pages.
- They reported about a dozen things missing or unclear, such as `vectorize` with two arguments, `∙`, ranges past the end, `bincount` with its zeros, and `NoAnswerError`.
- Three programs called `program.nim`, compiled at the same time, wrote over each other's files, because Nim names its folder after the program. `--nimcache` gives each its own.
- While the guide was mended, `full(4, 0.25)` was refused where `zeros(4)` is accepted. It is noted for the step before release 0.3.0.

## Terms

- Skill: a file of instructions that a coding agent finds by itself when a task calls for it.
- Helper: an agent started from inside another agent's session.
- Nimony: the new Nim compiler.

## Not known

Whether agents other than Claude can use it, whether an agent finds the skill without being told, and how much the guide helps. A later step tries newcomers with it and without it.

## Links

- [For agents using narry](https://pietroppeter.github.io/narry/for-agents/)
- `helpers.txt`, what each helper reported, and the programs, here
- [`skills/narry/evals/`](https://github.com/pietroppeter/narry/tree/main/skills/narry/evals), the three tasks
- [Docs that agents can read](https://pietroppeter.github.io/narry/devlog/docs-for-agents/)
