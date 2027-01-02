---
title: narry is written in American spelling
domain: How we work
status: accepted
date: 2027-01-02
---

## Context

The pages, the documentation and the messages of narry were written in British spelling. `narry/picture`, released on 1 January 2027, added names that a program types and that differ between the
two: the argument with the list of colors, and the list from black to white.

Pietro, 2 January 2027, asked whether *centered* stays British: "let's make the choice that we use American spelling (more international now and I a more used to it)". He was then shown the names that
programs type, and chose to change those too.

## Decision

1. **Everything is in American spelling**: pages, dated posts, documentation, messages, comments and names in code. `nim r tools/spelling.nim` (in CI) fails on a British word, and `--update` writes the
   American one.
2. **Four names change in 0.3.3.** In `narry/picture` the argument is `colors`, and the list is `grays`. In `narry/draw` the two looks are `lkGray` and `lkColor`.
3. **What stays**: what somebody else wrote, the addresses of posts, the ids of steps, and words that both spellings have, such as *towards*.

## Consequences

- The old names of the list and of the two looks still work, with a warning from the compiler. The argument has no second name: a program that names it with the old spelling does not compile with 0.3.3.
- The address of a section whose title changed still leads to it.
- On the page Playground a program shared before this day still runs: `picture` takes the old argument too.
