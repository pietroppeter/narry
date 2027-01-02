# Counts words in American and in British spelling in the repositories of twelve libraries, and in narry before and after its change.
#
#   python3 docs/devlog/data/narry_0_3/spelling.py FOLDER     (from the root of a whole clone of narry, with its tags)
#
# Each repository is cloned into FOLDER, its newest commit only. Every text file that git tracks is read: code, comments and documentation,
# but for what ELSEWHERE names, which is counted apart. A word counts wherever it is, also inside a name such as `NearestNeighbors`, in small or
# capital letters. It writes spelling.json beside this file. It is in Python because it only reads text, with nothing to install.
import json, pathlib, re, subprocess, sys

WORDS = [  # American, British. Not counted: optimist, organism, and analyses, which is the plural of analysis in both
    ("color", "colour"), ("behavior", "behaviour"), ("neighbor", "neighbour"), ("favor", "favour"), ("gray", "grey"), ("center", "centre"),
    ("normaliz", "normalis"), ("optimiz", "optimis(?![mt])"), ("initializ", "initialis"), ("recogniz", "recognis"), ("organiz", "organis(?!m)"),
    ("analyz", "analys(?=e(?!s)|ing)"), ("labeled", "labelled"), ("modeling", "modelling")]
LIBRARIES = [
    ("NumPy", "numpy/numpy"), ("SciPy", "scipy/scipy"), ("scikit-learn", "scikit-learn/scikit-learn"), ("pandas", "pandas-dev/pandas"),
    ("Polars", "pola-rs/polars"), ("matplotlib", "matplotlib/matplotlib"), ("JAX", "jax-ml/jax"), ("Array API standard", "data-apis/array-api"),
    ("Arraymancer", "mratsim/Arraymancer"), ("Nim", "nim-lang/Nim"), ("ggplot2", "tidyverse/ggplot2"), ("colour", "colour-science/colour")]

# Left out, because the library's authors did not write it: two books that an example of Arraymancer learns to write from, and the code of
# another project, the solver HiGHS, in SciPy.
ELSEWHERE = {"Arraymancer": ["examples/ex06_pride_and_prejudice.txt", "examples/ex06_shakespeare_input.txt"], "SciPy": ["subprojects/"]}

def git(*args, cwd="."):
    return subprocess.run(["git", *args], cwd=cwd, check=True, capture_output=True).stdout

def count(folder, commit="HEAD", skip=(), only=("",)):
    """How often each word is in the text files of a commit: [American, British] for each pair."""
    found = {a: [0, 0] for a, _ in WORDS}
    patterns = [(a, re.compile(a), re.compile(b)) for a, b in WORDS]
    files = 0
    names = git("ls-tree", "-r", "-z", "--format=%(objecttype) %(objectname) %(path)", commit, cwd=folder).decode().split("\0")
    names = [n.split(" ", 2) for n in names if n.startswith("blob")]
    blobs = [oid for _, oid, path in names if path.startswith(tuple(only)) and not path.startswith(tuple(skip))]
    out = subprocess.run(["git", "cat-file", "--batch"], cwd=folder, input="\n".join(blobs).encode(), capture_output=True, check=True).stdout
    at = 0
    for _ in blobs:
        end = out.index(b"\n", at)
        size = int(out[at:end].split()[2])
        data = out[end + 1:end + 1 + size]
        at = end + 1 + size + 1
        if b"\0" in data[:8000]: continue            # not text
        files += 1
        text = data.decode("utf-8", "replace").lower()
        for a, american, british in patterns:
            found[a][0] += len(american.findall(text))
            found[a][1] += len(british.findall(text))
    return {"files": files, "american": sum(x for x, _ in found.values()), "british": sum(y for _, y in found.values()), "words": found}

home = pathlib.Path(sys.argv[1])
home.mkdir(parents=True, exist_ok=True)
result = {"about": "How often words that differ are written in American and in British spelling. Written by spelling.py, whose first comment says how.",
          "words": [[a, b.split("(")[0]] for a, b in WORDS], "libraries": [], "narry": []}
for name, repo in LIBRARIES:
    folder = home / repo.replace("/", "-")
    if not folder.exists(): git("clone", "-q", "--depth", "1", "https://github.com/" + repo, str(folder))
    row = {"name": name, "repository": repo, "commit": git("rev-parse", "--short=10", "HEAD", cwd=folder).decode().strip(),
           "date": git("log", "-1", "--format=%cs", cwd=folder).decode().strip(), **count(folder, skip=ELSEWHERE.get(name, []))}
    if name in ELSEWHERE: row["elsewhere"] = {"paths": ELSEWHERE[name], **count(folder, only=ELSEWHERE[name])}
    result["libraries"].append(row)
    print(f'{name:20} {row["files"]:6} files {row["american"]:7} {row["british"]:6}  {100 * row["american"] / (row["american"] + row["british"]):5.1f}%')
for tag in ["v0.3.2", "v0.3.3"]:
    row = {"name": tag, **count(".", tag)}
    result["narry"].append(row)
    print(f'narry {tag:14} {row["files"]:6} files {row["american"]:7} {row["british"]:6}')
pathlib.Path(__file__).with_name("spelling.json").write_text(json.dumps(result, indent=1) + "\n")
