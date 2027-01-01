# ❄️ narry

Fun with arrays, for [Nim](https://nim-lang.org), for [Nimony](https://github.com/nim-lang/nimony), the new Nim compiler, and for Python.

- **It follows a standard.** narry has the functions of the [Python array API standard](https://data-apis.org/array-api/latest/), with linear algebra and Fourier transforms, and its answers are compared with NumPy's.
- **One source, many places.** The same code compiles with Nim 2, to C or to JavaScript for a web page, and with Nimony, to C. The [Python package](https://pietroppeter.github.io/narry/in-python/) needs no Nim, and also runs [in a web page](https://pietroppeter.github.io/narry/playground/).
- **You choose what computes.** A [backend](https://pietroppeter.github.io/narry/backends/) holds the numbers of an array and computes with them. There is narry's own, written in Nim, one that uses [Arraymancer](https://github.com/mratsim/Arraymancer), and one for a GPU. A program can bring its own.
- **It is fun.** The [side quests](https://pietroppeter.github.io/narry/side-quests/) are small projects made with it: snowflakes, old songs, planets, the history of arrays.

The last release is **0.3.2**. narry is young, and names and syntax can still change: the [changelog](https://pietroppeter.github.io/narry/changelog/) says what did.

## Install it

For Nim 2.4 or later:

```sh
nimble install narry
```

For Python, in a project of [uv](https://docs.astral.sh/uv/):

```sh
uv add narry
```

## A first program

```nim
import narry

let table = asarray([[1.0, 2.0, 3.0], [4.0, 5.0, 6.0]])
echo table + asarray([10, 20, 30])    # the row is added to both rows of the table
echo table[_, 0 .. 1]                 # every row, and the columns 0 and 1
echo mean(table, axis = 0)            # the mean of each column
echo table ∙ table.T                  # the matrix product of the table and its transpose
```
```text
[[11.0, 22.0, 33.0], [14.0, 25.0, 36.0]]
[[1.0, 2.0], [4.0, 5.0]]
[2.5, 3.5, 4.5]
[[14.0, 32.0], [32.0, 77.0]]
```

`∙` is the matrix product, which Python writes `@` and Arraymancer and Julia `*`. Here `*` multiplies item by item, as in NumPy, and `matmul(a, b)` is the same
product in ASCII. [Why a dot](https://pietroppeter.github.io/narry/guide/#the-matrix-product-is-a-dot).

The [user guide](https://pietroppeter.github.io/narry/guide/) goes on from here.

## The site

<https://pietroppeter.github.io/narry/> has these pages, and [llms.txt](https://pietroppeter.github.io/narry/llms.txt), a map of them for coding agents.

<!-- pages: written by `nim r tools/readme.nim --update` from docs/pages.nim -->

**Play with it**

- [Side quests](https://pietroppeter.github.io/narry/side-quests/): Things made with narry, to play with, to listen to or to read: snow globes, rainbows, old songs, the history of arrays.
- [Playground](https://pietroppeter.github.io/narry/playground/): Change a few lines of Python and run them in the page: a snow crystal, the game of life, a drum. Nothing to install, and what you make can be sent as a link.

**Use it**

- [User guide](https://pietroppeter.github.io/narry/guide/): Where to start: make an array, read and change it with brackets, compute with operators and functions, and why the syntax is what it is. Its examples run on Nim 2, on JavaScript and on Nimony.
- [For agents using narry](https://pietroppeter.github.io/narry/for-agents/): What a coding agent reads before it writes a program with narry: how to work, what stops a program, and how to port one from NumPy.
- [Reference](https://pietroppeter.github.io/narry/api/): Every name narry exports, with its signature and a small example, read from the source.
- [narry in Python](https://pietroppeter.github.io/narry/in-python/): The Python package: the names of the standard, arrays shared with NumPy, and scikit-learn on top of it.
- [Coverage map](https://pietroppeter.github.io/narry/coverage/): Every function of the Array API standard, where narry stands on it, and the cases NumPy answered.
- [Backends](https://pietroppeter.github.io/narry/backends/): Where an array's numbers live: the backends there are, what each can do, and how a program adds its own.
- [Benchmark](https://pietroppeter.github.io/narry/benchmark/): How long every operation takes beside NumPy, on Nim 2, on Nimony and in JavaScript, and how that is measured.

**Follow the work**

- [Devlog](https://pietroppeter.github.io/narry/devlog/): Every step, explained: research, the library itself, tooling, performance, prose, the look and side quests.
- [Changelog](https://pietroppeter.github.io/narry/changelog/): Every change to narry, release by release: what is new for a program, and every pull request, with a search.
- [Roadmap](https://pietroppeter.github.io/narry/roadmap/): The phases, their steps, who is working on each and when each is done.
- [Ideas](https://pietroppeter.github.io/narry/ideas/): What we could do and have not started, for the library, for fun and for this site: where each idea comes from, and what speaks for it and against it.
- [Visitors](https://pietroppeter.github.io/narry/visitors/): How many people read this site, which pages, and where they come from: the count is public. What is counted, and how to be left out.
- [How to review a page](https://pietroppeter.github.io/narry/review-a-page/): Every page of this site can be commented on with Bubble Star, in writing or by voice. How to do it, and where to send your comments.

**How it is made**

- [How agents build narry](https://pietroppeter.github.io/narry/how-agents-build-narry/): For people: who does what, one change followed from a question to the site, the mistakes behind the rules, and who decides.
- [Architecture](https://pietroppeter.github.io/narry/architecture/): How narry is built up: its goals in order, its parts and what each may use, a few calls followed through them, and our own words explained.
- [AGENTS.md, the rules for agents](https://pietroppeter.github.io/narry/agents/): The file AGENTS.md, word for word: the instructions that a coding agent reads before it works on narry itself. Long, and written for agents.
- [Decisions](https://pietroppeter.github.io/narry/decisions/): The design choices behind narry: for each one, what we chose, why, and what follows from it.
- [Human decisions](https://pietroppeter.github.io/narry/human-decisions/): Coding agents write narry and Pietro directs them. This is the list of what Pietro decided, and of what was left to the agents.
- [Effort](https://pietroppeter.github.io/narry/effort/): What each release of narry took: the tokens the coding agents used, and the hours of attention Pietro gave. Counted again after each release.
- [Weight](https://pietroppeter.github.io/narry/weight/): What you download to use narry or to read this site: the installs, the repository and the home page, weighed again after each release.
- [How side quests work](https://pietroppeter.github.io/narry/about-side-quests/): A side quest is a post that plays with narry, or tells a piece of the history of arrays. How we choose them, and what we learned from the ones that are done.
- [Nim 2 and Nimony](https://pietroppeter.github.io/narry/two-compilers/): narry compiles with Nim 2 and with Nimony, the new Nim compiler. Where the two behave differently, and what narry does there.
- [Upstream debt](https://pietroppeter.github.io/narry/upstream/): Fixes and small pieces of code written for narry that would be more useful inside another project, such as Nim, nimib or Arraymancer.
- [Switches](https://pietroppeter.github.io/narry/switches/): The options you can give the compiler to change how narry is built, and which combinations we test.
- [The look](https://pietroppeter.github.io/narry/look/): The colours, the typefaces and every piece the pages are made of, each at work: notes, tables, pictures, and the sliders and buttons of the figures.
- [How the home page is made](https://pietroppeter.github.io/narry/home-page/): The band of moving squares at the top of the home page: what was decided about it, and how a square or a film is made.

<!-- /pages -->

A coding agent can also install the guide for agents. In Claude Code: `claude plugin marketplace add pietroppeter/narry`, then `claude plugin install narry@narry`.

## Working on it

```sh
sh tools/setup.sh         # Nim, the pages' dependencies, and the pinned Nimony
nim r tests/all.nim       # the tests on Nim
sh tools/nimonytest.sh    # the tests on Nimony
nim js -d:nodejs -r tests/all.nim   # the tests on JavaScript (needs Node)
sh tools/arraymancer.sh r tests/all.nim   # the tests with the Arraymancer backend
sh tools/gpu.sh r tests/all.nim     # the tests with the GPU backend
uv run --project python pytest python/tests   # the tests of the Python package
nim r tools/difftest.nim  # narry against NumPy's values (reference/values/)
nim r tools/guide.nim     # the user guide's examples (guide/), on the three targets
nim r tools/readme.nim    # this file: its version, its example and its list of pages
nim r tools/installcheck.nim   # installs the package with nimble, then compares the installed copy with NumPy
nim r docs/all.nim        # the pages, and the files for agents (llms.txt, the Reference in Markdown)
nim r tools/agentfiles.nim   # checks those files: links, length, every page named
```

The working rules are in [AGENTS.md](https://github.com/pietroppeter/narry/blob/main/AGENTS.md), and `reference/PIN` has the versions narry is measured against.

The films and the GIFs of the site are in a repository of their own, [narry-media](https://github.com/pietroppeter/narry-media), so that whoever
installs narry does not download them.

## How it is made

narry is written by Pietro Peterlongo with Claude, an AI model by Anthropic: Claude writes
the code and the pages, Pietro decides and reviews. Every step is explained in the [devlog](https://pietroppeter.github.io/narry/devlog/), so
the work can be checked. It began as an experiment: how much of SciPy and scikit-learn can be written in Nim? The programs in `examples/` are the first pieces.

If something does not work, or you like something, press Bubble Star, the speech bubble at the top of every page of the site: what you write or say there becomes an issue on GitHub
([how](https://pietroppeter.github.io/narry/review-a-page/)). You can also open [an issue](https://github.com/pietroppeter/narry/issues) yourself.

narry was called nimarray until 26 December 2026 ([why, and what changed](https://pietroppeter.github.io/narry/devlog/from-nimarray-to-narry/)).

The library is MIT. It is an independent project, not affiliated with the Consortium for
Python Data API Standards, NumPy, Arraymancer or the Nim project.
