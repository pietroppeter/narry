<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# From nimarray to narry

```yaml
did:
  - {kind: added, part: entry, what: "The library is called narry and no longer nimarray"}
```

## Point

On 26 December 2026 the array library nimarray was renamed narry. One result changed too: a snow crystal grown from the letters of the name.

## Facts

- The name: *n* (for Nim, or any number of dimensions) and *array*. *Nary* is a dialect word for "not one": nary a loop to write, nary a dependency. Narry is also the fans' name for Niall and Harry of One Direction, and the numbers of an array lie in memory in one row.
- The old name was written 4,585 times, in 890 of 1,725 files. 133 files changed their own name or their folder's. 200 different words had the name inside.
- A program that uses the library changes one word, in its imports and switches. No second name exists, because 0.1 was not announced and few people have installed it. The old switch `-d:nimarrayStop` is ignored without an error.
- At the next release the entry in Nim's list of packages becomes narry, with no alias.
- The old name stays in 36 places: patches (10), the changelog up to 0.1.2 (5), and words about the rename or links to an old commit (21); and on this page.
- The snowflake: the letters of a name choose the weather (the water in the air, and the extra water that ice gets in each step) of the crystal. The new name gives another crystal, which reaches the edge in 510 steps; the old took 650.
- The rename is a program, `rename.py`, because several threads change the repository at once: it can be run again on a newer `main`. It needs only Python and Git, and two lists say what keeps the old name. It ran twice in the end: the first time it left history alone, and records with the old name were harder to read.
- A branch from before the rename crosses it with `rename.py --sync main`: the branch and the commit where it began are renamed first, then git merges. Tried on one pull request (18 files, 344 new lines): a plain merge had conflicts in 6 files, this way none.
- GitHub redirects the old address of the repository, not of the site. No pages were put at the old addresses: the site was three days old and nobody had announced it.
- A measurement that takes an older library out of git must be run from a checkout of that time.

## Terms

- Backend: the part of narry that holds the numbers and computes.
- Thread: a conversation with Claude that has a goal.

## Not known

- The pages of Merriam-Webster and Fanlore were read through a search engine, not directly.

## Links

- Decision 0113 in `docs/decisions/`; the posts *Growing a snowflake on a Playdate* and *How small can narry get?*; GitHub's *Renaming a repository*.
