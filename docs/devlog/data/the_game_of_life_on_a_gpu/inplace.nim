## The figure of the post that shows why the game needs two boards: three cells in a row on a board of 5 by 5, one cell at a
## time, with one board that is written over and with two. Drawn by the page when it is built and by app.nim when the slider moves.
import std/strformat

const
  side = 5
  work* = side * side

type Cells = array[work, bool]

const start: Cells = block:
  var b: Cells
  for i in 11 .. 13: b[i] = true
  b

func around(b: Cells; i: int): int =
  ## How many neighbours of cell `i` are alive. Past the edge everybody is dead.
  let (r, c) = (i div side, i mod side)
  for y in max(r - 1, 0) .. min(r + 1, side - 1):
    for x in max(c - 1, 0) .. min(c + 1, side - 1):
      if (y != r or x != c) and b[y * side + x]: inc result

func lives(b: Cells; i: int): bool = around(b, i) == 3 or (b[i] and around(b, i) == 2)

func after(done: int): tuple[one, two: Cells; countOne, countTwo: int] =
  ## The board that is written over and the second of the two boards, when `done` cells have been worked out, and what the last
  ## cell counted in each.
  result.one = start
  for i in 0 ..< done:
    result.countOne = around(result.one, i)
    result.countTwo = around(start, i)
    result.one[i] = lives(result.one, i)
    result.two[i] = lives(start, i)

func grid(b: Cells; left, top: float; name: string; looked, written: int; done = work): string =
  ## A board. The three by three around `looked` is framed, the cell `written` has a thick edge, and what is not yet written is empty.
  result = &"<text class=\"mark\" x=\"{left:.0f}\" y=\"{top - 8:.0f}\">{name}</text>"
  for i in 0 ..< work:
    let (x, y) = (left + float(i mod side) * 30.0, top + float(i div side) * 30.0)
    let colour = (if i >= done: "none" elif b[i]: "var(--primary)" else: "var(--photo-light)")
    result.add &"<rect x=\"{x:.0f}\" y=\"{y:.0f}\" width=\"28\" height=\"28\" fill=\"{colour}\" stroke=\"var(--{(if i == written: \"ink\" else: \"line\")})\" stroke-width=\"{(if i == written: 3 else: 1)}\"" &
      (if i >= done: " stroke-dasharray=\"3 3\"" else: "") & "/>"
  if looked >= 0:
    let (r, c) = (looked div side, looked mod side)
    let (r0, c0, r1, c1) = (max(r - 1, 0), max(c - 1, 0), min(r + 1, side - 1), min(c + 1, side - 1))
    result.add &"<rect x=\"{left + float(c0) * 30.0 - 1.5:.1f}\" y=\"{top + float(r0) * 30.0 - 1.5:.1f}\" width=\"{float(c1 - c0 + 1) * 30.0 + 1.0:.1f}\" height=\"{float(r1 - r0 + 1) * 30.0 + 1.0:.1f}\" fill=\"none\" stroke=\"var(--secondary)\" stroke-width=\"3\"/>"

func boards*(done: int): string =
  ## The drawing when `done` cells of 25 have been worked out.
  let (one, two, _, _) = after(done)
  let last = done - 1
  result = "<svg class=\"arr\" xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 342 372\" width=\"342\" role=\"img\" aria-label=\"The game on one board and on two\">"
  result.add grid(one, 4, 26, "One board, written over", last, last)
  result.add grid(start, 4, 216, "Two: read this one", last, -1)
  result.add grid(two, 188, 216, "write this one", -1, last, done)
  result.add "</svg>"

func said*(done: int): string =
  ## What the last cell counted, in words.
  if done == 0: return "<span>Nothing is worked out yet.</span>"
  let (one, two, a, b) = after(done)
  let i = done - 1
  func fate(alive: bool): string = (if alive: "alive" else: "dead")
  result = &"<span>cell <b>{done}</b> of {work}</span> <span>one board: counts <b>{a}</b>, {fate(one[i])}</span> <span>two boards: counts <b>{b}</b>, {fate(two[i])}</span>"
  if a != b: result.add " <span><u>they differ</u></span>"
  if done == work: result.add &" <span>{(if one == two: \"the same board\" else: \"two different boards\")}</span>"

when isMainModule:
  for d in 0 .. work: echo said(d)
