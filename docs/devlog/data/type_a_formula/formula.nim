## A formula typed by a reader becomes a list of steps. Plain Nim, without narry: the parser of the post
## *Type a formula, see its landscape*.
##
## `parse("2x + sin(y)")` gives the steps `2 x * y sin +`: a number or a name is put on a pile, and an operation takes what it
## needs from the top of the pile and puts its answer there. A text that is no formula gives an `error` and the place of it.
import std/strutils

type
  Op* = enum
    opNumber, opX, opY, opT, opR, opA,                          # these put a number on the pile
    opNegate = "-", opSquare = "^2", opSin = "sin", opCos = "cos", opTan = "tan", opAsin = "asin", opAcos = "acos", opAtan = "atan",
    opSinh = "sinh", opCosh = "cosh", opTanh = "tanh", opExp = "exp", opLog = "log", opSqrt = "sqrt", opAbs = "abs",
    opFloor = "floor", opSign = "sign",                          # these change the top one
    opAdd = "+", opSubtract = "-", opMultiply = "*", opDivide = "/", opPower = "^", opMin = "min", opMax = "max"   # these make one of two
  Step* = object
    op*: Op
    value*: float                   ## of `opNumber`
  Formula* = object
    text*: string
    steps*: seq[Step]
    deepest*: int                   ## how high the pile gets
    error*: string                  ## empty when the text is a formula
    at*, until*: int                ## where the mistake is, in characters of `text`

const
  oneToOne* = {opNegate .. opSign}
  twoToOne* = {opAdd .. opMax}
  mostSteps* = 200
  mostDeep* = 32

type
  TokenKind = enum tkNumber, tkName, tkSign, tkEnd
  Token = object
    kind: TokenKind
    text: string
    at, until: int

  Parser = object
    tokens: seq[Token]
    here: int
    height, depth: int
    f: Formula

const names = ["floor", "asin", "acos", "atan", "sinh", "cosh", "tanh", "sqrt", "sign", "sin", "cos", "tan", "exp", "log", "abs",
               "min", "max", "ln", "pi", "x", "y", "t", "r", "a", "e"]
  ## The longer ones first: `sinh` is not `sin` and `h`.

proc fail(f: var Formula; message: string; at, until: int) =
  ## Keeps the first mistake.
  if f.error.len > 0: return
  f.error = message
  f.at = at
  f.until = until

proc put(tokens: var seq[Token]; kind: TokenKind; text: string; at: int) =
  tokens.add Token(kind: kind, text: text, at: at, until: at + 1)

proc tokensOf(f: var Formula): seq[Token] =
  ## Cuts the text into numbers, names and signs. A phone writes some signs its own way: − × · ÷ ² ³ π.
  result = @[]
  var i = 0           # in bytes
  var at = 0          # in characters, which is what the reader counts
  let s = f.text
  while i < s.len:
    let c = s[i]
    if c in {' ', '\t', '\n', '\r'}:
      inc i; inc at
    elif c in {'0' .. '9', '.', ','}:
      if c == ',' : (result.add Token(kind: tkSign, text: ",", at: at, until: at + 1); inc i; inc at; continue)
      var j = i
      var dots = 0
      while j < s.len and s[j] in {'0' .. '9', '.'}:
        if s[j] == '.': inc dots
        inc j
      if j + 1 < s.len and s[j] == 'e' and s[j + 1] in {'0' .. '9'}:      # 1e3 is a thousand, as on a calculator
        inc j
        while j < s.len and s[j] in {'0' .. '9'}: inc j
      let number = s[i ..< j]
      if dots > 1 or number == ".": f.fail("This is not a number", at, at + j - i); return
      result.add Token(kind: tkNumber, text: number, at: at, until: at + j - i)
      at += j - i
      i = j
    elif c in {'a' .. 'z', 'A' .. 'Z'}:
      # the letters that stand together: `xsin(y)` is x times sin(y)
      var found = ""
      for name in names:
        if i + name.len <= s.len and cmpIgnoreCase(s[i ..< i + name.len], name) == 0:
          found = name
          break
      if found == "":
        # the whole word: in `sinus` it is not `us` that is wrong
        var first = i
        while first > 0 and s[first - 1] in {'a' .. 'z', 'A' .. 'Z'}: dec first
        var j = i
        while j < s.len and s[j] in {'a' .. 'z', 'A' .. 'Z'}: inc j
        f.fail("“" & s[first ..< j] & "” is not a name I know", at - (i - first), at + j - i)
        return
      result.add Token(kind: tkName, text: found, at: at, until: at + found.len)
      i += found.len
      at += found.len
    elif c in {'+', '-', '*', '/', '^', '(', ')'}:
      if c == '*' and i + 1 < s.len and s[i + 1] == '*':
        result.add Token(kind: tkSign, text: "^", at: at, until: at + 2)
        i += 2; at += 2
      else:
        result.add Token(kind: tkSign, text: $c, at: at, until: at + 1)
        inc i; inc at
    else:
      var size = 1
      while i + size < s.len and (ord(s[i + size]) and 0xC0) == 0x80: inc size
      let sign = s[i ..< i + size]
      case sign
      of "−", "–", "—": result.put(tkSign, "-", at)
      of "×", "·": result.put(tkSign, "*", at)
      of "÷": result.put(tkSign, "/", at)
      of "²": (result.put(tkSign, "^", at); result.put(tkNumber, "2", at))
      of "³": (result.put(tkSign, "^", at); result.put(tkNumber, "3", at))
      of "π": result.put(tkName, "pi", at)
      of "\u00A0": discard
      else: f.fail("“" & sign & "” has no meaning here", at, at + 1); return
      i += size
      inc at
  result.add Token(kind: tkEnd, text: "", at: at, until: at + 1)

proc valueOf(digits: string): float =
  ## `1.5` or `2e3` as a number: a whole number, over or times a power of ten. Up to 15 digits both are exact, so the answer is the nearest.
  var whole = 0.0
  var places = 0
  var power = 0
  var (dotted, raised) = (false, false)
  for c in digits:
    if c == '.': dotted = true
    elif c == 'e': raised = true
    elif raised: power = min(10 * power + ord(c) - ord('0'), 400)
    else:
      whole = 10.0 * whole + float(ord(c) - ord('0'))
      if dotted: inc places
  power = power - places
  var ten = 1.0
  for i in 1 .. abs(power): ten = ten * 10.0
  result = (if power < 0: whole / ten else: whole * ten)

proc now(p: Parser): Token = p.tokens[p.here]
proc on(p: Parser; sign: string): bool = p.now.kind == tkSign and p.now.text == sign
proc step(p: var Parser) = (if p.here < p.tokens.high: inc p.here)

proc put(p: var Parser; op: Op; value = 0.0) =
  ## One more step, and how high the pile is after it.
  if op in twoToOne: dec p.height
  elif op notin oneToOne: inc p.height
  if p.height > p.f.deepest: p.f.deepest = p.height
  p.f.steps.add Step(op: op, value: value)
  if p.f.steps.len > mostSteps or p.height > mostDeep: p.f.fail("This formula is too long for me", 0, p.now.until)

proc expression(p: var Parser) {.raises: [].}

proc closing(p: var Parser; opened: Token) =
  ## The bracket that closes `opened`. One missing at the very end is taken as written.
  if p.on(")"): p.step()
  elif p.now.kind != tkEnd: p.f.fail("A bracket “)” is missing before this", p.now.at, p.now.until)

proc argument(p: var Parser; name: Token) =
  if not p.on("("):
    p.f.fail(name.text & " needs brackets, as in " & name.text & "(x)", name.at, name.until)
    return
  let opened = p.now
  p.step()
  p.expression()
  if name.text in ["min", "max"]:
    if not p.on(","):
      p.f.fail(name.text & " needs two numbers, as in " & name.text & "(x, y)", name.at, name.until)
      return
    p.step()
    p.expression()
  p.closing(opened)

proc atom(p: var Parser) =
  ## A number, a name, a function with its brackets, or something in brackets.
  let token = p.now
  if p.f.error.len > 0: return
  inc p.depth
  if p.depth > 60: p.f.fail("This formula is too deep for me", token.at, token.until)
  case token.kind
  of tkNumber:
    p.step()
    p.put(opNumber, valueOf(token.text))
  of tkName:
    p.step()
    case token.text
    of "x": p.put(opX)
    of "y": p.put(opY)
    of "t": p.put(opT)
    of "r": p.put(opR)
    of "a": p.put(opA)
    of "e": p.put(opNumber, 2.718281828459045)
    of "pi": p.put(opNumber, 3.141592653589793)
    else:
      p.argument(token)
      if token.text == "ln": p.put(opLog)
      else:
        for op in Op:
          if op in {opSin .. opSign, opMin, opMax} and $op == token.text: p.put(op)
  of tkSign:
    if token.text == "(":
      p.step()
      p.expression()
      p.closing(token)
    else: p.f.fail("A number, x or y is missing before “" & token.text & "”", token.at, token.until)
  of tkEnd: p.f.fail(if p.f.text.strip.len == 0: "Type a formula with x and y" else: "The formula stops too early", token.at, token.until)
  dec p.depth

proc signed(p: var Parser) {.raises: [].}

proc raised(p: var Parser) =
  ## `x^2`, and `2^x^2`, which is 2^(x^2).
  p.atom()
  if p.on("^"):
    p.step()
    let before = p.f.steps.len
    p.signed()
    if p.f.steps.len == before + 1 and p.f.steps[before].op == opNumber and p.f.steps[before].value == 2.0:
      p.f.steps.setLen(before)            # by far the most common power, and a product is much faster
      dec p.height
      p.put(opSquare)
    else: p.put(opPower)

proc signed(p: var Parser) =
  ## A minus in front of a power belongs to the whole power: -x^2 is -(x^2), as in a book of mathematics.
  inc p.depth
  if p.depth > 60: p.f.fail("This formula is too deep for me", p.now.at, p.now.until)
  elif p.on("-"):
    p.step()
    p.signed()
    p.put(opNegate)
  elif p.on("+"):
    p.step()
    p.signed()
  else: p.raised()
  dec p.depth

proc product(p: var Parser) =
  ## Factors with `*` or `/` between them, or with nothing: `2x` is 2 * x.
  p.signed()
  while p.f.error.len == 0:
    if p.on("*") or p.on("/"):
      let op = (if p.on("*"): opMultiply else: opDivide)
      p.step()
      p.signed()
      p.put(op)
    elif p.now.kind in {tkNumber, tkName} or p.on("("):
      p.raised()
      p.put(opMultiply)
    else: break

proc expression(p: var Parser) =
  p.product()
  while p.f.error.len == 0 and (p.on("+") or p.on("-")):
    let op = (if p.on("+"): opAdd else: opSubtract)
    p.step()
    p.product()
    p.put(op)

proc parse*(text: string): Formula =
  ## The steps of a formula, or its mistake.
  var p = Parser(f: Formula(text: text))
  p.tokens = tokensOf(p.f)
  if p.f.error.len == 0:
    p.expression()
    if p.f.error.len == 0 and p.now.kind != tkEnd:
      p.f.fail(if p.on(")"): "This bracket was never opened" else: "I did not expect this here", p.now.at, p.now.until)
  if p.f.error.len > 0: p.f.steps = @[]
  result = p.f

proc uses*(f: Formula; op: Op): bool =
  result = false
  for s in f.steps:
    if s.op == op: return true

proc number*(x: float): string =
  ## A number as a person writes it: 2 and not 2.0.
  if x == 3.141592653589793: return "pi"
  if x == 2.718281828459045: return "e"
  result = $x
  if result.endsWith(".0"): result.setLen(result.len - 2)

proc written*(f: Formula): string =
  ## The formula again, with every sign it left out and only the brackets it needs: what was understood.
  ## Read again, it gives the same steps, so x + (y - 1) keeps its brackets: with floats the order of two sums is seen in the last digit.
  var texts: seq[string] = @[]
  var strengths: seq[int] = @[]      # 1 a sum, 2 a product, 3 a minus, 4 a power, 5 one thing
  proc within(text: string; strength, least: int): string = (if strength < least: "(" & text & ")" else: text)
  for s in f.steps:
    var text = ""
    var strength = 5
    case s.op
    of opNumber: text = number(s.value)
    of opX: text = "x"
    of opY: text = "y"
    of opT: text = "t"
    of opR: text = "r"
    of opA: text = "a"
    of opNegate:
      text = "-" & within(texts.pop, strengths.pop, 4)
      strength = 3
    of opSquare:
      text = within(texts.pop, strengths.pop, 5) & "^2"
      strength = 4
    of opSin .. opSign:
      discard strengths.pop
      text = $s.op & "(" & texts.pop & ")"
    of opMin, opMax:
      let b = texts.pop
      let a = texts.pop
      strengths.setLen(strengths.len - 2)
      text = $s.op & "(" & a & ", " & b & ")"
    of opAdd, opSubtract, opMultiply, opDivide, opPower:
      let (b, sb) = (texts.pop, strengths.pop)
      let (a, sa) = (texts.pop, strengths.pop)
      strength = (if s.op in {opAdd, opSubtract}: 1 elif s.op == opPower: 4 else: 2)
      if s.op == opPower: text = within(a, sa, 5) & "^" & within(b, sb, 3)
      else: text = within(a, sa, strength) & " " & $s.op & " " & within(b, sb, strength + 1)
    texts.add text
    strengths.add strength
  result = (if texts.len > 0: texts[0] else: "")
