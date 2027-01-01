## The interactive figure of the post *Three ways to say that a value is missing*, compiled with `nim js` when
## the page is built: tap a day to lose its temperature, and narry, in the browser, answers
## the same question three ways. The drawing is week.nim's, the one of the page.
import std/dom
import week
import ../../../figures/controls

type Figure = ref object
  root: Element
  lost: seq[bool]
  question: Question

proc render(f: Figure) =
  let html = "<div class=\"app-drawing\">" & drawWeek(f.lost, f.question) & "</div>"
  var questions: seq[(string, string)]
  for q in Question: questions.add ($ord(q), $q)
  f.root.innerHTML = cstring(html & choice("q", questions, $ord(f.question)))

proc number(node: Element; name: cstring): int =
  ## The number in the attribute `name` of the element or of the nearest one around it, or -1.
  var e = node
  while e != nil and e != document.documentElement:
    if e.hasAttribute(name):
      for c in $e.getAttribute(name): result = result * 10 + ord(c) - ord('0')
      return
    e = Element(e.parentNode)
  -1

for root in document.querySelectorAll(".app[data-app=\"week\"]"):
  let f = Figure(root: root, lost: @[false, false, true, false, false, false, false])
  f.render()
  root.addEventListener("click", proc (ev: Event) =
    let target = Element(ev.target)
    let (day, question) = (target.number("data-i"), target.number("data-q"))
    if day >= 0: f.lost[day] = not f.lost[day]
    if question >= 0: f.question = Question(question)
    if day >= 0 or question >= 0: f.render())
