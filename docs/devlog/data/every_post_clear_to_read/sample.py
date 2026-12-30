# Picks at random what the final evaluation looks at, before any of these posts is rewritten: python3 sample.py > sample.json
# The old text is the one of commit 920cfca. Python because it was written in a minute and runs twice.
import json, random, re, subprocess

BEFORE, SEED = "920cfca", 30122026
SEEN = {"guess_the_digit_you_draw", "how_fast_is_narry", "a_memory_checker"}  # Pietro has already compared these

def git(*a): return subprocess.run(["git", *a], capture_output=True, text=True, check=True).stdout

names = sorted(p[12:-4] for p in git("ls-tree", "--name-only", BEFORE, "docs/devlog/").split() if p.endswith(".nim"))
names = [n for n in names if n != "index" and n not in SEEN]

def sections(name):
    "The ## headings of a post, without the last two, which every post has (what it changes, the sources)."
    text = re.sub(r"```.*?```", "", git("show", f"{BEFORE}:docs/devlog/{name}.nim"), flags=re.S)
    return re.findall(r"^## (?!devlog:|kind:)(.+)$", text, flags=re.M)[:-2]

rng = random.Random(SEED)
order = rng.sample(names, len(names))
def one(name):
    s = sections(name)
    k = rng.randrange(len(s))
    return {"post": name, "section": k + 1, "heading": s[k]}

judged = [one(n) for n in order[:30]]
print(json.dumps({"about": "What the final evaluation looks at, picked by sample.py before the posts were rewritten.", "before": BEFORE, "seed": SEED, "posts": len(names),
                  "judged": judged, "pietro": [j["post"] for j in rng.sample(judged, 5)],
                  "readers": [j["post"] for j in rng.sample(judged, 10)], "facts": [one(n) for n in order[30:50]]}, indent=1, ensure_ascii=False))
