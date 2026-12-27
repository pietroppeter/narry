## The figure of the post *The build-up, replayed*, drawn when the page is built: every tile, with the minutes at which it appeared, was started and
## was done, shown as it is at the last moment. `replay.nim` then moves it through time.
import std/[json, strutils]
import moment

func esc(s: string): string = s.multiReplace(("&", "&amp;"), ("\"", "&quot;"), ("<", "&lt;"))
func minute(x: JsonNode): string = (if x.kind == JNull: "" else: $x.getInt)
func series(x: JsonNode): string =
  for pair in x: result.add (if result.len > 0: "," else: "") & $pair[0].getInt & ":" & $pair[1].getInt

func tile(kind, title: string; written, started, done: JsonNode): string =
  let state = if done.kind != JNull: " done" elif started.kind != JNull: " started" else: ""
  "<i class=\"" & kind & state & "\" data-k=\"" & kind & "\" data-t=\"" & esc(title) & "\" data-w=\"" & minute(written) & "\" data-s=\"" & minute(started) &
    "\" data-d=\"" & minute(done) & "\"></i>"

func startOfDay(h: JsonNode): int =
  let hour = h["start"].getStr[11 .. ^1].split(':')
  hour[0].parseInt * 60 + hour[1].parseInt

func still*(h: JsonNode): string =
  ## The figure at its last moment, whole: what is shown before the script runs, and what it then changes.
  let last = h["end"].getInt
  var posts = ""
  for p in h["posts"]: posts.add (if posts.len > 0: "\n" else: "") & $p[0].getInt & " " & p[1].getStr.replace("`", "")
  result = "<div class=\"app-replay\" data-end=\"" & $last & "\" data-day=\"" & $startOfDay(h) & "\" data-planned=\"" & series(h["planned"]) &
    "\" data-lines=\"" & series(h["lines"]) & "\" data-posts=\"" & esc(posts) & "\">"
  result.add "<p class=\"app-facts\"><span class=\"app-row\"><b data-now>" & clock(last, startOfDay(h)) & "</b></span>" &
    "<span>steps <b data-steps></b></span> <span>functions <b data-functions></b></span> <span>posts <b data-count></b></span> <span>lines <b data-size></b></span></p>"
  result.add "<div class=\"app-slide\"><input type=\"range\" min=\"0\" max=\"" & $last & "\" step=\"1\" value=\"" & $last & "\" aria-label=\"The moment\"></div>"
  result.add "<div class=\"app-buttons\"><button type=\"button\" data-play>▶ play</button>"
  for r in h["releases"]: result.add "<button type=\"button\" data-to=\"" & $r[0].getInt & "\">" & r[1].getStr[1 .. ^1] & "</button>"
  result.add "</div><p class=\"app-note app-two\" data-said>The last post: <b>" & esc(h["posts"][^1][1].getStr.replace("`", "")) & "</b></p>"
  for p in h["phases"]:
    if p["steps"].len == 0: continue
    result.add "<p class=\"app-title\">" & (if p["id"].getStr == "side": "" else: p["id"].getStr & ". ") & esc(p["title"].getStr) & "</p><div class=\"mosaic\">"
    for s in p["steps"]: result.add tile(s["kind"].getStr, s["title"].getStr, s["written"], s["started"], s["done"])
    result.add "</div>"
  result.add "<p class=\"app-title\">The functions of the standard</p><div class=\"mosaic app-names\">"
  for s in h["sections"]:
    for f in s["functions"]:
      if not f["out"].getBool: result.add tile("function", f["name"].getStr, h["mapped"], newJNull(), f["done"])
  result.add "</div></div>"
