## What the side quests made, for the page Side quests: which of them stand together, and the square that shows each
## (`docs/assets/band/<picture>.webp`, taken by tools/clips/tiles.js and cut by crop.py). The titles and the words come from the posts
## themselves. A finished side quest that is missing here stops the build.
import std/sets
import blocks, site

type Shelf = tuple[title, what: string; quests: seq[tuple[picture, post: string]]]

const shelves*: seq[Shelf] = @[
  ("Snow", "narry was made in December.", @[
    ("globe", "what-happens-in-a-snow-globe"), ("town", "a-town-of-arrays"), ("crystal", "how-snow-crystals-grow"),
    ("crank", "a-snowflake-with-a-crank"), ("flakes", "what-is-the-sound-of-snow"), ("walk", "a-walk-made-from-numbers")]),
  ("Pictures and light", "A picture is a table of numbers, and so is a ray of light.", @[
    ("ball", "rays-through-a-glass-ball"), ("rainbow", "a-rainbow-from-one-drop"), ("valley", "drawing-with-distances"),
    ("shader", "what-is-a-shader"), ("heal", "heal-a-picture"), ("few", "a-picture-in-few-numbers")]),
  ("Mathematics to touch", "Each has something to move, and an answer that moves with it.", @[
    ("life", "game-of-life-on-an-array"), ("guns", "the-game-of-life-on-a-gpu"), ("mandelbrot", "a-mandelbrot-set-broadcast"),
    ("julia", "a-map-of-julia-sets"), ("formula", "type-a-formula"), ("roots", "roots-that-fly")]),
  ("To listen to", "Turn the sound on.", @[
    ("modes", "two-drums-that-sound-the-same"), ("sound", "a-sound-as-a-picture"), ("stars", "name-that-tune")]),
  ("Find it in the data", "Programs that learn, or that work out what nobody saw.", @[
    ("digit", "guess-the-digit-you-draw"), ("line", "watch-a-line-learn"), ("planet", "a-planet-lost-and-found")]),
  ("Python in the page", "Change the program and run it, with nothing to install.", @[
    ("playground", "a-playground-in-python"), ("pyscript", "narry-in-pyscript")]),
  ("What an array is, and who had the idea", "Arrays explained from the beginning, and the people who made them.", @[
    ("why", "why-arrays"), ("ladybird", "why-many-dimensions"), ("pictures", "pictures-of-an-array"), ("first", "the-first-arrays"),
    ("iverson", "iversons-examples-run-again"), ("proofs", "proofs-that-run"), ("magnets", "fortran-90-in-plain-sight"), ("numpy", "how-numpy-started")]),
  ("Inside the machine", "Where the time goes, and what a number can hide.", @[
    ("strides", "are-smaller-strides-faster"), ("temporary", "what-does-a-plus-b-times-c-cost"), ("cache", "a-product-that-fits-the-cache"),
    ("small", "the-price-of-a-small-array"), ("oneloop", "a-plugin-that-knows-arrays"), ("webassembly", "a-backend-in-webassembly"),
    ("missing", "a-number-that-is-not-there"), ("nan", "not-a-number-a-biography")])]

proc finishedQuests*(): seq[string] =
  ## The posts of the finished side quests; each must stand on one shelf, and only one.
  var shown: HashSet[string]
  for shelf in shelves:
    for q in shelf.quests: doAssert not shown.containsOrIncl(q.post), "made.nim: " & q.post & " is there twice"
  for s in loadAlong().steps:
    if s.status == stDone and s.post.len > 0:
      doAssert s.post in shown, "made.nim: the side quest " & s.post & " has no place in `shelves`: give it a picture and a shelf"
      result.add s.post
  doAssert result.len == shown.len, "made.nim: a post in `shelves` is not a finished side quest"
