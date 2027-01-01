<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# How to describe the architecture of narry

```yaml
did:
  - {kind: found, part: records, what: "C4 fits the project around a library, and a list of parts that a program checks fits the library"}
  - {kind: found, part: gpu, what: "The GPU backend does not compile together with the ready-made library for C"}
  - {kind: open, part: records, what: "Our lists of work have no common names for the parts"}
```

## Point

C4 suits the project that builds narry, not the library. For the library we listed the parts, and a program compared the list and six working rules with the code: three rules are not followed, and one of them shows a fault.

## Facts

- C4 (Simon Brown) draws software at four levels: context, containers, components, code. A container is something that has to be running. For a library its site suggests UML, or a drawing of a program that uses the library.
- For a library, these fit better: Kruchten's development view (modules in layers), a short ARCHITECTURE file (Kladov), a dependency matrix, and a reflexion model (a program compares the drawing with the code).
- The trial: 2799 files in 28 parts, 13 of them the library.
- Four pairs of parts have imports that are not in the list (9 imports). Two are the GPU and the Arraymancer backend importing the CPU backend.
- Rules not followed: who may name a backend (5 modules), never import `backends/cpu` (2), where `when defined` may stand (12). The first and the third are too strict.
- The second is a fault: a program with the GPU backend and `-d:narryLibrary` (the CPU backend already compiled) does not compile.
- arc42 (a template, twelve sections) as a checklist: narry lacks the goals in order, a short strategy, a runtime view, a glossary of its own words. `a + b` on two arrays does not call `add`.
- Does such a description help agents? One study: no gain, 20% more cost. Another: 33 to 44% fewer steps.
- Our six lists share no names for parts.
- `did` entries (kind, part, a line) tried on 14 summaries: 39, of six kinds (`added`, `fixed`, `faster`, `found`, `rule`, `open`). Git names the part in 17 of the 27 that changed something, in 2 of the other 12.
- Operetta: 8 of its 20 parts are in at least five of six projects; four are in narry alone.
- Accepted by Pietro (1 January 2027): a page *Architecture* made from the list and checked in CI; `did` at the start of each `content.md`; Operetta waits.
- The goals, in his order: right numbers; one source for Nim 2, Nimony and a web page; any backend; small; fast enough, not necessarily the fastest.

## Terms

- Backend: the part of narry that holds an array's numbers and computes with them.
- Operetta: Pietro's name for the way of working that his projects with agents share.

## Not known

- Whether two agents would choose the same parts for the same entries.
- The Arraymancer backend has the same import as the GPU backend; it was not compiled with the library.

## Links

- [Decision 0138](https://pietroppeter.github.io/narry/decisions/#0138-narry-s-parts-are-one-list-that-a-program-compares-with-the-code) and [decision 0147](https://pietroppeter.github.io/narry/decisions/#0147-what-narry-is-for-in-order)
- [arc42](https://arc42.org/overview)
- [C4, questions and answers](https://c4model.com/faq)
- [Kladov, ARCHITECTURE.md](https://matklad.github.io/2021/02/06/ARCHITECTURE.md.html)
- Studies: [2602.11988](https://arxiv.org/abs/2602.11988), [2604.13108](https://arxiv.org/abs/2604.13108), [2611.29916](https://arxiv.org/abs/2611.29916)
