<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Decomposing a picture

```yaml
did:
  - {kind: found, part: solvers, what: "The singular value decomposition writes a simple picture with few numbers, and noise with nearly all"}
```

## Point

Any picture is a sum of simple pictures, each a column of numbers times a row of numbers. The singular value decomposition gives the best ones, the strongest first. A drawing needs few of them, noise nearly all.

## Facts

- The pictures have 72 rows and 96 columns. A part is 168 numbers, the picture 6,912 pixels, so from 42 parts on the parts take more numbers than the pixels.
- Parts to come within 5 greys of 256, and until nothing is missing: plaid 2 and 2, mosaic 7 and 9, the bay (a drawing) 14 and 52, noise 66 and 72.
- A plaid is a column and a row, so two parts. The mosaic has few different rows. In the bay neighbouring rows are similar. In noise no row says anything about another.
- The first part can be found without `svd`: take the best column for a row, then the best row for that column, again. After three rounds it is 0.0009 greys from the one of `svd`.
- No sum of k parts comes closer than the first k of the decomposition (Schmidt, 1907). 300 other sums of three parts all came out worse.
- A white bar is one part upright, and needs 20 parts to come within 10 greys when turned by 45 degrees. A slanted smooth wave needs 3 parts, a slanted wave with sharp edges 58.
- For a bay with noise, the first 5 parts are 18.6 greys from the clean bay and the whole noisy picture 37.9, less being better: the bay is in a few heavy parts, and noise spreads over all.
- The heaviest part of random numbers with spread σ in an m by n table weighs about σ(√m + √n): 2.74 here, and 2.59 was measured.
- History, after Stewart: Beltrami 1873, Jordan 1874, Sylvester 1889, Schmidt 1907, Eckart and Young 1936. After Moler: Golub and Kahan 1965, the first effective way to compute it.
- `svd` of the bay takes 0.65 ms on C and 2.7 in a browser.

## Terms

- Outer product: every number of a column times every number of a row.
- Part: one such product in the sum. Its weight is its singular value.
- Rank: how many outer products a table needs.
- Off by: the root of the mean of the squared differences, in greys of 256.

## Not known

- The best number of parts was found by looking at the clean bay, and holds for this noise and this bay.
- All pictures are drawn; no photograph was tried.
- The papers of Beltrami, Jordan, Sylvester and Schmidt were not read, and only the abstract of Andrews and Patterson.

## Links

- `parts.nim`, `pictures.nim`, `check.nim`, `oracle.py`, `measured.json`, here
- [Stewart's history](https://jontalle.web.engr.illinois.edu/Public/Steward-SVD-History.93.pdf)
- [Professor SVD](https://www.mathworks.com/company/technical-articles/professor-svd.html)
- Decisions 0092 and 0097
