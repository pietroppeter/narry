<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A standard way to draw an array

```yaml
did:
  - {kind: added, part: beyond, what: "draw and drawText show an array as a picture or as text, with its memory when asked"}
```

## Point

`import narry/draw` gives `draw(a)`, an array as SVG text, and `drawText(a)`, plain text for a terminal. The drawing came out of a post and is now part of the library, and three older posts draw with it. True of 24 December 2026.

## Facts

- By default a drawing is for looking at data: a header (shape, dtype, backend), arrows for the last two axes, and a tile for each number, shaded by its value.
- The rest is asked for: `memory = true` (the memory in one row, an arc for each stride, strides and start in words), `notes = true`, `mark` (with `itemsReadBy(a, view)`). The first version always drew the memory, until Pietro's review.
- Any number of axes: the last two are a grid, the one before repeats it side by side, the one before that repeats the line of grids. Of earlier axes only the first step is drawn.
- Large arrays are drawn as their head and tail. `edge` sets how many steps at each end, `keep` names steps in between (`headAndTail` writes the list). By default at most 4,096 tiles, and 48 items of memory.
- Axes can have names; `look = lkColour` paints one tile from red, green and blue.
- The same module runs on Nim 2, Nimony and JavaScript: one SVG has 6,658 characters on all three. It writes its own digits for floats, because the three print floats differently.
- A small program grows by about 60 KB on C and 108 KB of JavaScript when it draws. Nearly all of that is the drawing code. Without the import it carries nothing.
- A drawing works on a `Strided`: memory as one row, shape, strides, offset. A toy array can fill one by hand; a backend without views is drawn without its memory.
- One new function in the core: `memory(a)`, a copy of all the numbers an array reads from, also those a view steps over. A backend with views must have it.
- Colours: by default the SVG carries its own, for light and dark. A site uses `style = false` and `drawCss()`, and sets CSS variables.
- Decision 0028, accepted by Pietro: a module of narry that `import narry` leaves out.

## Terms

- Stride: how far a step along an axis goes in memory, in items.
- Ghost: a tile in dashes, an item read again through a stride of 0.
- View: an array that reads another one's memory.

## Not known

- How SVG readers that are not browsers show a drawing: without CSS variables, tiles should be black.
- Screen readers were not tried. Drawing time was not measured. Complex numbers could not be drawn yet.

## Links

- `sizes.sh`, `sizes.json`, `app.nim`, beside this file
- [Pictures of an array](https://pietroppeter.github.io/narry/devlog/pictures-of-an-array/), [Why so many dimensions?](https://pietroppeter.github.io/narry/devlog/why-many-dimensions/)
- [Decisions](https://pietroppeter.github.io/narry/decisions/)
