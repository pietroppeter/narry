<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Side quests in clay, a film

```yaml
did:
  - {kind: added, part: posts, what: "A film in clay about the side quests, for the announcement"}
```

## Point

Pietro asked for a film in clay for the announcement of narry on the Nim forum. The post shows the film (31 seconds, with sound), and says how it was made and what changed in it after another agent made a film from the same prompt.

## Facts

- No real clay and no camera: the film is a program, written by Claude and run on a Mac.
- claymation, a JavaScript kit made by others, draws the clay. The story, the tiles, the scenery, the movements, the music and plastilina are ours, in Nim.
- narry computes only the Game of Life in the third scene. The snow crystal and the snowman are shapes of clay, not computed by narry.
- Story: three blue tiles wait for the fourth, Tesserina. It is yellow while it visits three side quests (*How snow crystals grow*, *Game of Life on an array*, *Drawing with distances*). It comes home with a carrot, turns purple as it lands, and the four tiles are narry's logo.
- by 29 December 2026, 42 side quests were done; the film shows 3 and says that 39 more go by.
- The music is computed too, without recordings: clay pots, a jug and an ocarina. An earlier version had bells, which were too sharp for things of clay.
- Claude wrote the film from a few dictated sentences, then corrected it after two rounds of still pictures. The prompt on the page was written from the finished film.
- Pietro's three ideas: captions that name the side quests, a yellow tile that turns purple at home, and the pause with the number 39.
- A fresh agent, given the prompt as it was before those ideas, made a film of 27 seconds without sound: same story, other details.
- From that film ours took the grid of the board (which shows that the board is an array), the closed eyes with Zs, the scarf and the layered firs.
- Then the backgrounds changed: the first and the last scene are the same home, and each side quest is in another place.
- Nothing in the library changed.

## Terms

- **Side quest**: a small project that uses narry for something playful, scientific or historical.
- **Tesserina**: the purple tile of narry's logo; the name means *little tile*.
- **claymation**: a kit for clay scenes in JavaScript, on three.js.
- **plastilina**: our Nim wrapper of claymation, about 200 lines.

## Not known

The post names nothing open.

## Links

- The film: https://pietroppeter.github.io/narry-media/telling_the_forum/videos/clay-mountains.mp4
- The film before the last changes: `clay.mp4` in the same folder; the other agent's: `from-prompt.mp4`
- claymation: https://github.com/fournarin/claymation
- narry, in clay, where plastilina was first used: https://pietroppeter.github.io/claude-artifacts/narry-in-clay/
- The code: `docs/devlog/data/side_quests_in_clay/`
