---
title: The title and the opening of a post are read alone
domain: How we work
status: proposed
date: 2027-01-01
touches: how we work
look: "One more agent for each new post, the fifth. The other way is one more question to the agent who reads the whole page, which costs nothing, but that agent knows the answer by the time it is asked."
---

## Context

Eight side quests opened with a detail or a story, and not with what they show and what narry does in it. All eight had been read by the agent who reads the whole page (decision 0136). In all eight it had found an answer missing or late, and the repair had added the answers, without making the point come first. Pietro found the first of the eight, the town, and asked for the others.

## Decision

- Before the whole page is read, a new agent gets only the title, the lede and the opening, and says what the article shows and what the library does in it. The request is in the skill `.claude/skills/fresh-reader/`.
- If its answer is a detail, the opening is written again. Something is taken out before anything is added.

## Consequences

- A post needs five agents. The new one reads a few hundred words, so it is the cheapest of them.
- It has not been tried on the old openings, with agents who do not know which text is old. If it finds nothing in the next ten posts, it should go.
