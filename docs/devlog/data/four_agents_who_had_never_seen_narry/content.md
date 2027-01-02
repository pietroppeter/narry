<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Four agents who had never seen narry

```yaml
did:
  - {kind: added, part: beyond, what: "An array is saved as a picture, a pixel for each number: savePicture and picture, in narry/picture"}
  - {kind: added, part: functions, what: "meshgrid(x, y) and meshgrid(x, y, z) compile, beside the list"}
  - {kind: added, part: entry, what: "The installed package has a README, and narry.nim starts with links to the guides"}
  - {kind: found, part: guide, what: "Four new agents looked for documentation in the installed package, and none opened the site"}
```

## Point

On 1 January 2027 we gave two prompts to four AI agents that knew nothing of narry, an array library for Nim. All four made a working page. What got in their way became three changes, for version 0.3.2.

## Facts

- Two agents for each prompt: "Do something fun and scientific with Nim and narry (use nimib ;)", which ends the film about narry, and "Go wild with Nim and narry, and tell the story with nimib".
- Each was a new session of Claude Code with Claude Opus 5.5, in an empty folder, without memory or our instructions. They took 7 to 16 minutes.
- Three of the four pages are about the coats of animals. Two pages are online, unchanged: one grows six patterns and measures the distance between spots, the other makes an island from noise.
- **Pictures.** `draw` explains an array with large tiles. For a pixel for each number narry had nothing, so three agents wrote a PNG writer and one a BMP writer. Now `savePicture("coat.png", a)` writes a PNG, and `picture(a)` gives its bytes without a file.
- A table takes a list of colours, viridis by default (at most 7 of 255 from matplotlib's). A third axis of length 3 is red, green and blue. In a table, a NaN is transparent.
- The module needs no other package. Its compressor is about 100 lines, and its files were larger than Pillow's: 9% on one smooth pattern, 62% on one smooth picture in red, green and blue.
- `import narry` does not bring the module. The bytes are the same on Nim and on Nimony.
- narry's site uses it, in the block `nbPicture`. Older posts keep their own code.
- **meshgrid.** One agent typed `meshgrid(x, y)`, as in NumPy, and it did not compile, because narry accepted only a list. Both work now. `broadcastArrays` and `broadcastShapes` still take only a list.
- **README.** nimble installs only `src/`, and the README was outside it. All four agents looked for it. Two then read the README and the skill on GitHub, and two learned narry from its source alone. Now `src/` has a copy, and CI fails if it differs.
- Not changed: a number taken out of an array is still an array, so an `if` needs `toBool`. There is no `unravelIndex`. The agents wrote much HTML by hand, which concerns nimib.

## Terms

- nimib: the tool that turns a Nim program into a web page.
- nimble: Nim's package manager.
- Nimony: the new Nim compiler.
- viridis: a list of colours that get lighter at an even pace.

## Not known

- Whether an agent would now find `savePicture` and read the README: the prompts were not run again.
- Why three agents chose the same subject.

## Links

- `runs.json`, beside this file
- [Leopards and zebras from two equations](https://pietroppeter.github.io/narry-media/fresh_agents/leopards-and-zebras.html)
- [An island made of numbers](https://pietroppeter.github.io/narry-media/fresh_agents/an-island-made-of-numbers.html)
- [The film](https://pietroppeter.github.io/narry/devlog/arrays-as-small-tiles/)
- [Decisions 0029, 0051 and 0149](https://pietroppeter.github.io/narry/decisions/)
