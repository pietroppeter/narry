## devlog: 27 Dec 2026 11:45 tool.13 | The tests in real browsers | narry's JavaScript is meant for web pages, and until today its tests ran in a program that is not a browser. Now they run in Chrome, Firefox and Safari.
## kind: tooling
import std/[json, os, strformat, strutils, algorithm]
import nimib
import ../blocks

nbInit
nb.usePost()
nb.builtWith("tools/browser.sh", "Builds the tests for a page, and opens it in the browsers it is given.")
nb.builtWith("tools/page/visit.mjs", "Serves the page, starts a browser on it, and prints what the page says.")
nb.builtWith("tools/page/wrap.mjs", "Puts the end of the test in words: passes, or fails and why.")

let found = parseFile(docsDir / "devlog" / "data" / "the_tests_in_real_browsers" / "rows.json")
proc middle(browser, n, what: string): float =
  var all: seq[float]
  for run in found["runs"][browser]: all.add run[n][what].getFloat
  all.sort
  all[all.len div 2]
proc ns(browser, n, what: string): string = middle(browser, n, what).formatFloat(ffDecimal, 1)
proc table(what, other: string): string =
  result = "| Numbers, and the kind of array | Chrome | Firefox | Safari |\n|---|---:|---:|---:|"
  for (n, label) in {"n100": "100", "n10000": "10,000", "n1000000": "1,000,000"}:
    for (kind, name) in {what: "ordinary", other: "typed"}:
      result.add &"\n| {label}, {name} |"
      for b in ["linux chrome", "linux firefox", "mac safari"]: result.add " " & ns(b, n, kind) & " |"

nbText: &"""
Nim can turn a program into JavaScript, and narry, an array library for Nim, is written so that [an array can live in a web page](../../decisions/#0008-the-reference-implementation-also-runs-on-nim-s-javascript-backend). Every change is tested there. But *there* has been [Node](https://nodejs.org), a program that runs JavaScript without a page. This step opens real browsers, and runs in them the same file of tests, `tests/all.nim`, which among other things compares narry's functions with NumPy's answers. (Pietro, narry's author, builds it with coding agents, who are the *we* of this post.)

The browsers run on GitHub's machines: Chrome and Firefox on Linux, Safari on a Mac. In the same three we also timed two kinds of array of JavaScript, with a small program of its own that uses plain loops and not narry's functions.

## In short

- **The whole suite passes in Chrome, Firefox and Safari**, at the first try. (What exists only when Nim compiles to C, such as sharing an array with NumPy through DLPack, is not in it.) Nothing in narry had to change.
- **It runs on every pull request**, and takes about a minute on each of two machines, one for Chrome and Firefox and one for Safari.
- **An ordinary array of JavaScript stays the home of narry's numbers.** Firefox would like the other kind, a typed array, better, and Chrome would not.

## Why Node was not enough

A browser is many things, and one of them is an *engine*, the part that runs JavaScript. There are three that matter: V8 in Chrome (and in Edge), SpiderMonkey in Firefox, JavaScriptCore in Safari. Node is V8 without the browser around it.

They all follow one [standard](https://tc39.es/ecma262/), which says what `2 + 2` is, and leaves some things open. The last digit of `Math.exp(1.3)` is one: the standard [asks for an approximation](https://tc39.es/ecma262/#sec-function-properties-of-the-math-object) and lets the engine choose it. Another is speed: an engine watches a program while it runs, and decides which loops to turn into fast machine code, and when. And `nim js` writes a slightly different program for Node than for a page: how a program ends, or reads the clock, is not the same there. So passing in Node said something about Chrome, a little about Firefox, and nothing on some lines that only a page runs.

## How a test runs in a page

"""

nbMermaid("""flowchart TD
  T["tests/all.nim"] -->|"nim js"| J["one file of JavaScript"]
  J --> W["wrapped: at the end it says 'passes', or 'fails' and why"]
  W --> S["a small server on this machine"]
  S -->|"opens a page with it"| B["Chrome, Firefox or Safari"]
  B -->|"sends each line the tests print"| S""", "From a file of tests to an answer. The check is red unless a page says that it passes.")

nbText: """
The last arrow in the drawing, from the browser back to the server, is the only trick. A test speaks with `echo`, which in a page goes to a console that nobody is looking at. So the page sends each line back to the server that gave it, and the server prints it. After the tests the page sends one line more, *passes*, unless one of them failed on the way.

We had this server and page already [for the tests of narry's arrays on a GPU](../a-gpu-in-a-page/), which narry's JavaScript reaches only in a page. What is new is Firefox, the whole suite, and one command:

```sh
sh tools/browser.sh chrome firefox safari
```

We also gave it a test that is wrong, and one that crashes. Both turned the check red, with the line and the reason.

## A question left open since the first backend

JavaScript has two kinds of array. An *ordinary* one holds anything, and an engine has to notice by itself that all of it is numbers. A *typed* one, such as `Float64Array`, holds numbers of 64 bits and nothing else. The second sounds made for us. [We measured both](../the-reference-cpu-backend/#would-a-typed-array-be-a-better-buffer-in-the-browser) on Node, when we built the first backend (the part of narry that holds an array's numbers and computes with them), and kept the ordinary one: making a typed array was slow, and an operation makes a new one each time. We wrote down to ask again in a browser.

So a small program, `rows.nim` beside this post, adds two rows of numbers in the same browsers. It has one plain loop in Nim for each kind of array, and makes the ordinary ones as narry does. This is the loop, the same for both kinds:

```nim
for k in 0 ..< n: o[k] = x[k] + y[k]
```

Each time below is the middle of three runs. Adding two rows into a **new** one, which is what `a + b` does, takes this many nanoseconds for each number (less is better):

"""

nbText table("seq_fresh", "typed_fresh")

nbText: "And into a row that is there already, as `a += b` does:"

nbText table("seq_into", "typed_into")

nbText: &"""
**The engines disagree.** For a new row of a hundred numbers, which is the common case in a page, a typed array takes {(middle("linux chrome", "n100", "typed_fresh") / middle("linux chrome", "n100", "seq_fresh")).formatFloat(ffDecimal, 1)} times as long in Chrome, and about half as long in Firefox and Safari. Whichever we choose, somebody's page is slower than it could be. Chrome loses the most by the change, at every size, and Edge has the same engine. Its typed arrays are slower also where no new one is made; we did not look for the reason. So narry keeps the ordinary array.

It is no reason to look for a clever way out either. narry could ask, when a page opens, which engine it is in, and keep the numbers one way or the other. Then each loop has to work on two kinds of array, and an engine makes a loop fast by counting on what it has met there so far. We have seen [what it does when that changes](../whole-numbers-in-a-browser/): the loops that turn the rows of a table became slow when a float arrived among whole numbers. We did not try it, and expect a program to gain more from [making fewer new arrays](../an-array-nobody-can-name/).
"""

nbNote("""
- The tests: Chrome and Firefox on Linux, Safari on a Mac. No phone. Safari on an iPhone has the same engine, and was not tried.
- The rows were timed three times, one browser after the other, on GitHub's machines, which are shared and noisy. The tables show the middle one, and `rows.json` has all three with the versions (Chrome 158, Firefox 161, Safari 27.2). Chrome and Firefox were timed on the Mac too, and say there what they say on Linux.
- All this is narry computing on the processor. Its GPU backend is not part of it: three test files go on running with that one in Chrome on a Mac, as before.
- The suite in a page is built with `-d:release`, as a page would be. Node still runs it with all of Nim's checks.
""", nkDone, "What was checked, and what was not")

nbText: """
## What this changes for narry

- A pull request that breaks narry in one browser is red before it is merged.
- `ONE_BY_ONE=1` in front of the command runs the browsers in turn, for a program that measures time.
- On JavaScript the numbers of an array stay in a `seq`, Nim's list, which `nim js` makes an ordinary array. The question comes back if a page wants to hand narry's numbers to WebGL, which draws with the GPU, or to a worker, a second thread of the page, without a copy. Only a typed array can do that.

## Sources

- The [standard of JavaScript](https://tc39.es/ecma262/), on [`Math`](https://tc39.es/ecma262/#sec-function-properties-of-the-math-object), read in [its repository](https://github.com/tc39/ecma262).
"""
nbSave
