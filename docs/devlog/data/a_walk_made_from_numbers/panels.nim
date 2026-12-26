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

func guessFacts*(right, asked: int): string =
  if asked == 0: "<span>No guesses yet</span>" else: "<span><b>" & $right & "</b> right of <b>" & $asked & "</b></span>"

func guessPanel*(): string =
  "<div class=\"app-buttons\"><button type=\"button\" data-play=\"guess\">▶ play one</button></div><p class=\"app-note\">Was it…</p><div class=\"app-buttons\">" &
    "<button type=\"button\" data-guess=\"real\">real snow</button><button type=\"button\" data-guess=\"made\">made</button></div>" &
    "<p class=\"app-note\" data-part=\"answer\" aria-live=\"polite\">Press <b>play one</b> first.</p><p class=\"app-facts\" data-part=\"score\">" & guessFacts(0, 0) & "</p>"
