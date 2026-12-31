## devlog: 31 Dec 2026 19:00 tool.27 | Side quests in clay, a film | Half a minute of film in which a tile of clay leaves narry's logo, visits three side quests and comes home. This is how it was made, and what it learned from a film that another agent made from the same prompt.
## kind: tooling
import std/[os, strformat]
import nimib
import ../blocks

let here = docsDir / "devlog" / "data" / "side_quests_in_clay"
const media = mediaUrl & "telling_the_forum/"

nbInit
nb.usePost()

nbText """
narry's site has side quests: small projects that use the library for something playful, scientific or historical. For the announcement of narry on the [Nim forum](../telling-the-forum/), Pietro asked for a film in clay. This is it.
"""
nbFilm "telling_the_forum/videos/clay-mountains.mp4", "Three blue tiles of clay wait while a yellow one visits a snow crystal, the Game of Life and a snowman, comes home and turns purple", "The film, 31 seconds, with sound.", 1280
nbFold "Everything this film shows, scene by scene":
  nbText readFile(here / "screen.md")
nbFold "The prompt that describes this film":
  nbText readFile(here / "prompt.md")

nbText """
## What it shows

Three blue tiles make an array of 2 by 2, and one is missing. The last one, Tesserina, is away on side quests, and it is yellow, the colour of side quests on this site: it grows a snow crystal, follows a glider in the Game of Life, and becomes the head of a snowman, with a carrot for a nose. These are three of the 42 side quests, and the film says that the other 39 go by before the tile comes home. It still has the carrot, it turns purple as it lands, and the four tiles are the logo.

## How the clay moves

The film is made with [claymation](https://github.com/fournarin/claymation), a kit for clay scenes in JavaScript, and plastilina, a Nim wrapper of about 200 lines. `nim js` compiles each scene.

**A tile** is a box with round edges, pressed by the kit until it looks like clay, and two eyes:

```nim
let h = side / 2
result.body.add piece(box(0, h, 0, h, h, 0.2, 0.1), [-h - 0.1, -0.08, -0.32, h + 0.1, side + 0.1, 0.32], color,
                      opts(seed = seed, dents = 3, detail = 56, floating = true))
for x in [-0.15, 0.15]:
  let e = eye(0.105)
  e.at = [x, 0.5, 0.2]
  result.body.add e
```

**A scene** is a list of hops: when, how long, where to, how high. This is the way home:

```nim
last.body.follow([4.4, 0.0, 0.0], [leap(0.0, 0.5, [2.6, 0.0, 0.0], 0.6), leap(0.5, 0.5, [0.9, 0.0, 0.0], 0.6),
                                   leap(1.0, 0.25, [0.5, 0.0, 0.0], 0.15), leap(1.25, lands - 1.25, [right, pitch, 0.0], 0.7),
                                   leap(4.5, 0.5, [right, pitch, 0.0], 0.35)], t)
```

**The Game of Life is played by narry**, inside the scene. `step` is the code of the side quest [Game of Life on an array](https://pietroppeter.github.io/narry/devlog/game-of-life-on-an-array/), and a snowball stands where a cell is alive:

```nim
proc step*(board: Array): Array =
  let around = neighbours(board)
  let alive = board[1 .. ^2, 1 .. ^2] == 1
  result = zerosLike(board)
  result[1 .. ^2, 1 .. ^2] = (around == 3) or (alive and (around == 2))
```

The music is Nim too, invented for this film and played on things of clay: pots tapped with a finger, a jug that hums below, and an ocarina, the flute made of clay, where the tiles have something to say. Every note is something you see: a hop, a landing, a crystal that grows, a cell that is born. It stops while the blue tiles sleep, and only the ocarina breathes. No recording is in it: each instrument is a few lines of arithmetic, in `instruments.nim`.
"""

nbText """
## How the film was made

Pietro dictated a few sentences, and Claude wrote a storyboard and the code from them, and then corrected the film by looking at still pictures of it. The prompt folded under the film was written afterwards, from the finished film, for whoever wants to make one like it.

The film had its five shots written in one go, then two rounds of stills. They changed the framing, because some letters were cut, made the glider twice as fast, and moved the firs of the last shot out of the way.

Its first music had bells. They were too sharp for things made of clay, so the music was made again, and the picture stayed as it was.

Then three ideas of Pietro's: the captions name the side quests; the tile that goes on them is yellow, and purple only when it is back with the others (it has a name now, Tesserina, which means *little tile*); and while the three blue tiles sleep, the film says on the screen that 39 more side quests go by. The last changes came from another film, which is the next part of this story.
"""

nbText """
## The same prompt, another film

We gave the prompt of *Side quests* to a fresh agent, which was told not to look at our film. This is what it made:
"""
nbFilm "telling_the_forum/videos/from-prompt.mp4", "The same story in clay with other details: layered firs, a grid on the board, and a carrot that falls into the snow at the end", "The film a fresh agent made from the prompt, 27 seconds, without sound.", 1280
nbText """
It has the same story and the same five shots, and other details. The firs have layers, the crystal is blue, the board has a grid, and the sleeping tiles have a Z. The tile is purple from the start, as it was in our film then. When it gets home, the carrot falls into the snow.
The prompt did not say what becomes of the carrot, so the agent had to decide.

It did not start from nothing. The tools were already installed, and it had three of our files: the wrapper of the clay kit, narry's colours and the Game of Life. It was asked for no sound, and for at most two rounds of still pictures.
It used both, with a few last touches after them.

## What our film learned from it

Pietro watched both films and liked some things better in the second: the grid, the way the tiles sleep, the scarf and the layered firs. So our film took them:

- **The grid.** Before, the board was a smooth sheet. Now each cell is a pad of clay on a blue plate. Pietro found this one important: the board is an array, and now one sees its cells.
- **The sleep.** The eyes were half white lines. Now each has a lid with lashes, and Zs rise from them, so that one sees from afar that they sleep.
- **The scarf** of the snowman goes once around the neck, and one end hangs down in front.
- **The firs** have three layers of branches and a trunk.

Then Pietro watched the new film, and saw that the background was not the same from scene to scene: at the end there was one fir, and in *Playing life* none. So the last changes are about places. The first and the last scene are home, with the same mountains and the same firs. Each side quest is somewhere else, with quiet hills behind it, and the snowman has a small house. And *39 side quests later* is all in yellow, the colour of side quests, where only the number was.
"""
nbFilm "telling_the_forum/videos/clay-changes.jpg", "Four pictures of the film: above, a smooth board and tiles with thin white eyes; below, a board with a grid, firs and hills, and tiles with closed eyes and Zs in front of mountains", "Above, the film before these changes. Below, the same two moments now.", 1280
nbText &"""
What Pietro had asked for before stayed: the yellow tile, the names of the side quests, the pause with the 39 and the music. No scene became longer or shorter, so every note still falls on what it was written for.
The film before these changes is [still here]({media}videos/clay.mp4).

The prompt under our film changed each time the film did. It now asks for the grid, the closed eyes with the Zs, the scarf, the layers of the firs, and a background for each place. It also has what was missing when the other agent read it: the names in the captions, the yellow tile, the pause, the carrot that stays, and the music.
"""

nbText: """
## What this changes for narry

Nothing in the library.

## Sources

- [claymation](https://github.com/fournarin/claymation), the kit that draws the clay, and [narry, in clay](https://pietroppeter.github.io/claude-artifacts/narry-in-clay/), where plastilina, the Nim wrapper for it, was first used.
- The side quests in the film: [How snow crystals grow](../how-snow-crystals-grow/), [Game of Life on an array](../game-of-life-on-an-array/) and [Drawing with distances](../drawing-with-distances/).
"""

nbSave
