<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A rainbow from one drop

```yaml
did:
  - {kind: added, part: posts, what: "A program that bends sunlight in one drop of water and finds both rainbows and the dark band between them"}
```

## Point

A program written with narry bends sunlight in one round drop of water and counts where the light comes out. This gives the first rainbow, the second one above it, and the dark band between them.

## Facts

- After one bounce inside the drop, red light comes back at every angle up to 42.3 degrees. About half of it is within five degrees of that largest angle, so the sky is bright there. Within one degree of it comes 23%.
- The ray at the largest angle enters at 86% of the way from the middle of the drop to its rim.
- Water bends blue (index 1.340) a little more than red (1.331), so the blue circle is smaller: 41.0 degrees.
- After two bounces the bow is at 50.5 degrees for red and 52.8 for blue. Its colours are turned round, and it is 15% as bright as the first at its best.
- The sky inside the first bow is about 21 times as bright as the dark band, counting only light from the drops.
- Of the red light that meets a drop, 4.0% bounces once and comes out.
- The Array API standard has no histogram. `argsort`, `cumulativeSum`, `searchsorted` and `diff` make one.
- For 36 colours and both bows, the traced angles agree with the formula to a ten-thousandth of a degree.
- Newton measured about 42 degrees, and about 8.5 to the second bow. Ours are 42.1 and 8.8, where an edge is the place with half of the best brightness.
- For Newton's index, 4/3, he computed 42°2′ and 50°57′. Our rays give 42°2′ and 50°59′, and the formula agrees with the rays.
- With index 1 the sky is empty. With water that bends every colour alike the bow is white.
- A surface mirrors light that swings across and light that swings upright differently. Taking the mean of the two at the first surface would make the first bow 12% too bright, so `share` takes it at the end.
- In the first bow 96% of the light swings along the arc, so polarised sunglasses can make parts of it fade.

## Terms

- Index: how much a material bends light.
- Shadow of your head: the point opposite the sun. Angles in the sky are measured from it.
- Alexander's band: the dark sky between the two bows.

## Not known

- We did not measure a real rainbow.
- Large drops are flattened by the air, and light is also a wave. The program leaves out both.
- How strongly the rainbow shows against the cloud is our choice.

## Links

- `rainbow.nim` (the program), `check.nim`, `colours.py`, here
- [Rays through a glass ball](https://pietroppeter.github.io/narry/devlog/rays-through-a-glass-ball/), whose `meet` bends the light
- [Newton's *Opticks*](https://www.gutenberg.org/ebooks/33504)
