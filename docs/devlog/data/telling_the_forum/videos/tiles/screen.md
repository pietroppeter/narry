On the left there is code, typed a letter at a time: the line at work is bright, and the ones before it are dimmed. On the right, small tiles do what it says. A line of small text is under them, or over them.

#### Scene 1, 0:00 to 0:21: one array of 24 numbers

The code grows line by line and stays on the screen until the end of the scene. All of it, when it is done:

```nim
import narry
let a = arange(24).reshape([4, 6])
a.T
let x = a[0 .. 1, 0 .. 1]
let y = a[0 .. 1, 2 .. 3]
let c = x + y
x[0, 0] = 99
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
let x = a[0 .. 1, 0 .. 1]
let y = a[0 .. 1, 2 .. 3]
```

On the right: the tiles go back to 4 rows of 6. The square in the top left corner becomes gold, and the square beside it purple. The same numbers get the same colours in the memory. Small text, now over the array: `x and y: shape [2, 2]  strides [6, 1]`

**0:12**

```nim
let c = x + y
```

On the right: copies of the two squares come down under the array, and their sum appears beside them, in white: 0, 1, 6, 7 plus 2, 3, 8, 9 is 2, 4, 14, 16. The letters x, y and c are under the three squares. Then a copy of the sum goes to a short row of its own, `memory of c`, over the long one. Small text: `c is a new array, with a memory of its own`

**0:17**

```nim
x[0, 0] = 99
```

On the right: the first tile of `x` becomes 99, and at the same moment so do the first tile of `a` and the first of its memory. `y` goes away. `c` and its memory stay as they were. Small text: `x is a view: a has the 99 too, and c does not`

#### Scene 2, 0:21 to 0:31: a matrix stretches a circle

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

```nim
let t = arange(256) / 256
let s = sin(2*pi * 2*t) +
        0.5*sin(2*pi * 12*t)
let f = rfft(s)
irfft(where(abs(f) > 100, f, 0))
```

On the right: a slow sine is drawn as one blue line, and the second half of `s` adds ripples to it. With `rfft` a tall gold tower and a short purple one come up under the line. With `irfft` the short tower falls, and the line is the slow sine again. There is no small text.

#### Scene 4, 0:44 to 0:53: a picture from its strongest parts

```nim
let (u, s, vt) =
  svd(picture, fullMatrices = false)
for k in [1, 2, 3, 5, 8, 14, 36]:
  let p = u[_, 0 ..< k] * s[0 ..< k]
  matmul(p, vt[0 ..< k, _])
```

On the right: a picture of 36 by 48 small tiles, from dark over blue to white. At first it is a blur, and with every `k` it gets sharper, until it is a bay with a sun, a lighthouse and hills. Small text: `1 part of 36`, then 2, 3, 5, 8 and 14 parts, and at the end `all 36 parts`

#### Scene 5, 0:53 to 1:02: two drums

```nim
let (i, j) = (drum.i, drum.j)
let far = abs(i[_, newaxis] - i) +
          abs(j[_, newaxis] - j)
let (w, v) = eigh(4.0*(far == 0) -
                  1.0*(far == 1))
```

On the right: two drums beside each other, of different shapes, each made of small grey tiles. They move in three ways, purple up and blue down. Under them there are two rows of gold marks, one row for each drum: a mark is a tone, and the two rows have them at the same places. Small text over the drums: `eigenvectors v: the shapes in which a drum moves`. Small text under the marks, in gold: `eigenvalues w: its tones, the same for both`

#### Scene 6, 1:02 to 1:11: the Mandelbrot set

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

#### Scene 7, 1:11 to 1:15: where narry runs

There is no code. In the middle of the screen, the small tiles fly together into four large ones, narry's logo. Each gets a word, in this order:

1. **Nim 2**, top left
2. **Nimony**, bottom left
3. **Python**, bottom right
4. **Browser**, top right, on the purple tile

#### Scene 8, 1:15 to 1:19: the name

The logo is on the left now, without its words. On the right:

- **narry**
- Fun with arrays, everywhere
- `nimble install narry`
- `uv add narry`
