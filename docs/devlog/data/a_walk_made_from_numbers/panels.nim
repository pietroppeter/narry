## The figures to press of the post *A walk in the snow, made from numbers*, as HTML: the page calls these when it is built, for what is
## shown before a press, and app.nim after every press.
import std/[strutils, base64, math]
import narry
import walk
from first_walk as first import nil
from ../a_sound_as_a_picture/picture import picture, plotLeft, plotRight

type Board* = object
  parts*: Layers
  pace*: int                    ## steps a minute; 0 is the recipe's own
  more*: int                    ## cracks, in hundredths of the recipe's

const
  seconds* = 10.0
  excerpt* = 4.0                ## seconds of a sound to guess
  layerNames* = ["the wind", "the crush", "the cracks", "chance"]
  headFrom* = plotLeft()
  headTo* = plotRight(false)

proc samples*(wav: string): Array {.raises: ArrayError.} =
  ## The sound of a WAV file with 8 bits a sample.
  let start = wav.find("data") + 8
  var bytes = newSeq[int](wav.len - start)
  for i in 0 ..< bytes.len: bytes[i] = ord(wav[start + i])
  fromMuLaw(asarray(bytes))

proc packed*(wav: string): string = encode(wav)
proc unpacked*(text: string): string = decode(text)

func paceOf*(r: Recipe): int = int(60.0 / r.gap + 0.5)

proc made*(r: Recipe; rng: RandomState; long = seconds): Array {.raises: ArrayError.} =
  ## A new walk, through the same 8 bits a sample as the real one, so that the ear cannot tell them by that.
  fromMuLaw(toMuLaw(walk(r, long, rng)))

proc firstMade*(r: first.Recipe; rng: RandomState): Array {.raises: ArrayError.} =
  ## Six seconds as the first version made them.
  fromMuLaw(toMuLaw(first.walk(r, 6.0, rng)))

proc strengths(sound: Array): Array {.raises: ArrayError.} =
  ## Pieces of 512 samples, one every 1200, with the pitches four by four: 64 of them.
  let starts = arange(0, sound.shape[0] - 511, 1200)
  let window = 0.5 - 0.5 * cos(2.0 * PI * arange(512) / 512.0)
  let power = abs(rfft(sound[starts[_, newaxis] + arange(512)] * window)) ^ 2
  sqrt(mean(reshape(power[_, 0 ..< 256], [starts.shape[0], 64, 4]), axis = 2))

proc seen*(sound: Array; label: string; height = 110.0): string {.raises: ArrayError.} =
  "<div class=\"app-drawing\">" & picture(strengths(hiss(sound)), 11000.0, float(sound.shape[0]) / float(rate), rate, label, height = height) & "</div>"

func button(label, attrs: string; on = false): string =
  "<button type=\"button\" " & attrs & (if on: " class=\"app-on\"" else: "") & " aria-pressed=\"" & $on & "\">" & label & "</button>"

func slider(name, first, last: string; low, high, step, value: int): string =
  "<label class=\"app-slide\"><span>" & first & "</span><input type=\"range\" data-slide=\"" & name & "\" min=\"" & $low & "\" max=\"" & $high &
    "\" step=\"" & $step & "\" value=\"" & $value & "\"><span>" & last & "</span></label>"

proc twoPanel*(real, new: Array): string {.raises: ArrayError.} =
  "<div class=\"app-buttons\"><button type=\"button\" data-play=\"real\">▶ the real walk</button></div><div data-part=\"real\">" & seen(real, "The real walk") &
    "</div><div class=\"app-buttons\"><button type=\"button\" data-play=\"made\">▶ the made walk</button><button type=\"button\" data-play=\"new\">make another</button></div>" &
    "<div data-part=\"made\">" & seen(new, "A made walk") & "</div>"

proc cracksPanel*(sound: Array): string {.raises: ArrayError.} =
  "<div class=\"app-buttons\"><button type=\"button\" data-play=\"first\">▶ the first cracks</button><button type=\"button\" data-play=\"now\">▶ the new cracks</button>" &
    "<button type=\"button\" data-play=\"real\">▶ the real ones</button></div><div data-part=\"view\">" & seen(sound, "The first cracks") & "</div>"

func isOn*(b: Board; k: int): bool = [b.parts.air, b.parts.crush, b.parts.cracks, b.parts.chance][k]
proc turn*(b: var Board; k: int) =
  case k
  of 0: b.parts.air = not b.parts.air
  of 1: b.parts.crush = not b.parts.crush
  of 2: b.parts.cracks = not b.parts.cracks
  else: b.parts.chance = not b.parts.chance

proc layered*(r: Recipe; b: Board; rng: RandomState): Array {.raises: ArrayError.} =
  walk(r, 6.0, rng, b.parts, 60.0 / float(b.pace), float(b.more) / 100.0)

func layersFacts*(b: Board): string =
  "<span><b>" & $b.pace & "</b> steps a minute</span> <span>cracks × <b>" & formatFloat(float(b.more) / 100.0, ffDecimal, 1) & "</b></span>"

proc layersPanel*(b: Board; sound: Array): string {.raises: ArrayError.} =
  result = "<p class=\"app-note\">Press to switch each part on or off:</p><div class=\"app-buttons\">"
  for k, name in layerNames: result.add button(name, "data-layer=\"" & $k & "\"", b.isOn(k))
  result.add "</div>" & slider("pace", "slow", "fast", 40, 150, 1, b.pace) & slider("more", "no cracks", "many", 0, 500, 20, b.more) &
    "<p class=\"app-facts\" data-part=\"facts\">" & layersFacts(b) & "</p><div class=\"app-buttons\"><button type=\"button\" data-play=\"mine\">▶ listen</button></div>" &
    "<div data-part=\"view\">" & seen(sound, "The walk you made") & "</div>"

type Guess* = object
  ## One sound of the game: what it was, and what was said.
  isReal*, saidReal*: bool

const
  gamePage = "https://pietroppeter.github.io/narry/devlog/a-walk-made-from-numbers/#can-you-tell"
  wasNames = ["it was made", "it was real"]
  # by what it was, then by what was said: right, or one of the two ways to be wrong
  squareKinds = [["ok", "fooled"], ["doubted", "ok"]]
  squareSigns = [["🟩", "🟦"], ["🟨", "🟩"]]

func count(guesses: seq[Guess]; isReal, saidReal: bool): int =
  for g in guesses:
    if g.isReal == isReal and g.saidReal == saidReal: inc result

func right*(guesses: seq[Guess]): int = count(guesses, true, true) + count(guesses, false, false)

func byLuck*(right, asked: int): float =
  ## The chance of at least this many right when every guess is the toss of a coin.
  var ways = 1.0                # how many ways there are to be right k times
  for k in 0 .. asked:
    if k >= right: result += ways
    ways = ways * float(asked - k) / float(k + 1)
  result = result / pow(2.0, float(asked))

func odds(chance: float): string =
  if chance > 0.6: "most of the time" elif chance > 0.4: "about half of the time" else: "about once in " & $int(1.0 / chance + 0.5)

func guessFacts*(guesses: seq[Guess]): string =
  ## The score, and a square for each guess in one of four places: what it was, beside what was said.
  result = "<p class=\"app-facts\">"
  if guesses.len == 0: result.add "<span>No guesses yet: a square for each will come here</span>"
  else: result.add "<span><b>" & $right(guesses) & "</b> right of <b>" & $guesses.len & "</b></span>"
  if guesses.len >= 10: result.add "<span>a coin does this well " & odds(byLuck(right(guesses), guesses.len)) & "</span>"
  result.add "</p><table class=\"app-guesses\"><tr><td></td><th scope=\"col\">you said real</th><th scope=\"col\">you said made</th></tr>"
  for was in [1, 0]:
    result.add "<tr><th scope=\"row\">" & wasNames[was] & "</th>"
    for said in [1, 0]:
      let n = count(guesses, was == 1, said == 1)
      result.add "<td><b>" & $n & "</b> " & (if was == said: "right" else: "wrong") & "<span class=\"app-squares\">"
      for i in 0 ..< n: result.add "<i class=\"" & squareKinds[was][said] & "\"></i>"
      result.add "</span></td>"
    result.add "</tr>"
  result.add "</table>"

func shareText*(guesses: seq[Guess]): string =
  ## The game as a text to paste: a square for each guess in the order they came, ten in a line.
  let (reals, mades) = (count(guesses, true, true) + count(guesses, true, false), count(guesses, false, true) + count(guesses, false, false))
  result = "A walk in the snow: real or made? ❄️\n" & $right(guesses) & " right of " & $guesses.len & "\n"
  for i, g in guesses:
    if i mod 10 == 0: result.add "\n"
    result.add squareSigns[ord(g.isReal)][ord(g.saidReal)]
  result.add "\n\n🟩 right\n🟦 made, and I said real: " & $count(guesses, false, true) & " of " & $mades &
    "\n🟨 real, and I said made: " & $count(guesses, true, false) & " of " & $reals & "\n" & gamePage

func guessPanel*(): string =
  "<div class=\"app-buttons\"><button type=\"button\" data-game=\"next\">▶ play a sound</button><button type=\"button\" data-game=\"again\" disabled>↻ hear it again</button></div>" &
    "<p class=\"app-note\" data-part=\"answer\" aria-live=\"polite\">Play a sound, then say what it was.</p><div class=\"app-buttons\">" &
    "<button type=\"button\" data-guess=\"real\" disabled>real snow</button><button type=\"button\" data-guess=\"made\" disabled>made</button></div>" &
    "<div data-part=\"score\">" & guessFacts(@[]) & "</div><div class=\"app-buttons\"><button type=\"button\" data-game=\"copy\" disabled>copy my result</button>" &
    "<button type=\"button\" data-game=\"clear\" disabled>start over</button></div><textarea class=\"app-line\" data-part=\"text\" rows=\"9\" readonly hidden aria-label=\"My result\"></textarea>"
