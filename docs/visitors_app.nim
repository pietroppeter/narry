## The switch of the page Visitors: whether this browser is counted. It is the mark that Plausible's script looks for before it sends anything.
import std/dom
import figures/controls

proc ignored(): bool {.importjs: "(function () { try { return localStorage.getItem('plausible_ignore') === 'true'; } catch (e) { return false; } })()".}
proc ignore() {.importjs: "localStorage.setItem('plausible_ignore', 'true')".}
proc count() {.importjs: "localStorage.removeItem('plausible_ignore')".}

for app in document.querySelectorAll("[data-app=visitors]"):
  closureScope:
    let app = app
    app.innerHTML = cstring("<div class=\"app-buttons\">" & switchButton("data-counted", "count this browser", not ignored()) & "</div><p class=\"app-note\" data-said aria-live=\"polite\"></p>")
    let button = app.querySelector("[data-counted]")
    proc show() =
      button.turn(not ignored())
      app.querySelector("[data-said]").innerHTML =
        if ignored(): cstring"Your visits from this browser are not counted."
        else: cstring"Your visits from this browser are counted."
    button.addEventListener("click", proc (e: Event) =
      try:
        if ignored(): count() else: ignore()
        show()
      except: app.querySelector("[data-said]").innerHTML = cstring"This browser does not let the page remember your choice.")
    show()
