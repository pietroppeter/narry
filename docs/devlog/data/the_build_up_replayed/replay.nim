## The script of the figure, compiled with `nim js`: it moves the tiles of `tiles.nim` through time, and changes the class of a tile and nothing else.
import std/[dom, strutils]
import moment


proc number(s: string): int = (if s.len == 0: high(int32).int else: parseInt(s))       # never: later than every moment
proc attr(el: Element; name: cstring): string = $el.getAttribute(name)

type
  Tile = object
    el: Element
    written, started, done: int
    isStep, isSide: bool
    shown: string
  Replay = ref object
    root, slider, play: Element
    tiles: seq[Tile]
    planned, lines: seq[(int, int)]
    posts: seq[(int, string)]
    last, day, now: int
    playing: bool

proc pairs(s: string): seq[(int, int)] =
  for part in s.split(','):
    let two = part.split(':')
    result.add (parseInt(two[0]), parseInt(two[1]))

proc at(series: seq[(int, int)]; now: int): int =
  result = 0
  for (minute, value) in series:
    if minute <= now: result = value

proc put(r: Replay; name, text: string) = r.root.querySelector(cstring("[" & name & "]")).textContent = cstring(text)

proc show(r: Replay; moment: int) =
  r.now = max(0, min(moment, r.last))
  var steps, functions, posts = 0
  for t in r.tiles.mitems:
    let state = if r.now >= t.done: "done" elif r.now >= t.started: "started" elif r.now >= t.written: "planned" else: "later"
    if state == "done":
      if t.isStep: (if not t.isSide: inc steps)
      else: inc functions
    if state != t.shown:
      t.shown = state
      t.el.className = cstring(attr(t.el, "data-k") & " " & state)
  var title = "nothing yet"
  for (minute, name) in r.posts:
    if minute <= r.now:
      inc posts
      title = name
  r.put("data-now", clock(r.now, r.day))
  r.put("data-steps", $steps & " of " & $r.planned.at(r.now))
  r.put("data-functions", $functions)
  r.put("data-count", $posts)
  r.put("data-size", $r.lines.at(r.now))
  r.root.querySelector("[data-said]").innerHTML = "The last post: <b></b>"
  r.root.querySelector("[data-said] b").textContent = cstring(title)
  r.slider.value = cstring($r.now)

proc pause(r: Replay; playing: bool) =
  r.playing = playing
  r.play.textContent = if playing: "■ stop" else: "▶ play"

proc describe(r: Replay; el: Element) =
  ## What a tile is, when it is pressed.
  let done = number(attr(el, "data-d"))
  r.root.querySelector("[data-said]").innerHTML = "<b></b> <span></span>"
  r.root.querySelector("[data-said] b").textContent = el.getAttribute("data-t")
  r.root.querySelector("[data-said] span").textContent = if done > r.last: cstring"not done yet" else: cstring("done on " & clock(done, r.day))

proc start(root: Element) =
  let r = Replay(root: root, slider: root.querySelector("input"), play: root.querySelector("[data-play]"), last: number(attr(root, "data-end")),
                 day: number(attr(root, "data-day")), planned: pairs(attr(root, "data-planned")), lines: pairs(attr(root, "data-lines")))
  for line in attr(root, "data-posts").splitLines:
    let cut = line.find(' ')
    r.posts.add (parseInt(line[0 ..< cut]), line[cut + 1 .. ^1])
  for group in root.querySelectorAll(".mosaic"):
    let names = group.classList.contains("app-names")
    for el in group.querySelectorAll("i"):
      r.tiles.add Tile(el: el, written: number(attr(el, "data-w")), started: number(attr(el, "data-s")), done: number(attr(el, "data-d")),
                       isStep: not names, isSide: attr(el, "data-k") == "side")
  r.show(r.last)
  r.slider.addEventListener("input", proc (ev: Event) =
    r.pause(false)
    r.show(parseInt($r.slider.value)))
  root.addEventListener("click", proc (ev: Event) =
    let el = Element(ev.target)
    if el == r.play:
      if not r.playing and r.now >= r.last: r.show(0)
      r.pause(not r.playing)
    elif el.hasAttribute("data-to"):
      r.pause(false)
      r.show(number(attr(el, "data-to")))
    elif el.hasAttribute("data-t"):
      r.pause(false)
      r.describe(el))
  discard dom.window.setInterval(proc () =
    if r.playing:
      r.show(r.now + max(1, r.last div 600))                                  # the whole history in half a minute
      if r.now >= r.last: r.pause(false), 50)

for root in document.querySelectorAll(".app-replay"): start(root)
