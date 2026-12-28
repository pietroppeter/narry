## devlog: 25 Dec 2026 AR side.17 | A snowflake with a crank | A snow crystal that grows as you turn a crank, on a screen of black and white pixels. The same code runs in this page and on a Playdate, a small game console, and the crystal is NumPy's to the last bit.
## kind: side
import std/[base64, json, math, strformat, strutils]
import nimib
import ../blocks
import data/a_snowflake_with_a_crank/[check, still]

nbInit
nb.usePost(toc = false)      # the crank comes first, then the contents
let measured = parseFile(docsDir / "devlog" / "data" / "how_small_can_narry_get" / "measured.json")["crystal"]
proc millions(dtype: string): string = formatFloat(measured[dtype]["instructions"].getFloat / 1e6, ffDecimal, 1)
proc photo(file, label: string; wide, high: int): string =
  ## A JPEG file as an SVG of its own.
  let jpeg = readFile(docsDir / "devlog" / "data" / "a_snowflake_with_a_crank" / file)
  &"<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 {wide} {high}\" width=\"{wide}\" role=\"img\" aria-label=\"{label}\">" &
    &"<image width=\"{wide}\" height=\"{high}\" href=\"data:image/jpeg;base64,{encode(jpeg)}\"/></svg>"
let console = parseFile(docsDir / "devlog" / "data" / "a_snowflake_with_a_crank" / "on_the_console.json")
proc timings(): string =
  result = "| A step | On the console | Instructions |\n|---|---|---|\n"
  for row in console["steps"]:
    result.add &"| {row[\"step\"].getStr} | {row[\"ms\"].getFloat:g} ms | {row[\"instructions\"].getFloat:g} million |\n"
  result.add &"\nThe instructions are counted on the emulated processor. Painting takes another {console[\"paint\"].getInt} ms."
nb.builtWith("docs/devlog/data/how_small_can_narry_get/start.c", "What an emulated processor needs before a program starts, and the counters this post reads.")

nbText: """
Turn the crank with your finger, or with the mouse. Each bit of a turn is a moment in the life of a snow crystal, and the crystal belongs to the name on the screen.
"""

nbInteractive("crank", still(grownTo("narry", 4000)), """
**The arrows** change the name, **A** makes one up, and **B** shows the water in the air: watch the dark ring grow around the ice, where the crystal has drunk it.
""")
nbAppScript("data/a_snowflake_with_a_crank/app.nim")

nbText: """
It is [narry](../../) that grows it, in this page. The code was written for a [Playdate](https://play.date): a small console by Panic with a black and white screen, two buttons and a real crank.
A crank is a good way to grow something. You feel that time passes because you make it pass.
"""

nbToc("Contents")

nbText: &"""
## A crystal in two rules

The model is Clifford Reiter's, from [a paper of 2005](https://webbox.lafayette.edu/~reiterc/mvp/sfn/index.html). The floor is made of six-sided tiles, each with a little water. A tile with one unit of water or more is ice, and one tile in the middle starts as ice.

1. **Ice, and every tile that touches ice, keeps its water** and gets a little more.
2. **All other water spreads**, each tile sharing with its six neighbours.

With arrays, a step is a sum over neighbours and a few choices:

""" & codeOf("crystal.nim", "around", "grow") & """

The name is a seed. narry's random numbers are NumPy's, so a name draws the same weather everywhere, and grows the same crystal here, on a console and in Python.

## A screen with no grey

The screen has 400 by 240 pixels, and each is black or white. That makes a problem. Ice that holds more water should look whiter, and there is no such thing as whiter.

The way out is old, from printed newspapers: **more white dots or fewer**. Take a square of four by four pixels and number them, in an order that spreads neighbours apart:

```text
 0  8  2 10
12  4 14  6
 3 11  1  9
15  7 13  5
```

To show a grey of 6 sixteenths, make a pixel white where its number is under 6. The square repeats over the whole screen. From a distance the eye sees grey. It is called ordered dithering, and the square carries the name of Bryce Bayer.

narry works out the shade of every tile, again with a choice and no loop:

""" & codeOf("screen.nim", "shadesOf") & """

And each pixel asks which tile it is in. A tile is 2 pixels wide, each row of tiles starts half a tile further right, and rows are the square root of 3 pixels apart, which is why six arms come out equal:

""" & codeOf("screen.nim", "paint")

nbSvg(still(grownTo("Pietro", 4000)), "The crystal of *Pietro*, pixel by pixel as the console shows it.")
nbSvg(still(grownTo("Nim", 700), air = true), "The crystal of *Nim* after 700 steps, with button B held: the dots are water in the air, and around the ice there is less of it.")

nbHowMade """
The pictures are the bits that go to the console's screen, turned into SVG with a dash for each run of white pixels:
""" & codeOf("still.nim", "still") & """

**References**: Clifford A. Reiter, *A Local Cellular Model for Snow Crystal Growth*, 2005, for the crystal. [Ordered dithering](https://en.wikipedia.org/wiki/Ordered_dithering) on Wikipedia, for the square.
"""

nbText: &"""
## Half the digits, the same crystal

The console's processor computes with `float32`, numbers of about seven digits. For a `float64`, with sixteen, it has to imitate the arithmetic in many small steps. On an emulated processor of the same kind, a step of the crystal takes {millions("float32")} million
instructions in `float32` and {millions("float64")} million in `float64`.

So the crystal here is grown in `float32`. Is it still the same one? A tile turns to ice when it reaches 1, and a small error could make it do so a step earlier, change its neighbours, and grow another crystal. We asked NumPy to grow six names in both dtypes. For each name, the two have the same number of steps and
of tiles of ice; only the sum of all the water differs, after the sixth digit. narry agrees with NumPy in both, to the last bit. The page checks two of the names now, in both dtypes, as it is built:
"""

nbCode:
  echo checkCrystals(4)

nbText: """
## On the console

[playdate-nim](https://github.com/samdze/playdate-nim), by Samuele Zolfanelli, lets a Nim program talk to the console: its screen, its buttons, its crank. narry needed no change. This is all that happens thirty times a second:

""" & codeOf("console/src/snowflake.nim", "turn") & """

The crank says how many degrees it has moved since the last time, and six degrees are a step. If the hand is quicker than the processor, the steps wait their turn. With the crank folded in, the crystal grows by itself.

The whole program, narry included, is a file of 231 KB as a Mac made it with Nim 2.4.2 and the SDK's own C compiler. In the Simulator a step takes 5 ms, on a Mac. On a real console it took much longer.
"""

nbSvg(photo("console.jpg", "A yellow Playdate in a hand, its crank out. On the screen a white crystal with six arms, and beside it: narry, 510 steps, 8.2 ms a step, 5 ms to paint", 1100, 952),
  "The crystal of *narry*, complete, on Pietro's Playdate. The photograph is Pietro's.")

nbText: """
### 402 milliseconds, then 8

The game first ran on a real Playdate on 27 December, and a step took 402 ms: a crystal of 510 steps would have needed more than three minutes. The program writes the time on the screen, so each repair could be read there:

""" & timings() & "\n\n" & """
**The sums went the long way round.** narry wrote a sum of two `float32` as a sum of two `float64`, rounded at the end. The answer is the same, and a recent C compiler turns it into the one instruction it is. gcc 9, which built the game on the Mac, did not. This processor has no `float64`, so every sum became
two conversions, a small program that adds, and a conversion back. Our emulator had not seen it, because we had built for it with gcc 13. narry now [writes the sum as `float32`](https://github.com/pietroppeter/narry/pull/392), and no compiler has anything to guess.

**The memory is slow.** With that repaired, a step still cost some 1,400 cycles for each tile, for about ten sums. An operation on whole arrays walks over all of them, and the step had some twenty walks. The arrays do not fit in the processor's cache, so each walk waits for the memory again. Other developers
[found the same](https://devforum.play.date/t/dirty-optimization-secrets-c-for-playdate/23011): a quick processor with slow memory.

**So the console runs a loop.** It is the same step in one walk, three rows at a time, in the part of the memory that is fast, and it gives the same water in every tile, to the last bit. The game of today is in [a repository of its own](https://github.com/pietroppeter/playdate-snowflake); the code in this post is its first version.

### So what is narry good for there?

**For the steps, nothing.** A game that has 33 ms for each picture cannot spend 120 of them on a step, and that is what narry's formulas took at their best. The plain loop is the right tool for the part that runs hundreds of times.

**In the game, for the start.** When a name is chosen, narry turns it into the weather, with NumPy's own random numbers, and lays out the first grid with the seed in the middle. That happens once for each crystal, so its speed does not matter, and it is why a name grows the same crystal here, on the console and in Python.

**On the way there, for a good deal.** The model was first a few formulas, quick to write and to compare with NumPy's. The loop is longer and easier to get wrong: its first version was, on one row at the border. A check that compares it with the formulas in every tile found that at once, and it still runs at every change of the game.

This page still grows its crystals with the formulas: a computer or a phone has the speed to spare.

### One trap in the Simulator

The Simulator taught us one thing. The first time it said *The game "Snowflake" could not be loaded*, and nothing more. For the Simulator, playdate-nim turns every check of Nim on, also the two that stop a program at an infinity or a NaN. narry starts from an infinity
on purpose, to look for the largest number, so the program stopped before its first step. Two lines in the settings turn those two checks off. The build for the console never had them.

### Put it on yours

You need the [Playdate SDK](https://play.date/dev/), which is free and has its own licence, [Nim](https://nim-lang.org) 2.4 or later, and a Mac.

```sh
git clone https://github.com/pietroppeter/playdate-snowflake
nimble install narry playdate
sh playdate-snowflake/build.sh
```

That makes `Snowflake.pdx` in the folder of the script. Open it with the Playdate Simulator. To move it to the console, connect it with its cable, unlock it, and choose *Upload Game to Device*, under the Playdate button that appears in the lower right corner of the Simulator.
Without a cable, [play.date takes a zip of it](https://help.play.date/games/sideloading/) for a console registered to your account, and sends it over Wi-Fi.

## Why the page is not the console

The figure at the top is the same Nim, compiled to JavaScript: the crystal and the screen are the same two files, and a third one draws a crank for the finger. It is not the console's program running in a page. For that a page needs an emulator of the processor and of everything the console offers,
and we found none ready for a program of ours. [One site](https://emulators.org/emulator/playdate-arm/) describes an emulator of its own that runs in a page, with its own three games.

## What this taught narry

- **A program written for a computer runs on a console as it is, but not at once quickly.** The dtype is one argument. For the speed, the step had to become one walk over the memory: a formula that narry runs in one loop would do that by itself, and today only Nimony can ([one loop](../a-plugin-that-knows-arrays/)).
- **Look at what the user's compiler makes, not only ours.** The slow sums were invisible with a newer gcc.
- **`float32` is worth keeping good.** It was the dtype for large data; it is also the one for small machines. That it agrees with NumPy to the last bit, over hundreds of steps, was not a given.
- **It cannot run under Nim's checks for infinities and NaNs** (`--infChecks:on`, `--nanChecks:on`). They are off unless a program asks, and an array library needs both numbers. The [user guide](../../guide/) now says so.
- **It is large for what it does**, and why is in [How small can narry get?](../how-small-can-narry-get/), which also has the step that would make it smaller.

**Next quests it suggests**: Life on the console, where the board is `uint8` and the crank goes *back* in time too, with the generations kept in an array; and the microphone as a picture of sound, once there are Fourier transforms.

**And an idea of Pietro's, for later**: a backend made for a console like this one, which turns the formulas into one walk over the memory by itself. Two ways to it, neither tried. Nimony already [writes a formula as one loop](../a-plugin-that-knows-arrays/), but we don't know yet whether its programs can be built for a Playdate at all. Or narry records the formulas first, and computes them a few rows at a time in the fast part of the memory, which would work on Nim 2 too. It waits on the [roadmap](../../roadmap/), without a date.

## Sources

- Clifford A. Reiter, [*A Local Cellular Model for Snow Crystal Growth*](https://webbox.lafayette.edu/~reiterc/mvp/sfn/index.html), 2005.
- [Inside Playdate with C](https://sdk.play.date/inside-playdate-with-c), Panic's guide, read in the version that comes with their SDK 2.5.0.
- Panic's help on [the Simulator](https://help.play.date/manual/simulator/) and on [putting your own games on a console](https://help.play.date/games/sideloading/).
- [playdate-nim](https://github.com/samdze/playdate-nim), read at commit `bd99c51`.
- [Ordered dithering](https://en.wikipedia.org/wiki/Ordered_dithering), Wikipedia.
- `numpy_crystals.py`, below, grows the crystals with NumPy 2.5.5.

This is an independent program: Playdate is Panic's, and Panic has nothing to do with this page.
"""

nbSave
