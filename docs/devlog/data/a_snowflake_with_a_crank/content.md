<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Growing a snowflake on a Playdate

```yaml
did:
  - {kind: added, part: posts, what: "A snow crystal that grows as a crank turns, in the page and on a Playdate"}
  - {kind: found, part: cpu, what: "On the small console array formulas were too slow, and one loop written by hand took 8.2 ms a step in place of 120"}
```

## Point

A snow crystal grows as the reader turns a crank, in the page and on a Playdate, a small game console. The model is a few formulas on narry's arrays, and the crystal is NumPy's to the last bit. On the console the formulas were too slow, so there each step is now one loop written by hand.

## Facts

- Model: Clifford Reiter, 2005. Six-sided tiles hold water; a tile with 1 or more is ice. Ice and the tiles that touch it keep their water and get a little more; all other water spreads to the six neighbours.
- A name is the seed of the random numbers that draw the weather. They are NumPy's, so a name gives the same crystal everywhere.
- The console's processor computes with `float32` and imitates `float64`. On an emulated processor a step is 3.8 million instructions in `float32`, 22.1 million in `float64` (gcc 13).
- For six names, NumPy's crystals in the two dtypes have the same steps and the same tiles of ice. The sum of the water differs by less than two parts in a million.
- A step on a real Playdate (less is better): 402 ms at first, 120 ms with the sums repaired and half the walks over the memory, 8.2 ms with one loop. Painting takes 5 ms more.
- Why 402 ms: narry wrote a `float32` sum as a `float64` sum, rounded. gcc 9 kept that detour, on a processor without `float64`. narry now writes the sum as `float32`.
- Why 120 ms: some twenty walks over arrays that do not fit in the processor's cache, and the memory is slow. The loop walks once, with three rows at a time in fast memory, and gives the same bits.
- In the game, narry still draws the weather and lays out the first grid. The formulas are also the check of the loop, and found a mistake in its first version.
- playdate-nim turns on Nim's checks for infinities and NaNs in the Simulator. narry makes an infinity (1 divided by a zero, to learn the zero's sign), so the game turns them off.

## Terms

- Tile: one cell of the grid, one item of the arrays.
- Weather: how much water the air holds and how much the ice and the tiles that touch it get in a step, twelve values each.
- Walk: one pass over all the tiles in memory.

## Not known

- Whether a program made by Nimony can be built for a Playdate (Nimony is the new Nim compiler).
- Whether a backend that turns formulas into one walk by itself would work there: two ways are named, neither tried.

## Links

- `crystal.nim`, `screen.nim`, `on_the_console.json`, `expected.nim`, beside this file
- [The game's repository](https://github.com/pietroppeter/playdate-snowflake)
- [How small can narry get?](https://pietroppeter.github.io/narry/devlog/how-small-can-narry-get/)
- [Reiter's paper](https://webbox.lafayette.edu/~reiterc/mvp/sfn/index.html)
