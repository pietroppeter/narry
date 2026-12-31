## Two videos

Both are programs in Nim, and in both narry computes what moves. They end in the same place: narry's logo, an array of 2 by 2 with one tile of another colour.

### Tiles

VIDEO tiles-mountains.mp4

Each line of narry is typed, and small tiles do what it says. 24 numbers begin as one row, and become an array of 4 rows of 6 with that row as its memory. The film walks down a column and along a row, and shows how far each step goes in the memory: these are the strides. Then the array is transposed while its memory stays still. A column and a square of it are views. The column stretches over the square when they are added, and the sum is a new array with a memory of its own: a number written through a view is in the big array too, and not in the sum. Then a matrix makes a circle an ellipse, a Fourier transform finds the two pitches of a wave and takes one away, a picture comes back from its strongest parts, and two drums of different shapes sound the same: the film hits each of them once. 2,240 tiles become a Mandelbrot set. Then water flows from cell to cell of an array and freezes, until there is a whole snow crystal. The air around it folds into the four tiles of the logo, and the film ends with something to try: a prompt for your agent.

Each scene has a title in capitals. A title is made of arrays too: every letter is 7 rows of 5, and each 1 in it is a small tile that flies in.

The film is made with [Bloodshot](https://github.com/anomalyco/bloodshot), a film studio where a film is code, and nimshot, a small Nim wrapper for it (a proof of concept). A film in nimshot is a function from the time to a list of shapes, so it can import narry like any other Nim program.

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

### Side quests

VIDEO clay-mountains.mp4

Three blue tiles make an array of 2 by 2, and one is missing. The last one, Tesserina, is away on side quests, and it is yellow, the colour of side quests on this site: it grows a snow crystal, follows a glider in the Game of Life, and becomes the head of a snowman, with a carrot for a nose. These are three of the 42 side quests, and the film says that the other 39 go by before the tile comes home. It still has the carrot, it turns purple as it lands, and the four tiles are the logo.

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
