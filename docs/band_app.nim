## The band of pictures at the top of the home page: two rows of squares that move slowly sideways, in an order that
## is drawn at random at every visit, and never ends. A finger
## or the wheel pushes them. A press on a square makes it as tall as the band, with what it is and a link to its page; a
## press anywhere else makes it small again. Some squares have a film: a few of those on the screen play at a time, chosen at random, and when
## one ends another starts; under a mouse only that square plays. Nothing moves by itself for a reader who asked for less motion, and without
## this script the squares are links in a row that scrolls. Compiled with `nim js` when the page is built.
import std/[dom, math, random]

type
  Seen = ref object
    isIntersecting: bool
  Pointer = ref object of Event
    clientX: float
    pointerId, button: int
    pointerType: cstring
  Wheel = ref object of Event
    deltaX, deltaY: float
  Box = object
    x, y, width, height: float

proc stillness(): bool {.importjs: "matchMedia('(prefers-reduced-motion: reduce)').matches@".}
proc play(film: Element, failed: proc (refused: bool)) {.importjs: "#.play().catch(e => { if (e.name != 'AbortError') (#)(e.name == 'NotAllowedError') })".}
  ## A browser may refuse, to save power, or not find the file: the picture stays. A `pause` before the film has begun is no failure.
proc rewind(film: Element) {.importjs: "(#.currentTime = 0)".}
proc pause(film: Element) {.importjs: "#.pause()".}
proc watch(el: Element, changed: proc (seen: seq[Seen])) {.importjs: "((el, changed) => new IntersectionObserver(changed).observe(el))(#, #)".}
proc eachFrame(run: proc (now: float)) {.importjs: "requestAnimationFrame(#)".}
proc within(el: Element, selector: cstring): Element {.importjs: "#.closest(#)".}
proc attr(el: Element, name: cstring): cstring {.importjs: "(#.getAttribute(#) || '')".}
proc hold(el: Element, pointer: int) {.importjs: "#.setPointerCapture(#)".}
proc focusQuietly(el: Element) {.importjs: "#.focus({preventScroll: true})".}
proc unscroll(el: Element) {.importjs: "(#.scrollLeft = 0)".}
proc keyboardFocus(el: Element): bool {.importjs: "#.matches(':focus-visible')".}
proc place(el: Element, name, value: cstring) {.importjs: "#.style.setProperty(#, #)".}
proc ready(picture: Element, then: proc ()) {.importjs: "#.decode().then(#, () => {})".}
proc layOut(el: Element) {.importjs: "#.offsetWidth".}               # reading a size makes the browser apply what was set before

const
  cruise = 18.0      ## how fast the band goes by itself, in pixels a second
  tapped = 6.0       ## a finger that moved less than this pressed, it did not drag

let
  band = document.querySelector(".band")
  track = band.querySelector("ul")
  squares = block:             # in the order of this visit, which is also the order of the tabulator key
    randomize()
    var all: seq[Element]
    for square in track.querySelectorAll("li"): all.add square
    shuffle(all)
    for square in all: track.appendChild(square)
    all
  card = band.querySelector(".card")
  stopper = document.querySelector(".band-hint button")

var
  moving = not stillness()
  onScreen, over, held, dragged = false
  at, speed = 0.0                    # how far the band has gone, and how fast it goes now
  column = 1.0                       # the width of a column with its gap
  fromX, lastX, lastTime = 0.0
  opened: Element = nil
  lifted: Element = nil              # the square whose picture the card shows: it leaves its place, until the card is back in it
  ahead, behind: seq[int]            # which square stands in each place of the band: two places are a column, `ahead` from column 0 on, `behind` from column -1 back
  deck, deckBehind: seq[int]         # the squares that still have to be dealt, on either side, before all are dealt again
  spotOf = newSeq[int](squares.len)   # the place where each square was drawn last
  playing: seq[int]                  # the squares whose films have their turn, playing or held
  waiting: seq[int]                  # the squares whose films wait for theirs, in a random order: all have a turn before one has two
  under = -1                         # the square under the mouse
  refused = false                    # the browser plays no film by itself

proc box(el: Element): Box =
  ## Where an element is inside the band.
  let (r, b) = (el.getBoundingClientRect(), band.getBoundingClientRect())
  Box(x: r.left - b.left, y: r.top - b.top, width: r.width, height: r.height)

let apart = min(28, squares.len - 2)
  ## Two places with the same square are more than this many places apart: more than a window shows, since a column is at least 9.6 hundredths of
  ## it wide. So a square is never wanted in two places at once, also when their number is odd, and one is always free to be dealt.

proc deal(deck: var seq[int]; row: seq[int]; other: seq[int] = @[]) : int =
  ## The next square of a row: any that was not dealt a moment ago. All are dealt once before one is dealt twice.
  if deck.len == 0:
    for i in 0 ..< squares.len: deck.add i
  shuffle(deck)
  for k, i in deck:
    var near = false
    for back in 1 .. apart:
      let j = row.len - back
      if j >= 0: near = near or row[j] == i
      elif -j - 1 < other.len: near = near or other[-j - 1] == i      # `behind` starts beside the first squares of `ahead`
    if not near:
      result = i
      deck.delete(k)
      return
  result = deck.pop()       # only when a page has a handful of squares

proc squareAt(spot: int): int =
  ## Which square stands in a place. What was dealt stays, so a reader who pushes the band back finds what was there.
  while spot >= ahead.len: ahead.add deal(deck, ahead)
  while -spot - 1 >= behind.len: behind.add deal(deckBehind, behind, ahead)
  if spot >= 0: ahead[spot] else: behind[-spot - 1]

proc put(i, spot: int) =
  ## Draws a square in a place, by moving it from where the page has it.
  spotOf[i] = spot
  let (columns, rows) = (floorDiv(spot, 2) - i div 2, floorMod(spot, 2) - i mod 2)
  squares[i].place("transform", if columns == 0 and rows == 0: cstring"" else: cstring("translate(" & $(columns.float * column) & "px," & $(rows.float * column) & "px)"))

proc lay() =
  ## Moves the track, and draws the squares of the columns that come into the window. A square is touched only then, not at every frame.
  track.place("transform", cstring("translate3d(" & $(-at) & "px,0,0)"))
  let first = int(floor(at / column))
  for spot in 2 * (first - 1) .. 2 * (first + int(ceil(band.clientWidth.float / column)) + 1) + 1:
    let i = squareAt(spot)
    if spotOf[i] != spot: put(i, spot)

proc measure() =
  let before = column
  track.place("transform", "")
  for square in squares: square.place("transform", "")
  column = squares[2].box.x - squares[0].box.x      # to a fraction of a pixel: twelve roundings would close a gap
  if ahead.len == 0:
    for i in 0 ..< squares.len:                     # the page already has them in this order
      ahead.add i
      spotOf[i] = i
  else:
    at = at / before * column
    for i in 0 ..< squares.len: put(i, spotOf[i])
  lay()

proc film(i: int): Element = squares[i].querySelector("video")

proc inSight(i: int): bool =
  ## Whether at least half of a square is inside the window.
  let b = squares[i].box
  b.x + b.width / 2 > 0 and b.x + b.width / 2 < band.clientWidth.float

proc wantedFilms(): int =
  ## A third of the squares in sight, and four at most: two on a phone.
  clamp(int(band.clientWidth.float / column * 2 / 3 + 0.5), 1, 4)

proc start(f: Element, i: int) =
  f.play(proc (no: bool) =
    if no: refused = true
    f.classList.remove("on")
    if i in playing: playing.delete(playing.find(i))
    if i in waiting: waiting.delete(waiting.find(i)))
  f.classList.add("on")

proc films() =
  ## Gives each film its turn. Called when something changed, and twice a second while the band is on the screen.
  if refused: return
  let run = moving and onScreen and opened.isNil
  for i in 0 ..< squares.len:
    if i in playing and not inSight(i) and i != under:      # it left the window: its turn is over, and its picture is back
      playing.delete(playing.find(i))
      film(i).pause()
      film(i).classList.remove("on")
  if run and under < 0:
    while playing.len < wantedFilms():
      var next = -1
      for k, i in waiting:
        if i notin playing and inSight(i):
          next = k
          break
      if next < 0: break
      let i = waiting[next]
      waiting.delete(next)
      waiting.add i
      playing.add i
  elif run and under notin playing and not film(under).isNil: playing.add under
  for i in playing:
    let f = film(i)
    if run and (under < 0 or under == i): f.start(i)
    else: f.pause()

proc ended(i: int) =
  ## A film came to its end: another square has its turn, unless the mouse is on this one, which starts again.
  film(i).pause()        # or the browser goes on playing from the start
  film(i).rewind()
  if under == i:
    films()
    return
  if i in playing: playing.delete(playing.find(i))
  film(i).classList.remove("on")
  films()

var ticking = false
proc tick(now: float) =
  let dt = min(0.05, (now - lastTime) / 1000)
  lastTime = now
  let wanted = if moving and not over and opened.isNil: cruise else: 0.0
  if not held:
    speed += (wanted - speed) * min(1.0, dt * 3)
    at += speed * dt
    if abs(speed) > 0.05: lay()
  if onScreen: eachFrame(tick) else: ticking = false

proc letGo() =
  ## The picture is back in its square.
  if not lifted.isNil: lifted.classList.remove("lifted")
  lifted = nil

proc shut(back = false) =
  if opened.isNil: return
  let small = opened
  opened = nil
  band.classList.remove("open")
  card.querySelector("video").setAttribute("hidden", "")
  let done = proc () =
    if opened.isNil:
      card.setAttribute("hidden", "")
      letGo()
      films()
  if stillness(): done() else: discard setTimeout(done, 340)      # as long as the way back takes (theme.nim)
  if back: small.querySelector("a").focusQuietly()

proc open(square: Element) =
  ## The square's own picture grows out of its place, and the words come from behind it. Only `transform` moves, which the
  ## graphics chip does alone: the card has its last size from the start, and nothing is laid out again on the way.
  opened = square
  speed = 0
  let link = square.querySelector("a")
  let picture = card.querySelector("img")
  picture.setAttribute("src", square.querySelector("img").attr("src"))
  card.querySelector("b").textContent = link.attr("data-title")
  card.querySelector("p").textContent = link.attr("data-what")
  card.querySelector("a").setAttribute("href", link.attr("data-href"))
  picture.ready(proc () =
    if opened != square: return
    letGo()
    card.classList.add("still")
    band.classList.remove("open")
    card.removeAttribute("hidden")
    # the card stands over its square, and inside the window
    let (small, room) = (square.box, band.clientWidth.float)
    let x = clamp(small.x + small.width / 2 - card.offsetWidth.float / 2, 0.0, max(0.0, room - card.offsetWidth.float))
    card.place("left", cstring($x & "px"))
    let size = small.width / card.querySelector(".picture").offsetWidth.float
    card.place("--from", cstring("translate(" & $(small.x - x) & "px," & $small.y & "px) scale(" & $size & ")"))
    card.place("--words", cstring($card.querySelector(".words").offsetHeight & "px"))
    card.layOut()
    card.classList.remove("still")
    band.classList.add("open")
    lifted = square
    square.classList.add("lifted")
    films()
    card.querySelector("a").focusQuietly()
    # its film starts when the card has arrived: a film that starts on the way makes it stumble
    discard setTimeout(proc () =
      let source = square.querySelector("video")
      if opened != square or source.isNil or not moving: return
      let film = card.querySelector("video")
      if film.attr("src") != source.attr("src"): film.setAttribute("src", source.attr("src"))
      film.removeAttribute("hidden")
      film.play(proc (no: bool) = film.setAttribute("hidden", "")), 500))

# While this script runs a square is a button, not a link: an app that opens every pressed link by itself, whatever the page
# answers, would leave the page before the square has grown.
for link in track.querySelectorAll("a"):
  link.setAttribute("data-href", link.attr("href"))
  link.removeAttribute("href")
  link.setAttribute("role", "button")
  link.setAttribute("tabindex", "0")
band.classList.add("live")
measure()

proc give(i: int) =
  waiting.add i
  film(i).addEventListener("ended", proc (ev: Event) = ended(i))
for i in 0 ..< squares.len:
  if not film(i).isNil: give(i)
shuffle(waiting)
discard setInterval(proc () = (if onScreen: films()), 500)
window.addEventListener("resize", proc (ev: Event) = shut(); measure())
band.watch(proc (seen: seq[Seen]) =
  onScreen = seen[^1].isIntersecting
  films()
  if onScreen and not ticking:
    ticking = true
    eachFrame(proc (now: float) = lastTime = now; tick(now)))

# a mouse over the band stops it, so that a square can be looked at; a finger pushes it
band.addEventListener("pointerenter", proc (ev: Event) = over = Pointer(ev).pointerType == "mouse")
band.addEventListener("pointerleave", proc (ev: Event) =
  over = false
  under = -1
  films())
band.addEventListener("pointerover", proc (ev: Event) =
  if Pointer(ev).pointerType != "mouse": return
  let square = Element(ev.target).within("li")
  let before = under
  under = -1
  for i in 0 ..< squares.len:
    if squares[i] == square: under = i
  if under != before: films())
band.addEventListener("dragstart", proc (ev: Event) = ev.preventDefault())
band.addEventListener("pointerdown", proc (ev: Event) =
  let p = Pointer(ev)
  dragged = false
  if p.button != 0 or not opened.isNil: return
  held = true
  speed = 0
  fromX = p.clientX
  lastX = p.clientX)
band.addEventListener("pointermove", proc (ev: Event) =
  let p = Pointer(ev)
  if not held: return
  if not dragged and abs(p.clientX - fromX) > tapped:
    dragged = true
    band.hold(p.pointerId)
  if dragged:
    let step = lastX - p.clientX
    at += step
    speed = clamp(0.7 * speed + 0.3 * step * 60, -1500.0, 1500.0)      # what it keeps when the finger leaves
    lastX = p.clientX
    lay())
for ending in ["pointerup", "pointercancel"]:
  band.addEventListener(cstring(ending), proc (ev: Event) = held = false)
band.addEventListener("wheel", proc (ev: Event) =
  let w = Wheel(ev)
  if opened.isNil and abs(w.deltaX) > abs(w.deltaY):
    ev.preventDefault()
    at += w.deltaX
    lay())

# a link reached with the keyboard comes into view: the browser would scroll the band, and break its round
track.addEventListener("focusin", proc (ev: Event) =
  band.unscroll()
  let square = Element(ev.target).within("li")
  if not Element(ev.target).keyboardFocus: return
  over = true
  # a square that is out of the window may have been drawn long ago: its nearest place from here
  let i = squares.find(square)
  let middle = 2 * int(floor((at + band.clientWidth.float / 2) / column))
  for far in 0 .. 4 * squares.len:
    if squareAt(middle + far) == i or squareAt(middle - far) == i:
      put(i, if squareAt(middle + far) == i: middle + far else: middle - far)
      break
  let b = square.box
  at += b.x + b.width / 2 - band.clientWidth.float / 2
  lay()
  band.unscroll())
track.addEventListener("focusout", proc (ev: Event) = over = false)

document.addEventListener("click", proc (ev: Event) =
  let on = Element(ev.target)
  if dragged and not on.within(".band").isNil:       # the end of a push is not a press
    dragged = false
    ev.preventDefault()
    return
  if not opened.isNil:
    if on.within(".card a").isNil:
      ev.preventDefault()
      shut()
    return
  let link = on.within(".band li a")
  if link.isNil: return
  ev.preventDefault()
  open(link.within("li")))
document.addEventListener("keydown", proc (ev: Event) =
  let key = KeyboardEvent(ev).key
  let square = Element(ev.target).within(".band li")
  if key == "Escape": shut(back = true)
  elif opened.isNil and not square.isNil and (key == "Enter" or key == " "):
    ev.preventDefault()
    open(square))

proc name() = stopper.textContent = if moving: "pause" else: "move"
name()
stopper.removeAttribute("hidden")
stopper.addEventListener("click", proc (ev: Event) =
  moving = not moving
  name()
  films())
