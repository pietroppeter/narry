<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A town of arrays

## Point
A small town in the snow, built in the browser from one number (a seed). Seven trades make it, each a few lines of narry.

## Facts
- Town 7 has 24 houses, 190 firs and a lake.
- Surveyor: random numbers taken apart into waves (`rfftn`), each made weaker the shorter it is, and put together again (`irfftn`). The lowest tenth of the land is the lake. The land is 73 by 73 heights.
- Council: a wish (flat, dry, near the middle) and `choice` with weights, one family at a time.
- Builder: five patterns of a house, turned by a stack of small matrices, one for each house.
- Walkers: the cheapest way to church. Every post asks its eight neighbours again and again, 91 rounds in town 7 (Bellman and Ford's method). Where many pass, there is a path.
- Forester: a second table of waves and `choice`, 190 places at once. A digger, not in the figure, levels the land under the church and each house with `argmin`.
- Lamplighter: every face beside every lamp by broadcasting, one over the square of the distance, added up.
- Weather: snow stays on faces that look up, more so high up.
- Painter: 24,021 corners times one 3 by 3 table, then `argsort`, far faces first.
- Milliseconds, less is better: build 21.1 in C and 177.8 in JavaScript; light 26.3 and 111.4; turn 0.9 and 6.3. A whole step of a turn took about 37 ms in a Chromium without a graphics card.
- `check.nim` holds for towns 7, 8 and 9: no house in the lake, no two on one plot, everybody reaches the church, turning changes no length. C, JavaScript and Nimony agree on the church, the first homes and the number of posts in the lake.
- For narry: nothing changes in `src/`. Counting into bins (`bincount`, `add.at`) and a border around a table are missing in the standard, again. On Nimony an object that holds arrays cannot be filled in step by step.
- Townscaper works the other way round: the player adds blocks, and the program finds pieces that fit.

## Terms
- Post: one of the 73 by 73 places of the land where a height is known.
- Face: a piece with four corners, such as a tile of the ground or a wall.
- Nimony: the new Nim compiler.

## Not known
- The figures were pressed in a desktop Chromium at a phone's size, not on a phone.
- Nowell's own post on the mapping that makes the land round was not read.

## Links
- [Upstream debt](../../upstream/)
- [How Townscaper Works](https://www.gamedeveloper.com/game-platforms/how-townscaper-works-a-story-four-games-in-the-making)
- [Modelling the evolution of human trail systems](https://arxiv.org/abs/cond-mat/9805158)
- [Squaring the disc](https://arxiv.org/abs/1509.06344)
