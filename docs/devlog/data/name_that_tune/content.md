<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Recognising a song, the way Shazam does

```yaml
did:
  - {kind: added, part: posts, what: "A song named from four seconds in noise, after the method of Shazam's paper"}
```

## Point

Shazam names a song from a few seconds in a noisy room. The post rebuilds the method of its paper of 2003 (Avery Wang) with narry, and measures how much noise it can take.

## Facts

- Only the strongest points of the spectrogram are kept, without their strength. In a hiss three times as loud as the music, 24% of the stars of the twelve songs stay exactly in place, which is enough.
- Stars are looked up in pairs. The key of a pair (first pitch, how much higher the second is, how much later) does not depend on when the listening began.
- A pair is more particular than a star: about a million times in Wang's count, 1,407 times in our library of twelve melodies, which use the same few pitches.
- Each pair found votes for a song and a starting place. True pairs agree on the place.
- In a library of 500 songs (488 invented), clips of four seconds are named right 91% of the time under a hiss three times as loud as the music.
- One second without noise gives 52%; eight seconds at six times the loudness give 77%.
- Other music is worse than a hiss: half of the clips of four seconds are missed when four other songs together are 1.2 times as loud as the right one, against 5.7 times for a hiss.
- Two songs equally loud both came in the first two places in 85% of the tries.
- It knows recordings, not melodies: 1% faster is still found, 10% faster or a half tone higher almost never.
- The rule for "I do not know" (at least five votes, and twice those of the next song) is the weakest part: with a hiss twice as loud it names 91% of the songs in a library of 250, and 4% of those that are not in it.
- The simpler case first: the keys of a telephone play two of seven pitches at once, and one matrix product reads them. No key of 3,000 is misread with a hiss up to three times as loud; at ten times, 53% are.
- Nothing changes in `src/`. A filter for the largest number of a neighbourhood (SciPy's `maximum_filter`) is missing. The check on the tape found `zeros` made on the wrong backend.

## Terms

- **Star**: a point of the spectrogram stronger than all around it.
- **Pair**: a star and one up to two seconds later and 1000 hertz higher or lower.
- **Tape** (`bkTape`): the backend that records operations and runs them when the numbers are read.

## Not known

- Nothing was tried through a real microphone. Our numbers and Wang's cannot be compared: other music, noise and library.

## Links

- Wang's paper: https://www.princeton.edu/~cuff/ele201/files/Wang03-shazam.pdf
- `shazam.nim`, `study.nim`, here
- docs/devlog/a_sound_as_a_picture.nim (the spectrogram)
