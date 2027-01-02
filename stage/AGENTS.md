# Working on @NAME@

Notes for coding agents (and people) changing this repository. @WHAT@ It is built one explained step at a time. This file holds the working rules. It is rendered on the site as *Working rules*, so a change here is reviewed like any
page. It began as [narry](https://github.com/pietroppeter/narry)'s, without what is narry's own: change it as this library teaches you.

## The goal, and the reference

- What the library is for is in the post *The plan for the library*. Write here, in a line or two, what it settles.
- `reference/PIN` names the versions the library is built with and measured against; every page shows it in its footer
  (`docs/library.nim`). The project whose answers are the right ones is pinned there too, by the step `referee`.
- One source compiles on Nim 2.4 or later, on Nimony and with `nim js`. Code that only one of them compiles is not merged.
- A file ported from another project starts with a header naming the file it comes from (`## port-of:`), and the first one adds a
  `NOTICE` with the copyright notices. Check a license before reading code closely or reusing it.
- Everything outside this repository is read only: no issues, comments or pull requests on any other project. What we find about them
  goes in a post.

## Steps

- The work goes in steps. A step is a well defined task (research, a plan, a piece of the library, tooling), small enough to verify, and
  it ships with an explainer: a devlog post. Small fixes do not need one.
- **Claim before you start.** The roadmap (`docs/data/roadmap.json`, page *Roadmap*) lists the steps with an `owner`. A thread claims a
  step by setting `owner` to its title and `status` to `started`, in a small pull request merged first. A step that is not there is added
  the same way.
- One branch and one pull request per step, with the code and the post together. It sets the step's `status` to `done`, `post` and `pr`.
- **Who merges**: a thread merges its own pull request when CI is green and it has rebased on `main`. Tags, releases, a new pin and a
  decision record that changes the public interface wait for Pietro.
- **Research comes first**: the first phase has articles in depth, from primary sources, each ending with what it changes for the library.
  Research that proposes how to build something tries it on the cases most likely to break it.
- **A phase opens with its plan step**, whose article discusses what the phase will do and why, and gives the `order` of its steps. It mixes
  research, build steps and side quests. Check that everything its milestone counts belongs to a step.
- **A phase ends with its milestone step.** Its post shows the milestone with the proof run on the page, lists the steps and the side quests,
  looks back (what went well, what was messy, the changes to this file that follow, the human decisions: `nbHumanDecisions`), and looks
  at the split into phases as a whole.
- **The roadmap is reevaluated** at each milestone and about every ten merged steps: is each step still worth doing, in the right place and
  size? A change of the goal goes to Pietro first.
- **No step collects leftovers.** What a step leaves undone is written into the step that will build it.
- **When threads run at once, the numbers of posts and decisions are given with the task**, so that two never take the same.
- **Side quests** are steps of `along`; the page *Side quests* has the guidelines.
- **A release** bumps `@NAME@.nimble` and `src/@NAME@/version.nim`, and adds its section to `CHANGELOG.md`. `README.md` is read whole, and what is no longer true is rewritten. `vX.Y.Z` is tagged on a green
  `main` when Pietro says so. Each `0.x` has one post of kind `release`, which stays about 0.x: a patch adds a line with a link to its introduction, and a section at its end, before *Sources*.
- **The title of a pull request is its line on the page *Changelog***, so it says what changed. The page reads the merged pull requests from git
  (`docs/changes.nim`); `docs/data/changelog.json` corrects a title or a kind. A title is read alone: say what is different now, and for whom; if answers were wrong, say so. Read it again just before the merge, and all of them before a release. What changes for a program also goes in `CHANGELOG.md`, under *Unreleased*.
- The work must survive a session reset: what a later session needs is in the repository, not in a chat.
- **A tool is written in Nim, unless it needs something that Nim cannot reach**: Python, when it asks a Python library or reads Python code; JavaScript, when it works inside a
  browser; shell, when it only starts other programs, or runs before Nim is installed. A tool that is not in Nim says why in its first comment.

## Decisions

- Read the records (`docs/decisions/`, page *Decisions*) before choosing anything a later session could choose differently. A new choice of
  that kind is a new record, `docs/decisions/NNNN-slug.md`: a front matter with title, domain (`decisionDomains` in `docs/library.nim`),
  status, date; then Context, Decision, Consequences. A proposed one also has `touches` (`what a user types`, `what stays inside` or `how we
  work`) and `look`: the one thing Pietro should look at, and the other way it could have gone. A record is `accepted` only when Pietro
  decided it in their own words, and on `main` it is not rewritten: a new one supersedes it.
- **A hard decision is made with a quiz**: one fact with enough context to judge it, then what follows from it, one question at a time, three
  rounds at most; the recommendation comes after the answers. Anything else gets a recommendation and a plain question.
- **The human decisions are recorded too**: when Pietro decides, reverses or sends back something, the thread that hears it adds an entry in
  its next pull request, `docs/data/human_decisions/<yyyy-mm-dd>-<step id>.yaml`: `at` (UTC), `phase`, `about`, `context`, `decision` (a
  summary), `kind`, `weight`. `classes.yaml` there says what each word means, and `nim r tools/humandecisions.nim --check` checks the entries.
  Nothing personal goes in it.

## Writing for two compilers

- Run the tests the three ways before pushing: `nim r tests/all.nim`, `sh tools/nimonytest.sh`, `nim js -d:nodejs -r tests/all.nim`.
- What differs between the compilers is on narry's page [Nim 2 and Nimony](https://pietroppeter.github.io/narry/two-compilers/). Read it before
  writing code for the library.
- Compile switches (`when defined(...)`) are few and stay in modules of their own.

## Setup

- In a fresh checkout or sandbox, run `sh tools/setup.sh` first: Nim, PCRE, the pages' dependencies at the commits of `deps.lock` (into `deps/`,
  not committed; `nim.cfg` puts them on the path) and the pinned Nimony (`tools/nimony.sh`: a download of seconds; `--no-nimony` skips it). Safe to rerun.
- narry is a dependency of the pages: it draws the arrays of `nbFigure`.
- Network: GitHub is enough. If a step needs another host, ask Pietro for it by its exact name, and carry on meanwhile.

## Layout

```
src/@NAME@.nim           the entry point; src/@NAME@/ the library
tests/                  tests; tests/all.nim runs them all
reference/PIN           what the library is built with and measured against
tools/                  setup.sh, nimony.sh, nimonytest.sh, links.nim, drift.nim, agentfiles.nim, humandecisions.nim
docs/                   the site: every page is a nimib notebook, built by Nim 2
  all.nim               builds every page; a new page adds its import here, a post nothing
  library.nim           whose site this is: name, address, the pin, what the framework pages say about this library alone
  pages.nim             sitePages, the list of the living pages
  theme.nim             the look: fonts, colors, every CSS rule
  blocks.nim            the blocks of the pages, and usePage / usePost
  look.nim              the page The look: colors, typefaces, every block and every part figures share, at work
  figures/              what interactive figures share: controls.nim (sliders, choices, switches), a loudspeaker, a picture under a finger
  changelog.nim         the page Changelog; changes.nim reads the merged pull requests from git
  highlighter.nim       the colors of code in other languages than Nim
  site.nim              the data the living pages share
  data/roadmap.json     the roadmap
  devlog/<slug>.nim     a post; devlog/data/<slug>/ its data and images
```

## A devlog post

- One notebook, `docs/devlog/<slug>.nim` (snake_case). Its first line is `## devlog: 26 Dec 2026 17:45 build.4 | Title | One-sentence lede.`:
  the day, the hour (UTC; it only orders the posts of a day) and the number. Its second is `## kind: build` (or `research`, `plan`, `tooling`,
  `performance`, `prose` for work on how things are told, `look` for work on how the pages look, `side`, `release`). The number is a code (`research`, `plan`, `build`, `tool`, `perf`, `prose`, `look`, `side`, `release`) and the next free
  number of that code, also counting the open pull requests. It never changes.
- After `nbInit`, call `nb.usePost()`; then Markdown and blocks, then `nbSave`. The post of the plan is an example.
- A post tells one step as it happened. It is dated and not rewritten afterwards; what must stay true goes in a living page or in this file.
- **A finished post is rewritten to be clear before it is published** (Pietro, 30 December 2026). You write the draft; a new agent rewrites it with the guidelines, the code and the data at hand, and leaves alone every sentence that is already clear; a second
  new agent checks each statement against its source; a third says what the page shows from the title and the opening alone, then reads the words of the whole page, and says what it is for, how its main picture or number was made and what the library does in it; a fourth lists the sentences it cannot follow. What they miss is repaired. Follow the skills `.claude/skills/clear-post/` and `.claude/skills/fresh-reader/`. These are the only
  agents you start without being asked.
- **Every post has its content as plain Markdown too**, `docs/devlog/data/<the notebook's name>/content.md`: what the post says, in at most 500 words, for agents and for whoever rewrites it. The site serves it beside the post as `index.md`, and shows it in a fold of the footer, so its links are whole addresses; CI fails for a post without one.
- Lead with the findings. Readable on a phone in ten to fifteen minutes; long listings go in `nbFold`. End with `## What this changes for the
  library` and `## Sources`.
- Explain each concept from scratch, with a small example that runs on the page. A post about code shows the code, and why it is built that way.
- Numbers in the text come from code or a data file, not typed by hand. Say what was checked and what was not; a claim links its source.
- What a post used stays in its data folder, and the page shows it at its foot. Under an interesting picture goes `nbHowMade`: the steps, the
  code (`codeOf`), the references.
- When Pietro answers a question a post asks (an `nkQuestion` note), the post records the answer in that note.

## Pages

- **Blocks, not HTML.** A page is Markdown in `nbText`, nimib's blocks, tabelline's `nbTable` and the blocks of `docs/blocks.nim`, whose first
  comment lists them. No HTML in `nbText`, no CSS and no colors in a page: what is needed twice becomes a block, and its CSS goes in
  `docs/theme.nim`, from the tokens. `nim r tools/drift.nim --fail ...` (in CI) checks it.
- Notes have kinds: `nkReference` (what the reference says), `nkNim` (how this library does it), `nkDone` (what was verified), `nkMade` (how something is made), `nkWarning`,
  `nkQuestion` (what is open), `nkInfo`, `nkPlain`.
- Diagrams are `nbMermaid`, tables tabelline (`optCssTheme()`), a figure to press is Nim compiled with `nim js` (`nbInteractive`, `nbAppScript`).
- Sections and figures are numbered by themselves, and every section title has a link that copies its address. Check a new block in both modes and at 390px wide.
- **Corners come in two sizes** (the page *The look*, section *Corners*): a small tile takes `var(--dot)`, a part of its side, the same as the tiles of the logo; a sheet (a card, a note, code, a figure, a button) takes `var(--sheet)`.
  A new part takes one of the two, never a number of its own.
- **A figure takes its controls from `docs/figures/controls.nim`** and never draws its own. What a second figure needs moves to `docs/figures/`. A new block or shared part gets its place on the page *The look*
  (`docs/look.nim`) in the same pull request: the page does not build when a block is missing.
- No remote assets. A living page is kept up to date, and has its line in `sitePages`.
- Every link leads somewhere: `nim r -d:ssl tools/links.nim` after building the pages; `--external` asks other sites too.

## Bubble Star, for reviews

- Every page has [Bubble Star](https://github.com/pietroppeter/bubble-star), opened by the speech bubble in its header (every page loads its newest script from its own site; change it in its own repository): Pietro selects text, comments, and exports the comments as Markdown with a YAML block (`format: bubble-star/1`).
  When such an export is pasted in a chat, follow the skill `.claude/skills/nimib-review/`. In a talk, speech comes out with wrong words, so read it for the sense, and a mark such as `[tap 2]` can stand a few words
  away from what was meant: the list of taps says what was tapped.

## Tone, privacy, and handing work over

- American spelling everywhere, in pages, comments, messages and names.
- This is built in public. Professional, playful, kind to every project and person named; credit people for their work. Nothing personal about
  Pietro goes in the repository or on the site, beyond being the author and reviewer.
- Pietro reviews mostly on a phone: a reply that delivers a page links it rendered, and the pull request. A visual change comes with a phone-width
  screenshot. Every list of questions is numbered.
- A pull request with something to see shows it in its description: screenshots, before and after where there was a before. The pictures are kept outside this repository.
- A change to CI comes with what it costs on every run (measured) and what it catches.
