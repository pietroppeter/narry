---
title: narry's pages load Bubble Star from its own repository
domain: How we work
status: accepted
date: 2026-12-31
---

## Context

A reader of any page of the site can comment on it, by writing or by talking. The program that does this began in tabelline as the review mode, was copied here, and grew here. On 31 December 2026 Pietro called it Bubble Star
and asked for a repository of its own, [bubble-star](https://github.com/pietroppeter/bubble-star), so that it can be on every web page. Then there were two copies again, ours and that one.

## Decision

Pietro, 31 December 2026: "So now we will use this bubble star in narry directly from here."

- The repository is a dependency of the pages, as nimib is: `deps.lock` has its commit. narry has no copy in its own history, and nothing of Bubble Star is changed here.
- When the pages are built, the script is written to `docs/assets/bubble-star.js`, which every page shares and git ignores. So the site still loads nothing from elsewhere.
- Its colours are narry's. Pietro also asked that the bubble in the header has the grey of the icons beside it, and that an open review shows in the colours of the site, not as a black square. Bubble Star has settings for that now, and ours are in `docs/theme.nim`.
- Comments that a reader wrote before and never copied are kept: the first visit brings them along.
- A new repository written by `tools/stage.nim` gets the same dependency.

## Consequences

- A change is made once, in Bubble Star, and reaches narry when its commit in `deps.lock` moves. That is by hand, so a correction made there is not here by itself.
- An export begins with `format: bubble-star/1` in place of `nimib-review/6`. The skill that reads it knows both.
- This replaces no decision record: the copy was a rule of `AGENTS.md` only.
