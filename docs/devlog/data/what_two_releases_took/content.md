<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# What two releases took

```yaml
did:
  - {kind: added, part: records, what: "What the first two releases took, in time, threads and tokens"}
```

## Point

From the first message (23 December 2026, 18:43 UTC) to the eve of narry 0.2.0 (26 December, 09:05 UTC), the project took 62 hours, 87 threads of Claude and tokens worth about $1,709 at list price.

## Facts

- 275 pull requests merged, half of them within 6 minutes of being opened, because a thread merges its own work when the tests pass. 100 posts. 222 of the 226 names of the Array API standard, the list that narry follows. Three versions: 0.1.0, 0.1.1, 0.1.2.
- Cost by kind of work: build threads $441 (26%), 28 side quests $395 (23%), research $261 (15%), the main line $191 (11%), tools and site $178 (10%), coordination $157 (9%), releases $86 (5%).
- The largest thread is the main line, *Build narry, phase by phase*: more than three times the next one.
- 2,658 million tokens, 96% of them the same text read again from a cache, at a much lower price. Cost: text read for the first time 49%, read again 30%, written 20%, the rest 2%. So reading less saves more than writing less.
- Two models: Fable 5.2 ($872) costs twice as much per token as Opus 5.6 ($847), except for text from the cache.
- Pietro: at least 307 messages (21 of them reviews, with 55 comments), 24 taps on a decision card. 258 decisions on record: 141 his own, 72 a yes to a recommendation, 35 left to the agents, 10 chosen among options. 22 sent back or overruled something.
- A thread takes a new title when its goal changes, and the list of sessions keeps the old ones, because the roadmap names a step's owner by title.
- `collect.py` counts the repository, GitHub and `sessions.tsv` again. Two files are brought up to date first: `sessions.tsv`, what each session used, read by an agent, and `said.json`, how much Pietro wrote.

## Terms

- Thread: one conversation with Claude that has a goal.
- Main line: the thread that planned the phases and built many steps between them.
- Coordination: Pietro's conversation with the whole project, 8 sessions one after the other.
- Side quest: a small project that uses the library for something, or tells a piece of its history.
- List price: what the tokens would cost bought one by one, not a bill.

## Not known

- What was really paid, and how many hours Pietro gave.
- The tokens of the thread that wrote the post, and his messages in threads that were not read.
- The split between the models is an estimate from the cost of each session; the two add up to $1,719, 1% more than the recorded total.

## Links

- `usage.json`, `repo.json`, `prs.json`, `said.json`, `sessions.tsv`, `collect.py`, beside this file
- [Human decisions](https://pietroppeter.github.io/narry/human-decisions/)
- [What it took](https://pietroppeter.github.io/gleam-in-nim/devlog/what-it-took/), the same question for gleam-in-nim
