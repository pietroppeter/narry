## The band of pictures at the top of the home page: two rows of squares that move slowly sideways, round and round. A finger
## or the wheel pushes them. A press on a square makes it as tall as the band, with what it is and a link to its page; a
## press anywhere else makes it small again. Nothing moves by itself for a reader who asked for less motion, and without
## this script the squares are links in a row that scrolls. Compiled with `nim js` when the page is built.
import std/[dom, math]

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
proc play(film: Element) {.importjs: "#.play().catch(() => {})".}      # a browser may refuse, to save power: the picture stays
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
  squares = track.querySelectorAll("li")
  card = band.querySelector(".card")
  stopper = document.querySelector(".band-hint button")

var
  moving = not stillness()
  onScreen, over, held, dragged = false
  at, speed = 0.0                    # how far the band has gone, and how fast it goes now
  column, round = 1.0                # the width of a column with its gap, and of all of them
  fromX, lastX, lastTime = 0.0
  opened: Element = nil
  lifted: Element = nil              # the square whose picture the card shows: it leaves its place, until the card is back in it
  sent = newSeq[bool](squares.len)   # which squares are drawn one round further on

proc box(el: Element): Box =
  ## Where an element is inside the band.
  let (r, b) = (el.getBoundingClientRect(), band.getBoundingClientRect())
  Box(x: r.left - b.left, y: r.top - b.top, width: r.width, height: r.height)

proc lay() =
  ## Moves the track, and sends each column that has left on one side round to the other.
  at = floorMod(at, round)
  track.place("transform", cstring("translate3d(" & $(-at) & "px,0,0)"))
  for i, square in squares:
    let further = float(i div 2 + 1) * column <= at
    if further != sent[i]:                          # a square is touched only when it changes side, not at every frame
      sent[i] = further
      square.place("transform", if further: cstring("translateX(" & $round & "px)") else: cstring"")

proc measure() =
  track.place("transform", "")
  for i, square in squares:
    square.place("transform", "")
    sent[i] = false
  column = squares[2].box.x - squares[0].box.x      # to a fraction of a pixel: twelve roundings would close a gap
  round = column * float((squares.len + 1) div 2)
  lay()

proc films() =
  for film in band.querySelectorAll("ul video"):
    if moving and onScreen and opened.isNil: film.play() else: film.pause()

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
      film.play(), 500))

# While this script runs a square is a button, not a link: an app that opens every pressed link by itself, whatever the page
# answers, would leave the page before the square has grown.
for link in track.querySelectorAll("a"):
  link.setAttribute("data-href", link.attr("href"))
  link.removeAttribute("href")
  link.setAttribute("role", "button")
  link.setAttribute("tabindex", "0")
band.classList.add("live")
measure()
window.addEventListener("resize", proc (ev: Event) = shut(); measure())
band.watch(proc (seen: seq[Seen]) =
  onScreen = seen[^1].isIntersecting
  films()
  if onScreen and not ticking:
    ticking = true
    eachFrame(proc (now: float) = lastTime = now; tick(now)))

# a mouse over the band stops it, so that a square can be looked at; a finger pushes it
band.addEventListener("pointerenter", proc (ev: Event) = over = Pointer(ev).pointerType == "mouse")
band.addEventListener("pointerleave", proc (ev: Event) = over = false)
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
