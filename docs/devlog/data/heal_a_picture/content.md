<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Healing a picture

```yaml
did:
  - {kind: found, part: posts, what: "A missing pixel filled with the mean of its neighbours brings back what changes slowly, and blurs edges"}
```

## Point

A missing pixel can be filled with the mean of its neighbours, again and again. With nine pixels in ten lost, most of a drawn picture comes back, blurred. A mean restores what changes slowly, not edges or stripes.

## Facts

- The picture is a drawing by narry, 72 rows by 96 columns, so the truth is known. A missing pixel is a NaN.
- Closing: each missing pixel with a neighbour that is there takes the mean of those that are there, until none is missing. Settling: every pixel that was missing takes the mean of its four neighbours, again and again.
- Settling ends at the one solution of a system of linear equations, one for each missing pixel. NumPy's `linalg.solve` gives the same within 1e-10, on 28 pixels.
- Mean distance from the truth, in greys of 256, less is better (average grey, closed, settled): sky 18.8, 3.4, 0.2; sun 68.3, 15.8, 23.9; lighthouse 80.8, 94.7, 86.3; nine in ten lost 35.2, 17.1, 18.5.
- Settling is far better in the sky. At the edge of the sun and with pixels lost at random closing is closer, because settling blends the greys. In the lighthouse an average grey is the least wrong.
- A square hole 5, 10, 20, 40 and 80 pixels wide needs 36, 123, 453, 1,731 and 6,763 turns to come within a hundredth: about four times as many when the width doubles. One turn multiplies the slowest error by cos(π / (n + 1)).
- When no pixel moves by more than half a grey in a turn, the hole 20 wide is still 44 greys off.
- One settling turn, nanoseconds for each missing pixel, less is better (1000 by 1000 pixels, 31,417 missing): only the hole 45 on C, 646 in a browser, 21 in NumPy; the whole picture 286, 2,979 and 396; plain loops 3.4 on C and 18 in a browser.
- A read at pairs of positions (`pointsAt`) costs 6.5 ns on C, `take` at one list 2.2.
- `exp(-x ^ 2)` is `exp((-x) ^ 2)` in Nim. It made a flat sky without an error. Pietro decided on 25 December 2026 that narry does not refuse it.
- Oliveira and others published the settling in 2001, with eight neighbours. Telea's way (OpenCV) also carries slopes into the hole; scikit-image has `inpaint_biharmonic`.

## Terms

- Turn: one step in which missing pixels take the mean of their neighbours, all at once.
- Harmonic: a surface where each point is the mean of those around it, as a soap film.

## Not known

- Why a read at pairs costs three or four times a `take`.
- How a real photograph heals: only one drawing was tried.

## Links

- `heal.nim`, `plain.nim`, `check.nim`, `widths.nim`, `measured.json`, here
- [Fast Digital Image Inpainting](https://www3.cs.stonybrook.edu/~richard/docs/inpainting.pdf)
- [Telea's paper](https://webspace.science.uu.nl/~telea001/uploads/PAPERS/JGT04/paper.pdf)
- Decisions 0046 and 0048
