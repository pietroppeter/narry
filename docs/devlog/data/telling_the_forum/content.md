<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Telling the Nim forum

```yaml
did:
  - {kind: added, part: posts, what: "The facts, the pictures and the films for the announcement on the Nim forum"}
```

## Point

Pietro announced narry on the Nim forum on 2 January 2027: https://forum.nim-lang.org/t/14368. The post has the text as it was typed (Pietro wrote it, Claude corrected the English and added most of the links and the install lines), and the material collected before: Pietro's points, some facts, pictures and films with the lines to paste, and what a post on the forum can show.

## Facts

- Pietro's points: narry is an array library for Nim, Nimony and Python. It works with Nim 2 (C and JavaScript, so in the browser too), with Nimony (C) from the same source, from Python, and from Python in the browser. Fun with arrays: 42 side quests. Basically four days, and a bit more for some polish. Still a lot to polish, above all the prose of the articles, which sometimes cannot be understood.
- From the first commit (23 December 2026, 18:51 UTC) to the release of 0.3.0 (28 December, 03:08): four days and eight hours.
- At 0.3.0: 225 of the 226 names of the Python array API standard, 19,356 calls compared with NumPy's answers, all 770 of scikit-learn's own tests for array libraries passing, 153 posts, 39 of them of the kind *side*. Three more side quests count under *performance*.
- Five short films: the top of the home page, a snowflake grown from a name, the snowman's day, the Mandelbrot set with its Julia sets, and how narry was built, from the first commit to this announcement.
- The GIF of the home page has fewer pixels and colors than the MP4 and is still about five times as heavy (4.4 MB against 0.9), so most films are MP4s.
- Two longer films, both with sound: *Tiles*, 2 minutes, and *Side quests*, 31 seconds, in clay. Each has a post of its own on how it was made.
- On the forum, `.. image::` with an address shows a PNG, a JPEG or a GIF. With an MP4 it gives a film that starts by itself, silent, and repeats. A picture written as in Markdown does not show, and a YouTube address is only a link.
- The forum keeps no files. The pictures and films are in the repository narry-media.

## Terms

- Side quest: a small project that uses narry for something scientific, playful or historical, with a post of its own.
- Phase, step: the work was divided into phases, each with a goal, and each phase into steps.

## Not known

- An MP4 was not tried on the forum itself, and an iPhone may not play it inside the page.
- No post with a film in it was found on the forum.

## Links

- `announcement.txt`, `posts.json`, `when.json`, `page.js`, `atlas.js`, `make.sh`, here
- [Arrays as small tiles, a film](https://pietroppeter.github.io/narry/devlog/arrays-as-small-tiles/), [Side quests in clay, a film](https://pietroppeter.github.io/narry/devlog/side-quests-in-clay/)
- [The build-up, replayed](https://pietroppeter.github.io/narry/devlog/the-build-up-replayed/), [narry-media](https://github.com/pietroppeter/narry-media), [nimforum](https://github.com/nim-lang/nimforum)
