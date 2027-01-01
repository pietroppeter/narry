<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# You cannot hear the shape of a drum

```yaml
did:
  - {kind: added, part: posts, what: "Two drums of different shapes with the same tones, computed on a grid"}
```

## Point

One cannot hear the shape of a drum: two different shapes can have all their tones in common. The post proves this on a grid, and computes the L-shaped drum of MATLAB's logo.

## Facts

- Mark Kac asked the question in 1966. Carolyn Gordon, David Webb and Scott Wolpert answered no in 1992 with two flat shapes, each made of seven copies of half a square.
- On a grid a drum is a table: 4 on the diagonal, −1 for each pair of neighbours. Its eigenvalues are the squares of the pitches.
- On any grid that fits the triangles the two drums have the same eigenvalues. The smallest pair has six points each: 4 − √3, 3, 4, 4, 5, 4 + √3.
- The grid is slow to come near a real skin, because of the corners that point inwards: with 3441 points the lowest eigenvalue is 0.14% too high.
- Measured with microwaves in metal boxes (1994), the pair agrees within 0.2%; with thin films (1999), within about 1% in the rows shown.
- The proof (transplantation): each triangle of drum B gets three pieces of a movement of drum A, some upside down, added up. For points this is a table `C` of 0, 1 and −1, and `C ∙ A == B ∙ C` holds in whole numbers, with full rank, for 189 points.
- The area and the length of the edge can be heard. From the 100 lowest tones of drum A: 14.2 and 21.3; the true values are 14 and 20.5.
- The same tones are not the same sound: the place that is hit decides how loud each tone is. In a second pair (Buser, Conway, Doyle, Semmler, 1994; 21 triangles each) one spot on each drum, where six triangles meet, gives the same sound.
- A first draft of the second pair let points pull each other across an edge. The lowest eigenvalues were 2.975 and 2.952, close not equal: that showed the mistake.
- For the L, 705 grid points give 9.674 for the lowest eigenvalue. Twelve waves that are already still along the inner corner give 9.63972384, eight digits. The logo uses only the first two waves.

## Terms

- **Mode**: a way of moving in which every point swings at one pitch.
- **Eigenvalue**: here, the square of a mode's pitch.
- **Transplantation**: building a mode of one drum from pieces of a mode of the other.
- **Homophonic**: two drums that sound the same when each is hit at its special spot.

## Not known

- Nobody has listened to the drums yet: their samples were compared.
- We know of no published tones for drums C and D.

## Links

- Kac: https://www.math.ucdavis.edu/~hunter/m207b/kac.pdf
- Gordon, Webb, Wolpert: https://arxiv.org/abs/math/9207215
- Buser and others: https://arxiv.org/abs/1005.1839
- Giraud and Thas: https://arxiv.org/abs/1101.1239
- Moler: https://www.mathworks.com/company/technical-articles/the-mathworks-logo-is-an-eigenfunction-of-the-wave-equation.html
