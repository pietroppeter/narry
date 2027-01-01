<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# One slider for every figure

```yaml
did:
  - {kind: added, part: site, what: "The page The look, which shows the blocks and the controls at work"}
  - {kind: added, part: posts, what: "Every figure takes its sliders and buttons from one file"}
```

## Point

Almost every page of narry's site with an interactive figure had drawn its own sliders and buttons. Since 28 December 2026 they take these from one Nim file, `docs/figures/controls.nim`, and a page kept up to date, *The look*, shows the pieces of the site, or says where to see them. The controls are the project's own HTML, and do not use narry's arrays.

## Facts

- Before: 44 pages with 79 figures, 30 sliders and 409 buttons. Sliders came in five layouts. Choosing looked the same as doing.
- Files that declare a browser call, before and after (after the step the shared file is counted too, in the first four): read an attribute 17 and 4, find the element around 11 and 1, read a slider 12 and 3, move a slider 11 and 7, copy a text 10 and 10, the clock 39 and 39.
- A slider's buttons now hang from it by a line, each at its value.
- `laidOut` places the names: each must stay on its line and off its neighbours; otherwise it goes down a row. It estimates a name's width from its letters. It tries every way, up to four rows, and takes the fewest rows, then the most names in the upper ones. A slider with no room stops the program.
- Three kinds of button: a tray for choosing one of several, a tile for a part that is there or not, a plain button that starts something. If the name still describes what is shown after a press, it is a choice.
- The controls are HTML made by a function. One listener moves the slider and sends the same `input` event as a finger, so a figure listens only to its slider.
- *The look* reads the colours from their file, counts the pages that use each piece, and does not build when it neither shows a block nor says where to see it.
- Checked by a program in Chromium at a phone's width: 46 pages (the 44, *The look* and this post), 27 small buttons, 14 − and +, 141 choices, 22 tiles, nothing wrong.
- New rule in `AGENTS.md`: figures take their controls from the shared file. The library did not change.

## Terms

- The look: the design of the site, with six named colours; the others are mixed from them.
- Paper: the colour of a page's background.
- Thumb: the part of a slider that a finger drags.

## Not known

- Not tried in Safari, nor with a real finger.

## Links

- The page *The look*; the posts *Rays through a glass ball*, *The build-up, replayed*, *Watch a line learn to separate points*, *A sound as a picture*, *A map of Julia sets*, *The look, iterated*.
