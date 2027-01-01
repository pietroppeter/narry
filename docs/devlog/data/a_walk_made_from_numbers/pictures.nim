## The pictures of the post *Recreating the sound of a walk in the snow*, as SVG text: one step and its cracks, how strong each pitch is, and how far the walks are.
## They name no colour but the page's own, so they follow light and dark.
import std/[strutils, math]

const
  wide = 340.0
  left = 36.0
  right = 332.0
  above = 18.0
  tall = 130.0
  foot = above + tall

func n(x: float): string =
  result = formatFloat(x, ffDecimal, 1)
  if result.endsWith(".0"): result.setLen(result.len - 2)
  if result == "-0": result = "0"

func words(x, y: float; anchor, s: string): string =
  "<text class=\"lab\" x=\"" & n(x) & "\" y=\"" & n(y) & "\" text-anchor=\"" & anchor & "\">" & s & "</text>"
func line(x1, y1, x2, y2: float; strong = ".14"): string =
  "<line x1=\"" & n(x1) & "\" y1=\"" & n(y1) & "\" x2=\"" & n(x2) & "\" y2=\"" & n(y2) & "\" stroke=\"currentColor\" stroke-opacity=\"" & strong & "\"/>"
func svg(high: float; label, inside: string): string =
  "<svg class=\"arr\" xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 " & n(wide) & " " & n(high) & "\" width=\"" & n(wide) &
    "\" role=\"img\" aria-label=\"" & label & "\">" & inside & "</svg>"

func oneStep*(shape, cracks: seq[float]; first, each, crackFrom: float): string =
  ## The swell of a step, a point every `each` seconds from `first`, over bars with the cracks a second, from `crackFrom`.
  const (low, high) = (-0.4, 0.8)
  func px(t: float): float = left + (t - low) / (high - low) * (right - left)
  var most = 0.0
  for c in cracks: most = max(most, c)
  var body = words(0, 10, "start", "how strong")
  for i, c in cracks:
    let h = c / most * tall * 0.8
    body.add "<rect x=\"" & n(px(crackFrom + each * float(i)) + 1) & "\" y=\"" & n(foot - h) & "\" width=\"" & n(px(each) - px(0.0) - 2) & "\" height=\"" & n(h) &
      "\" fill=\"var(--secondary)\" fill-opacity=\".45\"/>"
  var d = ""
  for i, v in shape: d.add (if i == 0: "M" else: "L") & n(px(first + each * float(i))) & " " & n(foot - v * tall)
  body.add "<path d=\"" & d & "\" fill=\"none\" stroke=\"var(--primary)\" stroke-width=\"2.4\"/>"
  body.add line(left, foot, right, foot, ".5")
  for t in [-0.4, -0.2, 0.0, 0.2, 0.4, 0.6, 0.8]:
    body.add line(px(t), foot, px(t), foot + 4, ".5") & words(px(t), foot + 16, "middle", n(t).replace("-", "−"))
  body.add words(right, foot + 31, "end", "seconds from the loudest moment")
  body.add "<line x1=\"36\" x2=\"54\" y1=\"" & n(foot + 46) & "\" y2=\"" & n(foot + 46) & "\" stroke=\"var(--primary)\" stroke-width=\"2.4\"/>" &
    words(60, foot + 50, "start", "the crush")
  body.add "<rect x=\"36\" y=\"" & n(foot + 57) & "\" width=\"18\" height=\"11\" fill=\"var(--secondary)\" fill-opacity=\".45\"/>" &
    words(60, foot + 67, "start", "the cracks: how many come")
  svg(foot + 73, "One step: the crush swells and dies, and most cracks come as it dies", body)

func howFar*(rows: seq[(string, float, bool)]): string =
  ## A bar for each sound, as long as it is far from the real walk.
  var most = 0.0
  for r in rows: most = max(most, r[1])
  var body = ""
  for i, (name, far, real) in rows:
    let y = 38.0 * float(i)
    body.add words(0, y + 11, "start", name)
    body.add "<rect x=\"0\" y=\"" & n(y + 16) & "\" width=\"" & n(far / most * 296.0) & "\" height=\"13\" fill=\"var(--" & (if real: "primary" else: "secondary") & ")\"/>"
    body.add words(far / most * 296.0 + 6, y + 27, "start", formatFloat(far, ffDecimal, 1))
  svg(38.0 * float(rows.len), "How far each sound is from the real walk, in decibels", body)

func colours*(names: openArray[string]; pitch: seq[float]; strength: openArray[seq[float]]): string =
  ## Decibels under the loudest against pitch, a line for each name: the first grey, the others in the page's two colours.
  const (low, high, lowest) = (100.0, 10500.0, -45.0)
  func px(f: float): float = left + ln(f / low) / ln(high / low) * (right - left)
  func py(d: float): float = above + d / lowest * tall
  const inks = ["currentColor\" stroke-opacity=\".6", "var(--primary)", "var(--secondary)"]
  var body = words(0, 10, "start", "decibels under the loudest")
  for d in [0.0, -15.0, -30.0, -45.0]: body.add line(left, py(d), right, py(d)) & words(left - 5, py(d) + 4, "end", n(d).replace("-", "−"))
  for f in [100.0, 300, 1000, 3000, 10000]: body.add line(px(f), foot, px(f), foot + 4, ".5") & words(min(px(f), right - 14), foot + 16, "middle", n(f))
  body.add words(right, foot + 31, "end", "hertz (waves a second)")
  for k, name in names:
    var d = ""
    for i, v in strength[k]: d.add (if i == 0: "M" else: "L") & n(px(pitch[i])) & " " & n(py(v))
    let y = foot + 44 + 16 * float(k)
    body.add "<path d=\"" & d & "M36 " & n(y) & "H54\" fill=\"none\" stroke=\"" & inks[k] & "\" stroke-width=\"2.2\"/>" & words(60, y + 4, "start", name)
  svg(foot + 84, "How strong each pitch is in the three layers", body)

func fading*(names: openArray[string]; loud: openArray[seq[float]]): string =
  ## How loud the cracks are along a step, a point for each tenth of a second from -0.3: a line for each name.
  const (high, low) = (-24.0, -40.0)
  func px(t: float): float = left + (t + 0.3) * (right - left)
  func py(d: float): float = above + (high - d) / (high - low) * tall
  const inks = ["currentColor\" stroke-opacity=\".6\" stroke-dasharray=\"4 3", "var(--secondary)", "var(--primary)"]
  var body = words(0, 10, "start", "decibels")
  for d in [-24.0, -28.0, -32.0, -36.0, -40.0]: body.add line(left, py(d), right, py(d)) & words(left - 5, py(d) + 4, "end", n(d).replace("-", "−"))
  for t in [-0.2, 0.0, 0.2, 0.4, 0.6]: body.add line(px(t), foot, px(t), foot + 4, ".5") & words(px(t), foot + 16, "middle", n(t).replace("-", "−"))
  body.add words(right, foot + 31, "end", "seconds from the loudest moment")
  for k, name in names:
    var d = ""
    for i, v in loud[k]: d.add (if i == 0: "M" else: "L") & n(px(-0.25 + 0.1 * float(i))) & " " & n(py(v))
    let y = foot + 44 + 16 * float(k)
    body.add "<path d=\"" & d & "M36 " & n(y) & "H54\" fill=\"none\" stroke=\"" & inks[k] & "\" stroke-width=\"2.2\"/>" & words(60, y + 4, "start", name)
  svg(foot + 84, "How loud the cracks are along a step: the real ones, the first made ones and the new ones", body)
