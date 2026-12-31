## devlog: 26 Dec 2026 08:10 build.27 | A plain number in every function | `x % 360` worked, and `remainder(x, 360)`, the function under it, did not compile. Now every function of two arrays that the standard lets take a number takes one.
## kind: build
import nimib
import narry
import ../blocks

nbInit
nb.usePost()
nb.builtWith("src/narry/withnumbers.nim", "the forms with a number, whole")
nb.builtWith("src/narry/beside.nim", "what a number becomes beside an array")
nb.builtWith("tests/test_withnumbers.nim", "the test, on every backend")

nbText: """
## What was wrong

narry is an array library for Nim that follows NumPy. The post [A planet lost, and found with least squares](../a-planet-lost-and-found/) had angles to bring back to one turn of the circle: 370 degrees is 10, and -10 is 350. That
is a *remainder*, what is left after taking away whole turns. It has two ways to write one, the operator `%` and the function `remainder`, and they are meant to be the same thing under
two names. They were not:

| What a program writes | Before | Now |
|---|---|---|
| `angles % 360` | works | works |
| `remainder(angles, 360)` | does not compile | works |
| `remainder(angles, asarray(360.0))` | works | works |

The third line is what the compiler asked for: the number, first made into an array by hand. The operator `%` did that by itself: it made the number into an array and then called `remainder`, which took only arrays.

These are the first two lines of the table on three angles, in Nim. The examples of this post ran when the page was built, with the library as it is now:
"""

nbCode:
  let angles = asarray([370.0, -10.0, 45.0])
  echo remainder(angles, 360)
  echo angles % 360

nbText: """
## How many functions it was

The [Array API standard](https://data-apis.org/array-api/latest/) says, for each function, whether an argument may be a plain number. Reading its list beside ours gave twenty-two functions that refused one, and one, `clip`,
that took some and refused others:

| | Functions |
|---|---|
| Arithmetic | `add`, `subtract`, `multiply`, `divide`, `floorDivide`, `remainder`, `pow` |
| Comparisons | `equal`, `notEqual`, `less`, `lessEqual`, `greater`, `greaterEqual` |
| Logic, with a bool | `logicalAnd`, `logicalOr`, `logicalXor` |
| Bits | `bitwiseAnd`, `bitwiseOr`, `bitwiseXor`, `bitwiseLeftShift`, `bitwiseRightShift` |
| Searching | `searchsorted`, which finds the place of a value in a sorted array: the value could not be a plain number |
| In part | `clip`, which keeps numbers between two bounds: it took two floats or two whole numbers, and not one of each, nor one float alone, nor an array and a number |

`maximum`, `atan2`, `where` and a few more took a number already: they have no operator, and had been given forms with a number of their own. The operators `==`, `and`, `or` and `xor` gained one small thing: a plain bool, as in `mask xor true`.

Here are `clip` with one bound, with two of different kinds and with an array and a number, then `searchsorted` with a number, and a function of logic with a bool:
"""

nbCode:
  let x = asarray([0.5, 2.0, 9.0])
  echo clip(x, max = 2.5), " ", clip(x, 1, 2.5), " ", clip(x, asarray([1.0, 3.0, 5.0]), 6)
  echo toInt(searchsorted(asarray([10, 20, 20, 30]), 25))
  echo logicalXor(x < 1, true)

nbText: """
## What the number becomes

An array has a *dtype*, the kind of number it holds: `int8` is a whole number from -128 to 127, `float64` a number with decimals. A plain number in a program has none, so something must choose. The rule is NumPy's, and
narry's operators followed it already: the number takes the array's dtype when it can, and a number with decimals beside whole numbers makes everything `float64`.
"""

nbCode:
  let small = asarray([1, 2, 3], dtInt8)
  echo dtype(add(small, 1)), " ", dtype(add(small, 0.5))
  echo less(small, 300)

nbText: """
The last line is the one exception. 300 is not an `int8`, so `add(small, 300)` fails with a message. A comparison needs no room for the number, only an answer, and so it answers, as in NumPy: it compares the two as `int64`.

Each function has its forms written out, one for each kind of number on each side, and nearly all of them call one small procedure, `beside`. It makes the number into an array with no axes, which holds that one number, in the dtype that the rule gives. `beside(x1, x2)` is the number `x2` made ready to go with the array `x1`. These are the four forms of `remainder` (`canFail` marks a procedure that can fail):

```nim
proc remainder*(x1: Array; x2: float): Array {.canFail.} =
  result = remainder(x1, beside(x1, x2))

proc remainder*(x1: Array; x2: int): Array {.canFail.} =
  result = remainder(x1, beside(x1, x2))

proc remainder*(x1: float; x2: Array): Array {.canFail.} =
  result = remainder(beside(x2, x1), x2)

proc remainder*(x1: int; x2: Array): Array {.canFail.} =
  result = remainder(beside(x2, x1), x2)
```

A single form for "any number" would be shorter. It would also be a generic, a procedure written once for many types. When a call fits none of the forms, as `remainder(x, "a")`, the compiler lists the forms there are. Now it says that the second argument may be `x2: Array`, `x2: float` or `x2: int`. With a generic it would say `x2: T`,
with `T: SomeNumber`, and the reader would have to know what that stands for.

## The power that is not a power

One function needed more care. NumPy does not compute `x ** 2` as a power, but as `x * x`: it is faster, and it is the exact product, rounded once. A square root takes the place of the power 0.5, and a division
that of -1. Does the function `numpy.power(x, 2)` do the same? I asked NumPy 2.5.5, with twenty thousand numbers of each dtype. For real numbers it does, and its answers are those of `**` to the last bit. For
complex numbers it does not: there Python's `**` takes the short way and the function takes a true power, with other last digits. narry now does the same: its operator `^` follows Python's `**`, and its function `pow` follows `numpy.power`.

The difference between a product and a true power is small and it can be seen. Here the same thousand real numbers are squared twice, by the number 2 and by an array that holds a 2 for each of them. For real numbers `pow` takes the short way when the 2 is a plain number, and not when it comes in an array:
"""

nbCode:
  let many = randomState(1).randn([1000])
  let byNumber = pow(many, 2)
  let byArray = pow(many, fullLike(many, 2.0))
  echo toInt(sum(notEqual(byNumber, many * many))), " of 1000 differ from x * x, by a number"
  echo toInt(sum(notEqual(byArray, many * many))), " of 1000 differ from x * x, by an array"
  echo toFloat(max(abs(byArray - byNumber) / byNumber)) < 1e-15

nbText: """
The last line says that the two answers are never further apart than one part in a million billion.

## How it was checked
"""

nbNote("""NumPy's answers were written down first: 302 new cases, with numbers on either side, bools, bounds of `clip` in many mixes and single numbers for `searchsorted`. Every case of an operator that has a number beside an array
is now run twice, through the operator and through its function (powers of complex arrays aside, where the two differ). The cases run on Nim 2, on Nimony (the new Nim compiler) and in JavaScript, on both backends of the library (a backend is the part that keeps an array's numbers and computes with them): the one that computes at once, and the one that records the operations and computes them later. All of them give NumPy's values.""", nkDone, "Checked")

nbText: """
## What this changes for narry

- An operator and its function accept the same things. A program can be written with either.
- The forms with a number live in a module of their own, [`withnumbers.nim`](https://github.com/pietroppeter/narry/blob/main/src/narry/withnumbers.nim). A new function of two arrays gets its forms there, in the same pull request.
- Nothing that compiled before means something else now.

## Sources

- The Array API standard, 2025.12, [the elementwise functions](https://data-apis.org/array-api/latest/API_specification/elementwise_functions.html), [`clip`](https://data-apis.org/array-api/latest/API_specification/generated/array_api.clip.html) and [`searchsorted`](https://data-apis.org/array-api/latest/API_specification/generated/array_api.searchsorted.html): which arguments may be numbers.
- NumPy 2.5.5, run for the cases and for the question about powers.
"""

nbSave
