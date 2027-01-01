<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Recreating the sound of a walk in the snow

```yaml
did:
  - {kind: added, part: posts, what: "The sound of a walk in the snow, made from 130 numbers and chance"}
```

## Point

To make a sound artificially here means to keep a description of a recording and throw the recording away. We keep 130 numbers of a walk in the snow, and a program written with narry makes new walks from them and from chance.

## Facts

- The recording is *Walking in snow* by silentseason (Freesound, CC0). It has 112 steps, one every 0.98 seconds, and 337 cracks.
- A made walk has three layers: the wind, the crush of the snow and the cracks. Each starts as random numbers that get a strength for each pitch. The crush and the cracks also get a shape in time.
- The crush is separated from the cracks with a running middle value (0.062 seconds).
- Of the 130 numbers, 35 are for the cracks and 72 for the strength of the pitches (24 bands each).
- The crush is made of 8000 random clicks a second. Of those tried, this one jumps in power most like the real crush.
- The yardstick is 28 numbers: how loud the quiet, middle, loud and loudest moments are in seven octaves. The distance is their mean difference in decibels; less is closer.
- Distance from the real walk: the wind alone 9.4, with the crush 2.7, with the cracks 1.5. Two pieces of the real walk are also 1.5 apart, as the middle of all the pairs (the farthest pair: 3.0). The yardstick does not hear order: ten seconds of the real walk, shuffled, are 1.1 from the original.
- The program listens to the walk it made and corrects the recipe, in twelve rounds: from 2.1 to 1.5 decibels.
- The first version was at 1.5 too, but Pietro told real from made 8 times out of 10, because of the cracks. The first cracks were 5 decibels too loud after the crush, started at once, had too similar a low part, and a few samples inside each stood out too much from the others (kurtosis 9.5, against 5.7 for the real ones; steady noise has 3), mostly because of the sudden start.
- The new cracks agree with the real ones on these measures. They are about 20,000 random clicks a second that swell and fade.
- In the recording a loud step is often followed by another loud one. The made walk does not do this.

## Terms

- Recipe: the 130 numbers.
- Crush: the long, soft sound of snow giving way. Crack: a hard sound of a few thousandths of a second.

## Not known

- How often a listener is right with the new cracks.
- What makes the cracks after a step: perhaps snow that settles, or the boot as it leaves.

## Links

- `walk.nim` (measures and makes), `first_walk.nim` (the first version), `study.nim`, `recipe.json`, `check.nim`, here
- [The recording](https://freesound.org/people/silentseason/sounds/410236/)
- [McDermott and Simoncelli, 2011](https://pmc.ncbi.nlm.nih.gov/articles/PMC4143345)
