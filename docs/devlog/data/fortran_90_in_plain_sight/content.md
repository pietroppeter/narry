<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Fortran 90, the array language in plain sight

```yaml
did:
  - {kind: found, part: posts, what: "All 28 array examples of the Fortran 90 standard give the same answers in narry"}
```

## Point

Fortran 90, the standard of 1991, let programs work on whole arrays. We ran its examples in gfortran and in narry, read the committee's minutes, and found that its longest example, a model of a magnet, does the opposite of what the text expects.

## Facts

- All 28 examples give the same answers in both. 15 are the same line under other names; 13 are written another way.
- Of Fortran 90's 24 array functions, the Array API standard has 10, has 9 without something that Fortran's have (6 of them lack the `MASK` argument), and lacks 5: `EOSHIFT`, `UNPACK`, `LBOUND`, `UBOUND`, `ALLOCATED`.
- `CSHIFT` by 2 turns a list to the left, `roll` by 2 to the right.
- `MAXVAL` of nothing is the most negative number; NumPy and narry fail.
- `Z (U, W)` with two lists is a block. NumPy takes pairs. narry refuses two lists in brackets and has `blockAt` and `pointsAt`.
- John Reid, of the committee, wrote in 1992 that the design was much influenced by the ICL DAP, a computer of 64 by 64 processors. The spelling is closest to the Fortran of the Burroughs Scientific Processor. No source says that one came from the other.
- A survey by John R. Rice of January 1980 uses "broadcast" for a scalar, fifteen years before Python's mailing list.
- `IDENTIFY` could name a diagonal with no copy. It was removed in 1988, 34 to 1. Strides can do it.
- The Ising program flips an arrow when three or fewer of its six neighbours agree with it, all arrows at the same moment. In a 12 by 12 by 12 cube the pairs of neighbours that agree went from 51% to 18% in 200 turns: a chessboard. Two neighbours that disagree, each also at odds with most of its neighbours, both flip, and disagree again.
- Repair: colour the cube as a chessboard and update one colour, then the other. In a 24 by 24 by 24 cube 94% agree after 20 turns.
- narry: the roadmap asks for a diagonal that is a view; there is no `MASK` argument.

## Terms

- `MASK`: a table of true and false that says which items count.
- X3J3: the American committee that wrote the text. WG5: the international experts.
- Ising model: a magnet as a grid of arrows, each up or down.

## Not known

- Why a random start ends in a chessboard and not in agreement was seen, not worked out.
- One cube size and one set of chances were tried with the program as printed.
- The American committee's own minutes were not read, only reports by British members.

## Links

- Data: `examples.f90`, `notes.nim`, `functions.json`, `committee.json`, `lineage.json`, `ising.f90`, `ising.nim`
- The standard: https://wg5-fortran.org/N001-N1100/N692.pdf
- Posts: `../../the_first_arrays.nim`
