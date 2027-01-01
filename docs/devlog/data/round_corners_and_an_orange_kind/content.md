<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Round corners, and orange for the look

```yaml
did:
  - {kind: added, part: site, what: "Corners in two sizes, and a kind for work on how the pages look"}
```

## Point

Four changes to the site of narry on 1 January 2027. Small tiles have the corners of the tiles in the logo, and cards have corners of 6 pixels. Every tile of an open phase on the roadmap has a row. Work on how the pages look is a kind of its own, `look`, in orange. Work on tools is lime: it was green, then teal for an afternoon. The library is unchanged.

## Facts

- Small tiles were rounded in three ways: 0 for the squares of the roadmap, 18% of the side for most of the others, 13% (1.6 of 12) for the logo. They now have the logo's 13%, `--dot` in `docs/theme.nim`.
- Cards (notes, code, figures, buttons) had corners of 2 pixels, which looked sharp. They now have 6 (`--sheet`).
- Five finished steps of the roadmap had made a page and no post, so they had no row, and their tiles stayed at the top of an open phase. They now name their `page` in `roadmap.json`. A finished step with neither stops the build.
- For `look`, orange, teal, indigo and red were tried in squares of 13 pixels. Distance to the nearest kind, in OKLab (0 is the same colour, 1 is black to white, larger is better), light page then dark page: orange 0.12 and 0.14, teal 0.11 and 0.07, indigo 0.16 and 0.13, red 0.17 and 0.14. Teal was too close to the green of tooling. By eye, indigo looked like research or build, red like a failure.
- Three posts changed number, and kept their address: tool.3 is look.1, tool.18 is look.2, tool.20 is look.3.
- Pietro suggested teal for `tooling`, because green also marks what is done or right. For eyes that lack the cones for green, the nearest kind on a dark page was at 0.01 with green and at 0.07 with teal. For other eyes, on a dark page, it was at 0.13 with green and at 0.11 with teal. Online, Pietro found teal too easy to confuse with the blue of research, and chose lime, between gold and green, after seeing green, lime, indigo and brown on the whole roadmap (decision 0148). Lime is no better than green for eyes that lack those cones: 0.03 and 0.02.

## Terms

- Kind: what sort of work a post or a step is, such as research or performance. Each has a colour.
- OKLab: colours as three numbers, where equal distances look about equally large.

## Not known

- How the new corners look in Safari and on a real phone: not tried.
- The paper behind the colours without the cones for green was not read. Its numbers come from the Python library colour.

## Links

- [The look, section Corners](https://pietroppeter.github.io/narry/look/#corners)
- [Decision 0144](https://pietroppeter.github.io/narry/decisions/#0144-the-look-is-a-kind-of-work-in-orange)
- [OKLab, by Björn Ottosson](https://bottosson.github.io/posts/oklab/)
