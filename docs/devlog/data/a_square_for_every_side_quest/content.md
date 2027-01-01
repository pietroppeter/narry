<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A square for every side quest

```yaml
did:
  - {kind: added, part: site, what: "The band of the home page shows every finished side quest, one square each"}
```

## Point

The band of squares at the top of narry's home page now shows all 42 finished side quests, one square each, in a new order at every visit. 32 of them can move, a few at a time.

## Facts

- Before, the band had 24 squares from 16 of the 42 side quests, picked by eye, and four squares moved.
- The first version was seven dark films, the second a tilted wall of pictures (27 December, too tall), the third two straight rows (28 December).
- On a phone the growing square stumbled. Now a card of the final size is only moved and scaled.
- About a third of the squares in sight play: four on a computer, two on a phone. A film loads when its turn comes; under a mouse only that square plays.
- Squares are dealt like cards, two for each new column, so an odd number leaves no hole and nobody picks who comes first.
- `film.js` opens the built page of a post in Chromium with Playwright, uses the figure as a reader would, and takes a picture of each moment. For 22 of its 31 figures it stops the page's clock and moves it itself, so a slow machine makes a smooth film. The other nine run on the real clock, and the program waits a fixed time; for two of them it also sets the time the figure sees.
- In most figures narry computes in the page. The band and the filming do not use it.
- The machine has no graphics card, so Chromium imitates one with the processor.
- One film flashed about four times a second in 94% of its picture. Two others flashed more than three times a second in 21% and 13% of theirs. The web's accessibility guidelines allow three. All are slower now, the most is 6%, and `blink.py` stops above 10%.
- The figure of *Guess the digit you draw* asked for the file of narry 0.2.1, which the site no longer had. No check saw it. Every figure now takes the file's name from one place.
- The 32 films are 2.6 MB together, 420 pixels wide, the 42 pictures 781 kB.
- The page about the band does not build when a finished side quest has no square. Nothing changes in the library.

## Terms

- Side quest: a post that uses narry for something playful, or tells some history of arrays.
- Band: the two rows of squares that move slowly at the top of the home page.

## Not known

Not tried on a real iPhone, where Low Power Mode stops films that start by themselves.

## Links

- [How the home page is made](https://pietroppeter.github.io/narry/home-page/), kept up to date
- [Human decisions](https://pietroppeter.github.io/narry/human-decisions/)
- `weights.json` and `weigh.py`, here
- Pull requests [401](https://github.com/pietroppeter/narry/pull/401) and [421](https://github.com/pietroppeter/narry/pull/421)
