<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A sound as a picture

```yaml
did:
  - {kind: added, part: posts, what: "A spectrogram in thirteen lines of array code, and the way back to sound"}
```

## Point

A spectrogram, the picture of a sound with time to the right and pitch upwards, takes thirteen lines of array code with narry, Fourier transform included. The way back works too, so a part of the picture can be erased and the rest played.

## Facts

- The recipe: cut the sound into pieces, find how strong each pitch is in each piece, and keep the answers as an array of time by pitch.
- The strength of one pitch is found by a walk: each sample is a step, and the direction turns steadily. If the turning is in time with the wave, the steps add up. If not, they cancel.
- By the definition, a piece of 512 samples needs 262,144 products. The fast Fourier transform, which splits the samples into even and odd places repeatedly, needs 2,304. Cooley and Tukey published it in 1965; Gauss had it, most likely in 1805.
- `fourier` joins short sounds into longer ones, in all the pieces at once, in a loop of four lines. The idea is Jake VanderPlas's.
- Each piece is faded in and out (a Hann window), because a sudden edge has a little of every pitch.
- Short pieces show when a note starts and blur its pitch; long pieces do the opposite. The rows are one divided by the length of the piece apart: 62.5 hertz for 16 ms, 3.9 for 256 ms.
- 8000 samples a second cannot hold a pitch above 4000 hertz: a wave of 5000 gives the samples of one of 3000, upside down.
- A Bell Laboratories machine, described in 1946, drew such pictures row by row.
- Time for one number, 125 pieces of 512 samples, compiled to C; less is better: narry's array code 60 ns, the same lines in NumPy 47, loops by hand 9.5, `np.fft.fft` 6.4, the definition 4,419.
- In a browser: arrays 525 ns, loops 54.
- The transforms agree with each other, with loops and with NumPy; the pictures agree with `scipy.signal.stft` on a summary.
- A function that makes an array of its own must give it the backend of its argument, or it fails on another backend.
- Nothing changes in narry's own code. Its own Fourier transform, a later step, should be loops over two lists of floats.

## Terms

- **Hertz**: how many times a second a sound repeats.
- **Spectrogram**: the strength of each pitch in each piece of a sound.
- **Tape**: narry's backend that records the operations and runs them later.

## Not known

- No person listened to the sounds: their pictures and samples were checked.
- `fourier` is a toy: for lengths that are not powers of two it gives wrong answers or an unclear error.

## Links

- VanderPlas: https://jakevdp.github.io/blog/2013/08/28/understanding-the-fft/
- The machine: https://languagelog.ldc.upenn.edu/myl/koenig1946.pdf
- The tune: ../why-many-dimensions/
