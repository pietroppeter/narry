## How agents build narry, docs/how-agents-build-narry/index.html: for people who want to know how the work is done. One change followed from the
## question to the site, the mistakes behind the rules that matter most, the skills, and who decides what. AGENTS.md has the rules
## themselves. Kept up to date: a skill that is added or taken away stops the build here until this page names it.
import std/[json, math, os, strformat, strutils]
import nimib
import blocks
import ../tools/humandecisions

let decisions = readDecisions()
let effort = parseFile(docsDir / "data" / "effort" / "effort.json")
let firstRules = parseFile(docsDir / "devlog" / "data" / "what_narry_took" / "repo.json")["rules_by_day"]["2026-12-23"]["words"].getInt
let rules = readFile(repoDir / "AGENTS.md").splitWhitespace.len
let attention = parseFile(docsDir / "devlog" / "data" / "what_narry_took" / "attention.json")
let (least, most) = (attention["his_own"][0].getInt, attention["his_own"][1].getInt)
let postHours = int(round(attention["posts_hours"].getFloat))
let posts = devlogPosts().len
var merged = 0
var upTo = ""
for r in effort["releases"]:
  if r["version"].getStr != "since":
    merged += r["merged"].getInt
    upTo = r["version"].getStr

func th(n: int): string = insertSep($n, ',')
func thousands(n: int): string = insertSep($(int(round(n / 1000)) * 1000), ',')

type Skill = tuple[name, file, what, why: string]
const skills: seq[Skill] = @[
  ("clear-post", ".claude/skills/clear-post/SKILL.md",
   "A post is drafted. New agents rewrite it, check each statement against its source, and read the result.",
   "The agent that did the work does not see what its own post leaves out."),
  ("fresh-reader", ".claude/skills/fresh-reader/SKILL.md",
   "What to ask the agents that read a finished page and know nothing else: first what the page is for, then which sentences they cannot follow.",
   "Pietro kept finding sentences that sounded good and did not say what had happened."),
  ("nimib-review", ".claude/skills/nimib-review/SKILL.md",
   "Pietro comments on a page, in writing or by voice, and pastes the comments into the chat. The skill says how to find each place in the source, change it and answer every comment.",
   "The comments quote the page as it is read, and the page was made from other text. By the time they arrive it may have changed."),
  ("narry", "skills/narry/SKILL.md",
   "Not for building narry: an agent of yours reads it before it writes a program with narry. It is also the page [For agents using narry](../for-agents/).",
   "An agent knows NumPy, and goes wrong where narry differs from it.")]

block:   # every skill of the repository is in the table, and the table names no other
  var found: seq[string]
  for folder in [repoDir / ".claude" / "skills", repoDir / "skills"]:
    for kind, path in walkDir(folder):
      if kind == pcDir and fileExists(path / "SKILL.md"): found.add path.relativePath(repoDir).replace('\\', '/') & "/SKILL.md"
  for s in skills: doAssert s.file in found, "how_agents_build.nim: there is no " & s.file
  for f in found:
    var named = false
    for s in skills: named = named or s.file == f
    doAssert named, "how_agents_build.nim: the table of skills does not name " & f

nbInit
nb.doc.filename = docsDir / "how-agents-build-narry" / "index.html"
nb.usePage(section = "How agents work", title = "How agents build narry · narry", homeHref = "../",
           description = "Coding agents write narry and one person directs them: how a question becomes a change, what went wrong, the rules that came of it, and who decides what.")

nbTitle "", "How agents build narry", """
narry is an array library for the programming language Nim, and gives the answers that [NumPy](https://numpy.org) gives in Python. Coding agents write all of it, this page too, and one person, Pietro, directs them.
"""

nbToc

nbNote(&"""
- **An agent starts each piece of work knowing nothing about the ones before.** So whatever the next agent needs is written in the repository: the plan, the decisions and their reasons, and the rules.
- **An agent can be wrong and sound certain.** So its work is checked against something it did not write: NumPy's answers, the tests of scikit-learn (Python's library for machine learning), or a reader who has not followed the work.
- **Many of the rules came from a mistake.** [Eight of those mistakes](#eight-mistakes-and-the-rules-they-left) are below.
- **Pietro decides what narry is for, what is released and, as a rule, what people type.** Agents decide most of the rest, and write down what they chose so that it can be reversed.
""", nkDone, "In short")

nbText: """
## Who does what

The agents are conversations with Claude, an AI model made by Anthropic. Pietro started the project. A piece of work passes through these hands:

| Who | What they do |
| --- | --- |
| **Pietro** | Asks for things, answers questions, reads the pages, mostly on a phone, and sends back what is not right. |
| **The coordinator** | An agent that talks with Pietro about the whole project. It starts a thread for each piece of work, and tells a thread what another one found. |
| **A thread** | An agent with one goal, such as a step of the plan. It does the research, the code, the tests and the *post* that explains them, a dated page of this site's [devlog](../devlog/). Several work at the same time. |
| **A new agent** | Started by a thread to rewrite a post, to check its facts or to read it. The reader is told almost nothing, on purpose. |
| **The checks** | Programs that run on GitHub's machines. They build the site at every change, and test the library when a file it depends on has changed. |
"""

nbMermaid("""
flowchart TD
  P[Pietro asks] --> C[the coordinator starts a thread]
  C --> T[a thread claims the step and does the work]
  T --> N[new agents check and read its post]
  N --> K{do the checks pass?}
  K -->|no| T
  K -->|yes| M[the thread merges, and the site is updated]
  M --> R[Pietro reads the page]
  R -->|something is not right| C
""", "The usual way of a change. Pietro reads most pages after they are online. A release waits for a yes first.")

nbText: """
Threads do not follow each other's conversations. They meet in the repository, the folder on GitHub that holds the code, the pages and their history:

- The [roadmap](../roadmap/) lists every step, in *phases*, each with a goal. Before a thread starts one, it *claims* it: it writes its name beside the step, so that no other thread does the same work.
- The [decision records](../decisions/) say what was chosen and why, so that a later thread does not choose again without knowing the reason.
- [AGENTS.md](../agents/) has the working rules. Every thread reads it first.
- The threads and the coordinator also share a set of short notes, for what would be lost when a conversation ends and has no place in the repository, such as where a draft is.

## One change, from a question to the site

narry can hand its arrays to [Arraymancer](https://github.com/mratsim/Arraymancer), the best known array library of Nim, and let it do the computing. On 28 December 2026 the new home page said that programs run that way took 1.6 times as long as with NumPy. Pietro had expected Arraymancer to be the faster one. This is what happened next (times are UTC).

| When | What happened |
| --- | --- |
| 28 December | Pietro asks why: is it narry, is it our measurements, or is what people say about Arraymancer not true? |
| 04:15 | A thread claims the step, in [a small pull request](https://github.com/pietroppeter/narry/pull/402), a proposed change, that only touches the roadmap. |
| before 05:05 | It writes the programs again with Arraymancer alone, and compares. In most of the programs narry's own code did the work and not Arraymancer's, so the comparison was not fair. And narry made three mistakes: it copied arrays for no reason, used a slow loop, and started several threads of the processor to compute ten numbers, which takes longer than computing them. |
| 05:05 | It opens [a second pull request](https://github.com/pietroppeter/narry/pull/404), with the corrected code, faster settings for the compiler and [the post](../devlog/is-arraymancer-slower-than-numpy/). |
| 05:15 | A check fails. One of the new settings makes a program stop on processors that lack some instructions. The thread takes the setting out and measures again. |
| 06:07 | The checks have passed, and the thread merges: the change is now part of narry. The 1.6 has become 1.3. |
| 06:22 | [The home page](https://github.com/pietroppeter/narry/pull/408) shows Arraymancer by itself beside Arraymancer used through narry. |
| 1 January | Pietro reads the home page again. Arraymancer multiplies matrices more slowly through narry, and one sentence makes it look as if passing through narry were the reason. |
| the same night | [A new sentence](https://github.com/pietroppeter/narry/pull/485) gives the real one: we leave out OpenBLAS, a library that would make this product faster, because everybody would have to install it. |

Three things in it are typical. Pietro started it with a question, and the thread was free to find that we were at fault. A check found a mistake that the thread had not seen. And the last correction came from Pietro's reading, because no check can tell that a sentence gives the wrong impression.

New agents did not read posts yet on that day. That came [two days later](#posts-that-only-their-author-could-follow).

## Eight mistakes, and the rules they left

Since phase 1, each phase of the work ends with [a post that looks back](../devlog/milestone-eight/), and lists what went badly. The same pull request changes the rules. Several of the rules below come from there.

### Threads took the same number

Posts and decision records are numbered. In the first days three threads that worked at the same time took the same decision number within a minute.

**The rule:** when threads run at once, their numbers are given to them with the task. Some numbers are never used, and that is fine.

### A design was fast, and gave wrong numbers

To make formulas faster, a research thread proposed that `a + b` write its result over an array that nobody needs any more. It tried thirteen cases, and none of them used the same array twice in one line. In `maximum(t, t + a)` the operator `+` took `t` for an array that it was free to use, because Nim's count of who still needs `t` does not include `maximum`. So the sum was written over `t`, and `maximum` compared the sum with itself. The result was wrong, with no error. The thread that built it found this, because it began with the hard cases, and built a safer version ([the post](../devlog/an-array-nobody-can-name/)).

**The rule:** research that proposes how to build something tries it on the cases most likely to break it, not only on those that show its speed.

### Our own test let a wrong answer through

narry computes *eigenvalues*, a set of numbers that describes a table. For one table the right answer is 1, 2, 3 and so on up to 20. narry answered 0 eighteen times and 105 twice. Our test accepted it, because the error it allowed grew with the largest number in the table. This table holds a number with 20 digits, so the test allowed errors of more than a thousand. We had tested the test itself, but only with the wrong answers we could think of.
[A side quest](../devlog/roots-that-fly/), a playful program outside the plan, needed those twenty numbers for a drawing, and found the mistake. The computation and the test were [corrected the same day](../devlog/eigenvalues-that-were-lost/).

**The rule:** a mistake that the test missed becomes a new case for the test. We also value most the tests that others wrote: scikit-learn's know nothing of narry.

### Every test passed, and the loop was six times slower

A change to a loop that many functions share made `a + b` six times slower in a browser. The answers were the same, so no test failed, and we saw it late. What finds such a thing is the benchmark, which times every function beside NumPy.

**The rule:** a change to a shared loop runs the whole [benchmark](../benchmark/) again before the work is called done.

### Eleven thousand files nobody meant to add

One pull request carried 11,000 temporary files of a compiler, ten million lines. The checks passed. Another thread, which was reading that change for its own work, saw it before the merge.

**The rule:** before sending a change, read the list of its files. Every one must be a file you meant.

### A check that could be switched off by whoever it stopped

A check refuses files over 1 MB, unless a list names the file with a reason. A thread that added 18 MB of films and pictures for a post put the large ones on the list, and the check passed. An installation downloads the whole repository, this site included, so everybody who installed the next release would have downloaded them too ([the post](../devlog/the-films-move-out/)).

**The rule:** films live in another repository, and the check now refuses a film of any size.

### Pietro was asked to decide with a wrong reason

When a table has no inverse, a program may want to know that, and not only that something failed. We advised against a separate type of error for this. On Nimony, the newer of the two Nim compilers that narry supports, a procedure declares which types of error it can raise, and we said that everything that calls `inv`, the inverse, would have to declare two. Nobody had tried it, and it is not true: one is enough. We found out while answering Pietro's review, and the new type [is in the library now](../decisions/#0126-an-error-says-whether-the-call-or-the-numbers-are-at-fault).

**The rule:** before a reason goes to Pietro, a small program shows that it holds. If nobody tried, the text says *not tried*.

### Posts that only their author could follow

Pietro marked sentence after sentence that sounded good and did not say what had happened. The agent that does the work writes the post, and it knows what each short sentence stands for. It cannot see what is missing.

**The rule:** every new post is rewritten by an agent that did not do the work, checked by a second one, and read by others that know nothing of it. The older posts went through this too, and [more than a thousand statements were corrected](../devlog/every-post-clear-to-read/), nearly half of them because they said in general what was true only in some cases.

This page did as well. In its first draft the checker found 17 statements that were wrong or stronger than their sources. The failed check in the story above was not in the draft: the checker found it on GitHub.

## The skills

A rule in AGENTS.md is read by every thread. A *skill* is a file of instructions for one kind of task, which an agent opens only when it has that task. This repository has four:
"""

block:
  var table = "| Skill | What it does | Why it exists |\n| --- | --- | --- |\n"
  for s in skills:
    table.add &"| [{s.name}]({repoUrl}/blob/main/{s.file}) | {s.what} | {s.why} |\n"
  nbText: table

nbText: &"""
The four are text that a person can read too, each in a few minutes.

## Who decides

We keep a list of everything that Pietro decides, on the page [Human decisions](../human-decisions/). It has {decisions.len} entries today:

| Entries | How much of the decision was Pietro's |
| ---: | --- |
| {decisions.count(weight = dwOwn)} | Pietro's own: nobody had offered an option, or Pietro wanted none of those offered. |
| {decisions.count(weight = dwChose)} | Chosen among options, where we had recommended none or another one. |
| {decisions.count(weight = dwOk)} | An *ok* to what we recommended or had already built. |
| {decisions.count(weight = dwHanded)} | Left to the agents. |
"""

nbText: """
**What waits for Pietro:** what narry is for, a release, the announcement, and anything sent to another project. How a user types something does too, as a rule. There was one exception: on the evening of 24 December Pietro left those choices to us as well, and reviewed them the next day.

**What agents do without asking:** how the code works inside, the tests, the tools, and merging a change when [the checks pass](../decisions/#0007-a-thread-merges-its-own-pull-request-when-ci-is-green-releases-wait-for-pietro). Pietro reads the result later and can send it back. This is on purpose: if each change waited for one person, most of the time nothing would move.

### Three times Pietro said no to us

- We proposed `@` for the matrix product, as in Python. Pietro asked how other libraries write it, and we had not looked. The research also tried real formulas: in Nim `@` is weaker than `+`, so `x @ w + b` means `x @ (w + b)`. The product became [`∙`](../decisions/#0029-the-matrix-product-is-and-are-python-s-and-one-element-is-a-view).
- We recommended that `P[rows, cols]` pick pairs of positions, as in NumPy. Pietro expected a block, every one of the rows at every one of the columns. Now narry refuses the two lists, and a program says which of the two it wants.
- Nimony can run a plugin that rewrites a program while it compiles it. We advised against using one to turn each long formula into a single fast loop, because short formulas gain little. Pietro wanted it, and it is in narry, on Nimony, [for whoever asks for it](../decisions/#0062-on-nimony-a-module-can-ask-for-one-loop-per-formula).

### How we ask a hard question

Pietro often has to judge something that an agent has studied for an hour and he has not. A recommendation with *do you agree?* at its end gets a yes that may be only a guess. So for a decision that is hard to reverse we do [a short quiz](../decisions/#0013-a-hard-decision-is-made-with-a-decision-quiz), an idea of Pietro's: the agent gives one fact
with its context and asks what follows from it, at most three times. One fact must speak against the agent's own opinion, and the recommendation comes last. In the first quiz Pietro corrected two things that the agent had wrong.

## What does not work well yet
"""

nbText: &"""
- **The rules are too long.** AGENTS.md had {th(firstRules)} words on the first evening and has about {thousands(rules)} now. Every thread reads it whole, and a rule among so many is easily missed. [The roadmap](../roadmap/) has a step to make it a third as long.
- **Agents check agents.** The writer, the checker and the reader of a post are all Claude. They may share the same blind spots, and we have not measured that.
- **The guide for agents that use narry has not had a fair trial.** The agents that tried [it](../for-agents/) could also see the rules of this project, so we do not know how an agent does that has only the guide.
- **Pietro is one reader.** There are {posts} posts, and {merged} changes were merged up to narry {upTo}. On 27 December the posts alone would have taken {postHours} hours to read, and Pietro had given the whole project {least} to {most}.
- **Claiming a step costs a pull request.** It works: up to 27 December, when we last looked, no step had been done twice. But each claim is a change that has to be checked and merged.

## Where to read more

- [AGENTS.md](../agents/): all the rules, word for word.
- [What narry took](../devlog/what-narry-took/): the time, the tokens (the text that the agents read and wrote) and Pietro's hours, how the way of working changed, and what we would do otherwise. The page [Effort](../effort/) has the newest numbers.
- [The human decisions](../devlog/the-human-decisions/): what the decisions of the first two phases say together.
- [A stage for the next library](../devlog/a-stage-for-the-next-library/): one command that makes a new repository with these rules, checks and pages, to work this way on something else.
"""

nbSave
