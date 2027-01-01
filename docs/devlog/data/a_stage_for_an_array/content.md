<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A stage for an array

```yaml
did:
  - {kind: added, part: site, what: "The website, with its look and its page review"}
  - {kind: added, part: ci, what: "Tests on Nim 2, Nimony and JavaScript at every change"}
  - {kind: added, part: rules, what: "The working rules for agents"}
```

## Point

Before its first array, narry has a place to grow (the stage): a repository whose tests run on two Nim compilers and on JavaScript at every change, a website built by CI, working rules for agents, and a look called Abaco. Almost everything was copied from nimaki, an earlier project of Pietro's.

## Facts

- The goal behind narry is to learn how much of SciPy and scikit-learn can be written in Nim. Both stand on NumPy's array, so the array comes first. Agents write, Pietro decides and reviews.
- Why a new array: Nim's scientific libraries could share one interface, as Python's do with the Array API standard, and a library for Nim 2 alone would be rewritten soon for Nimony.
- One source for Nim 2 and Nimony. Nim 2 stays, and Nimony checks generic code more strictly. A small test (a concept, a generic procedure, a type) runs on both.
- During the review Pietro added a third way: the reference implementation must also run on Nim's JavaScript backend, so that an array can live in a web page.
- The pin, `reference/PIN`, names the versions narry is measured against. That day: Array API standard 2025.12, NumPy 2.5.5, Nim 2.4.4, Nimony `26f2211`. The standard says which functions exist, NumPy which values they return.
- Building Nimony from source took 352 seconds on 4 cores. CI caches the result.
- New compared with nimaki: a second compiler, a reference made of a standard and a library, and the look.
- No OpenSpec requirements for now, because the standard already says what most functions must do.
- First differences found: `echo` is in `std/syncio` on Nimony; Nimony reads neither `config.nims` nor `nim.cfg`, and rejects the pragma that switches a warning off.
- The roadmap had 12 steps in 2 phases: preparation and research, then an array for a logistic regression.
- Abaco has six colours for each mode, light and dark. The post shows every part of a page, because Pietro asked to see them all. On 24 December he chose another look, Tessere, and the page is drawn in it now.

## Terms

- Nimony: the new Nim compiler, still changing every day.
- Operetta: the list of parts that Pietro's projects made with an agent share. A project picks the ones it needs.
- Referee: the tool that compares narry's values with NumPy's (the next step).
- Backend: the code that computes.

## Not known

Not checked: macOS, Windows, and Nim's `devel` branch. Open when the post was written, and accepted the same evening: a thread merges its own pull request (decision 0007).

## Links

- [Decisions](https://pietroppeter.github.io/narry/decisions/) 0002, 0004, 0005, 0007, 0008 and 0010
- [The look, iterated](https://pietroppeter.github.io/narry/devlog/the-look-iterated/)
- [nimaki](https://github.com/pietroppeter/nimaki)
- [An array for scientific Nim](https://pietroppeter.github.io/claude-artifacts/nim-array-api/), where the idea was first worked out
- `measured.json` and `roadmap_that_day.json`, here
