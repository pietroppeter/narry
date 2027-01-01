<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Why the checks took ten minutes

```yaml
did:
  - {kind: faster, part: ci, what: "The automatic checks of a pull request take about five minutes in place of eight, and less for pages"}
```

## Point

From 23 to 27 December 2026 the median time a pull request waited for its automatic checks went from 0.7 to 7.8 minutes. After the changes of this post, one run that changed the library waited 5.2 minutes, and one that changed only pages 2.7. No check was dropped.

## Facts

- Four causes: about three new checks a day, most of them the same tests compiled another way; the site compiled without optimisation; the same files tested again; at busy hours, waiting for a free machine.
- Jobs run side by side, so the wait is the slowest job plus its time in the queue. On 27 December the slowest was the Mac's GPU job, about eight minutes.
- 1,427 runs, 7,943 jobs, 18,688 minutes of machine time: 13 days of one machine, in less than five days. Free, because narry is public. In a private repository: about 302 dollars.
- 66% of the machine time spent on testing the library went to files that had already passed: 557 of 904 runs of pull requests, 383 of 398 runs after a merge.
- The site: with `-O1` and all the programs of the figures compiled at once, its build went from 344 to 89 seconds on a machine with four cores, with the same output.
- A run now leaves a mark, a hash of every file the library's tests read, when all of them pass. A run that finds its own mark skips those tests. The hash leaves out a list of files that the tests do not read. A file missing from the list costs a run.
- Everything runs weekly. A mark lasts 30 days.
- The Mac's job and one Nimony job were split in two. A full run has 16 jobs, up to 14 at once, three on Macs. GitHub gives 20 machines at once, 5 of them Macs, so two full runs together still wait.
- Machine time, before and after: 35 and 37 minutes when the library changed, 4 now when it did not.
- A new check is asked two things: does it make the longest job longer, and does it need a Mac?

## Terms

- Run: all the checks, once, for one state of the files. Job: a part of a run, on a machine of its own.
- Nimony: the new Nim compiler. narry is tested on it and on Nim 2.

## Not known

- The very first run after the change still waited 7.8 minutes, because another pull request was using the machines.
- "After" is one run of each kind, and GitHub's machines differ by a third from hour to hour.
- For 82 of 1,303 commits the files are gone, and count as never tested before.

## Links

- `history.json`, `after.json`, `added.json`, `measure.py`, beside this file
- `.github/workflows/ci.yml`
