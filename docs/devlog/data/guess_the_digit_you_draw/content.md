<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Guess the digit you draw

```yaml
did:
  - {kind: added, part: posts, what: "A figure that reads the digit you draw"}
  - {kind: found, part: python, what: "scikit-learn runs on narry's arrays in a page, with nothing missing"}
  - {kind: rule, part: site, what: "Guideline for side quests: test a model on data from another source"}
```

## Point

The reader draws a digit, and a scikit-learn model on narry's arrays, in Python in the browser, guesses it. The first version failed because its training pictures were prepared in another way. Preparing the drawing in a similar way, and then learning from strokes drawn by our code, fixed it.

## Facts

- The model reads 97 of 100 digits right (more is better), on 8000 test digits by people it did not learn from.
- The three versions, on the same 8000 digits: scikit-learn's digits, drawing only scaled: 58 of 100. The same digits, drawing set upright and stretched: 80. De Jong's strokes drawn by our code, upright and stretched: 97.
- On scikit-learn's own digits, another fit, on 1200, got 96 of 100 of the others.
- Why 58: NIST's programs had normalized scikit-learn's digits (as tall as the picture, narrower). Our drawings were only made as large as the sheet, not stretched to one width or set upright.
- Why still 80: 13 people in Istanbul wrote those 1797 digits, in the 1990s, and they were scanned.
- A drawing becomes 8 by 8 numbers from 0 to 1: the share of touched squares in each 4 by 4 block of a 32 by 32 sheet.
- Model: PCA(30), PolynomialFeatures(2), LinearDiscriminantAnalysis, then a temperature found on 800 of the 4800 training digits, because the raw chances are far too sure.
- Its chances are right or a little low: guesses given 50 to 80 in 100 were right 75.1 in 100.
- It mixes up 4 and 9 most: 24 times in 8000.
- Colours: about nine pieces are rubbed out one at a time (occlusion), and the change in odds gives the colour.
- It always answers with a digit: a heart gets 9 (58 in 100) or 8 (35). A horizontal line gets 4 (99).
- Download: about 30 MB. In Node, in seconds (lower is better): start Python 1.7, unpack 3.3, import 5.3, read and learn 4.1, one answer 0.017.
- Learning takes 3.9 s with narry's arrays and 2.3 s with NumPy's, so narry is slower. Memory after both: 338 MB.
- narry had every function needed. Logistic regression was not used: in scikit-learn 1.8 (Pyodide's) it does not take other libraries' arrays.
- Lesson, now a side quest guideline: test a model on data from another source.

## Terms

- Temperature: one number that divides the scores, so the chances come closer or move apart and keep their order.

## Not known

- Whether NIST's programs set the digits upright: a guess, but it helped.
- How often it is right for a finger on glass: the test digits were written with a pen.

## Links

- Code: `guess.py`, `draw_them.py`, `speed.mjs`, `board.nim`, in this folder
- Data: https://github.com/edwin-de-jong/mnist-digits-stroke-sequence-data (CC BY-SA 3.0), https://doi.org/10.24432/C50P49
- Posts: `../../narry_in_pyscript.nim`, `../../a_playground_in_python.nim`
