<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The Game of Life on a GPU

```yaml
did:
  - {kind: added, part: posts, what: "The Game of Life as one small function on a GPU, on boards of a million cells"}
```

## Point

On a GPU the game is one small function, called for every cell at once. It needs two boards: one is read, the other written. The GPU lets a page play boards that were too large to move. A processor can do the same, more slowly.

## Facts

- With one board, a cell counts neighbours that are already new. With two, they change places after each generation.
- narry's shortest way adds three neighbours in a row, then three of those sums in a column: four additions, not eight.
- On GitHub's Mac, C, 1,024 by 1,024 cells, nanoseconds a cell, less is better: sums of three 0.41 on the processor and 0.91 on the GPU; a plain loop 1.70, a tuned one 0.13.
- With 32 cells in a number: 0.34 on the processor, 0.31 on the GPU.
- In Chrome, a generation of that board takes 0.35 ms with the kernel, written by hand without narry, and 32 with a loop in JavaScript. At 60 generations a second the kernel plays 4,096 by 4,096 cells (the largest tried), with 32 cells in a number 16,384 by 16,384 (the largest tried in the figure), the loop 512 by 512. A board of 32,768 by 32,768 took 12.9 ms.
- No request for neighbours in narry: about three times as fast, for this one game.
- Gliders make a clock, bits and a *nor* gate, and every other gate can be made of *nor*.
- One step of Rendell's Turing machine (11,040 generations), in seconds, less is better: kernel in a page 1.1, tuned loop on one core 2.2, narry 6.3 on the GPU and 18 on the processor. Golly's HashLife took 0.32 on another machine, and 0.50 for a hundred steps.
- HashLife (Gosper, 1984) remembers what becomes of each square it has met, so it is far better where patterns repeat.
- In a page narry on the GPU, with a cell in a number, takes 41 ms for a generation of 1,024 by 1,024 cells, and about 1 with C. In a page each new array needs new memory until the program pauses. With a cell in a number, a pause after each generation is about three times faster than after 20; with 32 it is slower, because the pauses save no memory there.

## Terms

- Kernel: a program that a GPU runs for each item of an array.
- *nor*: 1 only when neither bit is.

## Not known

- Where the rest of the time of arrays in a page goes.
- A phone, Safari and Firefox were not tried. Times come from one run on a shared Mac.

## Links

- `life.wgsl`, `bits.wgsl`, `ways.nim`, `gates.nim`, `mac.txt`, `turing_mac.txt`, `golly.txt`, here
- *Game of Life on an array*
- [Rendell's paper](https://www.cs.unibo.it/~babaoglu/courses/cas00-01/papers/Cellular_Automata/Turing-Machine-Life.pdf), [Loizeau's computer](https://github.com/nicolasloizeau/gol-computer), [Lisp in Life](https://github.com/woodrush/lisp-in-life)
- [Gosper's paper](https://gwern.net/doc/cs/cellular-automaton/1984-gosper.pdf)
