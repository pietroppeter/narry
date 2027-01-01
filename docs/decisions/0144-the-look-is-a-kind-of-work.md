---
title: The look is a kind of work, in orange
domain: How we work
status: accepted
date: 2027-01-01
touches: how we work
look: Three posts change their number, tool.3, tool.18 and tool.20 to look.1, look.2 and look.3, against the rule that a number never changes. The other way was to leave them, and to start the kind with the next post.
---

## Context

Work on how the pages look was filed under tooling: the choice among four looks, the sliders that every figure shares, the squares at the top of the home page. Decision 0143 had just made `prose` a kind of its own, for work on how things are told.

Pietro, 1 January 2027: "this kind of activity on the look, the style of the page, is something that in principle should be its own type of activity. I mean, it's not really tooling."

## Decision

- There is a ninth kind, `look`, with the code `look`: work on how the pages look and are used. Colours, corners, controls and the order of things on a page belong to it. The page *The look* shows the result.
- Its colour is orange, `--orange` in `docs/theme.nim`, one value for each mode. Four colours were tried among the small squares of the roadmap. Teal was too close to the green and to the blue, indigo stood between the blue and the purple, and red looked like an error. Indigo and red are farther from their nearest neighbour than orange on a light page, so this choice was made by eye.
- *The look, iterated* was `tool.3` and is now `look.1`, *One slider for every figure* was `tool.18` and is `look.2`, and *A square for every side quest* was `tool.20` and is `look.3`. Pietro said yes to moving them. Their addresses are the same, and the old numbers are not used again.
- This is the second exception to decision 0098, where a number never changes, after `prose.1`.
- `tooling` is teal, `--teal`, and no longer green. Pietro suggested it: green and red are the usual colours of success and failure, and green is used here for what is done or right.
- There should be no tenth kind with a colour of its own: in a square of 13 pixels it could not be told from the others.

## Consequences

- A link to `devlog/#tool.3` and to the other two old numbers leads to the top of the Devlog page. No page of this site had one.
- A small change to the look still needs no post. Several that belong together get one.
