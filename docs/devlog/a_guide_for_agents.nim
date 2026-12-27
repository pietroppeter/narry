## devlog: 27 Dec 2026 13:20 tool.14 | A guide for agents | What a coding agent needs before it writes a program with narry, found by porting three NumPy programs and then letting three helpers do the same.
## kind: tooling
import std/[os, strutils]
import nimib
import narry
import ../blocks

nbInit
nb.usePost()
nb.builtWith("skills/narry/SKILL.md", "the guide")
nb.builtWith("tools/skillexamples.nim", "runs its examples")
nb.builtWith("tools/skillevals.nim", "judges a program an agent wrote")

const here = docsDir / "devlog" / "data" / "a_guide_for_agents"
proc shown(name: string): string = readFile(here / name).split("\n", 1)[1].strip
let words = readFile(repoDir / "skills" / "narry" / "SKILL.md").splitWhitespace.len

nbText: """
Much of the code that will use narry will be typed by a coding agent, with a person beside it. Such an agent knows NumPy very well, and has never seen narry. It will write NumPy with Nim's words, and be wrong in the places where the two differ.

It can read the documentation, all of it, and that is the trouble: the Reference is long, and most of it is not what stops a program. This step writes the short thing to read first.

## In short

- **[For agents using narry](../../for-agents/)** is a new page. It says how to work, how NumPy's spellings become narry's, what NumPy has and narry does not, and what each common error means.
- **It is also a *skill***, a file of instructions that a coding agent finds by itself when a task calls for it. Claude Code installs it from the repository.
- **Three helpers tried it.** Each ported a NumPy program with it, and each first version ran on Nim 2 and on Nimony with NumPy's numbers.
- **They still found a dozen things to mend in the guide**, and one in the library.
- **They were not true newcomers.** They run inside the thread that builds narry, and see the project's rules. A stricter try comes later.

## What stops a program

Before writing advice it helps to be stopped. So the first thing was to port three small programs of the kind people write: one groups points around centres (*k-means*), one finds the tones in a noisy signal, one fits a line that a single far point cannot pull.

What stopped me most was this. In Python `x.max() < 1` is something that an `if` accepts. In narry it is an array with one number in it:
"""

nbCode:
  let moved = asarray([0.2, 0.0000001])
  echo max(moved) < 1, " is an Array: ", (max(moved) < 1) is Array
  if toBool(max(moved) < 1): echo "still moving, a little"

nbText: """
Without `toBool` the program does not compile, and the message says `got 'Array' but expected 'bool'`. It is clear once you know. The same happens with `float(x.sum())` and with `for v in x`.

Then I typed two dozen lines as somebody would who knows only NumPy, and read the errors: `x[-1]`, `x[1:3]`, `zeros((2, 3))`, `asarray([1, 2.5])`, `sqrt` of whole numbers. Some messages say what to write in its place. Others are a list of overloads, and leave you to guess. The guide has a line for each.

## What went in, and what did not

The rule is tabelline's, narry's older sister, which has [a skill](https://github.com/pietroppeter/tabelline/tree/main/skills/tabelline) already: **a skill holds only what the documentation does not say**. Signatures stay in the Reference and reasons in the user guide. What an agent reads before every task has to be short.
"""

nbText: "It is " & $words & """ words long, in this order:

| Section | For |
|---|---|
| Where the docs are | finding a name without reading everything |
| Install and run | the flags, and Nimony, which does not look where nimble installs |
| The shape of a program | one whole program that runs on both compilers, to start from |
| Work like this | a function at a time, compared with NumPy as you go |
| A number is an array too | the error above |
| The spellings a port needs first | a table, NumPy on the left |
| NumPy has it, narry does not | a median, a covariance, a moving average, written with what there is |
| What stops a program | the message on the left, what to write on the right |

A guide like this goes wrong in silence when the library moves. So its examples are whole programs, and a check compiles and runs each of them on every change, on Nim 2 and on Nimony. It adds about 20 seconds to a job that takes minutes. Running them once a week was the cheaper way, but then a change to narry could make the guide wrong and nobody would know which one did.

## Three helpers

A guide cannot be judged by who wrote it. The best judge would be an agent that knows nothing of narry, so the first plan was to start separate Claude processes, each in an empty folder. Pietro said yes, and they stopped at once: Claude Code is not signed in on this cloud machine.

So three *helpers* did it, agents that the thread itself starts. Each got one of the NumPy programs, the guide and narry's source, and was asked to write a first version from the guide, to keep every version that failed, and to list what had been missing, wrong or useless.

None had a version that failed. This is what one of them wrote for the signal:
"""

nbFold "The signal, by a helper that had the guide":
  nbText "```nim\n" & shown("signal.nim") & "\n```"

nbText: """
Three out of three sounds better than it is. The helpers see this project's rules, which say a good deal about narry. The example in the guide was a k-means, so one of them had half of the answer in hand. And nobody ported the three programs *without* the guide, so this does not measure what it is worth.

Their complaints are the useful part:

| What a helper said | What changed |
|---|---|
| The example is my task | The example ranks web pages now |
| `vectorize` seemed to take one number only, so I folded a second argument away | It says two and three |
| The matrix product `∙` is used and never explained | It is the first row of the table |
| Python's `x[7:99]` stops at the end, and here it fails | A row of the table |
| `bincount` without the zeros is no `bincount` | A line that keeps them |
| How do I catch a table without an inverse? | `NoAnswerError`, in the table |
| The linker misses something I never called | A line about `--nimcache` |

The last one is odd. The three programs were all called `program.nim`, and Nim keeps what it compiles in a folder named after the program. Three compilations at once wrote over each other. A person seldom does that, and several agents at work on one machine do it all the time.

## What the library should answer for

Every line of the guide is also a question to narry: why does it need saying? Most are Nim's own rules, or choices that were made on purpose, such as a range that includes its end. One is neither. I typed this for the new example, and it was refused:

```nim
full(4, 0.25)      # zeros(4) and ones(4) are fine; this has to be full([4], 0.25)
```

It is written in the step that closes this phase, which goes through such lines before the release.

## What this changes for narry

- The page and the skill are kept up to date like the user guide. A rule enters with somebody who was stopped, and leaves when narry stops needing it.
- `skills/narry/evals/` keeps the three programs with their requests and the numbers to find, and `tools/skillevals.nim` judges an answer on both compilers.
- A step of [the next phase](../../roadmap/) tries it with real newcomers on Pietro's Mac, with the guide and without it, so that the difference can be counted.
- Not checked: other agents than Claude, and whether an agent finds the skill without being told, since the helpers were told to read it.

## Sources

- The three programs in NumPy, with what each prints: [`skills/narry/evals/`](https://github.com/pietroppeter/narry/tree/main/skills/narry/evals).
- tabelline's skill and how it is tested: [its rules for agents](https://github.com/pietroppeter/tabelline/blob/main/AGENTS.md).
- [Docs that agents can read](../docs-for-agents/), the research this step was planned in, and decision [0031](../../decisions/).
"""

nbSave
