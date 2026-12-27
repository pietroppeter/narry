## The checks of the post *Type a formula, see its landscape*, on any target and backend. It writes `text | what was understood |
## the height at three places`, for referee.py, which asks Python. Before that: formulas made by chance must be read back as they were
## meant, and run to the same bits over whole arrays and one number at a time; and the two ways to paint must agree on every colour.
import std/strutils
when defined(nimony): import std/[syncio, assertions]
import narry
import formula, ways, picture

const
  written1 = ["2x + sin(y)", "-x^2", "xsin(y)/2x", "(x+y", "max(x,y²)", "2^x^2", "2^-x", "π·r", "−x × 3", "((((x))))-(y-1)", "(x-1)^2/(2(y+1))",
    "3 4", "e^(-r^2)", "x**3", "1e3x", "2e^x", "-2^2", "2^-2^2", "x-y-1", "x/y/2", "x/(y/2)", "x-(y-1)", "-(x+y)", "--x", "x - -y", "x(y+1)(y-1)",
    "SIN(X)", "ln(r)", "tan(x)+atan(y)+asin(x/9)+acos(y/9)", "sinh(x)cosh(y)tanh(x)", "sqrt(abs(x))floor(y)sign(y)", "min(x, y)a", "x^3^0.5", ".5x + 2.",
    "sin(x) * cos(y)", "x^2 - y^2", "cos(3r - 4t) / (1 + r)", "log(1 + (x^2 + y - 11)^2 + (x + y^2 - 7)^2)", "sin(x) + sin(1.7y) + sin(x + y) - 0.4", "sin(5a) * r * e^(-r)"]
  mistakes = ["", "x+", "x)", "foo+1", "2 + sinus(x)", "1.2.3", "min(x)", "sin x", "x$", "sin(,x)", "()", "x + * y", "."]

proc next(chance: var int; n: int): int =
  chance = (chance * 75 + 74) mod 65537
  chance mod n
proc made(chance: var int; deep: int): string =
  ## Each choice on a line of its own: the order in which one line makes several is not the same on every target.
  let stop = chance.next(5)
  if deep == 0 or stop == 0: return ["x", "y", "r", "a", "2", "0.5", "pi", "3"][chance.next(8)]
  let kind = chance.next(4)
  let which = chance.next(18)
  let first = chance.made(deep - 1)
  if kind == 0: return ["-", "sin", "cos", "exp", "abs", "floor", "tanh", "sqrt", "log"][which mod 9] & "(" & first & ")"
  if kind == 1: return "(" & first & ")^2"
  let second = chance.made(deep - 1)
  if kind == 2: return ["min", "max"][which mod 2] & "(" & first & ", " & second & ")"
  "(" & first & ")" & ["+", "-", "*", "/", "^", ""][which mod 6] & "(" & second & ")"

proc run() {.raises: ArrayError.} =
  for text in written1:
    let f = parse(text)
    let height = heightOf(f)
    var line = text & " | " & f.written
    for (x, y) in [(0.75, 1.5), (-1.25, 0.375), (2.0, -3.0)]: line.add " | " & $height(x, y)
    echo line
  for text in mistakes:
    let f = parse(text)
    doAssert f.error.len > 0 and f.steps.len == 0, text
    echo "mistake | ", text, " | ", f.error, " | ", f.at, " | ", f.until

  # formulas made by chance
  var chance = 2026
  var steps, points = 0
  for k in 1 .. 400:
    let deep = 1 + chance.next(4)
    let text = chance.made(deep)
    let f = parse(text)
    doAssert f.error == "", text & ": " & f.error
    let again = parse(f.written)
    doAssert again.steps == f.steps, text & " was read as " & f.written & ", which is something else"
    steps += f.steps.len
    let w = Window(x: 0.3, y: -0.2, width: 7.0)
    let xs = w.across(12)
    let ys = w.down(9, 12)
    let one = toFloats(ways.overArrays(f, xs, ys))
    let two = toFloats(vectorize(heightOf(f), xs, ys))
    doAssert one.len == 130 and two.len == 130
    for i in 0 ..< one.len:
      doAssert one[i] == two[i] or (one[i] != one[i] and two[i] != two[i]), text & ": " & $one[i] & " and " & $two[i]
    points += one.len
    if k mod 4 == 0:                              # on the backend that records too
      let there = toFloats(ways.overArrays(f, to(xs, bkTape), to(ys, bkTape)))
      for i in 0 ..< one.len: doAssert one[i] == there[i] or (one[i] != one[i] and there[i] != there[i]), text
  echo "chance | 400 formulas of ", steps, " steps, the same bits at ", points, " points"

  # the two ways to paint
  var colours: seq[float] = @[]
  for i in 0 ..< shades: (colours.add float(i mod 256); colours.add float(255 - i mod 256); colours.add float((7 * i) mod 256))
  let palette = reshape(asarray(colours), [shades, 3])
  for text in ["sin(x) * cos(y)", "1/x", "log(x)", "x^2 - y^2", "5", "1/(x-x)", "sqrt(1 - x^2)", "e^(9r)", "-3 - r"]:
    let w = Window(x: 0.0, y: 0.0, width: 8.0)
    let h = ways.overArrays(parse(text), w.across(80), w.down(60, 80))
    let s = scaleOf(h)
    let each = toFloats(vectorize(paint(s, colours, 80), h[_ .. ^2, _ .. ^2], h[_ .. ^2, 1 .. _], h[1 .. _, _ .. ^2]))
    let whole = toFloats(picture.overArrays(h, s, palette))
    for i in 0 ..< each.len:
      doAssert each[i] == whole[3 * i] * 65536.0 + whole[3 * i + 1] * 256.0 + whole[3 * i + 2], text
  echo "paint | 9 landscapes of 4,800 points, the same colours both ways"

try: run()
except ArrayError as e: quit "failed: " & e.msg
