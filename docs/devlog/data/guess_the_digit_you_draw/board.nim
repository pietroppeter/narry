## What the figure of *Guess the digit you draw* shows, as text: the board with the drawing, the ten chances, the words. The page uses it for the
## drawings it shows without Python, app.nim for the reader's.
import std/[json, math, strformat, strutils]

type
  Point* = array[2, float]
  Stroke* = seq[Point]
  Answer* = object
    chances*: seq[float]        ## of the ten digits
    without*: seq[seq[float]]   ## the same, with one piece of the drawing rubbed out
    pieces*: seq[Stroke]
    seen*: string               ## the 8 by 8 picture, drawn by narry

proc floats(j: JsonNode): seq[float] =
  for x in j: result.add x.getFloat

proc strokes*(j: JsonNode): seq[Stroke] =
  for s in j:
    result.add Stroke(@[])
    for p in s: result[^1].add [p[0].getFloat, p[1].getFloat]

proc readAnswer*(j: JsonNode): Answer =
  result.chances = floats(j["chances"])
  for w in j["without"]: result.without.add floats(w)
  result.pieces = strokes(j["pieces"])
  result.seen = j["seen"].getStr

func odds(p: float): float =
  ## The logarithm of the odds: from 0.98 to 0.99 is a step as large as from 0.5 to 0.67.
  let q = min(max(p, 1e-6), 1 - 1e-6)
  ln(q / (1 - q))

func best*(a: Answer): int =
  for d in 1 .. 9:
    if a.chances[d] > a.chances[result]: result = d

func counted*(a: Answer; piece, digit: int): float =
  ## How much a piece speaks for a digit: how far its odds fall when the piece is rubbed out.
  odds(a.chances[digit]) - odds(a.without[piece][digit])

func level(x: float): string =
  ## The class of a piece: for or against, a little or a lot.
  let size = if abs(x) < 0.3: 0 elif abs(x) < 1: 1 elif abs(x) < 2.5: 2 else: 3
  if size == 0: "even" elif x > 0: "for" & $size else: "against" & $size

func line(s: Stroke): string =
  for i, p in s: result.add (if i == 0: "M" else: "L") & &"{p[0]:.1f} {p[1]:.1f}"
  if s.len == 1: result.add "h0"

func drawn*(strokes: seq[Stroke]): string =
  ## A drawing nobody has looked at yet.
  for s in strokes: result.add &"<path class=\"pen\" d=\"{s.line}\"/>"

func judged*(a: Answer; digit: int): string =
  ## The drawing, each piece in the colour of what it said about a digit. The strongest pieces are drawn last, on top.
  for now in ["even", "for1", "against1", "for2", "against2", "for3", "against3"]:
    for k, p in a.pieces:
      if level(a.counted(k, digit)) == now: result.add &"<path class=\"pen {now}\" d=\"{p.line}\"/>"

func board*(inside: string; label = "A board to draw a digit on"): string =
  &"<svg class=\"app-board\" viewBox=\"0 0 320 320\" role=\"img\" aria-label=\"{label}\">{inside}</svg>"

func inHundred*(p: float): string =
  if p > 0.99: "99+" elif p < 0.01: "0" else: $int(round(100 * p))

func ten*(a: Answer; chosen: int; press = true): string =
  ## The ten digits side by side, each with its chance as a column.
  let kind = if press: "button" else: "span"
  for d in 0 .. 9:
    let p = if a.chances.len == 10: a.chances[d] else: 0.0
    let on = if d == chosen: " class=\"on\"" else: ""
    let tap = if press: &" type=\"button\" data-d=\"{d}\" aria-pressed=\"{d == chosen}\"" else: ""
    result.add &"<{kind}{on}{tap}><svg viewBox=\"0 0 10 60\" preserveAspectRatio=\"none\" aria-hidden=\"true\"><rect x=\"0\" y=\"{60 - 60 * p:.1f}\" width=\"10\" height=\"{60 * p:.1f}\"/></svg>" &
      &"<b>{d}</b><small>{inHundred(p)}</small></{kind}>"
  result = "<div class=\"app-ten\">" & result & "</div>"

func others(a: Answer): seq[int] =
  ## The digits it also has in mind, the likeliest first.
  for d in 0 .. 9:
    if d != a.best and a.chances[d] >= 0.1:
      var at = result.len
      while at > 0 and a.chances[result[at - 1]] < a.chances[d]: dec at
      result.insert(d, at)

func named(d: int): string = (if d == 8: "an " else: "a ") & $d

func guess*(a: Answer): string =
  ## What it says, with its doubts.
  let (d, p) = (a.best, a.chances[a.best])
  var also: seq[string]
  for o in a.others: also.add named(o)
  let rest = also.join(", or ")
  if p >= 0.95: &"It is {named(d)}."
  elif also.len == 0: &"{named(d).capitalizeAscii}, I think."
  elif p >= 0.6: &"{named(d).capitalizeAscii}, I think. Or {rest}?"
  else: &"Not sure. {named(d).capitalizeAscii}, or {rest}?"

func reason*(a: Answer; digit: int): string =
  ## The words under the coloured drawing.
  var strongest = 0
  for k in 1 ..< a.pieces.len:
    if a.counted(k, digit) > a.counted(strongest, digit): strongest = k
  if digit != a.best:
    return &"In colour, what each piece says about {named(digit)}: purple speaks for it, blue against it."
  if a.counted(strongest, digit) < 0.3: return "No single piece decides: with any one of them rubbed out, it is as sure as before."
  var now = 0
  for d in 1 .. 9:
    if a.without[strongest][d] > a.without[strongest][now]: now = d
  result = "Purple pieces convinced it, the thicker the more. Blue ones made it doubt."
  if now != digit: result.add &" Without the thickest purple one it would say {now}."
