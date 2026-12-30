---
title: Every post is rewritten to be clear, the published ones too
domain: How we work
status: accepted
date: 2026-12-30
touches: how we work
look: "Whether a post may become a quarter longer to be clear. The other way is a limit of about a tenth, which leaves some explanations out."
---

## Context

A fresh reader (decision 0134) finds sentences that a stranger cannot follow, but only a part of them, and only in new posts. Pietro asked for more ways of writing to be tried and judged, and for the best one to be applied to all the posts, those already published too.

Three passages, each in three versions, were put before him first. He ranked the published text last each time. New agents, who did not know which text was which, ranked the same passages, and agreed with him in 23 of 27 pairs, so agents judged the rest. Compared were: guidelines given from the first
sentence, a list of the content first and the prose from it, a rewrite of the finished text, and a rewrite by an agent who could also read the code and the data. The last one came first in every comparison of the last round. Checking the rewritten texts found statements that had become stronger than their
sources, and also some twenty statements of the published posts that were wrong or not exact.

He then read three published posts before and after, with a comment on each passage. The comments said that the process had also rewritten sentences that were clear, and that some had lost their life. He was asked whether the new pages are clearer, whether 25 to 29% longer is fine, and whether the other posts should follow with
the rule that a clear sentence stays as it is. His answer: "yes yes and yes".

He also asked for the content of a post in plain text beside it: "a plain way", in Markdown, "without all the HTML", useful for agents.

## Decision

- **A finished post goes through four hands before it is published**: whoever did the work writes the draft, a new agent rewrites it, another one checks each statement against its source, and a third reads only the finished page. How is in the skill `.claude/skills/clear-post/`.
- **A sentence that is already clear stays as it is**, also when it is playful.
- **A post may become about a quarter longer.**
- **The posts already published go through it too.** What a post says does not change, except a statement that its own sources contradict, which is corrected. The words of people stay to the letter.
- **Each post has `content.md` in its data folder**: what it says, in at most 500 words of plain Markdown, written from the finished text.

## Consequences

- A post costs three runs of agents, and more minutes, before it is published.
- A dated post may differ from the text of its day. Git keeps the old one.
- The files `content.md` are not served to agents yet, only kept in the repository.
