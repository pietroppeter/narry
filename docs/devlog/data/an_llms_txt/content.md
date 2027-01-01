<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# An llms.txt, and the Reference in Markdown

```yaml
did:
  - {kind: added, part: guide, what: "llms.txt, and the Reference and the coverage map in Markdown, for coding agents"}
  - {kind: added, part: checks, what: "tools/agentfiles.nim fails when a file for agents is too long or a link in it leads nowhere"}
```

## Point

narry's site now serves files for coding agents: `llms.txt`, a short index in Markdown, the Reference in Markdown and JSON with a file for each module, and the coverage map in Markdown. The build writes them from the source, and CI fails when one is too long to be read whole.

## Facts

- An agent reaches 26 files from `llms.txt`, 24 of them Markdown. `llms.txt` has 11,665 characters. The longest file, `api/index.json`, has 43,162.
- The one fetch tool that was tried hands over 100,000 characters of a page and drops the rest, so the old Reference page lost its last module. The Reference in Markdown has 176,852 characters in all, so it is split by module.
- The limit in CI is 80,000 characters: a fifth is left for what a tool adds, and for tools that give less. It is a guess from one tool.
- Pietro asked that `llms.txt` be kept up to date as the library moves. `docs/llms.nim` writes it at each build from the version, the pin, the coverage data, the source, the list of pages and the posts. Only the summary and the things to know first are written by hand.
- The home page and `llms.txt` read one list of pages, `sitePages`.
- `tools/agentfiles.nim` fails in five cases: no `llms.txt` or no `Base URL:`; a link that leads nowhere; a file over the limit; a page missing from `llms.txt`; a page whose head does not name `llms.txt` or its Markdown twin.
- The check takes about one second, measured on the machine where it was written, not in CI.
- The test: one agent, one run, given only the address, three questions and the rule to use nothing else. It fetched five files and answered all three correctly. It named three things that confused it. One was fixed in `llms.txt`, one needed no change, and one (the doc comment of `uniqueValues`, whose order is not NumPy's) went on the roadmap.

## Terms

- Reference: the page that documents every name narry exports.
- Markdown twin: the same page as a Markdown file.
- Pin: the versions narry is measured against, in `reference/PIN`.

## Not known

- Whether the fetch tool that cut the old page reads the new files whole: the site was not on the web yet.
- How other agents and tools read them.
- Whether an agent finds `llms.txt` without being told. The research says that mostly they do not.

## Links

- The proposal at llmstxt.org (Jeremy Howard, version 2.1); the post *Docs that agents can read*; decision 0031; tabelline's `docs/agents.nim` and `tools/apidoc.nim`, the models.
