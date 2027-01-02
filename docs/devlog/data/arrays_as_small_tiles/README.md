# The film of the tiles

The film itself is in [narry-media](https://github.com/pietroppeter/narry-media/tree/main/telling_the_forum/videos).

`tiles-mountains.mp4` (119 s) and `tiles-mountains.jpg`: made with [Bloodshot](https://github.com/anomalyco/bloodshot) through nimshot, from `tiles.nim`. `tiles-snow.mp4` (110 s) is the film before the new opening, the strides, broadcasting and the mountains, and `tiles.mp4` the one before the titles, the sound of the drums, the snow crystal and the prompt at the end.
`screen.md` says what the film shows, scene by scene, and `prompt.md` is a prompt for a film like it.

`nimshot.nim` and `nimfilm.blood` come from [the first version of nimshot](https://pietroppeter.github.io/claude-artifacts/nimshot/) (two calls renamed for the Bloodshot of that day). nimshot has [a repository of its own](https://github.com/pietroppeter/nimshot) now.
`preview.nim` and `preview.py` draw stills and short clips without Bloodshot, on any machine.

`make.sh` says what it needs. Bloodshot was at commit c39a375, Nim at 2.4.2, on a Mac with an M3 Pro.
Bloodshot wants clang 16 or later and the macOS 15 SDK; its `src/package.blood` needs `"nimfilm"` among the `libs` of macOS.

On this Mac the macOS SDK is 14.4, so six files of Bloodshot's `src/mac` got `#import "sdk15.h"` after their imports (canvas_mesh, field_history,
metal_archive, pathtrace_pipeline, pathtrace_texture, shader_custom_cache), and clang 21 from conda-forge was the `BLOOD_CC`: clang 19 and 20 crash on one file.
