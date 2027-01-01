<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Why so many dimensions?

```yaml
did:
  - {kind: added, part: posts, what: "An array gets one axis for each way in which the thing it holds can vary"}
```

## Point

An array gets one axis for each way in which the thing it holds can vary. A grey picture has two axes, a colour picture three, a clip four, a batch of clips five; a sound has two, and the air of a room over time four. Choosing one step along an axis removes it and copies nothing. The arrays are those of a toy in Nim, because narry could not yet take a table out of a larger array on that day.

## Facts

- More of the same kind makes an axis longer: transparency takes the axis of the colours from 3 to 4. A new way to step makes a new axis.
- Shapes: the picture (10, 12, 3), 360 numbers; the clip (8, 10, 12, 3), 2,880; the batch (4, 8, 10, 12, 3), 11,520; the sound (16000, 2); the room (4, 3, 5, 8).
- One row of the clip, kept through time, is a picture in which the ladybird's walk is a slanted band.
- The order of axes is a convention: scikit-image keeps the colours last, PyTorch's layers for pictures expect them before the rows. Moving an axis copies nothing, so both can use the same numbers.
- One rule draws every array of the post except the sound and a single pixel: the last two axes are a grid, the axis before repeats it side by side, the one before that repeats the line of grids.
- Further axes go to colour, to time, or to a loudspeaker for each ear.
- In memory every array is one row of numbers, with one stride for each axis.
- The toy, extended from *Pictures of an array*, agrees with NumPy on 1138 of 1138 chains of one or two operations; 730 give views.
- Bytes wrap: for the pixel [215, 40, 35] NumPy adds the three `uint8` numbers to 34, while `sum` gives 290, because it moves to a wider type.

## What it taught narry

- The drawing rule was ready for the library, and has moved there.
- Users with more than two axes first need one step along an axis, moving an axis, and a sum or a mean along one.
- People ask next for axes with names; the Array API standard has none.

## Terms

- Axis: a direction in which an array can be stepped through.
- Sheet: the table of one colour of a picture.
- Alpha: a fourth number for a pixel, which says how much of the picture above is seen.

## Not known

- The room's numbers come from a toy rule, and were not compared with a real room.
- The sound was heard on a desktop, not on a phone; the drawings were looked at in one browser.

## Links

- `nd.nim`, `scenes.nim`, beside this file
- [Pictures of an array](https://pietroppeter.github.io/narry/devlog/pictures-of-an-array/)
- [Why arrays?](https://pietroppeter.github.io/narry/devlog/why-arrays/)
- [scikit-image's guide](https://scikit-image.org/docs/stable/user_guide/numpy_images.html)
