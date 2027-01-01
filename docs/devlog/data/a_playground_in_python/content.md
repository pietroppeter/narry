<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A playground in Python

```yaml
did:
  - {kind: added, part: guide, what: "The page Playground: seven Python programs to change and run"}
  - {kind: rule, part: rules, what: "A page that runs Python does it in a worker"}
  - {kind: open, part: python, what: "No public way to give an array's numbers as bytes"}
```

## Point

A figure with seven short Python programs that use narry, which the reader changes and runs in the page. It also has a page of its own, the Playground. Python is Pyodide, and narry is compiled for it: everything runs on the reader's device.

## Facts

- The programs: Crystal, Lace, Life, Mandelbrot, Drum, Magnet, Array. The first press of *Run* downloads about 7 MB.
- The snow crystal is 29 lines, sliders included: Clifford Reiter's model of 2005. A tile with 1 or more of water is ice. Its `yield` gives one picture at a time, at most twenty a second.
- Python runs in a worker, a second program beside the page, so the page still scrolls. *Stop* first asks for no more pictures. If Python gives no sign for a second, the page ends the worker, and the next *Run* starts a new Python.
- The page's side and the worker's side are one Nim program compiled to JavaScript, `app.nim`. What starts the worker and talks to it is a module of its own, `pyworker.nim`.
- A line such as `water = 0.50     # 0.30 to 0.90` gets a slider, which writes the number back into the line.
- *Share* gives a link that holds the whole program. Nothing is stored. A program from a link waits for *Run*, runs in the worker, and of an SVG drawing only shapes and words enter the page, because SVG can carry scripts.
- Milliseconds under Node, first picture and each one after (lower is better): Crystal 6.3 and 6.4 (five steps for each picture), Lace 3.2 and 1.9, Life 2.8 and 1.6, Drum 192.7 and 2.4 (`eigh` runs once), Magnet 4.8 and 3.4. Mandelbrot is one picture, 748.8. Array was not timed.
- narry lacked nothing for writing the programs. To show them it lacked a public way to give an array's numbers as bytes: the playground calls a private method. `bytes(x)` or `memoryview(x)` is now something to look at in a planned research step of the roadmap.
- Every program ran in Chrome at an iPhone's width, in Safari 27.2 on a Mac, and in Safari 18.5 in the iPhone simulator. A program that never ends was stopped in all three.
- Safari on GitHub's Mac, which has no GPU, left the canvas blank with no error. With `willReadFrequently` the canvas is kept in ordinary memory and is drawn. Photographs of the screen showed it: the page's count of pictures did not.

## Terms

- Worker: a program that a browser runs beside the page. The two only send messages.
- Pyodide: Python compiled for a web page.

## Not known

- How it runs on a real phone, and in Firefox: not tried.

## Links

- The page: `docs/playground.nim`, `docs/playground/`
- Posts: `../../narry_in_pyscript.nim`, `../../how_snow_crystals_grow.nim`
- Measurements: `measure.mjs`, `measured.json`; the check in Safari: `safari.mjs`
