# Three estimates of how many hours of attention narry took from Pietro. It writes attention.json.
#
#     python3 attention.py WHEN.json CHAT_WORDS
#
# WHEN.json is private and not kept here: a list of [time, kind, words] for each message, review and tap of his (words is
# null where it was not counted). CHAT_WORDS is what the agents wrote to him, in words. Build the pages first: the words of the posts are counted in them.
import datetime, glob, html, json, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
READING = 238  # words a minute, silently, in English: Brysbaert 2019
WRITING = 40   # words a minute, by thumb or by voice: an assumption


def sittings(times, pause, before):
    """Hours at the project: pauses up to `pause` minutes count, and each sitting starts `before` minutes before its first message."""
    seconds, count = 0.0, 1
    for a, b in zip(times, times[1:]):
        gap = (b - a).total_seconds()
        if gap <= pause * 60:
            seconds += gap
        else:
            count += 1
    return {"pause": pause, "before": before, "sittings": count, "hours": round(seconds / 3600 + count * before / 60, 1)}


def words_of(page):
    """The words a reader meets in a post: no code, no drawings, nothing that is folded."""
    body = re.search(r"<main.*?>(.*)</main>", open(page).read(), re.S).group(1)
    for tag in ("script", "style", "svg", "pre", "details", "footer", "nav"):
        inner = re.compile(r"<%s\b(?:(?!<%s\b).)*?</%s>" % (tag, tag, tag), re.S)
        while inner.search(body):
            body = inner.sub(" ", body)
    return len(html.unescape(re.sub(r"<[^>]+>", " ", body)).split())


when = sorted(json.load(open(sys.argv[1])))
chat = int(sys.argv[2])
times = [datetime.datetime.fromisoformat(w[0]) for w in when]
posts = [words_of(p) for p in glob.glob(os.path.join(HERE, "../../*/index.html"))]
said = json.load(open(os.path.join(HERE, "said.json")))
messages = sum(d["messages"] for d in said["by_day"].values())
counted = [w[2] for w in when if w[1] != "tap" and w[2] is not None]
wrote = round(sum(counted) / len(counted) * messages, -2)

out = {
    "about": "Three estimates of Pietro's hours of attention, up to 27 December 2026, 19:40 UTC. Totals only: the times of his messages are private. attention.py says how each is made.",
    "his_own": [10, 20],  # what Pietro answered when he saw the three, on 27 December 2026
    "times_known": len(times),
    "likely": sittings(times, 15, 5),
    "likely_if_pause_is_10": sittings(times, 10, 5)["hours"],
    "likely_if_pause_is_20": sittings(times, 20, 5)["hours"],
    "least": sittings(times, 5, 1),
    "words_he_wrote": int(wrote),
    "writing_hours": round(wrote / WRITING / 60, 1),
    "writing_speed": WRITING,
    "reading_speed": READING,
    "posts": len(posts),
    "words_in_posts": sum(posts),
    "posts_hours": round(sum(posts) / READING / 60, 1),
    "words_in_chat": chat,
    "words_in_chat_counted": 73782,
    "chat_hours": round(chat / READING / 60, 1),
}
out["most_hours"] = round(out["posts_hours"] + out["chat_hours"] + out["writing_hours"], 1)
json.dump(out, open(os.path.join(HERE, "attention.json"), "w"), indent=1)
print(json.dumps(out, indent=1))
