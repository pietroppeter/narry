## Instruments of clay, synthesized: no samples, no libraries. Pots, a jug, an ocarina, steps in the snow, and the hops of a tile.
import std/[math, random]

const
  rate* = 44100
  beat* = 0.5                                       # 120 beats a minute
  scale = [0, 2, 4, 7, 9]                          # a major pentatonic: no note clashes with another

type Track* = object
  buf*: seq[float]
  seconds*: float

func newTrack*(seconds: float): Track =
  ## A loop of `seconds`, with room for the last notes to ring; `wrap` folds that tail back to the start.
  Track(buf: newSeq[float](int((seconds + 3) * rate)), seconds: seconds)

const middle* = 60

func note*(degree: int, base = middle): float =
  ## The frequency of a degree of the pentatonic scale above MIDI note `base` (60 is the C in the middle of a piano).
  let octave = floorDiv(degree, scale.len)
  let midi = base + 12 * octave + scale[floorMod(degree, scale.len)]
  440.0 * pow(2.0, (midi - 69).float / 12)

proc add*(t: var Track, at: float, sound: proc (s: float): float, length: float) =
  let start = int(at * rate)
  for i in 0 ..< int(length * rate):
    if start + i < t.buf.len: t.buf[start + i] += sound(i / rate)

func tone*(s, freq, attack, fade: float): float =
  ## A sine that comes in softly and fades.
  (1 - exp(-s / attack)) * exp(-s / fade) * sin(TAU * freq * s)

proc pot*(t: var Track, at, freq: float, loud = 0.25, length = 1.2) =
  ## A clay pot tapped with a finger: a round note, a duller one above it that is gone at once, and the knock of the finger.
  var r = initRand(int(at * 1000))
  var dull = 0.0
  t.add(at, proc (s: float): float =
    dull += 0.09 * (r.rand(2.0) - 1 - dull)                          # noise without its high part
    loud * (tone(s, freq, 0.004, 0.24) + 0.28 * tone(s, freq * 2.7, 0.003, 0.05) + 0.12 * tone(s, freq * 0.5, 0.006, 0.3) +
            1.1 * dull * exp(-s * 70)), length)

proc ocarina*(t: var Track, at, freq: float, loud = 0.12, length = 0.5) =
  ## A flute of clay: nearly a sine, with a little breath, and a tremble that comes late.
  var r = initRand(int(at * 1000) + 7)
  var breath, phase = 0.0
  t.add(at, proc (s: float): float =
    breath += 0.12 * (r.rand(2.0) - 1 - breath)
    let shape = (1 - exp(-s / 0.035)) * (if s < length: 1.0 else: exp(-(s - length) / 0.07))
    phase += TAU * freq * (1 + 0.004 * min(s, 1) * sin(TAU * 5.0 * s) - 0.02 * exp(-s / 0.03)) / rate
    loud * shape * (sin(phase) + 0.07 * sin(2 * phase) + 0.03 * sin(3 * phase) + 0.10 * breath), length + 0.5)

proc jug*(t: var Track, at, freq: float, loud = 0.16) =
  ## A clay jug, struck on its mouth: a low note that bends up as the hand leaves.
  var phase = 0.0
  t.add(at, proc (s: float): float =
    phase += TAU * freq * (1 + 0.35 * (1 - exp(-s / 0.07))) / rate
    loud * (1 - exp(-s / 0.006)) * exp(-s / 0.2) * sin(phase), 1.0)

proc crunch*(t: var Track, at: float, loud = 0.05, seed = 1) =
  ## A step in soft snow, in place of the sleigh bells: a breath of dull noise.
  var r = initRand(seed)
  var low, lower = 0.0
  t.add(at, proc (s: float): float =
    low += 0.25 * (r.rand(2.0) - 1 - low)
    lower += 0.05 * (low - lower)
    loud * (1 - exp(-s / 0.012)) * exp(-s / 0.045) * (low - lower) * 2, 0.3)

proc boing*(t: var Track, at: float, loud = 0.2) =
  ## A hop: clay that is pulled and let go, a sine that slides up a fifth and back.
  var phase = 0.0
  t.add(at, proc (s: float): float =
    phase += TAU * 165 * (1 + 0.5 * sin(PI * min(s / 0.26, 1))) / rate
    loud * (1 - exp(-s / 0.015)) * exp(-s * 8) * sin(phase), 0.5)

proc room*(t: var Track, much = 0.16) =
  ## A small room: a few soft echoes, each duller than the note.
  let dry = t.buf
  for (late, part) in [(0.031, 1.0), (0.047, 0.8), (0.071, 0.62), (0.097, 0.48), (0.139, 0.34), (0.193, 0.22)]:
    var dull = 0.0
    let d = int(late * rate)
    for i in d ..< t.buf.len:
      dull += 0.2 * (dry[i - d] - dull)
      t.buf[i] += much * part * dull

proc pcm*(t: Track): seq[int16] =
  ## 16 bits, with a fade in the last half second.
  let n = int(t.seconds * rate)
  var loop = t.buf[0 ..< n]
  for i in 0 ..< rate div 2: loop[n - 1 - i] *= i / (rate div 2)
  var peak = 1e-9
  for x in loop: peak = max(peak, abs(x))
  for x in loop: result.add int16(x / peak * 0.8 * 32767)

proc writeWav*(path: string, data: seq[int16]) =
  ## A mono 16-bit PCM WAV.
  var f = open(path, fmWrite)
  defer: f.close()
  proc u32(x: int) = (var v = uint32(x); discard f.writeBuffer(v.addr, 4))
  proc u16(x: int) = (var v = uint16(x); discard f.writeBuffer(v.addr, 2))
  f.write "RIFF"; u32(36 + data.len * 2); f.write "WAVEfmt "
  u32(16); u16(1); u16(1); u32(rate); u32(rate * 2); u16(2); u16(16)
  f.write "data"; u32(data.len * 2)
  if data.len > 0: discard f.writeBuffer(data[0].unsafeAddr, data.len * 2)

proc thud*(t: var Track, at: float, loud = 0.3) =
  ## Clay on snow: a low sine that drops.
  t.add(at, proc (s: float): float = loud * exp(-s * 18) * sin(TAU * (95 - 120 * s) * s), 0.25)
