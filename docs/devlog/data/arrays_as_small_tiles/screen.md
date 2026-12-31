On the left there is code, typed a letter at a time: the line at work is bright, and the ones before it are dimmed. On the right, small tiles do what it says. A line of small grey text is under them. Far behind are dark mountains, higher on the left. It snows behind the code from the first second, and the snow settles at the bottom, a little at a time.
Over the code, in purple and always in the same place, a title in capitals says what the scene is about: small tiles fly in and become its letters, and scatter when the scene ends. The last two scenes have none.

#### Scene 1, 0:00 to 0:30: one array of 24 numbers

Title: **ARRAYS**

The code grows line by line and stays on the screen until the end of the scene. All of it, when it is done:

```nim
import narry
let a = arange(24).reshape([4, 6])
a.T
let b = a[0 .. 1, 0 .. 0]
let c = a[0 .. 1, 4 .. 5]
let d = b + c
b[0, 0] = 99
```

On the right, from top to bottom: the array, as blue tiles with a number on each, and small text that says what we see. From the reshape on, along the bottom of the screen there is one long row of 24 smaller tiles, with the words `memory of a` over it.

What each line does there:

**0:01**

```nim
let a = arange(24)
```

24 tiles come down into one long row, 0 to 23, in the lower half of the screen. Small text over it: `shape [24]  strides [1]`

**0:04**

```nim
let a = arange(24).reshape([4, 6])
```

The second half of the line is typed now. The row goes down to the bottom and gets its name, memory of a, and a copy of each tile flies to the right, into 4 rows of 6. Small text under them: `shape [4, 6]  strides [6, 1]`

**0:07, the strides.** An arrow goes down beside the array, with `+6`. The tiles 0, 6, 12, 18 become gold one after the other, in the array and in the memory, and dotted arcs hop over the memory from one to the next, each with `+6`. Small text at the top, in gold: `strides: one row down is 6 steps in the memory`. Then the same to the right, in purple, with `+1`: the tiles 0, 1, 2, 3, 4, 5. Small text: `one column to the right is 1 step`. In `strides [6, 1]` the 6 is gold and the 1 is purple.

**0:11**

```nim
a.T
```

On the right: the tiles move to 6 rows of 4, and the memory stays still. Small text at the top: `the memory stays, the strides change places`, and under the array: `shape [6, 4]  strides [1, 6]`. Then the same two walks: down is `+1` now, in gold, and to the right is `+6`, in purple. Small text: `now one row down is 1 step`, then `and one column to the right is 6`

**0:18**

```nim
let b = a[0 .. 1, 0 .. 0]
let c = a[0 .. 1, 4 .. 5]
```

On the right: the tiles go back to 4 rows of 6. The first two tiles of the first column become gold, and the square in the top right corner purple. The same numbers get the same colours in the memory. Small text: `two views of a, shapes [2, 1] and [2, 2]`

**0:21**

```nim
let d = b + c
```

On the right: copies of the two views come down under the array. `b` has one column and `c` has two, so the column of `b` stretches: a second, darker one slides out of it. Small text, in gold: `broadcasting: b stretches over the columns of c`. Then the sum appears beside them, in white: 0, 0, 6, 6 plus 4, 5, 10, 11 is 4, 5, 16, 17. The letters b, c and d are under the three squares. Then a copy of the sum goes to a short row of its own, `memory of d`, over the long one. Small text: `d is a new array, with a memory of its own`

**0:26**

```nim
b[0, 0] = 99
```

On the right: the first tile of `b` becomes 99, and at the same moment so do the first tile of `a` and the first of its memory. `c` and the second column of `b` go away. `d` and its memory stay as they were. Small text: `b is a view: a has the 99 too, and d does not`

#### Scene 2, 0:30 to 0:40: a matrix stretches a circle

Title: **LINEAR ALGEBRA**

```nim
let t = 2*pi * arange(72) / 72
let circle = stack([cos(t), sin(t)],
                   axis = 1)
let m = asarray([[1.5, 0.6],
                 [0.6, 0.9]])
matmul(circle, m)
let (w, v) = eigh(m)
```

On the right: 72 small blue tiles make a circle. With `matmul` they move into a tilted ellipse, and the circle stays behind it in grey. With `eigh` two lines come in, a long gold one and a short purple one: the directions that the matrix only stretches. Small text: `eigenvectors v: two directions that only stretch`, and in gold `eigenvalues w: by how much, 0.53 and 1.87`

#### Scene 3, 0:40 to 0:52: Fourier

Title: **FOURIER TRANSFORM**

```nim
let t = arange(256) / 256
let y = sin(2*pi * 2*t) +
        0.5*sin(2*pi * 12*t)
let yf = rfft(y)
irfft(where(abs(yf) > 100, yf, 0))
```

On the right: a slow sine is drawn as one blue line, and the second half of `y` adds ripples to it. With `rfft` a tall gold tower and a short purple one come up under the line. With `irfft` the short tower falls, and the line is the slow sine again. There is no small text.

#### Scene 4, 0:53 to 1:02: a picture from its strongest parts

Title: **FUN WITH IMAGES**

```nim
let (u, s, vt) =
  svd(picture, fullMatrices = false)
for k in [1, 2, 3, 5, 8, 14, 36]:
  let p = u[_, 0 ..< k] * s[0 ..< k]
  matmul(p, vt[0 ..< k, _])
```

On the right: a picture of 36 by 48 small tiles, from dark over blue to white. At first it is a blur, and with every `k` it gets sharper, until it is a bay with a sun, a lighthouse and hills. Small text: `1 part of 36`, then 2, 3, 5, 8 and 14 parts, and at the end `all 36 parts`

#### Scene 5, 1:02 to 1:14: two drums

Title: **FUN WITH SOUND**

```nim
let (i, j) = (drum.i, drum.j)
let dist = abs(i[_, newaxis] - i) +
           abs(j[_, newaxis] - j)
let (w, v) = eigh(4.0*(dist == 0) -
                  1.0*(dist == 1))
```

On the right: two drums beside each other, of different shapes, each made of small grey tiles. First each drum is hit once, the left one and then the right one, and they sound the same. Then both move in three ways, purple up and blue down. Under them there are two rows of gold marks, one row for each drum: a mark is a tone, and the two rows have them at the same places. Small text over the drums: `eigenvectors v: the shapes in which a drum moves`. Small text under the marks, in gold: `eigenvalues w: its tones, the same for both`

#### Scene 6, 1:14 to 1:22: the Mandelbrot set

Title: **FUN WITH MATH**

```nim
let x = linspace(-2.2, 1.0, 56)
let y = linspace(1.14, -1.14, 40)
          .reshape([40, 1])
for turn in 1 .. 24:
  (zr, zi) = (zr*zr - zi*zi + x,
              2.0*zr*zi + y)
  stayed = stayed +
    (zr*zr + zi*zi <= 4.0)
```

On the right: 2,240 small tiles, 40 rows of 56. The set comes out turn by turn, purple for the points that are still there and blue for the ones that left. Small text: `shape [40, 56]`

The film does not show the three lines before the loop that set `zr`, `zi` and `stayed` to zero.

#### Scene 7, 1:23 to 1:45: a snow crystal

Title: **FUN WITH SNOW**

```nim
var water = full([81, 81], 0.70)
water[40, 40] = 1.0
for step in 1 .. 109:
  let ice = water >= 1.0
  let edge = ice or around(ice) > 0
  let air = where(edge, 0.0, water)
  water = where(edge, water, 0.0) +
    air/2 + around(air)/12
```

On the right, step by step:

- **1:23**, the first two lines: 25 square tiles, seen from close, each with the number 0.70. The one in the middle becomes white, 1.00. Small text: `water: how much is in each cell`
- **1:26**: the rows lean and the squares become hexagons, with the same numbers. Small text: `the same array, leaned: six neighbours`
- **1:28**: the other six lines are typed.
- **1:31**, the first step: white drops go from every cell of air to its six neighbours, and the numbers change. Small text: `air gives 0.058 to each neighbour`, and in gold, for a cell with a gold edge, `next to ice it stays: 0.70 + 3*0.058 = 0.875`
- **1:34**, three more steps. In the first of them the six cells around the middle pass 1.00 and turn white. Small text: `at 1.00 water is ice`
- **1:38**: the other steps go by faster and faster, and we go away from it. The numbers fade, and at 1:43 the whole snowflake is there.

The film does not show `around`, the sum of the six neighbours of every cell. It is six `roll`s.

#### Scene 8, 1:45 to 1:49: where narry runs

There is no code. The air around the snowflake flies together into four large tiles, narry's logo, and the snowflake floats on at the right. A few smaller ones fall at the sides. Each tile gets a word, in this order:

1. **Nim 2**, top left
2. **Nimony**, bottom left
3. **Python**, bottom right
4. **Browser**, top right, on the purple tile

#### Scene 9, 1:49 to 1:59: the name, and what to do now

The logo is on the left now, without its words, and the snowflake is still there. The snow at the bottom is at its highest. Beside the logo:

- **narry**
- Fun with arrays, everywhere
- `nimble install narry`
- `uv add narry`

At 1:52 the logo, the name and the two lines move up, and under them comes: or prompt your agent:

And in a box that starts where the logo starts, typed a letter at a time:

> Do something fun and scientific with Nim and narry (use nimib ;)
