## The figure to press of the post *narry 0.2*, compiled with `nim js` when the page is built: a snow crystal from few numbers, as a
## sum of parts and as a sum of waves. The page calls `firstPanel` too, for what is shown before the script runs.
import std/[math, strutils]
import narry
import few

const
  most = 30                    ## how many parts the slider goes to
  shades = 8
  width = 200.0
  across = width / float(side)       ## the width of a cell

func short(x: float): string = formatFloat(x, ffDecimal, 1)

proc drawing(picture: Array; title: string): string {.raises: ArrayError.} =
  ## A picture as a dot for each cell, on the six-sided floor: one path for each shade.
  let bright = toFloats(clip(picture, 0.0, 1.0))
  var paths: array[1 .. shades, string]
  for i, x in bright:
    let shade = int(x * float(shades) + 0.5)
    if shade == 0: continue
    let (row, column) = (i div side - edge, i mod side - edge)
    paths[shade].add "M" & short((float(column) + float(row) / 2) * across + width / 2) & " " & short(float(row) * across * sqrt(3.0) / 2 + width / 2) & "h0"
  result = "<svg class=\"flake\" viewBox=\"0 0 200 200\" role=\"img\" aria-label=\"" & title & "\"><rect class=\"sky\" width=\"200\" height=\"200\"/><g class=\"dots\" stroke-width=\"" &
    short(across * 1.25) & "\">"
  for shade, path in paths:
    if path.len > 0: result.add "<path class=\"ice5\" stroke-opacity=\"" & formatFloat(shade / shades, ffDecimal, 2) & "\" d=\"" & path & "\"/>"
  result.add "</g></svg>"

func percent(x: float): string = $int(x * 100 + 0.5) & "%"
func count(n: int; what: string): string = $n & " " & what & (if n == 1: "" else: "s")

proc pair(c: Crystal; k: int): string {.raises: ArrayError.} =
  ## Both pictures for one place of the slider, and what each says under it.
  let (parts, waves) = (c.fromParts(k), c.fromWaves(k))
  "<div><p class=\"app-title\">" & count(k, "part") & "</p>" & drawing(parts, "The sum of the first parts") & "<p class=\"app-note\">off by <b>" & percent(c.off(parts)) & "</b></p></div>" &
    "<div><p class=\"app-title\">" & count(wavesFor(k), "wave") & "</p>" & drawing(waves, "The sum of the largest waves") & "<p class=\"app-note\">off by <b>" & percent(c.off(waves)) & "</b></p></div>"

proc facts(k: int): string =
  "<span>numbers for each picture <b>" & $numbers(k) & "</b></span> <span>cells in the crystal <b>" & $(side * side) & "</b></span>"

proc panel(c: Crystal; text: string; k: int): string {.raises: ArrayError.} =
  "<p class=\"app-facts\" data-facts>" & facts(k) & "</p><div class=\"app-pair\" data-pair>" & pair(c, k) & "</div>" &
    "<div class=\"app-slide app-buttons\"><button type=\"button\" data-step=\"-1\" aria-label=\"less\">−</button><input type=\"range\" min=\"1\" max=\"" & $most &
    "\" value=\"" & $k & "\" aria-label=\"how many parts\"><button type=\"button\" data-step=\"1\" aria-label=\"more\">+</button></div>" &
    "<form class=\"app-buttons\"><input class=\"app-name\" maxlength=\"40\" autocomplete=\"off\" aria-label=\"The text that chooses the crystal\" value=\"" & text & "\"><button type=\"submit\">Grow</button></form>"

proc firstPanel*(): string {.raises: ArrayError.} = panel(crystal("narry"), "narry", 4)

when defined(js) and isMainModule:
  import std/dom
  proc valueOf(e: Element): int {.importjs: "(+#.value)".}
  proc textOf(e: Element): cstring {.importjs: "#.value".}
  proc setValue(e: Element; x: int) {.importjs: "#.value = #".}
  proc closest(e: Element; what: cstring): Element {.importjs: "#.closest(#)".}

  proc start(root: Element) =
    var c = crystal("narry")
    let slide = root.querySelector("input[type=range]")
    proc show() =
      let k = slide.valueOf
      root.querySelector("[data-facts]").innerHTML = cstring(facts(k))
      root.querySelector("[data-pair]").innerHTML = cstring(pair(c, k))
    slide.addEventListener("input", proc (ev: Event) = show())
    root.addEventListener("click", proc (ev: Event) =
      let button = Element(ev.target).closest("[data-step]")
      if button != nil:
        slide.setValue(slide.valueOf + parseInt($button.getAttribute("data-step")))
        show())
    root.querySelector("form").addEventListener("submit", proc (ev: Event) =
      ev.preventDefault()
      let field = root.querySelector(".app-name")
      c = crystal($field.textOf)
      field.blur()
      show())

  for root in document.querySelectorAll(".app[data-app=\"few\"]"): start(root)
