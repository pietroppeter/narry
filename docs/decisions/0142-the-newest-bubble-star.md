---
title: Every page loads the newest Bubble Star from its own site
domain: How we work
status: accepted
date: 2027-01-01
---

## Context

Bubble Star is the button with which a reader comments on a page. Since decision 0139 each change of it needed two pull requests, one in its own repository and one here that moved its commit in `deps.lock`, and the whole site was built again each time: about fifteen minutes. It changes several times a day at the moment.

## Decision

Pietro, 1 January 2027: "we could just have narry point to the latest version on GitHub, so that we do not have to go through the hassle of changing on narry side. It's all still very experimental."

- Every page loads `https://pietroppeter.github.io/bubble-star/bubble-star.js`. `docs/assets/bubble-star.js` is gone.
- Pietro knows that it goes against the rule that a page loads its files from `docs/assets/`: "it's an exception".
- A browser may keep an older script for up to ten minutes. So he asked that one can see which version is in use: the window behind **?** says the version, the commit and its time, and an export says the version and the commit.
- A page built with `-d:singleFile`, which must work alone, still has the script inside, from the commit of `deps.lock`.

## Consequences

- A change made in Bubble Star is on every page of narry without a pull request here. So is a mistake: Bubble Star's own tests are what stands before it.
- The address is on the same host as this site, so no other company learns about a reader.
- Old pages work with a newer script: an attribute of the tag must go on meaning the same.
- When Bubble Star settles, and has releases, the pages can go back to a fixed version.
- This replaces the part of decision 0139 on how the script reaches the pages, and for Bubble Star the part of decision 0141 on its address.
