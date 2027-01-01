---
title: Prose is a kind of work, in pink
domain: How we work
status: accepted
date: 2027-01-01
touches: how we work
look: One post changes its number, tool.26 to prose.1, against the rule that a number never changes. The other way was to leave it, and to start the new kind with the next post.
---

## Context

The devlog had seven kinds of post: research, plan, build, tooling, performance, side and release. Two pieces of work fitted none of them well: the rewriting of every post so that it can be understood, which was filed under tooling, and Pietro's review of the titles, pictures and openings of the side quests.

Pietro, 1 January 2027: "I am thinking about a new type of activity which is what I would call "prose related" and it is about improving how we tell things. I think the rewrite and this activity fall in this area."

## Decision

- There is an eighth kind, `prose`, with the code `prose`: work that changes how we tell something that is already there. Titles, openings, captions, pictures that explain and the order of an article belong to it.
- The article of a new piece of work is part of that work, and has the kind of that work.
- Its colour is pink. Pietro: "I do like pink for the colour." It is a colour of its own, `--pink` in `docs/theme.nim`, one value for each mode, because no mix of the six colours of the look gives a pink that can be told from the purple of `build` in a small square.
- The post *Every post, rewritten to be clear* was `tool.26` and is now `prose.1`. Pietro: "I would also change the old rewriting post and update accordingly." Its address is the same. The number `tool.26` is not used again.
- This is an exception to decision 0098, where a number never changes. The rule stays for every other post.

## Consequences

- A link to `devlog/#tool.26` leads to the top of the Devlog page. No page of this site had one.
- The review of the side quests is a step of kind `prose` on the roadmap, and ends with a post, `prose.2`.
