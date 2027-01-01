<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Milestone M8: a release that polishes

```yaml
did:
  - {kind: added, part: entry, what: "narry 0.3.1 is ready, and tried on five systems"}
```

## Point

narry 0.3.1 is ready to be released (31 December 2026). It is small: most of the work went into the site, the checks and the tools. The post also looks back at this phase, phase 7, *A bit of polish*.

## Facts

- The milestone asks three things of 0.3.1: it installs in a clean project for Nim and for Python; all the tests pass on Nim 2, on Nimony 6.0.0 and in a browser; lengi finds no memory that is lost or used after it was freed.
- The installation was tried on five systems without narry: Linux on Intel and ARM, Mac on Apple and Intel processors, Windows. The examples of the user guide, scikit-learn's tests and the library for C passed on each.
- lengi found no error in the 46 test files on Nim 2, in 38 of them on Nimony 6.0.0, and in a program that uses the library for C. The other 8 it cannot run on Nimony 6.0.0, and they had no error on the Nimony used before. The tests passed on both compilers and in three browsers.
- New for a user: a tidier drawing of several arrays, a faster Arraymancer backend, a new version of Nimony. No name changes.
- Fourteen programs that use Arraymancer inside narry took on average 1.6 times NumPy's time on one core and now take 1.3 (lower is better). narry's own code copied arrays for no reason and used a slow loop.
- narry is tested on Nimony 6.0.0, the first stable release, with no change to the library, and can be built without a C compiler.
- New on the site: the pages Effort, Weight and The look, and reviews by speaking.
- Went well: what Pietro noticed on the site was often corrected within hours, and his question on speed found our own mistake.
- Went badly: the posts were not clear to readers; one post added 18 MB of films and pictures; the README still said 0.2 after 0.3.0; the phase was put together afterwards.
- Rules: new posts are rewritten, checked and read by new agents; films and GIFs go to narry-media, and a check refuses them in narry; the README is read whole at every release. New: after a release, small things get a phase of their own from the first day, without a plan, which ends with a patch release.
- The phase went on after the release, with the announcement on the Nim forum, under the name *Polish, better prose and easier feedback*.
- Next is phase 8, *The first months*, with milestone M9: version 1.0, names that stop changing. Its plan waits until people have tried narry for some weeks.

## Terms

- lengi: a tool that runs a program and watches every piece of memory it asks for.
- Nimony: the new Nim compiler.
- Arraymancer: Nim's best known array library.

## Not known

- What people who try narry will ask for: it is not announced yet.

## Links

- Data: `phase.json`, `rehearsal.json`, beside this file
- [narry 0.3](https://pietroppeter.github.io/narry/devlog/narry-0-3/)
