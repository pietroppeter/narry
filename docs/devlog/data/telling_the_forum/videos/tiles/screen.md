On the left there is code, typed a letter at a time: the line at work is bright, and the ones before it are dimmed. On the right, small tiles do what it says. A line of small grey text is under them. Over the code, in purple and always in the same place, a title in capitals says what the scene is about: small tiles fly in and become its letters, and scatter when the scene ends. The last two scenes have none.

#### Scene 1, 0:00 to 0:21: one array of 24 numbers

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

On the right, from top to bottom: the array, as blue tiles with a number on each, and small text that says what we see. Along the bottom of the screen there is one long row of 24 smaller tiles, with the words `memory of a` over it.

What each line does there:

**0:01**

```nim
let a = arange(24).reshape([4, 6])
```

On the right: the tiles come down one by one, 0 to 23, into 4 rows of 6. A copy of each goes to the row called memory of a. Then the first row lights up in both: 0, 1, 2, 3, 4, 5. Small text: `shape [4, 6]  strides [6, 1]`

**0:06**

```nim
a.T
```

On the right: the tiles move to 6 rows of 4, and the memory stays still. The first row lights up in both: 0, 6, 12, 18. Small text: `shape [6, 4]  strides [1, 6]`

**0:09**

```nim
let b = a[0 .. 1, 0 .. 0]
let c = a[0 .. 1, 4 .. 5]
```

On the right: the tiles go back to 4 rows of 6. The first two tiles of the first column become gold, and the square in the top right corner purple. The same numbers get the same colours in the memory. Small text: `two views of a, shapes [2, 1] and [2, 2]`

**0:12**

```nim
let d = b + c
```

On the right: copies of the two views come down under the array. `b` has one column and `c` has two, so the column of `b` stretches: a second, darker one slides out of it. Small text, in gold: `broadcasting: b stretches over the columns of c`. Then the sum appears beside them, in white: 0, 0, 6, 6 plus 4, 5, 10, 11 is 4, 5, 16, 17. The letters b, c and d are under the three squares. Then a copy of the sum goes to a short row of its own, `memory of d`, over the long one. Small text: `d is a new array, with a memory of its own`

**0:17**

```nim
b[0, 0] = 99
```

On the right: the first tile of `b` becomes 99, and at the same moment so do the first tile of `a` and the first of its memory. `c` and the second column of `b` go away. `d` and its memory stay as they were. Small text: `b is a view: a has the 99 too, and d does not`

#### Scene 2, 0:21 to 0:31: a matrix stretches a circle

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

#### Scene 3, 0:31 to 0:43: Fourier

Title: **FOURIER TRANSFORM**

```nim
let t = arange(256) / 256
let y = sin(2*pi * 2*t) +
        0.5*sin(2*pi * 12*t)
let yf = rfft(y)
irfft(where(abs(yf) > 100, yf, 0))
```

On the right: a slow sine is drawn as one blue line, and the second half of `y` adds ripples to it. With `rfft` a tall gold tower and a short purple one come up under the line. With `irfft` the short tower falls, and the line is the slow sine again. There is no small text.

#### Scene 4, 0:44 to 0:53: a picture from its strongest parts

Title: **FUN WITH IMAGES**

```nim
let (u, s, vt) =
  svd(picture, fullMatrices = false)
for k in [1, 2, 3, 5, 8, 14, 36]:
  let p = u[_, 0 ..< k] * s[0 ..< k]
  matmul(p, vt[0 ..< k, _])
```

On the right: a picture of 36 by 48 small tiles, from dark over blue to white. At first it is a blur, and with every `k` it gets sharper, until it is a bay with a sun, a lighthouse and hills. Small text: `1 part of 36`, then 2, 3, 5, 8 and 14 parts, and at the end `all 36 parts`

#### Scene 5, 0:53 to 1:05: two drums

Title: **FUN WITH SOUND**

```nim
let (i, j) = (drum.i, drum.j)
let dist = abs(i[_, newaxis] - i) +
           abs(j[_, newaxis] - j)
let (w, v) = eigh(4.0*(dist == 0) -
                  1.0*(dist == 1))
```

On the right: two drums beside each other, of different shapes, each made of small grey tiles. First each drum is hit once, the left one and then the right one, and they sound the same. Then both move in three ways, purple up and blue down. Under them there are two rows of gold marks, one row for each drum: a mark is a tone, and the two rows have them at the same places. Small text over the drums: `eigenvectors v: the shapes in which a drum moves`. Small text under the marks, in gold: `eigenvalues w: its tones, the same for both`

#### Scene 6, 1:05 to 1:13: the Mandelbrot set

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

#### Scene 7, 1:14 to 1:36: a snow crystal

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

- **1:14**, the first two lines: 25 square tiles, seen from close, each with the number 0.70. The one in the middle becomes white, 1.00. Small text: `water: how much is in each cell`
- **1:17**: the rows lean and the squares become hexagons, with the same numbers. Small text: `the same array, leaned: six neighbours`
- **1:19**: the other six lines are typed.
- **1:22**, the first step: white drops go from every cell of air to its six neighbours, and the numbers change. Small text: `air gives 0.058 to each neighbour`, and in gold, for a cell with a gold edge, `next to ice it stays: 0.70 + 3*0.058 = 0.875`
- **1:25**, three more steps. In the first of them the six cells around the middle pass 1.00 and turn white. Small text: `at 1.00 water is ice`
- **1:29**: the other steps go by faster and faster, and we go away from it. The numbers fade, and at 1:34 the whole snowflake is there.

The film does not show `around`, the sum of the six neighbours of every cell. It is six `roll`s.

#### Scene 8, 1:36 to 1:40: where narry runs

There is no code. The air around the snowflake flies together into four large tiles, narry's logo, and the snowflake floats on at the right. A few smaller ones fall at the sides. Each tile gets a word, in this order:

1. **Nim 2**, top left
2. **Nimony**, bottom left
3. **Python**, bottom right
4. **Browser**, top right, on the purple tile

#### Scene 9, 1:40 to 1:50: the name, and what to do now

The logo is on the left now, without its words, and the snowflake is still there. The snow at the bottom is at its highest. Beside the logo:

- **narry**
- Fun with arrays, everywhere
- `nimble install narry`
- `uv add narry`

At 1:43 the logo, the name and the two lines move up, and under them comes: or prompt your agent:

And in a box that starts where the logo starts, typed a letter at a time:

> Do something fun and scientific with Nim and narry (use nimib ;)
