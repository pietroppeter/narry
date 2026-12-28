## The words, places and buttons of the explorer, for the page when it is built and for the script that runs in it.
import std/[math, strformat, strutils]
import digits, deep, spots
import ../../../figures/controls
export spots

func power*(x: float): string =
  ## A number as a reader likes it: 320, 12 thousand, 10²⁶.
  if x < 1000.0: return $int(x + 0.5)
  if x < 999_500.0: return insertSep($int(x + 0.5), ',')
  const up = ["⁰", "¹", "²", "³", "⁴", "⁵", "⁶", "⁷", "⁸", "⁹"]
  let e = int(floor(log10(x) + 1e-9))
  let first = x / pow(10.0, float(e))
  result = (if first < 1.05: "" else: formatFloat(first, ffDecimal, 1) & " × ") & "10"
  for ch in $e: result.add up[ord(ch) - ord('0')]

proc coordinate*(a: Long; width: float): string =
  ## With the digits that matter at this width.
  let digits = min(max(int(ceil(-log10(width))) + 3, 4), 36)
  var half = parseLong("0." & repeat('0', digits) & "5")
  half.neg = a.neg
  (a + half).text(digits).replace("-", "−")

func enough*(pixel: float): string =
  ## Which number can still tell two neighbouring pixels apart, near a place of size 1: a step of at least one unit in the last place.
  if pixel > 1.2e-7: "a float32 is enough"
  elif pixel > 2.3e-16: "past float32"
  else: "past float64"

func verdict*(p: Path; limit: int): string =
  ## What the path from 0 says of the Julia set.
  let n = p.x.len - 1
  if p.x[n] * p.x[n] + p.y[n] * p.y[n] > far:
    return &"The path leaves at turn <b>{n}</b>, so this Julia set is <b>dust</b>."
  var pull = 1.0                      # how much a small step grows on its way round: a cycle that pulls has less than 1
  for k in 1 .. min(n - 1, 999):
    pull *= 2.0 * sqrt(p.x[n - k] * p.x[n - k] + p.y[n - k] * p.y[n - k])
    if pull < 1.0 and abs(p.x[n] - p.x[n - k]) + abs(p.y[n] - p.y[n - k]) < 1e-7:
      return (if k == 1: "The path settles at one point" else: &"The path goes round a cycle of <b>{k}</b>") & ", so this Julia set is <b>in one piece</b>."
  &"After {insertSep($n, ',')} turns the path has neither left nor settled."

proc facts*(x, y: Long; width, pixel: float; p: Path; limit: int): string =
  &"<span class=\"app-row\">across <b>{coordinate(x, width)}</b></span><span class=\"app-row\">up <b>{coordinate(y, width)}</b></span>" &
    &"<span class=\"app-row\">closer <b>{power(whole.width / width)}</b> times: {enough(pixel)}</span><span class=\"app-row app-two\">{verdict(p, limit)}</span>"

func button(name, label: string; extra = ""): string = &"<button type=\"button\" data-do=\"{name}\"{extra}>{label}</button>"

proc atlasPanel*(map, julia: string; factsNow: string): string =
  ## The explorer before its script runs: two still pictures, and the buttons.
  result = "<div class=\"app-atlas\"><div class=\"app-two-views\">" &
    "<div class=\"app-map\"><div data-still>" & map & "</div><i class=\"app-aim\"></i></div>" &
    "<div class=\"app-julia\"><div data-still>" & julia & "</div><div class=\"app-path\" data-path></div></div>" &
    "<span class=\"app-drag\">Tap to explore</span></div><div class=\"app-under\">" &
    "<div class=\"app-buttons\">" & button("closer", "+", " aria-label=\"Closer: hold to keep going\"") & button("farther", "−", " aria-label=\"Farther: hold to keep going\"") &
    button("swap", "Swap") & button("full", "Full screen") & "</div>" &
    "<p class=\"app-facts\" data-facts>" & factsNow & "</p>" &
    "<div class=\"app-buttons app-of\"><span>Fly to</span>" & button("home", "Start")
  for i, p in places: result.add &"<button type=\"button\" data-place=\"{i}\">{p.name}</button>"
  result.add "</div><p class=\"app-note\" data-note></p><div class=\"app-buttons\">" & switchButton("data-do=\"path\"", "Show the path", false) &
    switchButton("data-do=\"same\"", "Same place in both", false) & button("colours", "Colours: dusk") & button("copy", "Copy a link") & "</div>" &
    "<p class=\"app-note\" data-gpu></p></div></div>"
