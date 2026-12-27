## The figures to press of the post *A walk in the snow, made from numbers*, compiled with `nim js` when the page is built. It is narry in
## the browser: every made walk is computed there, from the recipe and chance. A sound plays only when its button is pressed.
import std/[dom, strutils]
import narry
import ../a_sound_as_a_picture/audio
import walk, recipes, panels

proc now(): int {.importjs: "(Date.now() % 1000000007)".}
proc value(node: Element): cstring {.importjs: "#.value".}

proc `disabled=`(node: Element; off: bool) {.importjs: "#.disabled = #".}
proc `hidden=`(node: Element; off: bool) {.importjs: "#.hidden = #".}
proc setValue(node: Element; text: cstring) {.importjs: "#.value = #".}
proc selectAll(node: Element) {.importjs: "#.select()".}
proc copyText(text: cstring; done, refused: proc ()) {.importjs: "(navigator.clipboard ? navigator.clipboard.writeText(#) : Promise.reject()).then(#, #)".}
  ## A page inside another one may not be allowed to copy: `refused` is called then.

proc attr(node: Element; name: string): string =
  ## The attribute `name` of the element or of the nearest one around it that has it.
  var n = node
  while n != nil and n != document.documentElement:
    if n.hasAttribute(name.cstring): return $n.getAttribute(name.cstring)
    n = Element(n.parentNode)
  result = ""

proc part(root: Element; name: string): Element = root.querySelector(cstring("[data-part=\"" & name & "\"]"))

let real = samples(unpacked($document.querySelector("[data-real]").getAttribute("data-real")))
let recipe = theRecipe()
let firstRecipe = theFirstRecipe()
let rng = randomState(now())
var playing = ""                 # which button's sound is heard: pressing it again stops it

proc hear(place: Element; sound: Array; name: string) =
  ## Plays it while a line runs over the picture in `place`, when there is one.
  proc head(x: float) =
    if place == nil: return
    let line = place.querySelector("[data-head]")
    if line == nil: return
    line.setAttribute("x1", cstring($x))
    line.setAttribute("x2", cstring($x))
  silence()
  if playing == name:
    playing = ""
    return
  playing = name
  play(sound, rate, proc (part: float) = head(headFrom + part * (headTo - headFrom)), proc () =
    head(-9.0)
    if playing == name: playing = "")

proc mountTwo(root: Element) =
  var sound: Array
  var ready = false
  proc again() =
    sound = made(recipe, rng)
    ready = true
    root.part("made").innerHTML = seen(sound, "A made walk").cstring
  root.addEventListener("click", proc (ev: Event) =
    case Element(ev.target).attr("data-play")
    of "real": hear(root.part("real"), real, "real")
    of "made":
      if not ready: again()
      hear(root.part("made"), sound, "made")
    of "new":
      playing = ""
      again()
      hear(root.part("made"), sound, "made")
    else: discard)

proc mountCracks(root: Element) =
  root.addEventListener("click", proc (ev: Event) =
    let which = Element(ev.target).attr("data-play")
    if which.len == 0: return
    let name = "cracks " & which
    if playing == name:
      hear(nil, real, name)
      return
    let sound = case which
      of "first": firstMade(firstRecipe, rng)
      of "now": made(recipe, rng, 6.0)
      else: real[0 ..< 6 * rate]
    root.part("view").innerHTML = seen(sound, "The cracks you chose").cstring
    hear(root.part("view"), sound, name))

proc mountLayers(root: Element) =
  var b = Board(parts: everything, pace: paceOf(recipe), more: 100)
  root.addEventListener("input", proc (ev: Event) =
    let target = Element(ev.target)
    let v = parseInt($target.value)
    if target.attr("data-slide") == "pace": b.pace = v else: b.more = v
    root.part("facts").innerHTML = layersFacts(b).cstring)
  root.addEventListener("click", proc (ev: Event) =
    let target = Element(ev.target)
    let layer = target.attr("data-layer")
    if layer.len > 0:
      b.turn(parseInt(layer))
      let on = b.isOn(parseInt(layer))
      let button = root.querySelector(cstring("[data-layer=\"" & layer & "\"]"))
      button.setAttribute("aria-pressed", cstring($on))
      button.setAttribute("class", if on: cstring"app-on" else: cstring"")
      playing = ""
    elif target.attr("data-play").len == 0: return
    if playing == "mine":
      hear(root.part("view"), real, "mine")
      return
    let sound = layered(recipe, b, rng)
    root.part("view").innerHTML = seen(sound, "The walk you made").cstring
    hear(root.part("view"), sound, "mine"))

proc mountGuess(root: Element) =
  var guesses: seq[Guess]
  var (isReal, waiting) = (false, false)
  var number = 0                 # of the sound being heard, so that a new one is not taken for the same again
  var sound: Array
  proc say(text: string) = root.part("answer").innerHTML = text.cstring
  proc button(which: string): Element = root.querySelector(cstring("[data-" & which & "]"))
  proc refresh() =
    ## Only the buttons that make sense now can be pressed: a sound waits for its answer before the next one comes.
    button("game=next").disabled = waiting
    button("game=next").innerHTML = if number == 0: cstring"▶ play a sound" else: cstring"▶ play the next"
    button("game=again").disabled = number == 0
    for which in ["guess=real", "guess=made"]: button(which).disabled = not waiting
    for which in ["game=copy", "game=clear"]: button(which).disabled = guesses.len == 0
    button("game=copy").innerHTML = "copy my result"
    root.part("text").hidden = true
    root.part("score").innerHTML = guessFacts(guesses).cstring
  proc listen() =
    playing = ""                 # so that a press while it plays starts it again
    hear(nil, sound, "guess")
  root.addEventListener("click", proc (ev: Event) =
    let target = Element(ev.target)
    let guess = target.attr("data-guess")
    if guess.len > 0:
      waiting = false
      guesses.add Guess(isReal: isReal, saidReal: guess == "real")
      say((if (guess == "real") == isReal: "Yes" else: "No") & ": sound " & $number & " was <b>" & (if isReal: "real snow" else: "made of numbers") & "</b>.")
      refresh()
      return
    case target.attr("data-game")
    of "next":
      isReal = rng.randomSample() < 0.5
      let long = int(excerpt * float(rate))
      if isReal:
        let first = int(rng.randomSample() * float(real.shape[0] - long))
        sound = real[first ..< first + long]
      else: sound = made(recipe, rng, excerpt)
      waiting = true
      inc number
      say("Sound " & $number & ": real snow, or made?")
      refresh()
      listen()
    of "again": listen()
    of "copy":
      let text = shareText(guesses).cstring
      copyText(text, proc () = button("game=copy").innerHTML = "copied ✓", proc () =
        let box = root.part("text")
        box.setValue(text)
        box.hidden = false
        box.selectAll()
        button("game=copy").innerHTML = "copy it from below")
    of "clear":
      guesses = @[]
      number = 0
      waiting = false
      silence()
      playing = ""
      say("Play a sound, then say what it was.")
      refresh()
    else: discard)

# the script comes after the figures in the page, so they are there already
for root in document.querySelectorAll(".app[data-app]"):
  case $root.getAttribute("data-app")
  of "two": mountTwo(root)
  of "layers": mountLayers(root)
  of "guess": mountGuess(root)
  of "cracks": mountCracks(root)
  else: discard
