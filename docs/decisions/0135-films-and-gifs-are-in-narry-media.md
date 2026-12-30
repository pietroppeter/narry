---
title: The films and the GIFs of the site are in another repository, narry-media
domain: How we work
status: accepted
date: 2026-12-30
touches: how we work
look: "Whether the films are far from the pages that show them. The other way is to keep them beside each post, and let everybody who installs narry with nimble download them."
---

## Context

`nimble install narry` downloads the whole repository, site included, to install 1.2 MB of code. The post for the Nim forum added 18 MB of films, GIFs and pictures in one commit. With it, a copy of narry without its history was 35 MB compressed, and 22.5 of them were films, GIFs and pictures.
Films hardly compress, and git keeps every version of them, also after they are deleted.

Pietro asked on 30 December 2026 whether the videos were big and should be elsewhere, and proposed the name `narry-media`. He first asked whether the history would need a clean-up. No release contained that commit and hardly anybody had linked to it, so he agreed to replace it on `main`.

## Decision

- **Films and GIFs are in the public repository [narry-media](https://github.com/pietroppeter/narry-media)**, in a folder named after the post's notebook, or `band/` for the squares of the home page. GitHub Pages serves them.
  A heavy picture may go there too. The small pictures of a post stay in its data folder.
- **narry holds the list of those files with their sizes**, `docs/data/media.json`, written by `nim r tools/media.nim`. The pages find a film through it, and do not build when a film is not in it.
- **CI refuses a film or a GIF in narry**, of any size (`tools/bigfiles.nim`), and asks whether every file of the list is online with that size (`tools/media.nim --check`).
- **A film that a dated post shows is not replaced**: a new version has a new name.
- **The commit that brought the 18 MB is replaced on `main`, once.** The commit is the same without those files. This is an exception: history is not rewritten when a release holds it.

## Consequences

- A film is pushed to narry-media first, and the pull request in narry comes after.
- Without the network, a page shows a gap in place of its films. The home page keeps the picture under each one.
- The small films of the home page, 2.6 MB, stay in narry's history, because they came in with an older commit.
- The page *Weight* shows the size of narry-media too, so that we see it grow.
- What is left to download is the site's text and data, and NumPy's answers for the tests. Only a change in nimble would avoid those.
