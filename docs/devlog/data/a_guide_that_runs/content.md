<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A guide that runs

```yaml
did:
  - {kind: added, part: guide, what: "The user guide, whose examples run on Nim 2, JavaScript and Nimony on every push"}
  - {kind: fixed, part: functions, what: "echo prints an array on Nimony"}
  - {kind: rule, part: rules, what: "A change of the public interface changes the user guide in the same pull request"}
```

## Point

narry, an array library for Nim, has a user guide, from `import narry` to a logistic regression, with the reason for each choice of syntax. Its examples are programs that CI runs on Nim 2, on JavaScript and on Nimony on every push, so the page cannot show an output that is no longer true.

## Facts

- 48 examples in 12 files of `guide/`. `# ---- name` starts an example, and a `.txt` beside each file holds what the examples print. The page shows both and runs nothing. It does not build if an example is not shown.
- They are files and not code of the page, because a page runs its code only on Nim 2.
- `nim r tools/guide.nim` puts all files but one in one program, a procedure for each, compiles it three times and compares what it prints with the `.txt`. One program, because starting a compiler is what costs time. `guide/nimony.nim` is compiled alone, as it is: it is the program shown to a Nimony user.
- `--update` rewrites the `.txt` files from Nim. Their diff shows what a change of the library does to a user.
- A button runs 47 examples (all but the whole program) in the reader's browser: 1531 kB of JavaScript, 166 kB gzipped, 163 ms in a headless Chromium.
- Writing the guide found three things. `echo a` did not compile on Nimony, whose `echo` needs a `write` for each type: fixed in `src/narry/compat/printing.nim`. On Nimony a call that can fail must be inside a `try` or in a procedure marked as able to fail, so a program cannot compute with arrays at its top level outside a `try`: said in the guide, with a program that works. `1e-7` and `1e20` print differently on JavaScript: not fixed, and added to the roadmap step *Faster loops, and what is left*.
- The guide is also written as Markdown, `guide/index.md` (28,848 characters), the first link of `llms.txt`.
- The check takes 10 seconds for Nim and JavaScript and 10 for Nimony when nothing is compiled (Nimony's standard library already built), 2 and 1 when run again (measured once).
- A pull request that changes the public interface changes the guide too.

## Terms

- Nimony: the new implementation of Nim.
- `{.canFail.}`: says on Nimony that a procedure can fail, and nothing on Nim 2.
- `-d:narryStop`: a failure stops the program and raises nothing.

## Not known

- Browsers other than Chromium and `nimble install` were not tried.
- Whether a newcomer finds the order of the sections right.

## Links

- [User guide](https://pietroppeter.github.io/narry/guide/), `tools/guide.nim`, `docs/guide.nim`
- Decisions 0026, 0027, 0029 (syntax) and 0031 (Markdown for agents)
