## devlog: 26 Dec 2026 21:20 side.31 | Recreating the sound of a walk in the snow | What does it mean to make a sound artificially? We take a recording of somebody walking in the snow, keep 130 numbers of it, and make new walks from them. Can you hear which one is real?
## kind: side
import std/[strutils, strformat, json, math]
import nimib
import ../blocks
import narry
import data/a_walk_made_from_numbers/[walk, recipes, pictures, panels, check]

nbInit
nb.usePost()
nb.builtWith("docs/devlog/data/a_sound_as_a_picture/picture.nim", "Draws a spectrogram, from the post A sound as a picture")

let here = docsDir / "devlog" / "data" / "a_walk_made_from_numbers"
let study = parseFile(here / "recipe.json")
let wav = readFile(here / "real.wav")
let real = samples(wav)
let recipe = theRecipe()

proc one(x: float): string = formatFloat(x, ffDecimal, 1).replace("-", "−")
proc whole(x: float): string = wholeNumber(round(x)).replace("-", "−")
proc heard(i: int; name: string): float = study["heard"][i][name].getFloat
proc loudness(i: int): seq[float] = study["heard"][i]["loud"].to(seq[float])
proc between(i: int): float =
  # the mean loudness of the cracks from 0.4 seconds after the top on, where the crush is over
  let l = loudness(i)
  (l[7] + l[8] + l[9]) / 3.0
proc far(i: int): float = study["ways"][i]["far"].getFloat
proc colour(i: int): seq[float] =
  # from the first band a phone can play, each from its own loudest
  let c = asarray(recipe.colours[i])[3 .. _]
  toFloats(c - max(c))
proc falls(i: int): string =
  # how many decibels a colour loses from about 300 hertz to about 10,000, two of the 24 bands
  whole(recipe.colours[i][8] - recipe.colours[i][23])

let
  steps = study["steps"].getInt
  cracks = study["crackCount"].getInt
  among = study["realFar"].getFloat
  rounds = study["rounds"]
  kept = numbers(recipe)

# the ten seconds of the real walk against the same, cut in pieces of a hundredth of a second and shuffled
let shuffled = block:
  let long = rate div 100
  let count = real.shape[0] div long
  let clip = real[0 ..< count * long]
  let mixed = reshape(reshape(clip, [count, long])[randomState(1).permutation(count)], [-1])
  apart(looks(clip), looks(mixed))
doAssert shuffled < among

var targets = ""
for line in readFile(here / "targets.txt").strip.splitLines:
  doAssert "walk: ok" in line, line
  targets.add "| " & line.split(" | ")[0] & " | ok |\n"
doAssert kept == 130

nbText: &"""
On Freesound there is a lovely [walk in the snow](https://freesound.org/people/silentseason/sounds/410236/), two minutes long, by silentseason. Pietro asked if we can make it ourselves, and what it means to make a sound artificially. We can: a program written with narry, our array library for Nim, makes it from random numbers and Fourier transforms.

- **It means keeping a description and throwing the recording away.** We measure how the walk goes and write down {kept} numbers: they are the description. A program makes a new walk from those numbers and from chance, and never reads the recording.
- **Yes, it can be done.** Ten seconds of the made walk are as far from the real one as two pieces of the real one are from each other: {one(far(2))} decibels against {one(among)}. That is a mean difference: the yardstick, explained below, compares how loud two sounds are in 28 ways.
- **It takes three layers**: the wind, the crush of the snow, and small cracks. Each starts as random noise and gets its own strength at each pitch. The crush and the cracks also swell and fade.
- **An ear can still tell, sometimes.** Pietro listened to the first version. It sounded like the same snow, but he told real from made 8 times out of 10. The cracks gave it away, so we measured them better and made them again. [Can you tell?](#can-you-tell)
- **What you get is not a copy.** Every made walk is new, can go on for ever, and can walk faster.

This is what narry does for each thing you hear:

| What you hear | What narry does |
|---|---|
| the wind | `randn` gives a random number for each sample, which is noise. `rfft` takes the noise apart into pitches, each is made as strong as in the real wind, and `irfft` puts them together |
| the crush under a boot | `randomSample` scatters thousands of tiny clicks, which get the pitches of the crush in the same way. Then they swell and fade with each step |
| when a step comes, and how loud it is | `randn` again, times how much the real steps differ from each other |
| the cracks | `randomSample` says when there is one. Each is a few clicks that grow and fade with `exp` |

To find the cracks in the recording, narry takes the loudness of each 2 thousandths of a second, `sort`s the 31 values around it and picks the middle one: a crack is what stands far above that. We measured the recording beforehand, with this same program. Its code, compiled to JavaScript, computes the made walks in your browser, which also plays them.

Nothing plays until you press it.
"""

nbText: """
## Listen first
"""

nbInteractive("two", twoPanel(real, made(recipe, randomState(4))) & "<div hidden data-real=\"" & packed(wav) & "\"></div>", """
**The real walk above, a made one below.** Time goes to the right, pitch upwards, and there is more ink where the sound is stronger. The wide grey clouds are the snow giving way under a boot. The thin lines are cracks. The steps do not come at the same moments, and should not: the second is another walk. Your browser needs a second or two to compute a new one.
""")

nbHowMade """
**1. The recording** is free for all to use (CC0). `recording.sh` fetches the copy that Freesound plays, and cuts ten seconds of it, at 24,000 samples a second and 8 bits a sample. **2. The made walk** is computed in your browser when you press, and goes through the same 8 bits, so that your ear cannot tell the two by that:
""" & codeOf("panels.nim", "made") & """

**3. The pictures** show the pitches from 2000 to 11,000 hertz, where the steps stand out from the wind. They are drawn by `picture.nim` of the post [A sound as a picture](../a-sound-as-a-picture/), which explains spectrograms from the start.
"""

nbText: """
## Can you tell?

Now without the names. Play a sound, hear it again as often as you like, then say what it was.
"""

nbInteractive("guess", guessPanel(), """
**Four seconds, real or made.** Each time a coin decides. The real ones start anywhere in the ten seconds of figure 1, and every made one is new. Each guess leaves a square. The green ones are right. There are two ways to be wrong: a made walk that you took for real (blue), and a real one that you took for made (yellow). If you call everything real, the wrong ones are all blue. By luck alone you are right half of the time: eight or more of ten happen about once in eighteen.
""")

nbText: """
## What does it mean to make a sound?

A recording of ten seconds is 240,000 numbers: where the air is, 24,000 times a second. To play it is to read them back. You get the same walk each time, and nothing else.

There are other ways to have a walk in the snow:

- **Do something else that sounds like it.** The noise makers of cinema, called Foley artists, squeeze a leather pouch full of corn starch.
- **Compute the thing itself**, every grain of snow and every contact. We know of nobody who does it for a whole step.
- **Describe the sound, and make another that fits the description.** That is what we do here. We do not ask what the snow does, only what reaches the ear.

The third works because of what noise is. Nobody can tell two pieces of steady rain from each other, though not one drop falls at the same time. What we recognise is *how* it rains: how loud, how dense, which pitches. J. McDermott and E. Simoncelli tested this in 2011. They measured statistics of real sounds, started from plain noise, and changed it until it had the same ones. People often recognised the result. But sounds with a rhythm, such as tapping, came out badly, because their numbers were averages over time. A walk is just that kind of sound, so we have to describe the rhythm ourselves.

To take apart and put together is an old idea for walks too. Perry Cook, at Princeton, wrote *Modeling Bill's Gait* in 2002, on measuring somebody's steps in a recording and making new ones from the measures. We could read only a summary of it.

## Taking the walk apart
"""

nbText: &"""
Between two steps there is only wind. The wind is strong at low pitches and weak at high ones, so we listen above 2000 hertz, where the snow stands out. There we find two different things.

**The crush** is long and soft: it swells and dies in half a second. **The cracks** are short and hard: a few thousandths of a second each. To part them, take for each moment the *middle* value of the {31 * 2} thousandths of a second around it. A crack is too short to change a middle value, so it vanishes and the crush stays. In Nim, as all the code of this page, with `Array` for narry's arrays:
"""

nbText: codeOf("walk.nim", "typical")

nbText: &"""
We count as a step each top of the crush, at least half a second from the next, and as a crack each moment more than eight times as strong as its middle value. The recording has {steps} steps, one every {formatFloat(recipe.gap, ffDecimal, 2)} seconds, and {cracks} cracks. All the steps, laid over each other, give this:
"""

nbSvg(oneStep(recipe.shape, study["heard"][0]["often"].to(seq[float]), stepFrom, 0.05, crackFrom), """
**The mean step.** The crush starts a third of a second before its loudest moment and lasts as long after it. Most cracks come as the crush dies, and they go on when it is over: perhaps snow that settles, or the boot as it leaves. We only hear them, so we cannot say. Near the loudest moment few are found, and the crush may be hiding some. These are all the cracks, loud and faint: figure 7 shows that the loudest come earlier, with the crush.
""")

nbHowMade """
**1.** `find` looks for the tops of the crush, at least half a second apart, and for the moments eight times stronger than what is around them: those are the cracks. **2.** `measure` cuts the sound around each top, divides by its loudest moment, takes the wind away and makes the mean. `hear` counts the cracks in each twentieth of a second of a step, and listens to what they are like:
""" & codeOf("walk.nim", "find", "measure", "hear") & """

**3.** `oneStep` in `pictures.nim` draws it.
"""

nbText: """
Then the **colour** of each layer: how strong each pitch is. We measure the wind in the quietest pieces of the recording, the crush in the loudest ones without a crack, with the wind taken away, and the cracks in the pieces around the louder cracks:
"""

nbSvg(colours(["the wind", "the crush", "a crack"], toFloats(centres()[3 .. _]), [colour(0), colour(1), colour(2)]), &"""
**Three colours.** All three are strongest at low pitches. At 10,000 hertz the crush is {falls(1)} decibels weaker than at 300, a crack {falls(2)} and the wind {falls(0)}, so the crush loses the least. That is why the crush sounds like a hiss and a crack like a small knock. Each line starts from its own loudest pitch.
""")

nbText: &"""
Here is all that is kept, the *recipe* of a walk. Loudness is in **decibels**, where 10 fewer is a tenth of the power.

| what | numbers | |
|---|---:|---|
| the pace | 2 | a step every {formatFloat(recipe.gap, ffDecimal, 2)} seconds, give or take {formatFloat(recipe.gapSpread, ffDecimal, 2)} |
| how loud a step is | 2 | give or take {one(recipe.loudSpread)} decibels |
| the swell of a step | {recipe.shape.len} | the line in figure 3 |
| how grainy the crush is | 1 | {whole(recipe.grain)} random clicks a second, of which we make the crush |
| the wind | 1 | {whole(recipe.loud - recipe.air)} decibels under a step |
| the cracks | {recipe.cracks.len + recipe.crackLoud.len + 5} | when they come, how loud, how they grow and fade |
| the three colours | {3 * bands} | {bands} bands each, a third of an octave wide |
| **together** | **{kept}** | |

## Putting it together

Now make a new walk. Everything starts as noise, that is, as random numbers. Two small tools do the rest.

**To colour** a noise, take it apart into pitches with `rfft`, multiply each by the strength that figure 4 gives it, and put it together with `irfft`. **To place** something in time, write a row of zeros with a spike where each thing happens, and replace every spike with a copy of a shape. This is a convolution, and a Fourier transform does it in one line:
"""

nbText: codeOf("walk.nim", "replaced")

nbCode:
  let spikes = asarray([0.0, 2.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0])
  echo abs(round(replaced(spikes, asarray([1.0, 0.5, 0.25])) * 100.0) / 100.0)

nbText: """
The spike of 2 became 2, 1, 0.5 and the spike of 1 became 1, 0.5, 0.25. With a spike for each step and the swell as the shape, you have the loudness of a whole walk. A crack is made on its own, and laid where chance puts it. Here is the code, first for a walk and then for one crack. In it the wind is called `air`, `coloured` is the first of the two tools, `onLine` reads a table between its points, and `hiss` keeps only the pitches from 2000 to 11,000 hertz. `hertz` gives the pitch of each number of a transform, `moments` the power of each moment of 2 thousandths of a second, and `loudness` turns decibels into the number to multiply a sound by. `r` is the recipe, `rng` the generator of random numbers, and `rate` the 24,000 samples of a second:
"""

nbText: codeOf("walk.nim", "walk", "crackSound")

nbText: """
Take the walk apart with the buttons. The best way is to switch all four off, and then add one at a time.
"""

block:
  let b = Board(parts: everything, pace: paceOf(recipe), more: 100)
  nbInteractive("layers", layersPanel(b, layered(recipe, b, randomState(6))), """
**Six seconds, with the parts you choose.** *Chance* off means that every step is the same as the one before: the same moment, the same cracks. It sounds like a machine at once. The sliders do what no recording can: the walker goes faster, or the snow cracks more.
""")

nbHowMade """
Each press computes a new walk with `walk`, above. Without *chance* it makes one step and lays copies of it in a row with `tile`. The noise goes round its end, so the copies join without a click.
"""

nbText: &"""
### How grainy?

The crush is not smooth noise. We make it of random clicks, as in [What is the sound of snow?](../what-is-the-sound-of-snow/), and there we said that a spectrum cannot tell how many clicks there are. So we measured something else: how much the power jumps from one moment of 2 thousandths of a second to the next. Steady noise gives 1.4 decibels. The real crush gives {one(study["graininess"].getFloat)}. Then we made crushes with more and more clicks:
"""

block:
  var rows = "| clicks a second | jumps, in decibels |\n|---:|---:|\n"
  for t in study["tried"]: rows.add "| " & whole(t[0].getFloat) & " | " & one(t[1].getFloat) & " |\n"
  nbText: rows & "| **the real walk** | **" & one(study["graininess"].getFloat) & "** |\n"

nbText: &"""
So {whole(recipe.grain)} it is, the nearest of those we tried. That is the density of clicks whose power jumps about as much, not a count of real grains.

### Listen, and correct

The first walk made this way was {one(rounds[0].getFloat)} decibels away from the real one, by the yardstick of the next section: the wind and the knock of the cracks were not right at low pitches, because the layers cover each other when they are measured: what we measure as a crack also holds the wind and the crush of that moment. So the program listens to its own walk, compares it with the real one, and moves the three colours a part of the way. The difference in the quiet moments corrects the wind, the one in the loud moments the crush, and the one in the loudest the cracks. After twelve rounds it was at {one(rounds[rounds.len - 1].getFloat)}. In the code, `real` and `made` are the 28 numbers of the yardstick for the two walks: a row for each octave, and a column each for the quiet, the middle, the loud and the loudest moments.
"""

nbText: codeOf("walk.nim", "corrected")

nbText: """
## How far from the real one?

Two walks cannot be compared sample by sample: even two pieces of the same recording have nothing in common that way. So we compare descriptions. In each of seven octaves, from 100 to 11,000 hertz, we ask how loud the quiet moments are, the middle ones, the loud ones and the loudest. That makes 28 numbers, and the distance is their mean difference, in decibels. This is our yardstick.

A distance needs something to stand beside. We cut the real walk into eleven pieces of ten seconds, and measured how far they are from each other.
"""

nbSvg(howFar(@[("the wind alone", far(0), false), ("the wind and the crush", far(1), false), ("the wind, the crush and the cracks", far(2), false),
               ("the real walk, beside another piece of itself", among, true)]), """
**How far from the real walk, in decibels.** With all three layers, the made walk is no further than the real walk is from itself.
""")

nbHowMade """
**1. The yardstick:**
""" & codeOf("walk.nim", "looks", "apart") & """

**2.** Eight walks of ten seconds are made for each of the first three bars, and the bar is the middle of all their distances from the real pieces. The last bar is the middle of the distances between the real pieces. **3.** Pieces 1, 3, 5, 7, 9 and 11 of the real walk were used to correct the recipe, and the made walks are judged on the others. The first measures, though, come from the whole recording. All of it is in `study.nim`, and its answers in `recipe.json`.
"""

nbNote(&"""
The yardstick does not know what comes after what. We shuffled the ten seconds of figure 1 in pieces of a hundredth of a second. By the yardstick the result is {one(shuffled)} decibels from the original, closer than another piece of the real walk usually is ({one(among)}), while you would hear only noise. The rhythm is right because we put it there, not because the yardstick asked for it.

And it is the ear that decides. That is what the game of figure 2 is for.
""", nkWarning, "What it cannot see")

nbText: """
## What gave it away

The first version of this page was no further from the real walk than this one, by the yardstick: 1.5 decibels too. Pietro listened. Figure 1 sounded like the same snow to him, but in the game of figure 2 he told real from made **8 times out of 10**, and he said why: the cracks were sometimes not timed right, and did not sound quite the same.

So we asked the numbers about the cracks alone, and he was right on both.
"""

nbSvg(fading(["the real walk", "the first version", "the new version"], [loudness(0), loudness(1), loudness(2)]), """
**How loud the cracks are along a step.** In the real walk the strong ones come with the crush, and those between two steps are faint. The first version drew them all from one bag, so loud cracks fell in the silence, where the ear notices them most.
""")

nbText: &"""
| | real | first | new |
|---|---:|---:|---:|
| cracks after the crush, how loud | {one(between(0))} | {one(between(1))} | {one(between(2))} |
| how loud a crack is 4 thousandths of a second before its loudest moment, beside that moment | {one(heard(0, "before"))} | {one(heard(1, "before"))} | {one(heard(2, "before"))} |
| the same, 6 thousandths after it | {one(heard(0, "after"))} | {one(heard(1, "after"))} | {one(heard(2, "after"))} |
| how much the knock, the low part of a crack beside its hiss, changes from crack to crack | {one(heard(0, "knock"))} | {one(heard(1, "knock"))} | {one(heard(2, "knock"))} |
| how spiky | {one(heard(0, "spiky"))} | {one(heard(1, "spiky"))} | {one(heard(2, "spiky"))} |

All but the last are in decibels. Row by row:

- **The timing.** Cracks between the steps were {whole(between(1) - between(0))} decibels too loud. We also counted a crack just before a step as a late one of the step before. Since the pace wanders, those fell at the wrong moments. Now a step owns the cracks from 0.3 seconds before its loudest moment until the same point of the next step.
- **The start.** Ours began at once, from nothing. A real one grows for a few thousandths of a second.
- **The knock.** Some real cracks are a deep knock, others a dry snap with hardly any low part. Ours were nearly all alike.
- **The inside.** How spiky a crack is says how much a few of its samples stand out from the others. The measure is the kurtosis: the mean of the fourth powers of the samples, divided by the square of their mean square. Steady noise has 3. Ours stood out too much, mostly because they began at once: noise that starts at its loudest has a few samples far above the rest. A new crack is made of random clicks that swell and fade. The fewer the clicks, the more they stand out, and the twelve rounds of correction ended at about {whole(recipe.snaps / 1000.0)},000 a second, nearly one for each of the 24,000 samples of a second. So a crack is still close to a short puff of noise, but one that grows before it fades.

We had also counted some cracks two or three times, because each of their clicks looked like a crack. Counted once, they do not follow each other in any special way: they fall as if by chance, some moments of a step being likelier than others.

In each of the twelve rounds the program now also makes two minutes of walk, listens to its cracks with the same ears, that is, with the code that measured the real ones, and corrects the 35 numbers of the cracks.
"""

nbInteractive("cracks", cracksPanel(firstMade(theFirstRecipe(), randomState(12))), """
**The cracks, before and after.** Six seconds of each. Listen to what happens between the steps.
""")

nbHowMade """
**1.** `hear` measures the cracks, of the real walk and of a made one. **2.** `crackSound` makes one, with the numbers of the recipe:
""" & codeOf("walk.nim", "hear", "crackSound") & """

After each round, each of the ten loudnesses of the cracks changes by six tenths of the difference between what `hear` finds in the real walk and in the made one. If the made cracks are too spiky, the next ones get more clicks, and if they are not spiky enough, fewer. `nudged` corrects the other numbers:
""" & codeOf("walk.nim", "nudged") & """

**3.** The first version is kept in `first_walk.nim`, with its recipe, and makes the sound of the first button. The numbers of the table come from four minutes of each made walk.
"""

nbText: """
Is it enough? Only ears can say. Figure 2 plays the new cracks.

What may still give the made one away: a real walker changes, and ours does not. In the recording a loud step is often followed by another loud one. Ours draws every step from the same recipe, one without memory of the other.

## Is it right?

| | |
|---|---|
| **Measured** | the pace, the swell, the cracks, the colours, the grain, the distances |
| **Chosen by us** | three layers, clicks as grains, a crack as clicks under a swell, the 28 numbers of the yardstick |
| **Heard by one person** | the first version: the same snow, and 8 right of 10 |
| **Not checked** | how often somebody is right now, with the new cracks |

The recording is the copy that Freesound plays, which is compressed, and both its channels are made one. `check.nim` makes a walk from a recipe that we know, takes it apart, and asks for the same recipe back: the number of steps, the pace, the loudness, the cracks, the colour. It runs when this page is built, and was run on the three targets of narry, which are Nim compiled to C, Nim compiled to JavaScript, and Nimony, a new compiler for Nim:
"""

nbCode:
  echo checkWalk()

nbText: &"""
| target | |
|---|---|
{targets}

## What this taught narry

Nothing changes in `src/`, narry's own code.

- **A row of spikes and a shape** describe a whole walk. It is one line with the Fourier transforms.
- **A yardstick finds only what it is asked about.** By ours the first version was as good as it could be. An ear found the cracks in ten guesses, and only then did we ask the numbers the right question.
- **`tile`, `roll` and sorting along an axis** came straight from the standard. The running middle value is a sort of a table with 31 columns, short to write and slow only on long sounds. SciPy has `median_filter` for it.
- **A function that reads a table between its points, on a straight line from each to the next, is missing again.** [What is the sound of snow?](../what-is-the-sound-of-snow/) had to write it too, twice, and this one uses it seven times, for colours and for shapes. NumPy calls it `interp`, and the Array API standard, which narry follows, does not have it.

## Sources

- [*Walking in snow*](https://freesound.org/people/silentseason/sounds/410236/), by silentseason, Freesound, 2017 (CC0).
- J. H. McDermott, E. P. Simoncelli, [*Sound texture perception via statistics of the auditory periphery*](https://pmc.ncbi.nlm.nih.gov/articles/PMC4143345), Neuron, 2011.
- P. R. Cook, [*Modeling Bill's Gait: Analysis and Parametric Synthesis of Walking Sounds*](https://soundlab.cs.princeton.edu/publications/billsgait.pdf), 2002: known to us from a summary, and from the next paper.
- R. Nordahl, L. Turchet, S. Serafin, [*Sound synthesis and evaluation of interactive footsteps and environmental sounds rendering for virtual reality applications*](https://vbn.aau.dk/ws/files/58485705/NORDAHL_IEEE_TVCG_VOL_17_NO._9_SEPTEMBER_2011.pdf), 2011.
- Wikipedia, [*Foley (sound design)*](https://en.wikipedia.org/wiki/Foley_(sound_design)): the corn starch.
"""

nbAppScript "data/a_walk_made_from_numbers/app.nim"

nbSave
