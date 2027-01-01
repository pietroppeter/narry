<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The films move out

```yaml
did:
  - {kind: fixed, part: posts, what: "The films are in a repository of their own, so whoever installs narry does not download them"}
  - {kind: added, part: checks, what: "tools/media.nim keeps the list of the films"}
```

## Point

On 30 December 2026 a post for the Nim forum added 18 MB of films to what everybody downloads to install narry. The films moved to a repository of their own, narry-media, and the commit that had brought them was replaced.

## Facts

- nimble downloads every file of the repository, the site included, and the files of the older releases. If each commit were a release, the download would be 30 MB before the forum post, 48 with its films, 27 after the move. It is smaller than before because the short films of the home page moved too.
- Replacing the commit does not change an install. It changes a clone: the main branch with its history went from 43 to 25 MB, and a plain `git clone`, which takes every branch, from 72 to 26, once an old branch was deleted.
- Films stay large in Git because they are compressed already: 41 films and GIFs were 20 MB and stayed 20. NumPy's answers for the tests are 19 MB of text, packed in about 5.
- GitHub Pages serves the files of narry-media. A plain link to a file on GitHub does not say that it is a video, and a browser may refuse to play it.
- narry keeps a list of the files and their sizes, `docs/data/media.json`, written by `tools/media.nim`. Just after the move it had 50 files. A film that a post shows is not replaced: a new version gets a new name. A page that names a film outside the list does not build. The checks ask whether each file is online with that size, because the films of the forum post did not play at first and every check had passed.
- A commit's id is computed from its content and from the id of the commit before, so changing one changes all that follow. Three commits were written again with `git filter-branch`, after the films were online.
- The price was small: no release held the commits, and there were hardly any links to them. Commits that a release holds are never replaced.
- Left: 27 MB for an install, about 14 of them today's files. To go lower, nimble could download only what a package needs, which Pietro prefers, or the library could have its own repository. 2.6 MB of home page films stay in the history.

## Terms

- Tag: the name that marks a release in Git.
- Id: the name of a commit, computed from what is in it.

## Not known

- Who else has a clone. GitHub still shows the replaced commits in the old pull request, and pushing from an old clone would bring the films back.

## Links

- Decision 0135; the page *Weight*; the post *Telling the Nim forum*; narry-media; Pro Git on how a commit is stored.
