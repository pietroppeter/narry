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
narry is an array library for Nim, Nimony and Python. For its announcement on the [Nim forum](../telling-the-forum/), Pietro, the author of narry, asked for a technical film. This page shows the film, explains what narry computes in each scene, with the code, and tells how the film was made.

On the left of the film there is code, and on the right small tiles do what the code says.
"""
nbFilm "telling_the_forum/videos/tiles-mountains.mp4", "Lines of narry are typed under a title and small tiles move as they say. A snow crystal grows, four tiles make the mark of narry, and a prompt is typed for an agent", "The film, 2 minutes, with sound.", 1280
nbFold "Everything this film shows, scene by scene":
  nbText readFile(here / "screen.md")
nbFold "The prompt that describes this film":
  nbText readFile(here / "prompt.md")

nbText """
The film is a Nim program of ours, `tiles.nim`, which imports narry.

- **narry computes what the code on the screen says**: the numbers on the tiles, their places in a transposed array, the ellipse, the picture, the tones of the drums, the Mandelbrot set and the snow crystal.
- **narry does not draw.** The rest of `tiles.nim` decides when each tile moves, which colors are used and what one hears. The letters of the titles, the mountains and the snow that falls behind the code do not come from narry.
- **[Bloodshot](https://github.com/anomalyco/bloodshot) draws the pictures, mixes the sound and writes the video.** It is a film studio where a film is code, made by others, and it ran on a Mac.
- **[nimshot](https://github.com/pietroppeter/nimshot) connects the two.** It is a small Nim wrapper for Bloodshot, which we wrote as a proof of concept. A film in nimshot is a function from the time to a list of shapes, so it can import narry like any other Nim program.

## What it shows

Each line of narry is typed, and small tiles do what it says. The first seven scenes have a title in capitals:

- **Arrays.** 24 numbers begin as one row, and become an array of 4 rows of 6 with that row as its memory. The film walks down a column and along a row, and shows how far each step goes in the memory: 6 places for one row down, and 1 for one column to the right. These two distances are the strides. Then the array is transposed: its memory stays still, and the strides become 1 and 6.
  - Next come two views, which are arrays that read the same memory: a column of the array and a square of it. When the two are added, the column stretches over the square.
  - The sum is a new array with a memory of its own. So a number written through a view is in the big array too, and not in the sum.
- **Linear algebra.** A matrix makes a circle an ellipse.
- **Fourier transform.** It finds the two pitches of a wave, and the film takes one of them away.
- **Fun with images.** A picture of a bay is taken apart into 36 simple ones, and built up again from the ones that count most.
- **Fun with sound.** Two drums of different shapes have exactly the same tones. The film hits each of them once, and plays the tones that narry computed.
- **Fun with math.** The colors of 2,240 tiles show the Mandelbrot set, turn by turn as a loop computes it.
- **Fun with snow.** A simple model of how snow grows: water flows from cell to cell of an array and freezes, until there is a whole snow crystal.

Two short scenes without a title follow. The tiles of air around the crystal fly together into the four tiles of narry's logo. Then the film ends with a prompt that one can give to an AI agent: *Do something fun and scientific with Nim and narry (use nimib ;)*.

The titles are made of tiles too: every letter is a grid of 7 rows of 5, and each 1 in it is a small tile that flies in.

## The code behind the scenes

Most of the code below is what one reads in the film. The rest is in `tiles.nim`, which is at the end of this page with the other files, except the two `echo` lines about the views, which are here to show the answers. All of it is Nim. Some scenes come from narry's side quests: small projects that use the library for something playful, scientific or historical.

**Where does a tile go when the array is transposed?** The tile `k` carries the number `k`, so its place in the transposed array is wherever that number is. `argsort` finds the place of all the tiles at once. `places` turns each answer into a row and a column, and `numbers`, a small helper of the film, gives the numbers of an array to plain Nim:

```nim
let a = arange(24).reshape([4, 6])

proc places(m: Array): Places =
  let at = argsort(reshape(m, [-1]))
  let columns = m.shape[1]
  for p in numbers(at): result.add (float(p.int div columns), float(p.int mod columns))

let turned = places(a.T)
```

**What is a view, and what is new?** `a.T`, `b` and `c` are views: they read the numbers of `a`, with other strides or from another starting place in its memory. The sum is a new array. `b` has the shape [2, 1] and `c` the shape [2, 2], so `b` stretches over the two columns of `c`: this is called broadcasting. Because the sum is new, the 99 that is written through `b` shows up in the memory of `a`, and not in the memory of `d`:

```nim
let b = a[0 .. 1, 0 .. 0]
let c = a[0 .. 1, 4 .. 5]
let d = b + c
b[0, 0] = 99
echo a[0, 0], " ", d[0, 0]                           # 99 4
echo sharesMemory(a, b), " ", sharesMemory(a, d)     # true false
```

**What does a matrix do to a circle?** Each row of `circle` is a point, so one `matmul`, the matrix product, moves all 72. Most points also change direction, seen from the center, but along two directions they only move out or in. Those directions are the eigenvectors `v`. The eigenvalues `w` say by how much: along one direction the distance from the center is multiplied by 0.53, and along the other by 1.87.

```nim
let t = 2*pi * arange(72) / 72
let circle = stack([cos(t), sin(t)], axis = 1)
let m = asarray([[1.5, 0.6], [0.6, 0.9]])
matmul(circle, m)
let (w, v) = eigh(m)                                 # w is 0.53 and 1.87
```

**Which pitches are in the wave?** In this scene the line is a wave `y` of 256 samples, the sum of a slow sine and of a quick one that is half as strong. `rfft`, the Fourier transform of real numbers, gives a number for each pitch, and only two of them are not zero. Under the line, two towers of tiles show their absolute values, 128 for the slow sine and 64 for the quick one. A tile stands for 16, so the towers have 8 tiles and 4. `where` then sets the numbers up to 100 to zero, and `irfft`, the way back, gives a wave with the slow sine alone:

```nim
let yf = rfft(y)
irfft(where(abs(yf) > 100, yf, 0))
```

**What is a picture made of?** The picture of the bay is from the side quest [Decomposing a picture](https://pietroppeter.github.io/narry/devlog/a-picture-in-few-numbers/). `svd`, the singular value decomposition, takes it apart into 36 simple pictures, each a column of numbers times a row. They come in order: the first ones, with the largest number in `s`, count most. The film shows the sum of the first `k` of them, which `matmul` computes:

```nim
let (u, s, vt) = svd(picture, fullMatrices = false)
for k in [1, 2, 3, 5, 8, 14, 36]:
  let p = u[_, 0 ..< k] * s[0 ..< k]
  matmul(p, vt[0 ..< k, _])
```

**What do the drums have to do with linear algebra?** The drums are from the side quest [You cannot hear the shape of a drum](https://pietroppeter.github.io/narry/devlog/two-drums-that-sound-the-same/). Each drum is a set of points on a grid, and a matrix says how every point pulls on the ones beside it. The eigenvectors of this matrix are the shapes in which the drum moves, and its eigenvalues give the tones. The gold marks in the film are the square roots of the eigenvalues, and they are the same for both drums. Why two shapes can have the same tones is told in the side quest.

The film also plays these tones: it hits the left drum and then the right one, and each time all the tones that the marks show sound together. All the tones are multiplied by the same number, so that one hears them well and the lowest is at 196 Hz.

In the code, `i` and `j` are the row and the column of each point, and `dist` says how many steps apart two points are. The matrix has 4 for a point with itself, and -1 for two neighbors:

```nim
let (i, j) = (drum.i, drum.j)
let dist = abs(i[_, newaxis] - i) + abs(j[_, newaxis] - j)
let (w, v) = eigh(4.0*(dist == 0) - 1.0*(dist == 1))
```

**How does a tile move?** At the time `t`, a tile is part of the way between two places. This is the transpose, for the tile `k`. `ramp` goes from 0 to 1 in 0.85 seconds, `easeInOut` makes the start and the end of the move gentle, and `lerp` gives the point that is this far between the old place `p` and the new one. `tT` is the moment when `a.T` is typed, and `wave` is a short delay that differs from tile to tile. `panel` then gives the square to nimshot:

```nim
p = lerp(p, at(turned[k], 6, 4), easeInOut(ramp(t, tT + 0.35 + wave, 0.85)))
panel("tile", k, p[0] - Cell / 2, p[1] - Cell / 2, Cell, Cell, fill.alpha(a), radius = 5)
```

**What is counted for the Mandelbrot set?** Each tile is a point of the plane, and the loop computes a complex number `z` for it again and again: `zr` is its real part, and `zi` its imaginary part. For some points `z` stays small, and for the others it grows without end: once the size of `z` is over 2, it never comes back. `stayed` counts the turns in which the size was not over 2. The program runs the loop before the first frame and keeps `stayed` as it was after every turn. In the film a tile is purple as long as the `z` of its point has not gone over 2.

The film leaves out three lines before the loop, which set `zr`, `zi` and `stayed` to zero:

```nim
let x = linspace(-2.2, 1.0, 56)
let y = linspace(1.14, -1.14, 40).reshape([40, 1])
for turn in 1 .. 24:
  (zr, zi) = (zr*zr - zi*zi + x, 2.0*zr*zi + y)
  stayed = stayed + (zr*zr + zi*zi <= 4.0)
```

**How does the snow grow?** This is the model of the side quest [How snow crystals grow](https://pietroppeter.github.io/narry/devlog/how-snow-crystals-grow/), in its simplest form: a model that Reiter published in 2005, here with no water added while the crystal grows. `water` says how much water is in each cell, and a cell with 1.0 or more is ice. The array is square. The film draws each row half a tile further than the one above, so that every cell touches six others: the four beside it in the array, and two of the four on its diagonals.
At each step a cell of air keeps half of its water and gives a twelfth of it to each neighbor. Ice, and the cells that touch ice, only receive. So the cells beside the crystal fill up until they freeze:

```nim
var water = full([81, 81], 0.70)
water[40, 40] = 1.0
for step in 1 .. 109:
  let ice = water >= 1.0
  let edge = ice or around(ice) > 0
  let air = where(edge, 0.0, water)
  water = where(edge, water, 0.0) + air/2 + around(air)/12
```

The film leaves out the code of `around`, which gives the sum of the six neighbors of every cell. `around` moves the whole array with `roll`, once for each neighbor, and adds up the six moved arrays:

```nim
proc around(x: Array): Array =
  result = zeros(shape(x))
  for (i, j) in [(0, 1), (0, -1), (1, 0), (-1, 0), (1, -1), (-1, 1)]:
    result = result + roll(roll(x, i, 0), j, 1)
```

After the first step, a cell beside the ice has 0.70 + 3 * 0.70/12 = 0.875, because only three of its six neighbors give it water: one of the others is the ice in the middle, and two touch the ice too. After the second step it has 1.03 and is ice. After 109 steps the crystal has 841 cells, and no water was lost on the way: the array still holds the 4,593 it began with.
"""

nbText &"""
## How the film was made

Pietro dictated a few sentences, and Claude wrote a storyboard and the code from them, and then corrected the film by looking at still pictures of it. The prompt folded under the film was not used to make it: it was written afterwards, from the finished film, for whoever wants to make one like it.

The film began with two rounds of corrections, each with still pictures first. These rounds made the code on the left larger, and the snow that falls behind it fainter.

After watching it, Pietro asked for the view and its memory, some linear algebra, a Fourier transform and a new ending. The first linear algebra, a matrix that moved some points, was not clear, so two side quests took its place: the picture taken apart by `svd`, and the two drums.

Everything became slower, and the wave became a line that the eye can follow.

Then Pietro went through the film scene by scene. The film then had a scene that put the columns of the array in reverse order, and one that added a row of numbers to every row. Both were taken out, and the scene with the two squares and their sum took their place. The scene of the circle that a matrix stretches was new too: it is another way to show a matrix that moves points, and it comes before the picture taken apart by `svd`.

Then Pietro found that the film could be cryptic, and gave the scenes titles. The first titles were small, so now they are in capitals, and made of tiles that fly in.

In the same round the two drums got their sound, because the point of their scene is that they sound the same. The scene with the snow crystal is new, and Pietro described how it goes: first a few square cells with their numbers, then hexagons, then the water that flows, and only then the whole crystal. The prompt at the end was Pietro's idea too. [The film before this round]({media}videos/tiles.mp4) is 79 seconds long.

The last round began when the film was already online. Until then the strides were only two numbers under the array, and nothing showed what they mean. Now the 24 numbers begin as one row, `reshape` turns that row into the memory, and the film walks down a column and along a row to show how far each step goes in it.

The two views of the first scene now have different shapes, so that their sum also shows broadcasting. The snowflake has another shape, and the snow is white instead of gray: it falls from the first second and settles at the bottom.

The dark mountains behind the code are only decoration, and they took the most tries: first simple ones, then four real mountains drawn from elevation data, then sharp invented peaks, then hills. Pietro chose the simple ones, turned around so that the high side is behind the code. [The film before this round]({media}videos/tiles-snow.mp4) is 110 seconds long.
"""

nbText: """
## What this changes for narry

Nothing in the library.

## Sources

- [Bloodshot](https://github.com/anomalyco/bloodshot), which draws the film, and [nimshot](https://github.com/pietroppeter/nimshot), the Nim wrapper for it.
- The side quests in the film: [Decomposing a picture](../a-picture-in-few-numbers/), [You cannot hear the shape of a drum](../two-drums-that-sound-the-same/) and [How snow crystals grow](../how-snow-crystals-grow/).
"""

nbSave
