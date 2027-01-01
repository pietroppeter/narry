<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A map of Julia sets, and how deep it goes

```yaml
did:
  - {kind: added, part: posts, what: "A map of Julia sets to explore, and a zoom that goes on after the digits of float32 end"}
  - {kind: open, part: gpu, what: "A long loop that stops early cannot be one kernel of narry"}
```

## Point

Every point of the plane has a Julia set, and the Mandelbrot set is the map of which are in one piece. A zoom ends when the numbers run out of digits, but following one point with many digits and all others as small distances from it lets `float32` go far deeper.

## Facts

- Both sets are one rule, `z = z * z + c`: the Mandelbrot set begins at `z = 0` and tries every `c`, a Julia set keeps one `c` and tries every beginning `z`.
- If the path from 0 stays, the Julia set is in one piece; if it runs away, it is dust.
- In narry a wall of 266 Julia sets is one array with four axes, made by broadcasting.
- Around a point whose path from 0 ends in a cycle that 0 is not in, the map and the Julia set look more and more alike the closer you look (Tan Lei, 1990), but for a turn and a stretch.
- On a picture of 780 pixels, `float32` ends about 67,000 times closer than the whole map, `float64` about 3.6 × 10¹³ times.
- With the path `Z` of the middle known, a pixel's distance `d` from it goes to `(2Z + d)d + c`. When the pixel is nearer to 0 than to the path, it goes on beside the path from its beginning (Zhuoran's remedy).
- *The deepest* is 1.6 × 10⁻²⁶ wide, 1.9 × 10²⁶ times closer than the map. The explorer stops at 10⁻³².
- The explorer is not drawn with narry, which cannot put a long loop that stops early in one kernel. It computes on the GPU with a kernel written by hand, in `float32`, or on the processor, more coarsely, where a browser has no WebGPU.
- Checked against all the digits: 979 of 980 points have the same turns, on Nim to C, JavaScript and Nimony. The wrong one is next to an edge. Arrays and loops agree on all 800 points.
- The kernel against the `float64` loops: the same turns for 74% to 99% of the points, depending on the place. Those that differ are close to the edge.
- `path[at]`, an array of positions between the brackets, worked at once on the three targets.

## Terms

- Path: the places `z` goes through.
- Dust: endless points, no two of them joined.
- Turn: one application of the rule.
- Kernel: a small program that the GPU runs once for each pixel.

## Not known

- Not tried on an iPhone, in Safari, or on a real GPU, so there is no speed.
- Tan Lei's paper was not read; the theorem is told after Wikipedia and Mandala's guide.

## Links

- `digits.nim`, `deep.nim`, `deep.wgsl`, `arrays.nim`, `check.nim`, `targets.txt`, `shader.txt`, here
- [Deep zoom theory and practice](https://mathr.co.uk/blog/2021-05-14_deep_zoom_theory_and_practice.html) and [again](https://mathr.co.uk/blog/2022-02-21_deep_zoom_theory_and_practice_again.html)
- [Mandala's field guide](https://mandalart.net/learn/deep-zoom/)
- [The Mandelbrot set without a loop](https://pietroppeter.github.io/narry/devlog/a-mandelbrot-set-broadcast/)
