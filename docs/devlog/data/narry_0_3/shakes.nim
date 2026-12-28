## What a button does to the globe. The reader looks at the glass from the front, and it turns about the line of sight only, so the picture
## of the town is painted once and turned with the glass.
import std/math
import narry except round
import ../what_happens_in_a_snow_globe/globe
import plate

type
  Shake* = enum rest, shake = "Shake it", over = "Turn it over"
  Felt* = object
    pull*, turning*: Array   ## in the glass

const lasts*: array[Shake, float] = [0.0, 1.8, 2.6]     ## seconds

proc feels*(what: Shake; t: float; angle: var float; by = 0.0; held = false): Felt {.raises: ArrayError.} =
  ## What the glass feels at a time of a gesture. `angle` is how far it is turned, `by` how fast a finger turns it, and
  ## `held` whether a finger is on it.
  let part = t / lasts[what]
  let soft = min(1.0, max(0.0, 6.0 * min(part, 1.0 - part)))
  var (aside, spin) = (0.0, by)
  if t < lasts[what]:
    case what
    of rest: discard
    of shake:
      aside = 2.0 * soft * math.sin(2.0 * PI * 3.5 * t)
      spin += 9.0 * soft * math.cos(2.0 * PI * 3.5 * t)
    of over:                 # half a turn, a moment upside down, and back
      let (go, back) = (t / 0.9, (t - 1.7) / 0.9)
      if go < 1.0: spin += PI / 0.9 * (1.0 - math.cos(2.0 * PI * go))
      elif back > 0.0: spin += PI / 0.9 * (1.0 - math.cos(2.0 * PI * back))
  elif not held:             # the foot is heavy: a globe that is let go rights itself
    let off = angle - 2.0 * PI * math.round(angle / (2.0 * PI))
    if abs(off) > 0.001: spin -= 2.5 * off
  angle += spin * step
  let (c, s) = (math.cos(angle), math.sin(angle))
  let fall = toFloats(down())
  # from the room to the glass
  let (x, y) = (fall[0] - aside, fall[1])
  Felt(pull: asarray([x * c + y * s, -x * s + y * c, fall[2]]), turning: asarray([0.0, 0.0, spin]))
