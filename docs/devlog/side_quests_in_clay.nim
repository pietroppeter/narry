## devlog: 31 Dec 2026 19:00 tool.27 | Side quests in clay, a film | Half a minute of film in which a tile of clay leaves narry's logo, visits three side quests and comes home. This is how the film was made, and what we changed in it after another agent had made a film from the same prompt.
## kind: tooling
import std/[os, strformat]
import nimib
import ../blocks

let here = docsDir / "devlog" / "data" / "side_quests_in_clay"
const media = mediaUrl & "telling_the_forum/"

nbInit
nb.usePost()

nbText """
narry is an array library for Nim, and its site has side quests: small projects that use the library for something playful, scientific or historical. For the announcement of narry on the [Nim forum](../telling-the-forum/), Pietro, narry's author, asked for a film in clay. This page shows the film and says how it was made.
"""
nbFilm "telling_the_forum/videos/clay-mountains.mp4", "Three blue tiles of clay wait while a yellow one visits a snow crystal, the Game of Life and a snowman, comes home and turns purple", "The film, 31 seconds, with sound.", 1280
nbText """
Nobody touched real clay, and no camera was used. The film is a program, written by Claude, an AI: it was run on a Mac, which drew every picture and computed the sound. The work behind it is Claude's and Pietro's, except for the kit that draws the clay.

- **What draws the clay** is [claymation](https://github.com/fournarin/claymation), a kit for clay scenes in JavaScript, made by others. It stands on three.js, a JavaScript library for 3D pictures.
- **What is ours** is the story, the tiles, the scenery, the movements and the music, all written in Nim. So is plastilina, the small module through which a Nim program calls claymation.
- **What narry does** is one thing: it computes the Game of Life in the third scene. The film also visits a snow crystal and a snowman. They stand for two side quests that use narry, but here they are only shapes of clay. narry has no part in the drawing, the music or the hops of the tiles.
"""
nbFold "Everything this film shows, scene by scene":
  nbText readFile(here / "screen.md")
nbFold "The prompt that describes this film":
  nbText readFile(here / "prompt.md")

nbText """
## What it shows

narry's logo is an array of 2 by 2: three blue tiles and a purple one. At the start of the film the three blue tiles take their places, and the fourth is missing. This fourth tile, Tesserina, is away on side quests, and it is yellow, the colour of side quests on this site: it grows a snow crystal, follows a glider in the Game of Life, and becomes the head of a snowman, with a carrot for a nose. These are three of the 42 side quests that were finished by 29 December. Before the tile comes home, the film goes back to the three blue tiles, which are asleep, and the words *39 side quests later* appear. Tesserina still has the carrot, it turns purple as it lands, and the four tiles are the logo.

## How the clay moves

Each of the five scenes is a Nim program. It imports `troupe.nim`, our file with the tiles, the scenery and the hops, which stands on plastilina, about 200 lines that give claymation's functions Nim names, and `nim js` compiles it to JavaScript. claymation then runs it in Node, without a browser, poses the clay 12 times for each second of film, and makes a video of each scene. At the end, ffmpeg joins the five videos and the music. `make.sh`, at the end of this page with the other files, has all these steps.

**A tile** is a box with round edges, and two eyes. The kit gives its surface small dents, so that it looks like clay. In this code, `piece` takes a shape, the bounds of the space it is in, a colour and some options, such as how many dents the clay has:

```nim
let h = side / 2
result.body.add piece(box(0, h, 0, h, h, 0.2, 0.1), [-h - 0.1, -0.08, -0.32, h + 0.1, side + 0.1, 0.32], color,
                      opts(seed = seed, dents = 3, detail = 56, floating = true))
for x in [-0.15, 0.15]:
  let e = eye(0.105)
  e.at = [x, 0.5, 0.2]
  result.body.add e
```

**A tile moves** by a list of hops. Each `leap` says when the hop starts, how long it takes, where it lands (x, y, z) and how high it goes. This is Tesserina's way home. The times are in seconds, `lands` is the moment it lands in the logo, and `[right, pitch, 0.0]` is its place there, on top of the right tile. The last hop is on the spot, after the landing:

```nim
last.body.follow([4.4, 0.0, 0.0], [leap(0.0, 0.5, [2.6, 0.0, 0.0], 0.6), leap(0.5, 0.5, [0.9, 0.0, 0.0], 0.6),
                                   leap(1.0, 0.25, [0.5, 0.0, 0.0], 0.15), leap(1.25, lands - 1.25, [right, pitch, 0.0], 0.7),
                                   leap(4.5, 0.5, [right, pitch, 0.0], 0.35)], t)
```

**The Game of Life is computed by narry**, inside the scene. In this game a board has cells that are alive or dead, and a rule makes each new generation from the one before. The board is an array of 0 and 1, and the scene puts a snowball where a cell is alive. A glider is a pattern of five cells that walks across the board. `step`, from the side quest [Game of Life on an array](https://pietroppeter.github.io/narry/devlog/game-of-life-on-an-array/), makes the next generation. `neighbours` counts the cells alive around each cell: with three the cell is alive in the next generation, and with two it stays alive if it was. The comparisons and the `and` work on all the cells at once, and the cells on the edge of the board stay dead:

```nim
proc step*(board: Array): Array =
  let around = neighbours(board)
  let alive = board[1 .. ^2, 1 .. ^2] == 1
  result = zerosLike(board)
  result[1 .. ^2, 1 .. ^2] = (around == 3) or (alive and (around == 2))
```

**The music** is computed by a Nim program too. It was invented for this film, for instruments of clay: pots tapped with a finger, a jug that hums below, and an ocarina, a flute made of clay. The jug and the steps in the snow keep the time, and the other notes go with something you see: a hop, a landing, a crystal that grows, a new generation on the board. While the blue tiles sleep, the jug and the steps stop. The ocarina plays a few slow, soft notes, like breath, and soft pots sound as *39 side quests later* appears. No recording is in the music: each instrument is a few lines of arithmetic, in `instruments.nim`.
"""

nbText """
## How the film was made

Pietro dictated a few sentences, and Claude wrote a storyboard and the code from them, and then corrected the film by looking at still pictures of it. The prompt folded under the film was not used to make it: it was written afterwards, from the finished film, for whoever wants to make one like it.

Claude wrote the five scenes in one go, and then looked at still pictures twice and corrected what they showed. The framing changed, because some letters were cut, the glider became twice as fast, and the firs of the last scene moved out of the way.

The first music of the film had bells. They were too sharp for things made of clay, so the music was made again, and the picture stayed as it was.

Then Pietro had three ideas, and the film took them:

- The captions name the side quests.
- The tile that goes on them is yellow, and purple only when it is back with the others. It has a name now, Tesserina, which means *little tile*.
- While the three blue tiles sleep, the film says on the screen that 39 more side quests go by.

The last changes came from another film, which is the next part of this story.
"""

nbText """
## The same prompt, another film

The prompt was first written before Pietro's three ideas. We gave that version to a fresh agent, an AI that had not worked on our film and was told not to look at it. This is what it made:
"""
nbFilm "telling_the_forum/videos/from-prompt.mp4", "The same story in clay with other details: layered firs, a grid on the board, and a carrot that falls into the snow at the end", "The film a fresh agent made from the prompt, 27 seconds, without sound.", 1280
nbText """
It has the same story and the same five scenes, and other details. The firs have layers, the crystal is blue, the board has a grid, and the sleeping tiles have a Z. The tile is purple from the start, as it was in our film then. When it gets home, the carrot falls into the snow.
The prompt did not say what becomes of the carrot, so the agent had to decide.

It did not start from nothing. The tools were already installed, and it had three of our files: plastilina, narry's colours and the Game of Life. It was asked for no sound, and for at most two rounds of still pictures.
It used both rounds, and made a few last touches after them.

## What our film learned from it

Pietro watched both films and liked some things better in the second: the grid, the way the tiles sleep, the scarf and the layered firs. So our film took them:

- **The grid.** Before, the board was a smooth sheet. Now each cell is a pad of clay on a blue plate. Pietro found this one important: the board is an array, and now one sees its cells.
- **The sleep.** The eyes were half white lines. Now each has a lid with lashes, and Zs rise from them, so that one sees from afar that they sleep.
- **The scarf** of the snowman goes once around the neck, and one end hangs down in front.
- **The firs** have three layers of branches and a trunk.

Then Pietro watched our film with these changes, and saw that the background was not the same from scene to scene: at the end there was one fir, and in the scene *Playing life* none. So the last changes give each place one background of its own. The first and the last scene are the tiles' home, with the same mountains and the same firs. Each side quest is somewhere else, with quiet hills behind it, and the snowman has a small house. And the words *39 side quests later* are all in yellow, the colour of side quests, where before only the number was.
"""
nbFilm "telling_the_forum/videos/clay-changes.jpg", "Four pictures of the film: above, a smooth board and tiles with thin white eyes; below, a board with a grid, firs and hills, and tiles with closed eyes and Zs in front of mountains", "The board of the Game of Life, and the tiles asleep: above before these changes, below now.", 1280
nbText &"""
What Pietro had asked for before stayed: the yellow tile, the names of the side quests, the pause with the 39 and the music. No scene became longer or shorter, so every note still falls on what it was written for.
The film as it was before the grid and all that followed is [still online]({media}videos/clay.mp4).

The prompt under our film changed each time the film did. It now asks for the grid, the closed eyes with the Zs, the scarf, the layers of the firs, and a background for each place. It also has what was missing from it when the other agent read it: the names in the captions, the yellow tile, the pause, the carrot that stays, and the music.
"""

nbText: """
## What this changes for narry

Nothing in the library.

## Sources

- [claymation](https://github.com/fournarin/claymation), the kit that draws the clay, and [narry, in clay](https://pietroppeter.github.io/claude-artifacts/narry-in-clay/), an earlier page of ours, where plastilina, the Nim wrapper for it, was first used.
- The side quests in the film: [How snow crystals grow](../how-snow-crystals-grow/), [Game of Life on an array](../game-of-life-on-an-array/) and [Drawing with distances](../drawing-with-distances/).
"""

nbSave
