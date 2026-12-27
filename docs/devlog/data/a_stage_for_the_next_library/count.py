# Counts for the post A stage for the next library: what the command writes, file by file, and what became of the files that three
# projects handed on by copying them. Writes counts.json beside this file.
#
#   python3 count.py NEW_REPOSITORY GLEAM_IN_NIM NIMAKI       (folders: one the command just wrote, and two checkouts)
import datetime, difflib, json, os, subprocess, sys

here = os.path.dirname(os.path.abspath(__file__))
narry = os.path.abspath(os.path.join(here, "../../../.."))
new, *older = sys.argv[1:]

def lines(path):
    if not os.path.exists(path): return None
    with open(path, encoding="utf-8") as f: return [l.strip() for l in f if l.strip()]

def kept(a, b):
    return sum(m.size for m in difflib.SequenceMatcher(None, a, b, autojunk=False).get_matching_blocks())

# what the command writes: a file is the framework's when narry has it at the same path and stage/ does not hold it
files = subprocess.run(["git", "-C", new, "ls-files"], capture_output=True, text=True, check=True).stdout.split("\n")[:-1]
own = {"AGENTS.md", "CLAUDE.md", "README.md", "CHANGELOG.md", ".gitignore", "reference/PIN", ".github/workflows/ci.yml",
       "docs/library.nim", "docs/pages.nim", "docs/all.nim", "docs/index.nim", "docs/llms.nim", "docs/side_quests.nim", "docs/data/roadmap.json",
       "docs/data/side_quests_gone.json"}
framework, start, assets = [], [], 0
for f in files:
    if f.startswith(("docs/assets/fonts/", "docs/assets/katex/")): assets += 1; continue
    here_too = os.path.exists(os.path.join(narry, f)) and f not in own and not f.startswith(("tests/", "src/", "docs/decisions/", "docs/devlog/the"))
    (framework if here_too else start).append({"file": f, "lines": len(lines(os.path.join(new, f)))})
    if here_too: framework[-1]["narry"] = len(lines(os.path.join(narry, f)))

# the files handed on by hand: gleam in nim, then nimaki, then narry
chain = []
for f in ["AGENTS.md", "docs/blocks.nim", "docs/theme.nim", "docs/roadmap.nim", "docs/devlog/index.nim", "docs/decisions.nim", "tools/setup.sh",
          "docs/assets/review.js", "tools/links.nim", "tools/drift.nim"]:
    a, b, c = [lines(os.path.join(root, f)) for root in older + [narry]]
    chain.append({"file": f, "lines": [len(a), len(b), len(c)], "kept": [kept(a, b), kept(b, c)]})

json.dump({"about": "Written by count.py: lines that are not empty, in the files of a repository written by tools/stage.nim and in the files three projects copied from each other.",
           "on": datetime.date.today().isoformat(), "assets": assets, "framework": framework, "start": start, "chain": chain},
          open(os.path.join(here, "counts.json"), "w"), indent=1)
print(sum(f["lines"] for f in framework), "lines of the framework,", sum(f["lines"] for f in start), "to start from")
