#!/usr/bin/env python3
"""Weighs what somebody downloads to use narry or to read its site, for the page *Weight*.

    python3 tools/weigh.py [--site FOLDER]

Run it after a release (AGENTS.md, Steps), from the root of a whole clone with its tags. It writes docs/data/weight.json,
which the page reads. All numbers are bytes.

For each release, and for main as it is now:

nimble   what `nimble install narry` downloads. nimble makes a clone of the release alone (`git clone --depth 1 -b TAG`) and then
         asks for every tag (`git fetch --tags`), so this does the same from a copy that has only the tags of that day, and
         weighs what git received. For main, a tag is put on it.
installed  what stays: src/ and narry.nimble.
history  the clone of main, with all its history.
files    the files of the checkout, and `parts` how they split.
pip      the smallest and the largest wheel on PyPI, for the releases that have some.

And as they are today: `clone`, a clone with every branch; `home`, what a browser receives when it opens the home page of the
site, before the reader moves; `site`, the whole site. The site needs FOLDER, the site as CI puts it together (the job
`pages`, step *Assemble site*); without it, the number there is stays.
"""
import argparse, collections, datetime as dt, json, pathlib, subprocess, tempfile, urllib.error, urllib.request
from concurrent.futures import ThreadPoolExecutor

ADDRESS = "https://github.com/pietroppeter/narry"
SITE = "https://pietroppeter.github.io/narry/"
PICTURES = {".gif", ".mp4", ".jpg", ".png", ".webp", ".wav"}

options = argparse.ArgumentParser()
options.add_argument("--site")
options = options.parse_args()
root = pathlib.Path(__file__).resolve().parent.parent
out = root / "docs/data/weight.json"
before = json.loads(out.read_text()) if out.exists() else {}


def git(*words, at=root):
    return subprocess.run(["git", "-C", str(at), *words], check=True, capture_output=True, text=True).stdout


def packed(at):
    """What git keeps of a repository, in bytes: near enough what it received."""
    return sum(p.stat().st_size for p in pathlib.Path(at).rglob("*.pack"))


def folder(at):
    return sum(p.stat().st_size for p in pathlib.Path(at).rglob("*") if p.is_file())


def part(path):
    if path.startswith("reference/"):
        return "answers"
    if path.startswith("docs/"):
        return "media" if pathlib.Path(path).suffix in PICTURES else "site"
    return "library" if path.startswith("src/") else "rest"


def weigh(ref, tags):
    """`tags` are the releases there were when `ref` was the newest, itself left out."""
    parts = collections.Counter()
    installed = 0
    for line in git("ls-tree", "-r", "-l", ref).splitlines():
        meta, path = line.split("\t")
        size = int(meta.split()[3])
        parts[part(path)] += size
        if path.startswith("src/") or path.endswith("narry.nimble") or path == "nimarray.nimble":
            installed += size
    with tempfile.TemporaryDirectory() as tmp:
        shop, home = f"{tmp}/shop", f"{tmp}/home"
        subprocess.run(["git", "init", "-q", "--bare", shop], check=True)
        git("fetch", "-q", "--no-tags", str(root), f"{git('rev-parse', ref + '^{commit}').strip()}:refs/tags/this",
            *[f"refs/tags/{t}:refs/tags/{t}" for t in tags], at=shop)
        subprocess.run(["git", "-c", "advice.detachedHead=false", "clone", "-q", "--depth", "1", "-b", "this", f"file://{shop}", home], check=True)
        git("fetch", "-q", "--tags", "--force", at=home)
        nimble = packed(home)
    return dict(date=git("log", "-1", "--format=%cs", ref).strip(), nimble=nimble, installed=installed,
                history=int(git("rev-list", "--objects", "--disk-usage", ref)), files=sum(parts.values()), parts=dict(parts))


def wheels(version):
    try:
        with urllib.request.urlopen(f"https://pypi.org/pypi/narry/{version}/json") as answer:
            sizes = [f["size"] for f in json.load(answer)["urls"] if f["filename"].endswith(".whl") and "pyemscripten" not in f["filename"]]
    except urllib.error.HTTPError as error:
        if error.code != 404:
            raise
        sizes = []
    return [min(sizes), max(sizes)] if sizes else None


HOME = """
const { chromium } = require('playwright');
(async () => {
  const browser = await chromium.launch();
  const page = await browser.newPage({ viewport: { width: 390, height: 844 } });
  const line = await page.context().newCDPSession(page);
  await line.send('Network.enable');
  let bytes = 0, files = 0;
  line.on('Network.loadingFinished', e => { bytes += e.encodedDataLength; files += 1 });
  await page.goto(process.argv[1], { waitUntil: 'networkidle' });
  console.log(JSON.stringify({ bytes: Math.round(bytes), files }));
  await browser.close();
})();
"""


tags = sorted(git("tag", "--list", "v*").split(), key=lambda t: [int(n) for n in t[1:].split(".")])
with ThreadPoolExecutor(4) as pool:
    wheel = list(pool.map(lambda t: wheels(t[1:]), tags))
    *weights, main = pool.map(lambda i: weigh((tags + ["origin/main"])[i], tags[:i]), range(len(tags) + 1))
releases = [dict(version=t[1:], pip=p, **w) for t, p, w in zip(tags, wheel, weights)]
for name, w in zip(tags + ["main"], weights + [main]):
    print(name, w)
with tempfile.TemporaryDirectory() as tmp:
    subprocess.run(["git", "clone", "-q", "--bare", ADDRESS, tmp + "/all"], check=True)
    clone = packed(tmp + "/all")
home = json.loads(subprocess.run(["node", "-e", HOME, SITE], check=True, capture_output=True, text=True).stdout)
site = folder(options.site) if options.site else before.get("site")
assert site != 0, f"no site in {options.site}"
out.write_text(json.dumps(dict(about="Written by tools/weigh.py: what somebody downloads, in bytes.",
                               weighed=dt.datetime.now(dt.timezone.utc).date().isoformat(),
                               releases=releases, main=main, clone=clone, home=home, site=site), indent=1) + "\n")
print("clone", clone, "home", home, "site", site)
