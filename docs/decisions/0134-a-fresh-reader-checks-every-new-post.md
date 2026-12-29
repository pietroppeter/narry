---
title: A fresh reader checks every new post before it is published
domain: How we work
status: accepted
date: 2026-12-29
touches: how we work
look: "Whether each post waits a few minutes for an agent who has not followed the work to read it. The other way is to trust whoever wrote it, and to leave the unclear sentences to Pietro."
---

## Context

Pietro found more and more sentences in the posts that sounded like slogans and did not tell him anything, such as *One name, one home*. An agent writes them just after doing the work. It knows what the short sentence stands for, and does not see that the page never says it.

We tried a reader that had only the finished page. Two agents, one with Opus and one with Fable, each read two posts and listed up to 15 sentences they could not follow. Six sentences that both had listed were put before Pietro, and he found all six unclear. The readers
also miss some: of six sentences that he had marked by himself, one reader listed two and the other one.

Pietro, on 29 December 2026: "yes, a fresh reader should check every new post".

## Decision

- **Before a new post is published, an agent who knows nothing of the work reads the finished page** and lists the sentences it cannot follow.
- **The thread that wrote the post rewrites them**, from what it knows of the work, before the pull request is merged or a preview goes to Pietro. One that stays as it is has its reason in the pull request.
- **It is one agent, and it is new**: it gets the words of the page and one request, the same for every post, and nothing else. This is the one case where a thread starts another agent without being asked.
- How to do it, the request and the rules for rewriting are in the skill `.claude/skills/fresh-reader/`.

## Consequences

- A post waits a few minutes more, and costs one short run of an agent.
- `tools/pagetext.nim` writes the words of a page, without its folds and its source, so that the reader meets what a person meets.
- The reader finds a part of what is unclear, not all of it. What Pietro marks after that is a reason to change the request.
- Posts that are already published are not read again because of this rule.
