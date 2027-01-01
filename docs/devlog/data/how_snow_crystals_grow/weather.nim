## From a text to a crystal, for the post How snow crystals grow: the twelve kinds of weather that a text draws, seen as rings around the crystal
## that grows in them. The crystal is the one of the post narry 0.1 (`flake.nim` there): Reiter's model, where the air and the extra water
## change as the tips get farther from the middle. This file only shows what that program does.
## No colours here: classes, and docs/theme.nim has their rules (`.snow`).
import std/[math, strutils]
import narry
import ../narry_0_1/flake except around
import picture

export flake except around

const
  kinds* = 12                            ## how many kinds of weather a crystal meets
  reached = float(radius - 6) / kinds    ## how many tiles wide the ring of one kind is: a crystal is done 6 tiles from the edge
  shown = 56                             ## how many tiles from the middle the window shows
  pitch = size / (2.0 * shown + 3.0)     ## the width of a tile in the drawing

func seedOf*(text: string): int =
  ## The number that a text becomes, letter by letter: the same line as in `weatherOf`, which draws the weather from it.
  for letter in text: result = (result * 31 + ord(letter)) mod 1000003

func kindOf*(f: Flake): int =
  ## Which kind of weather the crystal is in, from 0: it follows from how far its tips have got.
  min(kinds - 1, f.reach * kinds div (f.edge - 6))

func d(x: float; digits = 1): string = formatFloat(x, ffDecimal, digits)

func damp(vapour: float): string =
  ## How strong the colour of an amount of water in the air is: 0.36 is the driest weather there is, and 0.6 the dampest.
  d(0.06 + 0.74 * (vapour - 0.36) / 0.24, 2)

func rings(w: Weather; now: int): string =
  ## Twelve rings with six sides, the outermost first, each as strong in colour as its air is damp. The ring `now` has an outline.
  func ring(k: int; class, more: string): string =
    let r = reached * float(k + 1) * pitch
    let tall = r * sqrt(3.0) / 2.0
    "<path class=\"" & class & "\"" & more & " d=\"M" & d(r) & " 0L" & d(r / 2) & " " & d(tall) & "L" & d(-r / 2) & " " & d(tall) & "L" & d(-r) & " 0L" &
      d(-r / 2) & " " & d(-tall) & "L" & d(r / 2) & " " & d(-tall) & "Z\"/>"
  for k in countdown(kinds - 1, 0):
    result.add ring(k, "snow-sky", "") & ring(k, "snow-damp", " fill-opacity=\"" & damp(w.vapour[k]) & "\"")
  if now >= 0: result.add ring(now, "snow-now", "")

func bars(w: Weather; now: int): string =
  ## The 24 numbers of the weather: a column for each kind, the damp of the air above and the extra water under it.
  const (left, wide) = (4.0, 332.0 / kinds)
  if now >= 0:
    for y in ["364", "440"]: result.add "<rect class=\"snow-here\" x=\"" & d(left + float(now) * wide) & "\" y=\"" & y & "\" width=\"" & d(wide) & "\" height=\"" & (if y == "364": "56" else: "36") & "\"/>"
  result.add "<text class=\"snow-name\" x=\"4\" y=\"358\">how damp the air is</text><text class=\"snow-name\" x=\"4\" y=\"434\">extra water for the ice, in thousandths, each step</text>"
  for k in 0 ..< kinds:
    let x = left + float(k) * wide
    let (up, more) = (4.0 + 30.0 * (w.vapour[k] - 0.36) / 0.24, 2.0 + 18.0 * w.extra[k] / 0.0025)
    result.add "<rect class=\"snow-damp\" fill-opacity=\"" & damp(w.vapour[k]) & "\" x=\"" & d(x + 4) & "\" y=\"" & d(405 - up) & "\" width=\"" & d(wide - 8) & "\" height=\"" & d(up) & "\"/>" &
      "<text x=\"" & d(x + wide / 2) & "\" y=\"417\" text-anchor=\"middle\">" & d(w.vapour[k], 2)[1 .. ^1] & "</text>" &
      "<rect class=\"snow-extra\" x=\"" & d(x + 4) & "\" y=\"" & d(460 - more) & "\" width=\"" & d(wide - 8) & "\" height=\"" & d(more) & "\"/>" &
      "<text x=\"" & d(x + wide / 2) & "\" y=\"472\" text-anchor=\"middle\">" & d(w.extra[k] * 1000, 1) & "</text>"

proc weatherDrawing*(f: Flake; label: string): string {.raises: ArrayError.} =
  ## The crystal over its weather, and the numbers of the weather under it.
  let now = if f.done: -1 else: f.kindOf
  "<svg class=\"snow snow-weather\" viewBox=\"0 0 340 480\" role=\"img\" aria-label=\"" & label & "\"><g transform=\"translate(170 170)\">" &
    rings(f.weather, now) & iceDrawing(f.water >= 1.0, shown) & "</g>" & bars(f.weather, now) & "</svg>"

proc twoTexts*(one, other: string): string {.raises: ArrayError.} =
  ## The crystals of two texts side by side, each over its weather, with the text and its seed under it.
  result = "<svg class=\"snow\" viewBox=\"0 0 340 200\" role=\"img\" aria-label=\"The crystals of " & one & " and of " & other & ", each over the rings of its weather\">"
  for i, text in [one, other]:
    let f = grown(text)
    result.add "<g transform=\"translate(" & $(85 + 170 * i) & " 78) scale(.5)\">" & rings(f.weather, -1) & iceDrawing(f.water >= 1.0, shown) & "</g>" &
      "<text class=\"snow-name\" x=\"" & $(85 + 170 * i) & "\" y=\"174\" text-anchor=\"middle\">" & text & "</text><text x=\"" & $(85 + 170 * i) &
      "\" y=\"190\" text-anchor=\"middle\">seed " & $seedOf(text) & "</text>"
  result.add "</svg>"
