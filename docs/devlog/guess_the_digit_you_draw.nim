## devlog: 27 Dec 2026 15:00 side.38 | Guess the digit you draw | Draw a digit with a finger. A scikit-learn model, running in this page, says which digit it is, how sure it is, and which strokes convinced it.
## kind: side
import std/[json, os, strformat, strutils]
import nimib
import ../blocks
import data/guess_the_digit_you_draw/board

nbInit
nb.usePost()
nb.builtWith("docs/playground/pyworker.nim", "Python in a worker beside the page, shared with the playground.")

let here = docsDir / "devlog" / "data" / "guess_the_digit_you_draw"
let checked = parseFile(here / "checked.json")
let speed = parseFile(here / "speed.json")
let examples = parseFile(here / "examples.json")
doAssert execShellCmd("cd " & quoteShell(docsDir.parentDir) & " && sh docs/devlog/data/guess_the_digit_you_draw/fetch.sh") == 0, "scikit-learn for Pyodide could not be fetched"

proc percent(name: string): string = wholeNumber(100 * checked[name].getFloat)
proc seconds(names: varargs[string]): string =
  var ms = 0.0
  for n in names: ms += speed[n].getFloat
  formatFloat(ms / 1000, ffDecimal, 1)
proc example(name: string): Answer = readAnswer(examples[name])
proc chance(name: string; digit: int): string = wholeNumber(100 * example(name).chances[digit])
proc part(first, last: string): string =
  ## The lines of guess.py from the one that begins with `first` up to the one that begins with `last`.
  let text = readFile(here / "guess.py")
  let a = text.find("\n" & first)
  let b = text.find("\n" & last, a + 1)
  doAssert a >= 0 and b > a, first
  text[a + 1 ..< b].strip
proc shown(name: string; digit = -1): string =
  let a = example(name)
  board(a.judged(if digit < 0: a.best else: digit), "A drawing, each piece in the color of what it said")

var bands = ""
for b in checked["bands"]:
  let (low, high) = (b["from"].getFloat, b["to"].getFloat)
  let name = if low == 0: "less than 50 in 100" elif high >= 1: "more than 99 in 100" else: &"{wholeNumber(100 * low)} to {wholeNumber(100 * high)} in 100"
  bands.add "| " & name & " | " & $b["digits"].getInt & " | " & formatFloat(100 * b["right"].getFloat, ffDecimal, 1) & " in 100 |\n"

# the pair of digits it mixes up most often
var (worst, wrote, said) = (0, 0, 0)
for i in 0 .. 9:
  for j in i + 1 .. 9:
    let n = checked["confused"][i][j].getInt + checked["confused"][j][i].getInt
    if n > worst: (worst, wrote, said) = (n, i, j)

doAssert example("closed").best == 4 and example("heart").best == 9 and example("three").best == 3

nbText: """
## Try it

Press *Wake it up*, then draw a digit from 0 to 9. The model guesses while you draw. When you lift your finger, the page cuts your drawing into about nine pieces of the same length, takes out each piece in turn and asks the model again. The colors show which pieces made the guess more likely, and which less.
"""

nbInteractive "digit", board(example("three").judged(3)), "Your drawing, and the chance that the model gives to each digit. Press a digit to see which strokes speak for it."
nbAppScript "data/guess_the_digit_you_draw/app.nim"

nbText: &"""
Your drawing stays in your browser: nothing is sent anywhere. The model is scikit-learn's, and its numbers are in arrays of narry, our array library for Nim, which Python can use too. It has not learned anything when you arrive: after *Wake it up*, your browser downloads {checked["learned"].getInt} pictures of digits and the model learns from them there.

Things to try:

- Draw a 4, then join its arms at the top. When does it become a 9?
- Draw a 7, then add a bar through the middle.
- Draw something that is not a digit.

## In short

- **The model reads {percent("right")} of 100 digits right.** It was tested on {checked["asked"].getInt} digits of MNIST, a well-known collection of handwritten digits, by people whose digits it did not learn from. That test ran on a computer and not in a browser, with the Python code that this page runs.
- **You can trust how sure it says it is.** When it gives its guess a chance of about 9 in 10, the guess is right about 9 times in 10.
- **The first version got {wholeNumber(100 - 100 * checked["oldAsDrawn"].getFloat)} of 100 wrong**, although such a model did well on pictures like the ones it had learned from. Those pictures were made in another way than the picture of your drawing.
- **scikit-learn runs unchanged on narry's arrays**, in Python, in a web page.

## A drawing becomes 64 numbers

A model takes numbers, and always the same count of them. So the page turns your drawing into a picture of 8 by 8 squares, each with a number from 0 to 1 for how much ink is in it.

Your finger leaves a list of points, and each step from one to the next is a short line. The page keeps these lines in one narry array of shape `(n, 2, 2)`: `n` lines, start and end, x and y.

Next, the page finds which squares the pen touches, on a sheet of 32 by 32. The pen is `PEN` = 5 squares thick, so a line touches a square if its nearest point is at most 2.5 from the middle of the square. The code of this page is Python, and `ny` is narry, with NumPy's names:

```python
{part("def near", "def pictures")}
```

The code has no loop. The {32 * 32} squares have shape `(1, 1024, 2)` and the starts of the lines `(n, 1, 2)`, so [broadcasting](../a-mandelbrot-set-broadcast/) compares every square with every line. `way` goes from the start of a line to its end, and `along` says how far along it the nearest point is, from 0 to 1.

A square of the sheet has ink if any of the lines touches it. The last step counts the touched squares in each block of 4 by 4 and divides by 16, which leaves 8 by 8 squares:

```python
{part("def pictures", "def segments")}
```

## The first version failed because its training pictures were made in another way

scikit-learn comes with 1797 handwritten digits. They are 8 by 8 pictures too, so they were the obvious choice. A model that learned from 1200 of them got {percent("oldAtHome")} of 100 of the others right.

Then the same kind of model learned from all 1797, and we tested it on digits drawn stroke by stroke, like yours. They come from MNIST: Edwin de Jong turned its pictures back into pen strokes, each a list of points. We drew {checked["asked"].getInt} of these digits with the code that draws yours, and the model got {percent("oldAsDrawn")} of 100 right.

A text file that comes with the 1797 digits explains the difference. Before they became 8 by 8 squares, programs of NIST, the American National Institute of Standards and Technology, had brought them to a standard form. We could see this in the pictures: nearly every digit is as tall as the picture and narrower than it. We had only made each drawing as large as the sheet, without stretching it to one width.

We guessed, without confirming it, that those programs had also removed the slant of the digits. Doing it to a drawing helped:

```python
{part("def upright", "def in_the_box")}
```

`upright` finds the leftmost point in the top 2% of the drawing and in the bottom 2%. (`y` grows downward, so the top has the smallest `y`.) `lean` is the horizontal distance between the two, divided by the height of the drawing, and kept between -0.8 and 0.8. The last line moves each point sideways in proportion to its `y`, which brings the top point above the bottom one, unless `lean` was cut off.

After `upright`, another function, `in_the_box` in the file `guess.py` at the foot of this page, stretches the digit to a fixed height and width, but leaves a very narrow one, such as a 1, narrow. With both steps, the same model got {percent("oldAbroad")} of 100 right.

The other {wholeNumber(100 - 100 * checked["oldAbroad"].getFloat)} were still wrong, and two differences were left. The 1797 digits were written by only 13 people, in Istanbul, in the 1990s, and other people may write their 1 and their 7 in other ways. Also, they were scanned from paper, while the page draws your strokes itself.

So the model now learns from {checked["learned"].getInt} other digits of de Jong's, the first of the part of MNIST that is meant for learning, drawn with the page's code. Other people wrote them than wrote the test digits. The model gets {percent("right")} of 100 right.

The second column of the table says how a drawing is prepared for the model:

| What it learned from | Your drawing is | Right, of 100 |
|---|---|---|
| scikit-learn's digits | only made as large as the sheet | {percent("oldAsDrawn")} |
| scikit-learn's digits | set upright and stretched | {percent("oldAbroad")} |
| de Jong's strokes, drawn by our code | set upright and stretched | **{percent("right")}** |

All three were tested on the same {checked["asked"].getInt} digits.

## The model has three steps and a correction

This function makes the model. `X` holds a picture in each row, and `y` the digits that they show:

```python
{part("def learn", "def pieces")}
```

All its parts are scikit-learn's:

1. **PCA**, principal component analysis, finds the 30 patterns of ink that tell most about how the pictures differ. Each picture becomes 30 numbers, one for each pattern.
2. **PolynomialFeatures** adds every product of two of these numbers. So the model can react when two patterns appear together, and not only to each one alone.
3. **LinearDiscriminantAnalysis** treats the pictures of each digit as a cloud of points, and finds which of the ten clouds a drawing is closest to.

The correction is needed because these steps alone are far too sure. So the three steps learn from only the first {checked["learned"].getInt - 800} of the {checked["learned"].getInt} digits. On the last 800, `CalibratedClassifierCV` finds one number, called a *temperature*. The model's scores are divided by it before they become chances, which moves the chances closer together or further apart but keeps their order. `FrozenEstimator` keeps the three steps unchanged meanwhile.

All the arrays are narry's. scikit-learn asks for the functions of the [Array API standard](https://data-apis.org/array-api/latest/), which array libraries agree on, and narry has them.

## Its chances are right, or a little too low

A weather forecast is honest if it rains on 7 of the 10 days for which it said 70 percent. We tested the model in the same way. Each row says how many of the guesses with such a chance were right:

| The chance it gave | Guesses | Right |
|---|---|---|
{bands}
In the middle ranges the chances are a little too low. In the second row, the model gave {wholeNumber(100 * checked["bands"][1]["said"].getFloat)} on average, and {wholeNumber(100 * checked["bands"][1]["right"].getFloat)} were right. The model mixes up {wrote} and {said} most: {worst} times in {checked["asked"].getInt}.

Here is a 4 with its top closed. The model gives 4 a chance of {chance("closed", 4)} in 100, the 9 {chance("closed", 9)}, and the 7 {chance("closed", 7)}. The colors show why it says 4:
"""

nbSvg shown("closed"), "Which pieces speak for a 4. Purple speaks for it, blue against it. A thicker piece counts more."

nbText: """
In the next figure, the colors of the same strokes show what speaks for a 9:
"""

nbSvg shown("closed", 9), "The same drawing, with the colors for a 9."

nbHowMade &"""
If a 4 becomes less likely without a piece, that piece spoke for the 4.

The whole drawing and the ones with a piece missing go to the model together, each on a sheet of its own. `kept` says which steps of the pen are on each sheet: the first sheet has all of them, and every other sheet leaves out one piece. `touched` says which squares each step touches. Their matrix product then gives the ink on every sheet:

```python
{part("def answer", "def begin")}
```

How much a piece counts is measured in odds, the chance of a digit divided by the chance that it is another. From 98 to 99 in 100 the odds double, as they do from 50 to 67, so the two steps count the same. `examples.py` made the drawings, and `judged` in `board.nim` chooses the colors. Both files are at the end of the page. The method is an old one, known as *occlusion*: hide a part and see what changes.
"""

nbText: &"""
The colors show only what happens when one piece is missing. If two pieces tell the model the same thing, it can do without either, so both look unimportant. That is why a clear digit is often mostly gray, the color of a piece that counts little.

## It always answers with a digit, even for a heart

We drew a heart. The model said 9, with a chance of {chance("heart", 9)} in 100, or 8, with {chance("heart", 8)}. It knows only ten answers, and their chances always add up to 100, so it cannot say that a drawing is not a digit. A horizontal line is worse: the model says 4, with a chance of 99 in 100.

Its chances were corrected and tested on digits. For any other drawing they mean nothing.

## What the page downloads, and how long it takes

*Wake it up* downloads about 30 MB: Python, NumPy, SciPy, scikit-learn, narry and the digits to learn from. Your browser keeps them for the next time. After the download, the rest took this long on our computer:

| | Seconds |
|---|---|
| Start Python | {seconds("python")} |
| Unpack the libraries | {seconds("packages")} |
| Import them | {seconds("imports")} |
| Read the digits and learn | {seconds("read", "learn")} |
| **Answer once**, with every piece rubbed out in turn | {formatFloat(speed["twentyAnswers"].getFloat / 20000, ffDecimal, 3)} |

We measured this in Node, which runs JavaScript with the same engine as Chrome. Which processor it was, we did not write down. Learning took {seconds("learn")} seconds with narry's arrays and {seconds("learnFromNumPy")} with NumPy's, so narry is slower here. After both, Python was using {speed["megabytesOfMemory"].getInt} MB of memory.

Python runs in a *worker*, a second program beside the page. So you can draw while Python starts or the model computes. The code that starts the worker is shared with [a playground for Python](../a-playground-in-python/), which was built at the same time.

## What this taught narry

- **narry had every function that this needed**, for the model, the correction and the drawing, and scikit-learn needed no change. [A logistic regression](../a-logistic-regression-like-scikit-learns/), a model that gives each square a weight for each digit, would have been the first choice. But Pyodide, the page's Python, has scikit-learn 1.8, where it does not take other libraries' arrays yet.
- **narry is slower than NumPy when this model learns.** When this post was written, we planned to measure narry's speed before version 0.3. That work can start from `speed.mjs`, the script behind the table of times, in the fold at the foot of this page.
- **Test a model on data from another source.** Two fits of the same kind of model got {percent("oldAtHome")} of 100 right on digits from their own collection, and {percent("oldAsDrawn")} on drawn ones. The guidelines for our [side quests](../../about-side-quests/), playful projects such as this one, now ask for such a test.
- **What was checked, and where.** MNIST keeps 10,000 digits apart for tests. We used the first 2000 to choose the steps of the model, and the other {checked["asked"].getInt} to test it. We tried the figure in Chromium, in the size of a phone, and in Safari on a Mac. All the test digits were written with a pen. Nobody has measured yet how well the model reads fingers on glass.

## Sources

- [MNIST digits stroke sequence data](https://github.com/edwin-de-jong/mnist-digits-stroke-sequence-data), by Edwin D. de Jong, from the [MNIST digits](http://yann.lecun.com/exdb/mnist/) of Yann LeCun, Corinna Cortes and Christopher J.C. Burges. CC BY-SA 3.0, and so are the {checked["learned"].getInt} pictures made from it (`drawings.txt`).
- [Optical Recognition of Handwritten Digits](https://doi.org/10.24432/C50P49), by E. Alpaydin and C. Kaynak, with the note on how the pictures were made. These are the digits of scikit-learn.
- scikit-learn on [the Array API](https://scikit-learn.org/stable/modules/array_api.html) and on [calibration](https://scikit-learn.org/stable/modules/calibration.html).
- [narry in PyScript](../narry-in-pyscript/), which brought narry to Python in a page.
"""
nbSave
