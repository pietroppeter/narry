---
title: narry's parts are one list, that a program compares with the code
domain: How we work
status: proposed
date: 2026-12-31
touches: how we work
look: "Whether a page Architecture is worth a list that has to be kept. The other way is a text written by hand and read again twice a year, which is less work and finds nothing by itself."
---

## Context

Pietro noticed on 30 December 2026 that narry has no single view of its components. He asked for a study of C4 or of other methods, for narry and for Operetta, his name for what his projects with agents share. He also proposed to give each piece of a post's summary a kind (a fix, a feature) and to track what it depends on.

The post [How to describe the architecture of narry](../devlog/does-c4-fit-a-library/) tried the methods on this repository. C4 draws things that run, so it fits the project around the library, and not the library. A list of parts with the files of each and the parts it may import could be compared with the real imports. The same program checked six working rules: the code does not follow three, and one of these shows a program that does not compile. The roadmap, the decisions, the changelog and the posts have no name in common for a part of narry.

## Decision

- **One file lists the parts of narry**: an id, a name, what it is, its files, and for the library the parts it may import. Every file of the repository belongs to one part.
- **A program compares the list with the imports, in CI**, and fails on an import that the list does not allow. The rules on what may import what are in this list, and `AGENTS.md` names it instead of repeating them.
- **A living page, *Architecture*, is made from it**, in the order of arc42's template: the goals, a C4 drawing of the project, the strategy in a few lines, the layers of the library with the table of who imports whom and for each part what happened to it, two or three calls followed through the parts, and a glossary of our own words. What has a page already is linked and not repeated.
- **The summary of a post, `content.md`, starts with `did`**: a kind (`added`, `fixed`, `faster`, `found`, `rule`, `open`), the id of a part, and a line. What waits for what stays in the roadmap, and is not written twice.

## Consequences

- A new file under a folder that no part has, or a new import between two parts, fails until somebody decides where it belongs.
- Decisions and steps of the roadmap can name a part by the same id later. This record does not ask for it.
- Operetta gets the list, the program and the page through the stage, once they have worked here.
