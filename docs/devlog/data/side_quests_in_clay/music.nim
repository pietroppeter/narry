## The sound of "Side quests", with pots and an ocarina: every note is something you see, a hop, a landing, a crystal that grows, a cell that
## is born. The times are those of the scenes.
##
##   nim r -d:release music.nim side_quests.wav [pots]     pots: without the ocarina
import std/[math, os]
import instruments

proc film(sung: bool): Track =
  ## `sung`: the ocarina has the melody where the tiles have something to say; without it, pots have it too.
  proc call(t: var Track, at: float, n: int, long: float) =
    if sung: t.ocarina(at, note(n), 0.085, long) else: t.pot(at, note(n), 0.13)
  result = newTrack(31)
  const (a, b, c, d, z, e) = (0.0, 5.0, 10.0, 14.5, 19.0, 23.0)       # when each shot starts; at z the blue tiles sleep
  # a jug and steps in the snow under it all, but not while the tiles sleep, nor when the last tile is in the air
  for i in 0 ..< 62:
    let at = i.float * beat
    if at >= z and at < e: continue
    let i = if at >= e: i - 8 else: i                                  # the bass goes on from where it stopped
    if at >= e + 1.0 and at < e + 2.0: continue
    result.crunch(at, if i mod 2 == 0: 0.07 else: 0.04, seed = i)
    if i mod 2 == 0: result.jug(at, note([0, 0, 3, 3, 1, 1, 4, 4][(i div 2) mod 8], 41), 0.17)
  # three tiles arrive, one note each; the fourth note does not come
  for (at, n) in [(0.5, 0), (1.0, 0), (1.0, 2), (1.5, 2), (1.5, 4), (2.2, 4)]:
    result.boing(a + at - 0.4, 0.07); result.thud(a + at, 0.22); result.pot(a + at, note(n), 0.16)
  for i, n in [6, 5]: result.call(a + 3.0 + 0.3 * i.float, n, 0.26)
  # the crystal: a hop, a landing, a chime one step higher
  for i in 0 ..< 7:
    let at = b + 0.5 * (i + 1).float
    result.boing(at - 0.4, 0.07); result.thud(at, 0.2)
    if i >= 1: result.pot(at, note(2 * (i - 1)), 0.18)
  result.boing(b + 4.05, 0.14); result.thud(b + 4.5, 0.3)
  for n in [4, 7]: result.call(b + 4.5, n, 0.45)
  # the game of life: a tick for each generation
  for g in 0 ..< 18: result.pot(c + 0.25 * g.float, note([0, 2, 4, 2][g mod 4] + g div 4, middle), 0.13, 0.5)
  # the snowman gets a head, then a nose
  for at in [0.5, 1.0]: result.boing(d + at - 0.4, 0.07); result.thud(d + at, 0.2)
  result.boing(d + 1.6, 0.16); result.thud(d + 2.0, 0.35)
  result.pot(d + 2.5, note(9), 0.2)
  for i, n in [4, 6, 4, 6]: result.call(d + 2.9 + 0.33 * i.float, n, 0.24)
  # they sleep: a slow breath, in and out, twice; a pot for each figure of the 39, and a drop for each letter that comes
  for (late, n, long) in [(0.1, -3, 0.5), (0.85, -5, 0.6), (2.5, -3, 0.3)]: result.ocarina(z + late, note(n), 0.035, long)
  result.pot(z + 1.08, note(2), 0.13); result.pot(z + 1.33, note(4), 0.13)
  for i in 0 ..< 8: result.pot(z + 1.5 + 0.1 * i.float, note([5, 7, 5, 7, 8, 7, 5, 4][i]), 0.035, 0.4)
  # home: the fourth note at last, and a chord
  for at in [0.5, 1.0, 1.25]: result.boing(e + at - 0.4, 0.06); result.thud(e + at, 0.2)
  result.boing(e + 1.4, 0.16); result.thud(e + 2.0, 0.45)
  for n in [0, 2, 4, 5]: result.pot(e + 2.0, note(n), 0.17, 2.5)
  for i, n in [0, 2, 4, 5, 7]: result.pot(e + 3.33 + 0.25 * i.float, note(n), 0.2)      # N A R R Y
  result.thud(e + 5.0, 0.3)
  for i, n in [10, 9, 7, 5]: result.pot(e + 5.0 + 0.125 * i.float, note(n), 0.12)
  for n in [0, 2, 4]: result.pot(e + 6.0, note(n), 0.14, 2.5)
  for n in [4, 7]: result.call(e + 6.0, n, 0.9)
  result.room

when isMainModule:
  writeWav(if paramCount() > 0: paramStr(1) else: "side_quests.wav", film(sung = paramCount() < 2 or paramStr(2) != "pots").pcm)
