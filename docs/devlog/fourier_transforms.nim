## devlog: 26 Dec 2026 05:30 build.23 | Fourier transforms | The fourteen names of the standard's `fft` extension, in plain Nim: for any length, on every backend, as exact as NumPy's, and with the time each choice bought.
## kind: build
import std/[strutils, strformat, json, os, math, algorithm]
import nimib, tabelline, tabelline/nimib
import narry
import ../blocks, ../site
import data/fourier_transforms/pictures

nbInit
nb.usePost()
nb.builtWith("src/narry/fourier.nim", "the functions a user calls")
nb.builtWith("src/narry/waves.nim", "the transforms, on rows of floats")
nb.builtWith("tests/test_fourier.nim", "the test, on every backend")

let here = docsDir / "devlog" / "data" / "fourier_transforms"
let speed = parseFile(here / "speed.json")["times"]
let far = parseFile(here / "accuracy.json")["rows"]

proc ns(program, name: string): float = speed[program][name].getFloat
proc short(x: float): string = (if x >= 100: $int(round(x)) else: formatFloat(x, ffDecimal, 1))
proc beside(name: string; program = "gcc"): string = short(ns(program, name) / ns("numpy", name))
proc worst(names: varargs[string]): float =
  for r in far:
    for name in names: result = max(result, r[name].getFloat)
proc middle(name: string): float =
  var all: seq[float]
  for r in far: all.add r[name].getFloat
  all.sort
  all[all.len div 2]

var cases = 0
for f in walkFiles(docsDir.parentDir / "reference" / "values" / "*fft*_values.nim"):
  for line in lines(f):
    if line.startsWith("case "): inc cases
doAssert cases > 2000, $cases

nbText: &"""
narry, our array library for Nim, now has the fourteen Fourier functions of the Array API standard, the list of functions that narry follows: `fft` and `rfft`, their ways back (`ifft`, `irfft`), the same along several axes, and what goes with them, such as `fftfreq` and `fftshift`. All the code on this page is Nim, except where a block says Python. The methods are the textbook ones, and the code of the transforms is our own, in the file `src/narry/waves.nim`. It works on plain rows of floats, and narry's arrays go in and come out.

- **They agree with NumPy** on {insertSep($cases, ',')} stored cases, on every backend (the part of narry that holds the numbers of an array and computes with them), on Nim 2, on Nimony (the new Nim compiler) and on JavaScript. Every length is fast, a prime one too.
- **They are as exact as NumPy's.** The farthest answer found is {short(worst("c", "c_real", "js", "js_real"))} roundings of its largest number from the true one (a rounding is the relative precision of a float, 2.2e-16); NumPy's is {short(worst("numpy", "numpy_real"))}.
- **They are mostly slower than NumPy's**, which are C++. For 125 signals of 512 numbers in one call, narry takes {beside("many-rfft-125x512")} times as long as NumPy when they are real and {beside("many-fft-125x512")} times when complex; for one complex signal of 1,024 numbers {beside("one-fft-1024")} times, and for a picture of 512 by 512 {beside("picture-rfftn-512x512")}. In JavaScript the same four take
  {beside("one-fft-1024", "js")} to {beside("many-rfft-125x512", "js")} times as long as NumPy. We measured this before writing the post, on a shared machine with an Intel processor (its model was not noted down), with one thread, and ran the JavaScript in Node.
- **One call copied from NumPy may need a change**: `fftn` takes `axes` before `s`, the lengths, and NumPy the other way around ([a question at the end](#one-order-that-is-not-numpy-s)).

## What a transform says

A signal is a list of numbers in time. It can also be written as a sum of waves, each with a pitch (how many times it goes around) and a strength. The Fourier transform finds them. Here is a second of sound, made of two waves:
"""

nbCode:
  let t = arange(200) / 200.0
  let sound = sin(2.0 * pi * 5.0 * t) + sin(2.0 * pi * 12.0 * t) / 3.0
  let waves = rfft(sound)
  let strength = abs(waves) / 100.0
  let pitch = rfftfreq(200, d = 1.0 / 200.0)
  echo pitch[strength > 0.1]
  echo round(strength[strength > 0.1] * 1000.0) / 1000.0

nbSvg wavesPicture(values(sound).f, values(strength[0 .. 24]).f), "**One signal, two ways.** Above, two hundred numbers in time. Below, the first 25 numbers of its transform: a wave that goes around 5 times, and one a third as strong that goes around 12 times. Nothing else is there."

nbHowMade """
The signal and its strengths are the arrays of the code above. The drawing is SVG, written as text:
""" & codeOf("pictures.nim", "wavesPicture") & """

The strength is the size of each complex number divided by half the length, because a real wave of size one gives a number of size `n/2`.
"""

nbText: """
Each number of the answer is complex: its size is the strength of the wave, and its angle is where the wave starts. The definition is short. Number `k` of the answer is the signal, times a wave that goes around `k` times, added up. With all the waves in a table, one in each row, the whole transform is one matrix product (`∙`). The last line prints the largest difference from the answer of `fft`:
"""

nbCode:
  let n = 12
  let x = randomState(3).uniform(-1.0, 1.0, [n])
  let turns = 2.0 * pi / float(n) * outer(arange(n), arange(n))
  let circle = complex(cos(turns), -sin(turns))
  let slow = circle ∙ astype(x, dtComplex128)
  echo toFloat(max(abs(slow - fft(x))))

proc perPass(n: int): int =
  var left = n
  while left > 1:
    result += 1
    left = left div 4

nbText: &"""
That is `n` products for each of `n` numbers. For a signal of 1,024 it is about a million, and for one of a million numbers a million million. The fast way does the same in a few passes over the signal.

## Passes

Take every second number of the signal, and transform that half; then the other half. The two answers have everything that is needed: the full answer is their sum and their difference, after the second one has been turned: its number `k` is multiplied by the point that lies `k` twelfths of the way around the circle. In the code, `x[1 .. ^1|2]` is NumPy's `x[1::2]`, and the last line prints the difference from `fft` again.
"""

nbCode:
  let evens = fft(x[0 .. ^1|2])
  let odds = fft(x[1 .. ^1|2])
  let k = arange(6)
  let turned = odds * complex(cos(2.0 * pi / 12.0 * k), -sin(2.0 * pi / 12.0 * k))
  let joined = concat([evens + turned, evens - turned])
  echo toFloat(max(abs(joined - fft(x))))

nbText: &"""
Each half can be cut again, and so on down to single numbers. Each round of cuts is one pass over the signal. Cutting in four at a time needs fewer products still, and 1,024 numbers, which are 4 × 4 × 4 × 4 × 4, take {perPass(1024)} passes. A length that has threes and fives in it is cut in three and in five.
Our passes are written the way T. G. Stockham arranged them: each reads one row and writes another, and the answer comes out in order, with no shuffling at the end, which passes that write over their own input need. This is the inner loop of the pass that cuts in two, the smallest:
""" & codeOf("src/narry/waves.nim", "two") & """

`x` is read and `y` written; the real and the imaginary parts are rows of their own (`xr` and `xi`), so the loop is on floats. The two numbers that are added and subtracted stand `step` apart, and `wr` and `wi` are the point of the circle that turns the second result. Here the turn comes after the subtraction, not before it as in the example above; both ways give the transform. The loop over `q` does the same arithmetic on numbers that stand side by side, so a C compiler does several at a time.

`a` is the place where the loop starts to read, and `b` where it starts to write. `s` is how many numbers stand side by side. It is 1 in the first pass of a single signal, and each pass multiplies it by the number of parts it cuts in.

A length takes one of two ways:
"""

nbMermaid("""flowchart TD
  A["signals of n numbers"] --> R{"real, and<br>n even?"}
  R -->|yes| F["fold: two real numbers<br>make one complex, n is halved"]
  R -->|no| B
  F --> B{"a prime above 50<br>in n?"}
  B -->|no| P["passes of 4, 2, 3, 5,<br>or any odd number"]
  B -->|yes| C["the chirp: a longer signal,<br>whose length we choose"]
  C --> P
  P --> D["the waves, in order"]
""", "Which way a length takes. A real signal of even length is folded into a complex one half as long; one more loop at the end undoes that.")

nbText: """
**Real signals are folded.** The transform of a real signal mirrors itself, so half of it says everything; that is what `rfft` returns. The work is halved too: the numbers at even places are taken as real parts and those at odd places as
imaginary ones, half as many complex numbers go through the passes, and a last loop takes the two apart.
It can, because each half was real, so its transform mirrors itself: adding the answer to its own mirror image leaves the waves of the even places, and subtracting leaves those of the odd ones. Here is the same on the twelve numbers from above, compared with `evens` and `odds`:
"""

nbCode:
  let folded = fft(complex(x[0 .. ^1|2], x[1 .. ^1|2]))
  let mirrored = conj(roll(flip(folded), 1))         # number k is the conjugate of number -k
  echo toFloat(max(abs((folded + mirrored) / 2.0 - evens)))
  echo toFloat(max(abs((folded - mirrored) / 2'j - odds)))

nbText: """
The two halves are then joined as in the section on passes.

**A long prime goes around.** A length such as 1,009 cannot be cut. In the definition, number `j` of the signal is multiplied by a point of the circle whose angle grows with `jk`. L. I. Bluestein's way rewrites `jk` as half of `j² + k² - (k - j)²`. The part with `j²` depends only on the number of the signal, and the part with `k²` only on the number of the answer. So the transform becomes three steps: multiply the signal by a wave whose pitch keeps rising (a chirp), take a sum in which only `k - j` matters, and multiply by the chirp again.
Such a sum is a convolution, and transforms can do it: transform both rows, multiply them number by number, and transform back. Those transforms may have any length from about twice as long on, so we take the first one made of 2, 3 and 5. An odd prime up to 50 has a pass of its own, whose work grows with the square of the prime; past there
the chirp is quicker, in C and in JavaScript. We timed both ways for lengths around the crossing, and it lies between 40 and 67.
"""

nbFold "The pass that cuts in four, and the one for any odd number":
  nbText: codeOf("src/narry/waves.nim", "four", "odd")
nbFold "The chirp":
  nbText: codeOf("src/narry/waves.nim", "aroundFor")

nbText: &"""
## Many signals at once

Most programs transform many signals: the pieces of a sound, the rows of a picture. In the first pass of a single signal `s` is 1, so the inner loop runs once, and there is nothing that the C compiler could do several at a time. With 16 signals interleaved (the first number of each, then the second of each)
`s` starts at 16, so every inner loop does the same arithmetic at least 16 times in a row. Up to 16 go together, which was the best of 4, 8, 16 and 32 on this machine.

It shows in the times. A number of a complex signal of 1,024 takes {short(ns("gcc", "one-fft-1024"))} ns alone. Down the columns of a table of 125 rows of 512, where 16 signals already stand side by side in memory, it takes {short(ns("gcc", "many-fft-125x512-axis0"))}. Along its rows, where
they have to be gathered first, {short(ns("gcc", "many-fft-125x512"))}.

A signal gets the same bits alone as among others, on whichever axis it lies, because its arithmetic is the same: a test asks for that.

## When is an answer right?

NumPy's last digits cannot be ours: they depend on how it cuts a length into passes. And digit by digit is the wrong question. Every number of a transform is a sum over the whole signal, so its rounding error is as large for a wave that is not there (a number that
should be zero) as for the strongest one. So the tests measure each number's error against the *largest* number of the answer, in roundings, and allow 8 between narry's number and NumPy's.

To know whether 8 is fair, narry's answers and NumPy's were both compared with the definition itself, summed with 80-bit numbers, for every length to 256 and a few longer ones:
"""

var dots: seq[Distances]
for r in far:
  if r["n"].getInt <= 256: dots.add (r["n"].getInt, r["numpy"].getFloat, r["c"].getFloat)
nbSvg distancePicture(dots, 8.0), &"**How far from the exact answer**, for complex signals of 1 to 256 numbers, in roundings of the largest number. The median is {short(middle(\"numpy\"))} for NumPy and {short(middle(\"c\"))} for narry."

nbHowMade """
`accuracy.py` makes a random signal for each length, sums the definition in numbers of 80 bits (`longdouble` on an Intel processor, 2,000 times finer than a float), runs NumPy and narry on the same signal, and writes the largest distance of each answer to `accuracy.json`. The heart of it:

```python
turns = 2 * PI * np.arange(n, dtype=np.longdouble) / n
c, s = np.cos(turns), np.sin(turns)
k = np.outer(np.arange(n), np.arange(n)) % n
c, s = c[k], s[k]
return c @ re + s @ im, c @ im - s @ re
```

The drawing:
""" & codeOf("pictures.nim", "distancePicture")

nbText: """
Two answers that are each a little over three away can be almost seven apart, so 8 is just enough, and a wrong step in the method, such as a wrong point of the circle, moves an answer by far more. Most of the exactness comes from the points of the circle, the `cos` and `sin` the passes multiply by. Each angle is first brought within an
eighth of a turn, where `cos` and `sin` lose nothing. The other points are the same numbers, mirrored, so a quarter turn is exactly `-i` and points across from each other agree.

## Beside NumPy

NumPy calls PocketFFT, in C++. Ours is plain Nim, and nothing is borrowed ([decision 0093](../../decisions/)).
"""

type Timed = object
  what, a, b, ny, js: string
var timed: seq[Timed]
for (name, what) in {"one-fft-8": "fft of 8", "one-fft-1024": "fft of 1,024", "one-rfft-1024": "rfft of 1,024", "one-fft-1009": "fft of 1,009, a prime",
                     "one-fft-1048576": "fft of a million", "many-fft-125x512": "fft, 125 rows of 512", "many-fft-125x512-axis0": "fft, 512 columns of 125", "many-rfft-125x512": "rfft, 125 rows of 512",
                     "many-irfft-125x512": "irfft, 125 rows of 512", "picture-rfftn-512x512": "rfftn, 512 by 512"}:
  timed.add Timed(what: what, a: short(ns("numpy", name)), b: short(ns("gcc", name)), ny: short(ns("nimony", name)), js: $int(round(ns("js", name))))
let timedTable = tabella(timed):
  tabHeader("Nanoseconds a number", "less is better; the fastest round of three runs, one thread; Nim 2 with gcc")
  colsLabel:
    what: ""
    a: "NumPy"
    b: "Nim"
    ny: "Nimony"
    js: "JS"
  optCssTheme()
nbTable timedTable

nbText: &"""
With clang in place of gcc the times are close to these (`speed.json` has them). Where narry is behind, and why:

- **Many signals along the rows** is the widest gap. Of its {short(ns("pieces", "whole"))} ns a number, {short(ns("pieces", "out") + ns("pieces", "in"))} go to copying the numbers out of the backend and the answer back in, the price of one code for every backend. The transforms themselves take
  {short(ns("pieces", "transforms"))}, still more than all of NumPy's {short(ns("numpy", "many-fft-125x512"))}. (Each part was timed by itself, so the parts do not add up exactly.) NumPy is not faster by using wider registers, the places in a processor that hold several numbers at once: its compiled file holds no instruction for the wide ones, so it works on two floats at a time, as ours does. A likely reason is the number of passes: 512 takes ours five, and a pass
  that cuts in eight would make it three. That was not tried.
- **Short signals** are the other way around, and narry compiled to C is faster: a call to NumPy has more to do before it starts.
- **In JavaScript** an engine does one float at a time.

Three things were found by timing:

- **Signals of 512 numbers push each other out of the cache.** Rows that are a power of two apart fall on the same few places of the processor's cache, its small fast memory. Before the passes, 16 signals are copied side by side. Reading a number from each of the 16 in turn kept throwing out what the next step needed. Now that copy reads four signals along their whole length, then the next four, and many signals became a quarter faster. The passes still take 16 together.
- **gcc did one number at a time, because it had too much to check.** It can do several at a time only if the rows it writes do not overlap those it reads, so it puts a check of each pair of rows before the loop. With more than ten pairs to check it gives up. Telling it that the rows do not overlap (`noalias`), and letting it check more pairs, gave up to a quarter of the time back.
- **In JavaScript, half the time was a copy.** Reading a complex array out of the backend copied its numbers twice, because the JavaScript that Nim writes copies a list when it is assigned. Passing on the same list instead, as the rest of the library does, nearly halved the time of a transform there, and helps everything else that reads complex numbers.

The [Benchmark](../../benchmark/#fourier-transforms) page has all fourteen names at three sizes.

## One order that is not NumPy's

Along several axes, NumPy writes `np.fft.fftn(x, s, axes)`: first the lengths, then the axes. Here it is `fftn(x, axes, s)`:
"""

nbCode:
  let picture = randomState(1).uniform(0.0, 1.0, [3, 8, 8])
  echo rfftn(picture, axes = [1, 2]).shape
  echo rfftn(picture, axes = [1, 2], s = [16, 16]).shape
  echo fftn(picture).shape

nbNote("""
Pietro, whose project narry is, decides how its functions are called. Decision [0103](../../decisions/#0103-the-fourier-transforms-are-plain-nim-and-judged-as-a-whole) is about this. What a user sees of it: `axes` comes before `s`. By name, as the standard asks for both, every order works. By position, `fftn(x, [16, 16], [1, 2])` copied from NumPy reads the lengths as axes, and fails, unless the lengths are so small that they are axes too.

The reason is Nimony: with NumPy's order, `fftn(x, axes = [1, 2])`, the form people type most, stops the compiler with an error of its own. The other way is NumPy's order, once that is mended there. There is a second, smaller difference, which has nothing to do with Nimony: an axis named twice fails, where NumPy transforms it twice.

**Pietro's answer**, 26 December 2026: `axes` first, and the difference marked on the page [Nim 2 and Nimony](../../two-compilers/).
""", nkQuestion, "For Pietro: `axes` before `s`?")

nbNote("""
The definition against `fft` for every length to 40 and nine others up to 128; the way back, for every length to 130; the fourteen names against NumPy's values for lengths with every kind of factor, on each axis, in each of the three scales; that a signal has the same bits alone and in a stack; what must fail. On Nim 2, Nimony and JavaScript, on every backend.
Not checked: an ARM processor, `float32` beyond NumPy's cases, and signals longer than a million numbers.
""", nkDone, "What was checked")

nbText: """
## What this changes for narry

- The fourteen rows of the `fft` extension say done on the [coverage map](../../coverage/), and the [user guide](../../guide/#fourier-transforms) has a section on them.
- The transforms are outside the backends, as narry's decompositions of a matrix are, so a backend that somebody else writes has them without a line of code for them. A backend with a transform of its own, on a GPU say, would need a new request (a function that narry asks of a backend); there is none until such a backend needs it.
- The referee, the tool that compares narry's answers with NumPy's stored ones, has a third way to measure an error: against the number itself, against a complex number as a whole, and now against the whole answer.
- The [side quests](../../side-quests/) that waited for a transform can start: a song named from a recording, two drums that sound the same, a picture that is a sound.
- Left for later: keeping the points of the circle between calls (now they are worked out again at each one), and a pass that cuts in eight. Both are noted as work to do in the step `fast-linalg` of the [roadmap](../../roadmap/).

## Sources

- The Array API standard, [the `fft` extension](https://data-apis.org/array-api/2025.12/extensions/fourier_transform_functions.html): the names, the arguments, the three scales.
- NumPy's [`numpy.fft`](https://numpy.org/doc/stable/reference/routines.fft.html), asked for the values. It computes them with [PocketFFT](https://github.com/mreineck/pocketfft), by Martin Reinecke; its code was not read, only the instructions of the built file were counted (`objdump`, NumPy 2.5.5's wheel).
- The methods are the textbook ones, and were written from the method, not ported: the passes of J. W. Cooley and J. W. Tukey (*An algorithm for the machine calculation of complex Fourier series*, 1965) in Stockham's order (*High-speed convolution and correlation*, 1966), and L. I. Bluestein's chirp
  (*A linear filtering approach to the computation of discrete Fourier transform*, 1970). The three papers were not read for this post.
- [A sound as a picture](../a-sound-as-a-picture/), the side quest whose toy transform came first, and which tells how Gauss had the idea in 1805.
"""

nbSave
