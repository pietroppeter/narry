## The four pictures of the post *Round corners, and orange for the look*, as SVG text. The first two are in the page's own colours, the other
## two in the colours of that day, which they read from colours.json.
import std/[json, strutils]

func n(x: float): string = formatFloat(x, ffDecimal, 1)
func words(x, y: float; s: string; fill = "var(--ink)"; anchor = "start"): string =
  "<text font-size=\"12\" font-family=\"var(--mono)\" fill=\"" & fill & "\" x=\"" & n(x) & "\" y=\"" & n(y) & "\" text-anchor=\"" & anchor & "\">" & s & "</text>"
func box(x, y, wide, high, round: float; paint: string): string =
  "<rect x=\"" & n(x) & "\" y=\"" & n(y) & "\" width=\"" & n(wide) & "\" height=\"" & n(high) & "\" rx=\"" & formatFloat(round, ffDecimal, 2) & "\" " & paint & "/>"
func picture(wide, high: float; label, parts: string): string =
  "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 " & n(wide) & " " & n(high) & "\" width=\"" & n(wide) &
    "\" role=\"img\" aria-label=\"" & label & "\">" & parts & "</svg>"

func tilesPicture*(shares: openArray[(string, float)]): string =
  ## A large tile for each share of the side, and under it three tiles of 13 pixels, the size they have on the roadmap.
  var parts = ""
  for i, (name, share) in shares:
    let x = 6.0 + 112.0 * float(i)
    parts.add box(x, 6, 72, 72, 72 * share, "fill=\"var(--secondary)\"")
    for k in 0 .. 2: parts.add box(x + 16.0 * float(k), 90, 13, 13, 13 * share, "fill=\"var(--secondary)\"")
    parts.add words(x, 122, name) & words(x, 138, formatFloat(100 * share, ffDecimal, 0).strip(leading = false, chars = {'.'}) & "%", "var(--muted)")
  picture(330, 144, "Three tiles: with sharp corners, with the corners of the logo, and with the corners that the other small tiles had", parts)

func cardsPicture*(radii: openArray[int]): string =
  ## The same card with each radius.
  var parts = ""
  for i, r in radii:
    let (x, y) = (6.0 + 166.0 * float(i mod 2), 6.0 + 74.0 * float(i div 2))
    parts.add box(x, y, 152, 60, float(r), "fill=\"var(--surface)\" stroke=\"var(--neutral-5)\"") & words(x + 12, y + 34, $r & " pixels")
  picture(330, 148, "The same card with corners of 2, 4, 6 and 8 pixels", parts)

proc kindsPicture*(colours: JsonNode): string =
  ## For each mode and each colour tried, a row of squares as the roadmap has them, with the new colour in four places.
  const row = ["plan", "research", "", "build", "build", "", "tooling", "performance", "", "prose", "side", "", "research", "tooling"]
  var parts = ""
  var y = 0.0
  for mode in ["light", "dark"]:
    let c = colours[mode]
    parts.add box(0, y, 330, 118, 6, "fill=\"" & c["ground"].getStr & "\"")
    var line = y + 14
    for name, tried in c["tried"]:
      parts.add words(12, line + 11, name, c["text"].getStr)
      for i, kind in row:
        let colour = if kind == "": tried["colour"].getStr else: c["kinds"][kind].getStr
        parts.add box(76.0 + 16.0 * float(i), line, 13, 13, 13 * 1.6 / 12, "fill=\"" & colour & "\"")
      line += 25
    y += 126
  picture(330, 244, "Rows of small squares in the colours of the kinds of post, with orange, teal, indigo or red among them, on a light and on a dark ground", parts)

proc toolsPicture*(colours: JsonNode): string =
  ## For each mode, a row of squares with tooling in green, one in teal and one in lime.
  const row = ["plan", "research", "tooling", "build", "tooling", "performance", "tooling", "prose", "look", "tooling", "side", "research", "tooling", "tooling"]
  var parts = ""
  var y = 0.0
  for mode in ["light", "dark"]:
    let c = colours[mode]
    parts.add box(0, y, 330, 93, 6, "fill=\"" & c["ground"].getStr & "\"")
    var line = y + 14
    for name, tools in c["tools"]:
      parts.add words(12, line + 11, name, c["text"].getStr)
      for i, kind in row:
        let colour = case kind
          of "tooling": tools["colour"].getStr
          of "look": c["tried"]["orange"]["colour"].getStr
          else: c["kinds"][kind].getStr
        parts.add box(76.0 + 16.0 * float(i), line, 13, 13, 13 * 1.6 / 12, "fill=\"" & colour & "\"")
      line += 25
    y += 101
  picture(330, 194, "Rows of small squares in the colours of the kinds of post, with tooling in green, in teal and in lime, on a light and on a dark ground", parts)
