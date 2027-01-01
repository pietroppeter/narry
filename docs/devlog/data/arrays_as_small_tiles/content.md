<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Arrays as small tiles, a film

```yaml
did:
  - {kind: added, part: posts, what: "A film of two minutes that shows with small tiles what lines of narry do"}
```

## Point

A technical film of two minutes, with sound, made for the announcement of narry (an array library for Nim, Nimony and Python) on the Nim forum. Lines of narry are typed on the left, and small tiles on the right do what they say.

## Facts

- The film is a Nim program, `tiles.nim`, that imports narry. narry computes what the code on the screen says: numbers, places, the ellipse, the picture, the tones, the Mandelbrot set, the crystal. It does not draw: the movement, the colours, the letters of the titles, the mountains and the falling snow are not narry's.
- Bloodshot, made by others, draws the pictures, mixes the sound and writes the video. nimshot, ours, is a small Nim wrapper for it, a proof of concept.
- Arrays: 24 numbers in one row become 4 rows of 6. A transpose changes the strides, not the memory.
- `b` ([2, 1]) and `c` ([2, 2]) are views of `a`, and `b` stretches over `c` when they are added. The sum is a new array, so 99 written through `b` is in `a` and not in the sum.
- Linear algebra: `matmul` moves the 72 points of a circle onto an ellipse. The eigenvalues are 0.53 and 1.87.
- Fourier: `rfft` of 256 samples has two values that are not zero, 128 and 64.
- Picture: the sum of the first `k` of 36 parts from `svd`.
- Drums: the square roots of the eigenvalues are the tones, the same for both drums.
- Snow: 81 by 81 cells start with 0.70 of water, and a cell with 1.0 or more is ice. A cell beside the first ice has 0.875 after one step and 1.03 after two. After 109 steps 841 cells are ice, and all the water, 4,593, is still there.
- Pietro dictated a few sentences and later asked for changes, scene by scene. Claude wrote the storyboard and the code, and corrected the film from still pictures. The prompt on the page was written afterwards.
- Later rounds added the titles, the sound of the drums, the snow crystal, the prompt at the end, the walk along the strides, broadcasting and the mountains. Earlier versions, of 79 and 110 seconds, are still online.

## Terms

- Strides: how far one step along each axis goes in the memory.
- View: an array that reads the memory of another one.
- Broadcasting: an axis of length 1 stretches to match the other array.
- Eigenvector: a direction that a matrix only stretches. Its eigenvalue says by how much.

## Not known

- How long the film took to make.

## Links

- `tiles.nim`, `snippets.nim`, `screen.md` (scene by scene), `prompt.md`, `make.sh`, beside this file
- [The film](https://pietroppeter.github.io/narry-media/telling_the_forum/videos/tiles-mountains.mp4)
- [Bloodshot](https://github.com/anomalyco/bloodshot), [nimshot](https://pietroppeter.github.io/claude-artifacts/nimshot/)
- [Telling the forum](https://pietroppeter.github.io/narry/devlog/telling-the-forum/)
