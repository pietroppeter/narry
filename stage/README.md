# @NAME@

@WHAT@

Early work: there is nothing to use yet. The site tells the work step by step: <https://@OWNER@.github.io/@NAME@/>.

## Working on it

```sh
sh tools/setup.sh         # Nim, the pages' dependencies, and the pinned Nimony (built from source)
nim r tests/all.nim       # the tests on Nim
sh tools/nimonytest.sh    # the tests on Nimony
nim js -d:nodejs -r tests/all.nim   # the tests on JavaScript (needs Node)
nim r docs/all.nim        # the pages, and llms.txt
```

The working rules are in [AGENTS.md](AGENTS.md).

## How it is made

@NAME@ is written by Pietro Peterlongo with Claude, an AI model by Anthropic: Claude writes
the code and the pages, Pietro decides and reviews. Every step is explained in the devlog, so
the work can be checked. The library is MIT.
