<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A stage for the next library

```yaml
did:
  - {kind: added, part: stage, what: "tools/stage.nim writes a new repository with narry's site, rules and checks"}
```

## Point

One command, `tools/stage.nim`, writes a new repository with the site, the working rules and the checks of narry, and without what is about arrays. It copies from narry as it is today.

## Facts

- `nim r tools/stage.nim ../twig twig "What it is."` writes 4,431 lines copied from narry and 617 for the new library to change (27 December 2026; empty lines, fonts and the files that draw formulas are not counted).
- The pages of *twig*, the example, build, and its tests pass on Nim, on Nimony and on JavaScript.
- Copied: the page review, the site's blocks and look, the devlog, the roadmap, the decisions, the checks, the setup.
- A start to change: the working rules, the home page, CI in four jobs, an entry point, a first phase of five steps.
- Stays in narry: rules on arrays, the comparison with NumPy, the guide, the Reference, the benchmark, the library.
- narry's name, address, icon and versions were spread over eight files. Now they are in `docs/library.nim`, and the list of pages in `docs/pages.nim`.
- Lines that are only narry's stand between the marks `>>> only narry` and `<<< only narry`, and are left out. So are the CSS rules made for one post. `docs/theme.nim` goes from 935 lines to 652.

## Why a command and not a GitHub template

- Ten files are in all three projects, copied from one to the next (`review.js` from tabelline). `tools/drift.nim` is the same in all three, but `docs/blocks.nim` grew from 531 lines to 690 to 1,157, and only 63 of nimaki's 226 lines of rules are still in narry word for word.
- A template would soon be old, and somebody would have to update it.
- The price: narry's shared files must not name narry. CI writes *twig* in every pull request and builds, tests and checks it, without the tests on Nimony and without publishing. It does not search for the word narry.

## By hand in a new repository

Make it on GitHub, read its `AGENTS.md`, write its first post, choose its look.

## Terms

- Framework: what a library needs to be built this way, whatever it is about.
- Referee: the tool that compares answers with those of a reference.
- narry itself is a package of the new site, because the pages draw arrays with it. The library does not need it.

## Not known

- No repository has been made on GitHub with it, so GitHub has not run its CI file.
- The guide, the Reference and the benchmark are not in it: they still know that they are about narry.
- Whether the framework should be a package that both libraries depend on.

## Links

- `tools/stage.nim`, `tools/stagetest.sh`, `stage/`; the post *A stage for an array*; decision 0005.
