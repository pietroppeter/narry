<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A planet lost, and found with least squares

```yaml
did:
  - {kind: added, part: posts, what: "A least squares fit of the orbit of Ceres from Piazzi's nineteen sightings of 1801"}
```

## Point

Piazzi followed Ceres for six weeks in 1801, and then it was lost behind the sun. narry fits an ellipse to his nineteen sightings with least squares, in the browser too. Ten months later that ellipse is 0.9° from the place where Ceres was found.

## Facts

- An orbit is six numbers (a place and a speed). Nineteen nights give thirty-eight angles.
- Method: start from a circle at 2.8 times the earth's distance, compute the misses and their slopes (twelve changed orbits in one array), take a step with `pinv`. Three steps are enough.
- The best ellipse misses the sightings by 3.7″ (root mean square). SciPy, with other formulas, finds the same orbit to six decimals.
- Distance from the place found on 7 December 1801 (smaller is better): Gauss's fourth ellipse 0.2°, ours 0.9°, the best circle 10.2°, the circular orbit of the journal's November issue 8.6°.
- Sixty fits to simulated errors of 4.0″ spread by 0.33° in longitude. Our 0.9° is 2.6 times the computed uncertainty (0.35°), so the errors alone hardly explain it. With a modern formula for the sun it is 0.68°.
- The angle between the orbit and the earth's (10.6°) helps: without it the December longitude would be 2.1 times as unsure.
- With the last latitude wrong by 120″, least squares is 5.0° off and least sizes (the sum of the misses without squares) 1.4° off, and least sizes stays there up to 600″. On the true sightings it meets six of the thirty-eight angles almost exactly.
- Gauss's reasons for squares in 1809: the other even powers are more complicated, and for errors on a bell curve least squares gives the most probable orbit.
- The journal of December 1801 describes ellipses through three sightings, corrected against all of them. It does not mention squares. Legendre printed least squares in 1805; Gauss wrote in 1809 that he had used it since 1795.
- For narry: many orbits in one array replaced a derivative; `remainder(x, 360.0)` did not compile and was filed; `pinv` stood in for `lstsq`; Nim, Nimony and JavaScript give the same orbit.

## Terms

- **Least squares**: choose the orbit with the smallest sum of squared misses.
- **Least sizes**: the same with absolute values, the rule of Boscovich and Laplace.
- **Miss**: the seen angle minus the computed one, in seconds of arc (″).
- **`pinv`**: the pseudoinverse, which solves each least squares step.

## Not known

- Whether Gauss used least squares in 1801: the sources read neither show it nor exclude it. Later historians were not read.

## Links

- Code: `orbit.nim`, `study.nim`, `check.nim`, `oracle.py` in this folder
- [Sightings and Gauss's ellipses, 1801](https://archive.org/details/bub_gb_MZwAAAAAMAAJ), [the finding, 1802](https://archive.org/details/bub_gb_x3EEAAAAQAAJ)
- [Gauss, 1809, in English](https://archive.org/details/motionofheavenly00gausrich), [Legendre, 1805](https://archive.org/details/nouvellesmthode00legegoog)
