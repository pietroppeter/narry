## The code of the film, as it is on the screen.
import narry
from two_drums_that_sound_the_same/pairs import sevens
from a_picture_in_few_numbers/pictures import bay
block arrays:
  let a = arange(24).reshape([4, 6])
  let b = a[0 .. 1, 0 .. 0]
  let c = a[0 .. 1, 4 .. 5]
  let d = b + c
  b[0, 0] = 99
  echo a
  echo d, " shares memory with a: ", sharesMemory(a, d), ", and b does: ", sharesMemory(a, b)
block ellipse:
  let t = 2*pi * arange(72) / 72
  let circle = stack([cos(t), sin(t)],
                     axis = 1)
  let m = asarray([[1.5, 0.6],
                   [0.6, 0.9]])
  echo matmul(circle, m).shape
  let (w, v) = eigh(m)
  echo w, v
block fourier:
  let t = arange(256) / 256
  let y = sin(2*pi * 2*t) + 0.5*sin(2*pi * 12*t)
  let yf = rfft(y)
  echo yf.shape, " ", round(abs(yf))
  let clean = irfft(where(abs(yf) > 100, yf, 0))
  echo max(abs(clean - sin(2*pi * 2*t)))

block mandelbrot:
  let x = linspace(-2.2, 1.0, 56)
  let y = linspace(1.14, -1.14, 40).reshape([40, 1])
  var zr = asarray(0.0)
  var zi = asarray(0.0)
  var stayed = asarray(0)
  for turn in 1 .. 24:
    (zr, zi) = (zr*zr - zi*zi + x, 2.0*zr*zi + y)
    stayed = stayed + (zr*zr + zi*zi <= 4.0)
  echo stayed.shape, " ", sum(stayed == 24)
block parts:
  let picture = bay()[0 .. _ | 2, 0 .. _ | 2]
  let (u, s, vt) =
    svd(picture, fullMatrices = false)
  for k in [1, 2, 3, 5, 8, 14, 36]:
    let p = u[_, 0 ..< k] * s[0 ..< k]
    echo k, " parts, the farthest pixel is off by ", max(abs(matmul(p, vt[0 ..< k, _]) - picture))

block drums:
  for which in 0 .. 1:
    let drum = sevens(which, 8)
    let (i, j) = (drum.i, drum.j)
    let dist = abs(i[_, newaxis] - i) +
               abs(j[_, newaxis] - j)
    let (w, v) = eigh(4.0*(dist == 0) -
                      1.0*(dist == 1))
    echo v.shape, " ", round(w[0 ..< 6] * 1e6) / 1e6


proc around(x: Array): Array =
  ## The sum of the six neighbours. The film does not show it.
  result = zeros(shape(x))
  for (i, j) in [(0, 1), (0, -1), (1, 0), (-1, 0), (1, -1), (-1, 1)]:
    result = result + roll(roll(x, i, 0), j, 1)

block snow:
  var water = full([81, 81], 0.70)
  water[40, 40] = 1.0
  for step in 1 .. 109:
    let ice = water >= 1.0
    let edge = ice or around(ice) > 0
    let air = where(edge, 0.0, water)
    water = where(edge, water, 0.0) +
      air/2 + around(air)/12
    if step in [1, 2]: echo "step ", step, ": ", water[40, 41]
  echo "cells of ice: ", sum(water >= 1.0), ", all the water: ", sum(water), " of ", 0.7 * 81 * 81 + 0.3
