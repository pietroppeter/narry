## devlog: 27 Dec 2026 15:00 side.38 | Guess the digit you draw | Draw a digit with a finger. Python, in this page, says which one it is, how sure it is, and which strokes convinced it.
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
  board(a.judged(if digit < 0: a.best else: digit), "A drawing, each piece in the colour of what it said")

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

Press the button, then draw a digit from 0 to 9. It guesses while you draw. When you lift your finger, the colours show which pieces of your drawing counted.
"""

nbInteractive "digit", board(example("three").judged(3)), "scikit-learn guesses your digit from narry's arrays, in your browser. Press one of the ten digits to see which strokes speak for it."
nbAppScript "data/guess_the_digit_you_draw/app.nim"

nbText: &"""
Your drawing stays in your browser. Nothing is sent anywhere.

Things to try:

- Draw a 4, then join its two arms at the top. When does it become a 9?
- Draw a 7, then add a bar through the middle.
- Draw something that is not a digit.

## In short

- **It reads {percent("right")} of 100 digits right**, on {checked["asked"].getInt} digits by people it did not learn from.
- **Its doubts can be trusted.** When it says 9 in 10, it is right about 9 times in 10.
- **The first version got {wholeNumber(100 - 100 * checked["oldAsDrawn"].getFloat)} of 100 wrong**, with a model that did well on its own test. The model was fine. The pictures it had learnt from were made in another way than yours.
- **scikit-learn runs unchanged on narry's arrays**, in Python, in a web page.

## From a finger to 64 numbers

A model cannot look at a drawing. It wants numbers, always as many. So your drawing becomes a picture of 8 by 8 squares, each with a number from 0 to 1: how much ink is in it.

Your finger leaves a list of points. Each step from one point to the next is a short line. narry keeps them in one array of shape `(n, 2, 2)`: `n` lines, from and to, x and y. The question is then which squares of the sheet the pen touches. That is a distance: from the middle of a square to the nearest point of a line.

```python
{part("def near", "def pictures")}
```

There is no loop. The {32 * 32} squares have shape `(1, 1024, 2)` and the lines `(n, 1, 2)`, so [broadcasting](../a-mandelbrot-set-broadcast/) compares every square with every line. `along` is how far along the line the nearest point is, from 0 to 1.

The sheet has 32 by 32 squares. The last step counts the touched ones in each block of 4 by 4, which leaves 8 by 8:

```python
{part("def pictures", "def segments")}
```

## Why the first version failed

scikit-learn comes with 1797 handwritten digits, in just this form. It is the obvious place to learn from, and a model does well there: it learns from 1200 of them and gets {percent("oldAtHome")} of 100 of the others right.

Then we gave it digits drawn as you draw them, stroke by stroke. It got {percent("oldAsDrawn")} of 100 right.

The answer was in a text file that comes with the data. The digits had gone through programs of NIST, an American institute for measures, before they became 8 by 8. In the pictures, nearly every digit is as tall as the sheet and narrower than it. We guessed that they had been set upright too, and it helped, so we do the same to a drawing:

```python
{part("def upright", "def in_the_box")}
```

`upright` pushes the rows sideways until the left end of the top is above the left end of the bottom. After it, another function stretches the digit to one size. With both, the same model gets {percent("oldAbroad")} of 100.

One in five is still wrong. Those 1797 digits were written by only 13 people, in Istanbul, in the 1990s. Others write their 1 and their 7 in other ways. And our pen is not their scanner.

So we changed what it learns from. Edwin de Jong turned the famous MNIST digits back into pen strokes, point by point. We draw {checked["learnt"].getInt} of them with the same code that draws yours, and it learns from those. Now it gets {percent("right")} of 100.

| What it learnt from | Your drawing is | Right, of 100 |
|---|---|---|
| scikit-learn's digits | only made as large as the sheet | {percent("oldAsDrawn")} |
| scikit-learn's digits | set upright and stretched | {percent("oldAbroad")} |
| digits drawn by our own pen | set upright and stretched | **{percent("right")}** |

All three rows were asked about the same {checked["asked"].getInt} digits. The people who wrote them are not the ones it learnt from.

## The model

```python
{part("def learn", "def pieces")}
```

It has three steps and a correction, all from scikit-learn:

1. **PCA** finds the 30 patterns that tell most about the 64 squares. A digit becomes 30 numbers.
2. **PolynomialFeatures** adds every product of two of them. Now the model can say *ink here and ink there*, not only *ink here*.
3. **LinearDiscriminantAnalysis** gives each digit a cloud of points, and asks which cloud the drawing is closest to.

Then comes the correction. The model alone is far too sure of itself. So 800 digits are kept aside, and `CalibratedClassifierCV` finds one number on them, called a *temperature*: every score is divided by it, so the chances move closer together or further apart. The order of the guesses stays the same.

`FrozenEstimator` means that the correction does not teach the model again. Everything that goes in and out is an array of narry's: scikit-learn asks for the functions of the [Array API standard](https://data-apis.org/array-api/latest/), and narry has them.

## Can you trust its doubts?

A weather forecast is honest if it rains on 7 of the 10 days for which it said 70 percent. We asked the same of this model:

| It said | How often | It was right |
|---|---|---|
{bands}
It is even a little too modest in the middle. The two digits it mixes up most are {wrote} and {said}: {worst} times in {checked["asked"].getInt}.

Here is a 4 with its top closed. It says 4 with {chance("closed", 4)} in 100, 9 with {chance("closed", 9)}, and 7 with {chance("closed", 7)}. The colours answer the question *why a 4?*
"""

nbSvg shown("closed"), "Which pieces speak for a 4. Purple speaks for it, blue against it, and a thicker piece says more."

nbText: """
And these are the same strokes with the question *why a 9?*
"""

nbSvg shown("closed", 9), "The same drawing, asked about a 9."

nbHowMade &"""
The drawing is cut into about nine pieces of the same length. Each piece is rubbed out in turn, and the model is asked again. If a 4 becomes less likely without a piece, the piece spoke for the 4.

All the questions go in one array. `kept` says which steps of the pen each sheet keeps: the first keeps all, every other one leaves out a piece. One matrix product then gives every sheet its ink:

```python
{part("def answer", "def begin")}
```

How much a piece counts is measured in odds: from 98 to 99 in 100 is as large a step as from 50 to 67. The drawings were made by `examples.py`, and the colours are given by `judged` in `board.nim`. Both are at the end of the page. The idea is an old one, known as *occlusion*: hide a part and see what changes.
"""

nbText: &"""
Read the colours with some care. They say what happens when one piece is missing. If two pieces say the same thing, each alone looks unimportant. That is why a clear digit is often mostly grey.

## It always gives an answer

We drew a heart. It said 9, with {chance("heart", 9)} in 100, or 8, with {chance("heart", 8)}. It only knows ten answers, and its ten chances always add up to 100. A line lying down is worse: it says 4, and is sure.

Its doubts are honest for digits, because they were measured on digits. They mean nothing for anything else.

## In your browser

The button fetches about 30 MB: Python, NumPy, SciPy, scikit-learn, narry and the digits. Your browser keeps them for the next time. On our computer, waking up took this long, without the download:

| | Seconds |
|---|---|
| Start Python | {seconds("python")} |
| Unpack the libraries | {seconds("packages")} |
| Import them | {seconds("imports")} |
| Read the digits and learn | {seconds("read", "learn")} |
| **One answer**, with every piece rubbed out in turn | {formatFloat(speed["twentyAnswers"].getFloat / 20000, ffDecimal, 3)} |

Learning from narry's arrays took {seconds("learn")} seconds, and from NumPy's {seconds("learnFromNumPy")}. It needs {speed["megabytesOfMemory"].getInt} MB of memory. These were measured in Node, which has Chrome's engine.

Python runs in a *worker*, a second program beside the page. So you can draw while it wakes up, and the line follows your finger while it thinks. That part is shared with a playground for Python that is being built at the same time.

## What this taught narry

- **Nothing was missing.** The model, the correction and the drawing use only what narry has, and scikit-learn needed no change. A logistic regression would have been the first choice, but in scikit-learn 1.8, the one Pyodide has, it does not take other libraries' arrays yet.
- **Learning is where narry is slower than NumPy here.** The step that measures narry before 0.3 has a real program to start from: `speed.mjs`, at the end of the page.
- **Test on data from somewhere else.** {percent("oldAtHome")} of 100 at home was {percent("oldAsDrawn")} abroad. This is now a guideline for [side quests](../../about-side-quests/).
- **What was checked, and where.** The recipe was chosen on 2000 digits, and the numbers above come from {checked["asked"].getInt} others. The figure was tried in Chromium, in the size of a phone, and in Safari on a Mac. The digits it was asked were written with a pen. Nobody has yet measured how it does with fingers on glass.

## Sources

- [MNIST digits stroke sequence data](https://github.com/edwin-de-jong/mnist-digits-stroke-sequence-data), by Edwin D. de Jong, from the [MNIST digits](http://yann.lecun.com/exdb/mnist/) of Yann LeCun, Corinna Cortes and Christopher J.C. Burges. CC BY-SA 3.0, and so are the {checked["learnt"].getInt} pictures made from it (`drawings.txt`).
- [Optical Recognition of Handwritten Digits](https://doi.org/10.24432/C50P49), by E. Alpaydin and C. Kaynak, with the note on how the pictures were made. These are the digits of scikit-learn.
- scikit-learn on [the Array API](https://scikit-learn.org/stable/modules/array_api.html) and on [calibration](https://scikit-learn.org/stable/modules/calibration.html).
- [narry in PyScript](../narry-in-pyscript/), which brought narry to Python in a page.
"""
nbSave
