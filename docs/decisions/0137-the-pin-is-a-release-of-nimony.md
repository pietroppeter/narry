---
title: The pin is a release of Nimony
domain: How we work
status: accepted
date: 2026-12-31
touches: how we work
look: From now on narry is tested with the last release of Nimony, about one every three months, and no longer with a commit of the day. The other way is to go on taking the newest commit, to meet its changes sooner.
---

## Context

Nimony had no stable release, so narry named one commit of it, the pin, and moved it with every release of narry and when a
phase opened (decision 0081). Nimony 6.0.0 came out on 29 December 2026, with a promise: "Code that compiles with 6.0.0 keeps
compiling with the releases of the 6 line". A release is planned about every three months. The project also publishes finished
compilers for each release.

Pietro, on 30 December 2026, asked to update to 6.0.0 before the next release of narry.

## Decision

- **The pin is a release of Nimony.** `reference/PIN` has its version, its commit and the name of its download.
- **It moves when Nimony has a new release**, with the steps that decision 0081 set: the differences asked again, the tests, the speed.
- **`tools/nimony.sh` downloads the compiler**, checks that it was built from the commit of the pin, and builds that commit from the source where there is no download.
- A commit between two releases is taken only when it corrects something that narry waits for.
- Everything else of decision 0081 stays.

Pietro accepted it on 2 January 2027.

## Consequences

- A user reads *Nimony 6.0.0* and can download the same one.
- GitHub's test machines and a new cloud session have Nimony in seconds. A build takes minutes.
- narry hears of a change in Nimony up to three months later. Whoever wants to know sooner sets `NIMONY_HOME` to a newer build.
- The promise is about programs. narry also reads the count of owners of a `ref` from memory (`src/narry/compat/owners.nim`) and has plugins, which are written with the
  compiler's own modules: these can still change, so the tests are run again at each release.
