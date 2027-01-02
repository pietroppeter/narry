# Weighs the index of the search and the words it was made from, and writes measured.json beside this file. Run it after the pages are built:
#   python3 docs/devlog/data/a_search_for_every_page/measure.py
import collections, gzip, json, pathlib
here = pathlib.Path(__file__).parent
assets = here.parents[2] / "assets"
raw = (assets / "search.json").read_bytes()
index = json.loads(raw)
program = (assets / "apps" / "search.js").read_bytes()
size = lambda b: len(gzip.compress(b, 6))      # as a server sends it
kinds = collections.Counter(e[2] for e in index["entries"])
(here / "measured.json").write_text(json.dumps({
    "about": "The index of the search on 2 January 2027, and what a browser downloads for it, in bytes.",
    "posts": kinds["post"], "pages": kinds["page"], "decisions": kinds["decision"], "names": kinds["name"],
    "sections": len(index["parts"]), "words": len(index["words"]), "common": len(index["common"]),
    "index": len(raw), "index_sent": size(raw), "program_sent": size(program)}, indent=2) + "\n")
