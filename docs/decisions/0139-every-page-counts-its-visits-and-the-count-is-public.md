---
title: Every page counts its visits, and the count is public
domain: How we work
status: accepted
date: 2026-12-31
touches: how we work
look: "Every page now asks another site, plausible.io, for a script. The other way is to know only what GitHub tells the owner of a repository, which says nothing of the site's pages."
---

## Context

narry is about to be announced on the Nim forum, with three posts that hold films. Pietro asked on 31 December 2026 how to know how many people see them. GitHub Pages does not say.

He uses [Plausible](https://plausible.io) on his other sites and keeps their dashboards public, in the list [public-analytics](https://github.com/pietroppeter/public-analytics). He proposed the same here, on every page,
with the dashboard shown in a page of the site and all of it documented.

The site had a rule against it: no script, font or style from another site.

## Decision

- **Every page counts its visits with Plausible**, which uses no cookies. The script comes from plausible.io: an exception to the rule, for this alone.
- **The count is public**: the page *Visitors* shows the dashboard and says what is counted. The footer of every page leads there.
- **Only the site itself is counted**, not a preview, a copy or a build on a laptop.
- **What follows `#` in an address is not sent.** The playground keeps a reader's program there.
- **A film that a reader starts is counted**, as an event called `Film`. One that plays by itself is not.
- **A reader can leave the count** with a switch on *Visitors*.

## Consequences

- A page works the same when plausible.io does not answer, or when an ad blocker stops the script. Those visits are missing from the count.
- A direct link to a film cannot be counted. To know how often a film is seen, share the page it is on.
- Plausible makes a script for each site, and its settings there also decide what it counts: today visits, links to other sites, downloads and forms that are sent. A change of the settings changes the page *Visitors* too.
- nimib 0.4 has no place for what a site adds to every head, as `head_other.mustache` was before. `docs/blocks.nim` adds it under the same name, until nimib does.
- A new library made from this stage counts nothing until it writes its name in `plausibleSite`.
