<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# What is a shader?

```yaml
did:
  - {kind: added, part: posts, what: "The same picture drawn by narry and by a shader, and what differs in the order of the work"}
```

## Point

A shader is a small function that is told where one pixel is and answers its colour. The GPU calls it for many pixels at once. The same formula, `sin(9.0 * x)`, draws the same picture in narry and in a shader. What differs is the order of the work.

## Facts

- In narry `x` is a row and `y` a column; in a shader each is one number.
- An array finishes one operation for every pixel, then starts the next. A shader finishes one pixel.
- One picture of five waves, 360 by 240, on one core, milliseconds, less is better: with C narry 4.7 and a plain loop 6.8; in JavaScript narry 19.8 and the loop 11.7.
- The shader works out `cos(angle)` for every pixel, narry once for each wave. narry goes through a whole picture in memory for most steps of the formula.
- The place of a pixel is its middle, so narry's row starts from `arange(columns) + 0.5`.
- On an iPhone the largest difference between the two pictures was 0.0000021, on numbers from -1 to 1, and 6 of 86,400 pixels got another shade. The GPU worked out the numbers of a picture in 0.037 ms, as a kernel, and narry in JavaScript in 3.6 ms. Compiling took 20 ms.
- On SwiftShader, a stand-in for a GPU, the largest difference was 0.0012927. The waves go beyond π, where WGSL promises nothing.
- WGSL lets a cosine be wrong by almost 0.0005 between -π and π. So narry has its own functions for the GPU.
- A shader remembers nothing: each picture is made from its time alone. A number that changes goes in as a number, not in the shader's text, or each value is another program to compile.
- A kernel is the same function called once for each item of an array. It may write anywhere in its arrays, so one call can move numbers about, as a sort does.
- History: Cook's *Shade Trees* (1984), the language of Hanrahan and Lawson (1990), programs on a graphics card with the GeForce 3 (2001), Brook (2004), CUDA with the GeForce 8.

## Terms

- WGSL: the language in which a web page talks to a GPU.
- Vertex shader: called for each corner of a triangle, answers where it is on the screen.
- Fragment shader: called for each pixel inside the triangle, answers its colour.
- Kernel, or compute shader: a program that a GPU runs for arrays.

## Not known

- No computer with its own GPU had run the page; an iPhone had.
- Of the papers by Cook, by Hanrahan and Lawson, and on Brook, only the abstracts were read.

## Links

- `waves.nim`, `waves.wgsl`, `shader.wgsl`, `kernel.wgsl`, `measured.txt`, `browser.txt`, `iphone.txt`, here
- [WGSL](https://www.w3.org/TR/WGSL/)
- [A GPU for narry](https://pietroppeter.github.io/narry/devlog/a-gpu-for-narry/), [A right answer in float32](https://pietroppeter.github.io/narry/devlog/a-right-answer-in-float32/)
