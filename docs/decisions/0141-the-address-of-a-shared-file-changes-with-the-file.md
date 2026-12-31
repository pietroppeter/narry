---
title: The address of a shared file changes with the file
domain: How we work
status: proposed
date: 2026-12-31
touches: how we work
look: "The addresses of the style file and of Bubble Star's script now end with a mark such as ?v=749a1e72. The other way is to change nothing: after an update, some readers see a page in the wrong style for up to ten minutes."
---

## Context

All the pages share one style file, `site.css`, and one script, `bubble-star.js`. GitHub Pages tells a browser that it may keep a file for ten minutes without asking again (`cache-control: max-age=600`), and a site cannot change that number there.

On 31 December 2026, minutes after Bubble Star came online, Pietro saw two icons in the header of his phone where there should have been one: the old pencil and the new bubble. The phone had the new page, and the style file of the page before. The home page with that
older file shows the same two icons in Chromium.

## Decision

- The address of a shared file that changes with the site ends with a mark made from the file's content: `assets/site.css?v=749a1e72`. Another content gives another mark, so the browser takes it for a file it does not have, and asks for it.
- `assetHref(name, page, content)` in `docs/theme.nim` writes such an address. The style file, Bubble Star's script and the program of the snowflake on the home page use it.
- The site of Bubble Star does the same.

## Consequences

- A page that the browser has just downloaded never gets an older style file or an older Bubble Star.
- When nothing changes in the file the mark stays, and the browser uses the copy it has, as before.
- The other way round is still possible: a page that the browser kept, whose style file it no longer has, gets the newest one, because GitHub Pages ignores what follows the `?`. It lasts ten minutes at most, as before.
- The fonts, KaTeX and the pictures have no mark, because they seldom change. The programs of the other interactive figures are inside their pages, so they cannot be mixed.
