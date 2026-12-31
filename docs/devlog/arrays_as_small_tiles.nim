## devlog: 31 Dec 2026 19:10 tool.28 | Arrays as small tiles, a film | Two minutes of film in which lines of narry are typed and small tiles do what they say, from strides to a snow crystal. This is what each scene computes, and how the film was made.
## kind: tooling
import std/[os, strformat]
import nimib
import ../blocks

let here = docsDir / "devlog" / "data" / "arrays_as_small_tiles"
const media = mediaUrl & "telling_the_forum/"

nbInit
nb.usePost()

nbText """
narry is an array library for Nim, Nimony and Python. For its announcement on the [Nim forum](../telling-the-forum/), Pietro asked for a technical film. This is it. On the left of the film there is code, and on the right small tiles do what the code says. narry computes the place, the number or the colour of every tile.
"""
nbFilm "telling_the_forum/videos/tiles-mountains.mp4", "Lines of narry are typed under a title and small tiles move as they say. A snow crystal grows, four tiles make the mark of narry, and a prompt is typed for an agent", "The film, 2 minutes, with sound.", 1280
nbFold "Everything this film shows, scene by scene":
  nbText readFile(here / "screen.md")
nbFold "The prompt that describes this film":
  nbText readFile(here / "prompt.md")

nbText """
## What it shows

Each line of narry is typed, and small tiles do what it says. 24 numbers begin as one row, and become an array of 4 rows of 6 with that row as its memory. The film walks down a column and along a row, and shows how far each step goes in the memory: these are the strides. Then the array is transposed while its memory stays still. A column and a square of it are views. The column stretches over the square when they are added, and the sum is a new array with a memory of its own: a number written through a view is in the big array too, and not in the sum. Then a matrix makes a circle an ellipse, a Fourier transform finds the two pitches of a wave and takes one away, a picture comes back from its strongest parts, and two drums of different shapes sound the same: the film hits each of them once. 2,240 tiles become a Mandelbrot set. Then water flows from cell to cell of an array and freezes, until there is a whole snow crystal. The air around it folds into the four tiles of the logo, and the film ends with something to try: a prompt for your agent.

Each scene has a title in capitals. A title is made of arrays too: every letter is 7 rows of 5, and each 1 in it is a small tile that flies in.

The film is made with [Bloodshot](https://github.com/anomalyco/bloodshot), a film studio where a film is code, and nimshot, a small Nim wrapper for it (a proof of concept). A film in nimshot is a function from the time to a list of shapes, so it can import narry like any other Nim program.

## The code behind the scenes

**Where does a tile go?** The tile `k` carries the number `k`, so its place in a new array is wherever that number is. `argsort` finds the place of all the tiles at once:

```nim
let a = arange(24).reshape([4, 6])

proc places(m: Array): Places =
  let at = argsort(reshape(m, [-1]))
  let columns = m.shape[1]
  for p in numbers(at): result.add (float(p.int div columns), float(p.int mod columns))

let turned = places(a.T)
```

**What is a view, and what is new?** `a.T`, `b` and `c` are views: they read the numbers of `a`, with other strides or from another place. The sum is a new array. `b` has the shape [2, 1] and `c` the shape [2, 2], so `b` stretches over the two columns of `c`: this is called broadcasting. That the sum is new is why the 99 shows up in one memory and not in the other:

```nim
let b = a[0 .. 1, 0 .. 0]
let c = a[0 .. 1, 4 .. 5]
let d = b + c
b[0, 0] = 99
echo a[0, 0], " ", d[0, 0]                           # 99 4
echo sharesMemory(a, b), " ", sharesMemory(a, d)     # true false
```

**What does a matrix do to a circle?** Each row of `circle` is a point, so one `matmul` moves all 72. Most points also change direction, but along two directions they only move out or in. Those are the eigenvectors `v`, and `w` says by how much:

```nim
let t = 2*pi * arange(72) / 72
let circle = stack([cos(t), sin(t)], axis = 1)
let m = asarray([[1.5, 0.6], [0.6, 0.9]])
matmul(circle, m)
let (w, v) = eigh(m)                                 # w is 0.53 and 1.87
```

**Which pitches are there?** In this scene the line is a wave `y` of 256 samples, the sum of a slow sine and of a quick one that is half as strong. `rfft(y)` has a number for each pitch, and only two of them are not zero. Under the line, two towers of tiles show their absolute values, 128 for the slow sine and 64 for the quick one. A tile stands for 16, so the towers have 8 tiles and 4.

**What is a picture made of?** The bay is from the side quest [A picture in few numbers](https://pietroppeter.github.io/narry/devlog/a-picture-in-few-numbers/). `svd` takes it apart into 36 simple pictures, the strongest first, and the film shows the sum of the first `k`:

```nim
let (u, s, vt) = svd(picture, fullMatrices = false)
for k in [1, 2, 3, 5, 8, 14, 36]:
  let p = u[_, 0 ..< k] * s[0 ..< k]
  matmul(p, vt[0 ..< k, _])
```

**What do the drums have to do with it?** They are from the side quest [Two drums that sound the same](https://pietroppeter.github.io/narry/devlog/two-drums-that-sound-the-same/). A drum is a matrix as well, which says how every point pulls on the ones beside it. Its eigenvectors are the shapes in which the drum moves, and its eigenvalues give the tones: the gold marks are their square roots, and they are the same for both drums. The film also plays these tones: it hits the left drum and then the right one, and each time all the tones that the marks show sound together. They are moved to where one hears them well, with the lowest at 196 Hz.

```nim
let (i, j) = (drum.i, drum.j)
let dist = abs(i[_, newaxis] - i) + abs(j[_, newaxis] - j)
let (w, v) = eigh(4.0*(dist == 0) - 1.0*(dist == 1))
```

**How does it move?** At the time `t`, a tile is part of the way between two places. This is the transpose, for the tile `k`:

```nim
p = lerp(p, at(turned[k], 6, 4), easeInOut(ramp(t, tT + 0.35 + wave, 0.85)))
panel("tile", k, p[0] - Cell / 2, p[1] - Cell / 2, Cell, Cell, fill.alpha(a), radius = 5)
```

**The Mandelbrot set** is the code you read in the film, which leaves out three lines before the loop: they set `zr`, `zi` and `stayed` to zero. Each tile is a point of the plane, and the loop computes a number `z` for it again and again. For some points `z` stays small, and for the others it grows without end: once its size is over 2 it never comes back. `stayed` counts the turns in which it was not over 2. The program runs the loop before the first frame and keeps `stayed` as it was after every turn. In the film a tile is purple as long as its point has not gone over 2.

```nim
let x = linspace(-2.2, 1.0, 56)
let y = linspace(1.14, -1.14, 40).reshape([40, 1])
for turn in 1 .. 24:
  (zr, zi) = (zr*zr - zi*zi + x, 2.0*zr*zi + y)
  stayed = stayed + (zr*zr + zi*zi <= 4.0)
```

**How does the snow grow?** This is the model of the side quest [How snow crystals grow](https://pietroppeter.github.io/narry/devlog/how-snow-crystals-grow/), in its simplest form. `water` says how much water is in each cell, and a cell with 1.0 or more is ice. The array is square, but the film leans its rows so that every cell has six neighbours.
At each step a cell of air keeps half of its water and gives a twelfth of it to each neighbour. Ice, and the cells that touch ice, only receive. So the cells beside the crystal fill up until they freeze:

```nim
var water = full([81, 81], 0.70)
water[40, 40] = 1.0
for step in 1 .. 109:
  let ice = water >= 1.0
  let edge = ice or around(ice) > 0
  let air = where(edge, 0.0, water)
  water = where(edge, water, 0.0) + air/2 + around(air)/12
```

The film leaves out `around`, the sum of the six neighbours of every cell. It moves the array with `roll`, once for each neighbour, and adds:

```nim
proc around(x: Array): Array =
  result = zeros(shape(x))
  for (i, j) in [(0, 1), (0, -1), (1, 0), (-1, 0), (1, -1), (-1, 1)]:
    result = result + roll(roll(x, i, 0), j, 1)
```

After the first step, a cell beside the ice has 0.70 + 3 * 0.70/12 = 0.875, because three of its neighbours are air. After the second step it has 1.03 and is ice. After 109 steps the crystal has 841 cells, and no water was lost on the way: the array still holds the 4,593 it began with.
"""

nbText &"""
## How the film was made

Pietro dictated a few sentences, and Claude wrote a storyboard and the code from them, and then corrected the film by looking at still pictures of it. The prompt folded under the film was written afterwards, from the finished film, for whoever wants to make one like it.

The film began with two rounds, each with still pictures first. They made the code on the left larger, and the snow that falls behind it fainter.

After watching it, Pietro asked for the view and its memory, some linear algebra, a Fourier transform and a new ending. The first linear algebra, a matrix that moved some points, was not clear, so two side quests took its place: the picture taken apart by `svd`, and the two drums.

Everything became slower, and the wave became a line that the eye can follow.

Then Pietro went through the film scene by scene. The film then had a scene that put the columns of the array in reverse order, and one that added a row of numbers to every row. Both were taken out, and the scene with the two squares and their sum took their place. The scene of the circle that a matrix stretches was added before the one with the picture taken apart by `svd`.

Then Pietro found that the film could be cryptic, and gave each scene a title. The first titles were small, so now they are in capitals, and made of tiles that fly in.

The two drums can now be heard, because the point of their scene is that they sound the same. The scene with the snow crystal is new, and Pietro described how it goes: first a few square cells with their numbers, then hexagons, then the water that flows, and only then the whole crystal. The prompt at the end was Pietro's idea too. [The film before this round]({media}videos/tiles.mp4) is 79 seconds long.

The last round began when the film was already online. The strides were two numbers under the array, and nothing showed what they mean. Now the 24 numbers begin as one row, `reshape` turns that row into the memory, and the film walks down a column and along a row to show how far each step goes in it.

The two views of the first scene have different shapes, so that their sum also shows broadcasting. The snowflake has another shape, and the snow is white instead of grey: it falls from the first second and settles at the bottom.

The dark mountains took the most tries: first simple ones, then four real mountains drawn from elevation data, then sharp invented peaks, then hills. Pietro chose the first ones, turned around so that the high side is behind the code. [The film before this round]({media}videos/tiles-snow.mp4) is 110 seconds long.
"""

nbText: """
## What this changes for narry

Nothing in the library.

## Sources

- [Bloodshot](https://github.com/anomalyco/bloodshot), which draws the film, and [nimshot](https://pietroppeter.github.io/claude-artifacts/nimshot/), the Nim wrapper for it.
- The side quests in the film: [A picture in few numbers](../a-picture-in-few-numbers/), [Two drums that sound the same](../two-drums-that-sound-the-same/) and [How snow crystals grow](../how-snow-crystals-grow/).
"""

nbSave
