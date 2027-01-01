<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# How snow crystals grow

```yaml
did:
  - {kind: added, part: posts, what: "Four models of snow crystals, and their history from 1611"}
```

## Point

Snow has six corners because the water molecules of ice sit in a lattice of hexagons. It has branches because a growing crystal dries the air around it, and a corner reaches into damper air than a flat side. The post tells the history from 1611 and grows crystals with four models written in narry.

## Facts

- Nakaya grew the first snow crystal in a laboratory in 1936. His diagram gives the shape by temperature and vapour: plates near −2 °C, columns and needles near −5, plates and stars near −15, columns and plates in deep cold. More vapour gives more elaborate shapes.
- The hexagonal floor is a square array where each row is seen half a tile further right. The sum of the six neighbours is eight `roll`s and five additions.
- **Packard, 1984**: a tile freezes when its number of icy neighbours is in a list, so there are 64 rules. The shares of ice in our crystals are close to the limits proved by Gravner and Griffeath (0.6353 for rule 1, 5/6 for rule 1 or 3).
- **Sticking particles, 1981** (Witten and Sander): branches, but no flat sides and no symmetry.
- **Reiter, 2005**: water spreads in the air; tiles that are ice or touch ice keep theirs and gain `gamma`. Water is not conserved. Noise in the air, our addition, makes the six arms differ.
- **From a text to a crystal**: the app on the home page and in the post narry 0.1 is Reiter's model with a weather that changes, our addition. The letters become one whole number, a seed; the seed draws twelve kinds of weather (how damp the air is, and the extra water the ice gets); the crystal meets them one after the other as its tips grow.
- **Gravner and Griffeath, 2008**: vapour, film and ice, seven numbers, mass conserved. Eleven recipes of the paper were grown on 301 by 301 tiles.
- Their crystals keep the same shape after a sixth of a turn, but the masses differ by a few parts in a million billion, because a sum of floats depends on its order.
- A step of the last model on 9,409 tiles cost as much as 111 additions of arrays: 245 microseconds in C.
- The timing found that narry's loops in JavaScript had become about six times slower (`a + b` from 2.6 to 17 nanoseconds an item), because every new array was copied once more. Fixed the same evening, in pull request 225. The step went from 13.2 to 4.6 milliseconds on Node.

## Terms

- **Receptive tile**: ice, or touching ice (Reiter).
- **Film**: almost-liquid water on the crystal's surface (Gravner and Griffeath).
- **Recording backend** (`bkTape`): writes down each operation and runs them when the numbers are read.

## Not known

- Why the shape flips between plates and columns with temperature is still argued about.
- Our crystals were compared with the papers' pictures only by eye.
- The papers of Packard, of Witten and Sander, of Mullins and Sekerka and of Demange, and Nakaya's book, were not read.

## Links

- Reiter 2005: https://www.patarnott.com/pdf/SnowCrystalGrowth.pdf
- Gravner and Griffeath 2006 and 2008: https://www.math.ucdavis.edu/~gravner/papers/hl.pdf, https://www.math.ucdavis.edu/~gravner/papers/h2l.pdf
- Libbrecht, *Snow Crystals*: https://arxiv.org/abs/1910.06389
- Pull request 225: https://github.com/pietroppeter/narry/pull/225
