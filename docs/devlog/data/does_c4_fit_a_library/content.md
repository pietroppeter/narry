<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Does C4 fit a library?

## Point

C4 suits the project that builds narry, not the library. For the library we listed the parts and compared the list with the code: three of six working rules are not followed, and one of them hides a fault. We propose one list of parts, checked by a program.

## Facts

- C4 (Simon Brown) draws software at four levels: context, containers, components, code. The first two need something that runs. For a library its site suggests another notation, such as UML, or a drawing of a program that uses the library.
- For a library, these fit better: Kruchten's development view (modules in layers), a short ARCHITECTURE file (Kladov), a dependency matrix, and a reflexion model (a program compares the drawing with the code).
- The trial: 2799 files in 28 parts, 13 of them the library.
- Four imports between parts are not in the list. Two are the GPU and the Arraymancer backend importing the CPU backend.
- Rules not followed: who may name a backend (5 modules), never import `backends/cpu` (2), where `when defined` may stand (12). The first and the third are too strict: their text should change.
- The second is a fault: a program with the GPU backend and `-d:narryLibrary` (the CPU backend already compiled) does not compile.
- Studies disagree on whether a description of a project helps agents. One found no more tasks solved in general, and over 20% more cost. Another found 33 to 44% fewer steps. So the map is for people and for the check.
- Our six lists, such as the roadmap and the decisions, share no names for the parts.
- Trial of `did` entries (kind, part, a line) on 14 summaries: 39 entries, six kinds (`added`, `fixed`, `faster`, `found`, `rule`, `open`). Git names the right part in 17 of the 27 entries that changed something, and in 2 of the 12 that are found or open. So the writer names it.
- Operetta: 8 of its 20 parts are in at least five of six projects; four are in narry alone.
- Proposed to Pietro: a page *Architecture* made from the list and checked in CI; `did` at the start of each `content.md`; Operetta waits until the page works for narry.

## Terms

- Backend: the part of narry that holds an array's numbers and computes with them.
- Operetta: Pietro's name for the way of working that his projects with agents share.

## Not known

- Whether two agents would choose the same parts for the same entries.
- The Arraymancer backend has the same import as the GPU backend; it was not compiled with the library.
- C4's passage on libraries was read only in a search engine's excerpts.

## Links

- [Decision 0138](../../../decisions/#0138-narry-s-parts-are-one-list-that-a-program-compares-with-the-code), proposed
- `parts.json`, `parts.nim`, `measured.json`, `trial.yaml`, `projects.json`, `shared.json`, in this folder
- [C4, questions and answers](https://c4model.com/faq)
- [Kladov, ARCHITECTURE.md](https://matklad.github.io/2021/02/06/ARCHITECTURE.md.html)
- Studies: [2602.11988](https://arxiv.org/abs/2602.11988), [2604.13108](https://arxiv.org/abs/2604.13108), [2611.29916](https://arxiv.org/abs/2611.29916)
