<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Docs that agents can read

```yaml
did:
  - {kind: found, part: guide, what: "Agents need an index and a Reference split in files they can read whole"}
```

## Point

Research and a plan, built nowhere yet: what narry's site should serve to coding agents. The recommendation, which Pietro accepted on 24 December 2026, is an `llms.txt` index and the Reference in Markdown, split so that an agent reads each file whole in one fetch.

## Facts

- `llms.txt` is a small Markdown index of a site, whose links lead to Markdown pages. It is a proposal by Jeremy Howard. Version 2.1 lets the file sit under a path, which a GitHub Pages project site needs.
- Agents that work for a user read it when something gives them the address. Almost nothing else does: in Ahrefs' study of 137,210 sites, 97% of the files were not requested once in May 2026. Publishing one makes no agent find narry.
- The site had 25 pages and no file for agents. One agent's fetch tool (WebFetch) read 100,000 of the 114,393 characters of the Reference and missed its end.
- The Reference as one Markdown file would be 112,004 characters, also too long. As an index (18,315) and a file for each module (the largest 30,646), each part is read whole.
- Great Docs, Posit's site generator for Python packages, serves an `llms.txt`, a full-text file, a Markdown twin of every page, skills, an inventory and, as an experiment, tools for an agent in the browser. The one page compared is a twelfth as long in Markdown as in HTML.
- Its full-text file is 1.1 MB, more than ten times what the tool we tried reads.
- Of nine documentation tools read, all write an index, most write Markdown twins, some add a copy button.
- tabelline already serves an `llms.txt`, its reference in Markdown and JSON, and two skills. narry's `tools/apidoc.nim` is a port of tabelline's, so the data is there.

## The options

- A: the index only. Cheap, but the Reference is still cut off.
- B: the index, the Reference in Markdown and JSON, two links in the head of every page, and a check in CI of links and lengths. Chosen.
- C: B, and every page in Markdown with a copy button. Every block of the pages would need a Markdown form.
- D: everything Great Docs has.
- Later: the user guide's Markdown twin as the first link, a guide for agents written as a skill, and search for people.

## Terms

- Markdown twin: the Markdown version of a page.
- Skill: a sheet of instructions that a coding agent loads when it needs it.

## Not known

- How other agents read pages, and with what limits.
- Whether Chrome's Lighthouse finds an `llms.txt` under a path.
- Whether nimib's Markdown output handles these pages: the cost of option C is an estimate.

## Links

- Decision 0031 in `docs/decisions/`; the proposal at llmstxt.org; Great Docs at github.com/posit-dev/great-docs.
