## Loads the script of a large interactive figure when the reader comes near it, so that a page opens as fast as without the figure
## (`nbAppScriptLater`, in blocks.nim). Compiled with `nim js` when the page is built.
import std/dom

proc whenNear(el: Element, run: proc ()) {.importjs: """((el, run) => new IntersectionObserver((seen, watcher) => {
  if (seen.some(s => s.isIntersecting)) { watcher.disconnect(); run() } }, {rootMargin: '1000px'}).observe(el))(#, #)""".}

for mark in document.querySelectorAll("[data-later]"):
  closureScope:
    let source = mark.getAttribute("data-later")
    mark.removeAttribute("data-later")
    mark.parentElement.whenNear(proc () =
      let script = document.createElement("script")
      script.setAttribute("src", source)
      document.body.appendChild(script))
