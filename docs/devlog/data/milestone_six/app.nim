## The proof of the post, run on the GPU of whoever reads it: `learn.nim`, a case at a time, with a pause between them. Compiled with
## `nim js` when the page is built, with the flags of `nim.cfg` beside this file.
import std/[dom, strformat, strutils]
import narry, narry/pages
import learn

proc now(): float {.importjs: "performance.now()".}
proc pause(): Future[void] {.importjs: "new Promise(f => setTimeout(f, 10))".}
proc copyText(s: cstring) {.importjs: "navigator.clipboard.writeText(#)".}
proc browserName(): cstring {.importjs: "(navigator.userAgent)".}
proc escaped(s: string): string = s.multiReplace(("&", "&amp;"), ("<", "&lt;"))

const allowed = 1.0e-3         ## as in tests/test_half_the_digits.nim

proc said(l: Learned): string =
  ## How far apart, in words of a thousandth.
  if l.apart <= allowed: &"{l.apart * 1000.0:.3f}" else: &"<b>{l.apart * 1000.0:.3f}</b>"

proc run(root: Element) {.async.} =
  var body = ""
  var lines: seq[string] = @[]
  var (good, all) = (0, 0)
  proc show(head: string; over = false) =
    root.innerHTML = cstring("<p class=\"app-note\">" & head & "</p>" & (if body == "": "" else:
      "<table><thead><tr><th>Model</th><th>Rows</th><th>Steps</th><th>Apart, in 1,000</th></tr></thead><tbody>" & body & "</tbody></table>") &
      (if over: "<div class=\"app-buttons\"><button type=\"button\" data-copy>Copy the results</button></div>" else: ""))
  proc add(model: string; l: Learned) =
    inc all
    if l.apart <= allowed: inc good
    let steps = (if l.steps == 0: "–" elif l.steps == l.stepsHere: $l.steps else: &"{l.steps}, {l.stepsHere} here")
    body.add &"<tr><td>{model}: {l.label.replace('-', ' ')}</td><td>{l.rows}&nbsp;×&nbsp;{l.columns}</td><td>{steps}</td><td>{said(l)}</td></tr>"
    lines.add &"{model} | {l.label} | {l.rows} | {l.columns} | {l.steps} | {l.stepsHere} | {l.apart}"
  show("Asking the browser for a GPU…")
  try:
    await gpuReady()
    let who = gpuName()
    lines.add who & " | " & $browserName()
    let start = now()
    for c in fits:
      show(&"<b>{escaped(who)}.</b> Learning: {c.label.replace('-', ' ')}…")
      await pause()
      add("regression", learnRegression(c))
    for c in clouds:
      show(&"<b>{escaped(who)}.</b> Finding directions: {c.label.replace('-', ' ')}…")
      await pause()
      add("PCA", learnDirections(c))
    let counts = gpuCounts()
    lines.add &"{counts.kernels} kernels, {int(now() - start)} ms"
    show(&"<b>{escaped(who)}.</b> {good} of {all} give the processor's answer to a thousandth. Your GPU ran {counts.kernels} kernels for it.", over = true)
    let text = lines.join("\n")
    root.querySelector("[data-copy]").addEventListener("click", proc (ev: Event) =
      copyText(text.cstring)
      ev.target.innerHTML = "Copied")
  except CatchableError as e: show("It stopped: " & escaped(e.msg))

for root in document.querySelectorAll(".app[data-app=\"proof\"]"):
  let r = root
  r.innerHTML = "<div class=\"app-buttons\"><button type=\"button\">Let both models learn on my GPU</button></div>"
  r.querySelector("button").addEventListener("click", proc (ev: Event) = discard run(r))
