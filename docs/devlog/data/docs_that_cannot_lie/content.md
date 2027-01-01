<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Docs that cannot lie

```yaml
did:
  - {kind: added, part: guide, what: "The Reference, made from the source"}
  - {kind: added, part: checks, what: "tools/apidoc.nim runs every example of the Reference"}
```

## Point

narry's API reference is made from the source by a tool, and CI runs every example in it. An example that does not print what it says fails the run, so the page cannot fall behind the code.

## Facts

- On 24 December 2026 the library exported one name, `narryVersion`, with one example. The rule was put in place before the first array code arrived.
- nimaki and gleam-in-nim have no reference and did not miss one: nimaki has one entry point, and Gleam's compiler is a program. narry is to have a few hundred functions, called by name; the Array API standard has 226 entries.
- `tools/apidoc.nim`, adapted from tabelline's, asks the compiler (`nim jsondoc`) which names are exported, and takes each doc comment from the source as written.
- A doc comment holds an example in a `nim` fence and what it prints in a `text` fence.
- `nim r tools/apidoc.nim --check` fails on: a module or exported name with no doc comment; a proc, func, template, macro or iterator with no example; an example with no `text` fence or another output; a function that the coverage map calls done and no module exports.
- All the examples are compiled once, as one program.
- Four failures were tried by hand on a scratch module, and each gave one `ERROR` line: an undocumented constant, a proc with no example, a wrong output, an example that does not compile.
- The check takes 4.5 seconds, most of it to compile the tool.
- The coverage map says what should exist, by the standard. The Reference says what exists, by the code.
- The rule that every function needs an example was the agent's. Pietro adopted it as a trial (decision 0017): "We can try to adopt it now and see if we need to allow for exceptions later".

## Terms

- Doc comment: a comment that starts with `##` under a declaration; Nim's compiler keeps it.
- Fence: a block of code between lines of three backticks.
- Referee: the tool that compares narry's answers with NumPy's.

## Not known

- What the check will cost when the library has its first fifty functions.
- Whether the words of a doc comment are true: no check reads them.
- The examples run on Nim 2 only. Whether a value is right on Nim, on Nimony and in JavaScript is the referee's job.

## Links

- Decision 0017; tabelline's `tools/apidoc.nim` and Reference; Nim's documentation of `jsondoc`; the post *The referee*.
