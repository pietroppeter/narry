---
title: The search of the site runs in the reader's browser, from an index made with the pages
domain: How we work
status: proposed
date: 2027-01-02
touches: how we work
look: Every page has one more icon, a magnifier. The other way was a page of its own for the search, or a link to a search engine.
---

## Context

The site has many posts, decisions and names of the Reference, and a reader found one only by knowing where it was. Pietro met this on 2 January 2027, when he wanted to send a post to a forum, and asked to
work on the step *Search on the site*. The pages are files on GitHub Pages: no server of ours can answer a search.

## Decision

1. **The index is made from the finished pages**, by `docs/search.nim`, the last module of `docs/all.nim`. Nobody keeps it up to date by hand.
2. **The search runs in the page** (`docs/search_app.nim`, compiled with `nim js`). What a reader types is sent nowhere.
3. **A page downloads the program and the index only when the search is opened.** Until then it has a button and a few lines of script.
4. **The index has, for each word, the sections where it stands**, not the text. So a result names a section and shows no sentence around the word.
5. A word that no page has is replaced by the closest ones, and the window says so.

The other ways:

1. [Pagefind](https://github.com/Pagefind/pagefind), a search for sites without a server. It would be a new program in the build. Not tried.
2. A search engine, limited to the site. It knows a new page only after some days, and sends what is typed to somebody else.

## Consequences

- A page built by itself has the button, and the search works once `docs/all.nim`, or `docs/search.nim` after the pages, has written the index.
- A page that must work alone (`-d:singleFile`) has no search.
- A new kind of thing to find is added in `docs/search.nim`.
