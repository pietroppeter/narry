<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Which tools should be in Nim

```yaml
did:
  - {kind: rule, part: rules, what: "A tool is written in Nim, unless it needs something that Nim cannot reach"}
```

## Point

narry has 56 tools in `tools/`, 18 of them in Python. Ten of those need Python, and eight were only convenient. The rule from now on: a tool is written in Nim, unless it needs something that Nim cannot reach. Pietro said yes to it.

## Facts

- Ten Python tools stay. Seven ask NumPy, SciPy or scikit-learn for the right answers, two are NumPy's side of the benchmark, and `coverage.py` reads the Array API standard, which is published as Python files.
- Eight were only convenient: they read files, start other programs and write JSON, which Nim's standard library does too. Two also need a Python package: `blink.py` NumPy, for which the trial used narry, and `crop.py` Pillow.
- Four move now: `bigfiles.py`, `weigh.py`, `releases.py`, `effort.py`. Four at their next change: `run.py`, `whole.py`, `blink.py`, `crop.py`.
- For Nim: the pages can import a tool's code; Nim is installed wherever narry is worked on; a new library starts with a copy of some of the tools, all in Nim or shell; there is one language less to know.
- Against: Nim compiles first, and a tool that works can break when it is rewritten.
- Two were tried in Nim, with the same output in about as many lines. Seconds, less is better:
  - `bigfiles`: Python 0.1, Nim 1.4 the first time (compiling included), then 0.4.
  - `blink`, on 32 films, with narry in place of NumPy: Python 5.6, Nim 21 the first time, then 7.0.
- The compiler stopped the agent who wrote the post four times: twice on `split` in the head of a `for`, where Nim takes the version that gives the parts one at a time, which cannot be sorted or numbered; twice on gaps in narry (`asarray` takes no list of bytes, `zerosLike` takes no dtype).
- The rule: Python to ask a Python library or read Python code; JavaScript to work inside a browser; shell to only start other programs, or to run before Nim is installed. A tool not in Nim says why in its first comment. An old tool moves when it next needs a real change, and goes only when both versions give the same output.

## Terms

- Tool: a program in `tools/` for who builds narry. A user of the library never runs it.
- `bigfiles`: a check that fails when a file over 1 MB is not on a list of exceptions.
- `blink`: measures how much a film of the home page flashes.

## Not known

- `weigh`, `releases`, `effort`, `run`, `whole` and `crop` were read, not tried in Nim.
- The times are from one machine with four cores, in the cloud.
- What a rewrite costs in tokens, and why `blink` is slower in Nim.

## Links

- `tools.json`, `trials.json`, the trials and `inventory.nim`, beside this file
- [Decision 0133](https://pietroppeter.github.io/narry/decisions/#0133-a-tool-is-written-in-nim-unless-it-needs-something-that-nim-cannot-reach)
