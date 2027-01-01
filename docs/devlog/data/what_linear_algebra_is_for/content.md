<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# What linear algebra and Fourier transforms are for

```yaml
did:
  - {kind: added, part: posts, what: "27 ideas for side quests, from what linear algebra and Fourier transforms are used for"}
```

## Point

Pietro found the plan for linear algebra short of playful side quests. This post looks at what linear algebra and Fourier transforms have been used for, by whom, and plans 27 new side quests from it. (26 December 2026.)

## Facts

- 8 side quests were planned beside the phase. This post adds 16, so there are 24, three times as many, and 11 more in the pool.
- That day 10 of the 27 could start, on the decompositions and `eig`. The others waited for `solve` (3) or for the Fourier transforms (14).
- Five ideas carry nearly all the uses:
  - The best fit: least squares, with `pinv` or `qr`. Gauss and Ceres, laying one shape on another, scanners, Kalman's filter.
  - What vibrates: eigenvectors, with `eigh`; the square roots of the eigenvalues are the pitches. Chladni's plates, two drums that sound the same, cutting a network, random tables.
  - What settles: the eigenvector whose eigenvalue is 1, with `eig`. Markov's letters, the ranking of the web. Wilkinson's roots are a case that does not settle.
  - A table in simple parts: the singular value decomposition. A map of texts. Lights Out is a system of equations beside it.
  - A sum of waves: the Fourier transform, which narry lacked that day. Tides, Photo 51, JPEG, products of large numbers, naming a song, fluids.
- Two Nim programs run on the page with narry. A square skin of 14 × 14 points, held at its edge: its pitches beside the lowest are 1, 1.574, 1.574, 1.989 and so on. They come in pairs because a square can be turned a quarter.
- The other counts how vowels and consonants follow each other in `AGENTS.md`. The chain settles on the share of vowels that a plain count gives.
- A side quest adds nothing to the library. Two need a toy of their own: elimination modulo two, and a transform of cosines.
- Left out on purpose: eigenfaces, ciphers with matrices, and models of scikit-learn.

## Terms

- Side quest: a post that uses the library for something playful, or tells a piece of history.
- Phase, stretch: a part of the roadmap, and a group of its steps.
- Pool: ideas that have no place yet.

## Not known

- The stories come from summaries found by search. No original paper was opened. The years of Ritz, Wigner and Kalman are from memory.
- No side quest was tried, so whether a browser is fast enough for them is a guess.

## Links

- [The plan for linear algebra](https://pietroppeter.github.io/narry/devlog/the-plan-for-linear-algebra/)
- [Side quests](https://pietroppeter.github.io/narry/side-quests/)
- `quests.json` and `pictures.nim`, beside this file
