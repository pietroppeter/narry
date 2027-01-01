<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The look, iterated

```yaml
did:
  - {kind: added, part: site, what: "Tessere, the look of the site, chosen among four"}
```

## Point

The site of narry, an array library for Nim, started with a look called Abaco, made in one sitting. This post puts it beside three others, Telaio, Tessere and Millimetrata, so that Pietro can choose. On 24 December 2026 he chose Tessere, as it is (decision 0010).

## Facts

- A look is a name with its picture, six colours for the light mode and six for the dark, a few shapes and three typefaces. Every other colour of a page is mixed from the six by the browser.
- The roles of the colours are the same in every look. The primary marks the reference (the Array API standard and NumPy) and the step being built, the secondary marks narry, Nim and links, the warning is never text, the success says done. No look has a red primary, because Pietro read red as an error.
- Abaco (abacus) has cream paper and beads. Telaio (loom) has linen, a navy night and a woven thread. Tessere (the tiles of a mosaic) has near-white paper, square shapes and a purple primary. Millimetrata (graph paper) has a grid on the paper and a blue night.
- Each look is shown as small sample pages, drawn by the browser from its values. narry does not run in them.
- While the choice was open, buttons put any look, or a mix of the colours, shapes and typefaces of several, on the whole site, in the reader's browser only.
- Every text colour passes level AA of WCAG on its paper, in both modes: a contrast of at least 4.5. The page does not build if one is lower. The muted greys and some greens are under 7, level AAA.
- Text in a role's colour is 55 parts of that colour and 45 of the ink, mixed in Oklab.
- The agent that made the looks would have chosen Tessere's colours (its primary is the furthest from its warning), the shapes of Abaco or Tessere, Telaio's text face and Abaco's code face.
- All typefaces are free to ship (SIL Open Font License), and their files are in the repository.

## Terms

- Paper and ink: the background and the text colour.
- Rule: the line between two parts of a page. Wordmark: the name with its small drawing.
- WCAG: the Web Content Accessibility Guidelines, which also say how much contrast a text needs.
- Oklab: a colour space in which a mix of two colours looks halfway between them.

## Not known

- The contrast of most colours of code was not measured, nor how the looks read for people who see colours differently.
- The history of looms, dyes and mosaics was not read.

## Links

- [A stage for an array](https://pietroppeter.github.io/narry/devlog/a-stage-for-an-array/), where Abaco is described
- [Decision 0010](https://pietroppeter.github.io/narry/decisions/#0010-the-look-is-tessere)
- `looks.json` and `contrast.nim` in this folder, `docs/theme.nim`
