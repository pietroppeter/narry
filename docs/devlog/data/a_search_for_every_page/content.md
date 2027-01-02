<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A search for every page of this site

```yaml
did:
  - {kind: added, part: site, what: "A search in the bar of every page, for posts, pages, decisions and names of the Reference"}
  - {kind: added, part: guide, what: "Every name in the Reference has an address of its own"}
  - {kind: open, part: site, what: "The search is not tried on a real phone"}
```

## Point

Every page of narry's site has a magnifier. It finds posts, pages, decisions and exported names by a few letters, and takes the closest words when one is misspelled. The search runs in the browser, on an index made when the site is built.

## Facts

- It started when Pietro, who makes narry, had no way to search for the post on lengi, a memory checker, which he wanted to send to a forum.
- narry is an array library for Nim. Its site is files on GitHub Pages, with no server of ours, so the search runs in the page. What is typed is sent nowhere.
- The index has, for each word, the sections where it stands. It is made from the finished pages, by `docs/search.nim`. Nothing is added by hand.
- Words in more than half of the posts and pages are listed without places, and a result does not need to have them.
- A page downloads the index (about 340 KB compressed) and the program (about 20 KB) only when the search is first opened.
- The window and its field are made at once, because an iPhone shows its keyboard only for a field chosen in direct answer to a press.
- A result has every word typed, or longer words that start with it; in a title the letters can be in the middle of a word. The words can be in different sections of a page. An exact title gets the most points, then a word in a title, in the description, in a heading. A word in the text gets more points when few sections have it.
- A word that no page has is replaced by the closest ones: one letter added, removed or changed, or two neighbors swapped, in words of three or four letters, two from five letters on, three words at most. *langhi* finds *lengi*.
- A result names sections and cannot show the sentence around a word, because the index does not hold the text.
- It was checked in Chromium at a phone's width, by `browser.mjs`, which is run by hand.

## Terms

- Index: a list of words, each with the places where it stands.

## Not known

- How it behaves on a real phone, above all the keyboard of an iPhone.
- Pagefind, an existing search for such sites, was not tried.
- Whether the magnifier stays in the bar: a question for Pietro (decision 0152).

## Links

- [Decision 0152](https://pietroppeter.github.io/narry/decisions/#0152-the-search-of-the-site-runs-in-the-reader-s-browser-from-an-index-made-with-the-pages)
- [A memory checker, and the bytes a failure kept](https://pietroppeter.github.io/narry/devlog/a-memory-checker/)
- [Docs that agents can read](https://pietroppeter.github.io/narry/devlog/docs-for-agents/), which proposed the step
- [Pagefind](https://github.com/Pagefind/pagefind)
