# Counts what the programs of the interactive figures declare again and again, in one or more checkouts of this repository.
#   python3 survey.py before=/path/to/old after=/path/to/new > declared.json
import json, pathlib, re, sys

# what every program needs from the browser, under the names the programs gave it
wanted = {
    "read an attribute": r"proc attr\*?\(", "find the element around": r"proc closest\*?\(", "read a slider": r"proc (?:valueOf|value|wholeValue)\*?\(",
    "move a slider": r"proc (?:setValue|setTo|moveTo)\*?\(", "copy a text": r"proc copyText\*?\(", "the clock": r"proc now\*?\(",
}
answer = {"about": "How many files of docs/ declare each of these for themselves, before and after the step; written by survey.py."}
for given in sys.argv[1:]:
    name, folder = given.split("=")
    files = [p.read_text() for p in pathlib.Path(folder, "docs").rglob("*.nim")]
    answer[name] = {what: sum(bool(re.search(pattern, text)) for text in files) for what, pattern in wanted.items()}
print(json.dumps(answer, indent=1))
