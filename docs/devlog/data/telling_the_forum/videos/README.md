# The two films of the announcement

The films themselves are in [narry-media](https://github.com/pietroppeter/narry-media/tree/main/telling_the_forum/videos).

- `tiles-mountains.mp4` (119 s) and `tiles-mountains.jpg`: made with [Bloodshot](https://github.com/anomalyco/bloodshot) through nimshot, from `tiles/tiles.nim`. `tiles-snow.mp4` (110 s) is the film before the new opening, the strides, broadcasting and the mountains, and `tiles.mp4` the one before the titles, the sound of the drums, the snow crystal and the prompt at the end.
- `clay-mountains.mp4` (31 s) and `clay-mountains.jpg`: made with [claymation](https://github.com/fournarin/claymation) through plastilina, from `clay/scenes/`. `clay.mp4` is the film before the grid, the Zs, the new scarf and firs, and the backgrounds.
- `sections.md`: the two sections of the post; `tiles/screen.md` and `clay/screen.md`: what each film shows, scene by scene.

`nimshot.nim` and `nimfilm.blood` come from [nimshot](https://pietroppeter.github.io/claude-artifacts/nimshot/) (two calls renamed for today's
Bloodshot), `plastilina.nim`, `palette.nim` and the first instruments of `instruments.nim` from [narry, in clay](https://pietroppeter.github.io/claude-artifacts/narry-in-clay/),
`clay/life.nim` from the side quest *Game of Life on an array*.

Each folder has a `make.sh`, which says what it needs. Bloodshot was at commit c39a375, claymation at e0e7413, Nim at 2.4.2, on a Mac with an M3 Pro.
Bloodshot wants clang 16 or later and the macOS 15 SDK; its `src/package.blood` needs `"nimfilm"` among the `libs` of macOS.

On this Mac the macOS SDK is 14.4, so six files of Bloodshot's `src/mac` got `#import "sdk15.h"` after their imports (canvas_mesh, field_history,
metal_archive, pathtrace_pipeline, pathtrace_texture, shader_custom_cache), and clang 21 from conda-forge was the `BLOOD_CC`: clang 19 and 20 crash on one file.
