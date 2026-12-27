## The short films of the home page: each plays while it is on the screen, and stops when it leaves, so a page with seven of
## them loads and draws only what is looked at. A button stops them all. Nothing plays for a reader who asked for less motion:
## the stills stay, and the button plays them. Compiled with `nim js` when the page is built.
import std/[dom, sugar]

type Seen = ref object
  isIntersecting: bool
  target: Element

proc stillness(): bool {.importjs: "matchMedia('(prefers-reduced-motion: reduce)').matches@".}
proc play(film: Element) {.importjs: "#.play().catch(() => {})".}      # a browser may refuse, to save power: the still stays
proc pause(film: Element) {.importjs: "#.pause()".}
proc watch(film: Element, changed: proc (seen: seq[Seen])) {.importjs: "((film, changed) => new IntersectionObserver(changed, {threshold: .2}).observe(film))(#, #)".}

let films = document.querySelectorAll(".wall video, .clips video")
var onScreen = newSeq[bool](films.len)
var moving = not stillness()

proc show(i: int) =
  if moving and onScreen[i]: films[i].play() else: films[i].pause()

for i, film in films:
  capture i:
    film.watch(proc (seen: seq[Seen]) =
      onScreen[i] = seen[^1].isIntersecting
      show(i))

let line = document.querySelector(".clips-still")
let button = line.querySelector("button")
proc name() =
  button.innerHTML = if moving: "stop the pictures" else: "play the pictures"
name()
line.removeAttribute("hidden")
button.addEventListener("click", proc (ev: Event) =
  moving = not moving
  name()
  for i in 0 ..< films.len: show(i))
