<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The tests in real browsers

```yaml
did:
  - {kind: added, part: ci, what: "The tests run in Chrome, Firefox and Safari on every pull request"}
```

## Point

narry's JavaScript is meant for web pages, and its tests ran only in Node, which is not a browser. Now the whole suite runs in Chrome, Firefox and Safari on every pull request, and passes. The step also asked again, in browsers, which kind of JavaScript array should hold narry's numbers, and kept the ordinary one.

## Facts

- Node has Chrome's engine, V8. Firefox has SpiderMonkey and Safari JavaScriptCore. The standard of JavaScript leaves the last digit of `Math.exp` and the speed of loops to the engine, and `nim js` writes a slightly different program for Node than for a page.
- `sh tools/browser.sh chrome firefox safari` compiles `tests/all.nim` with `nim js -d:release`, serves a page with it, opens the browsers, and prints what the page sends back. The check is red unless the page says that it passes. A wrong test and one that crashes both turned it red.
- The suite passed at the first try, and nothing in narry had to change. It takes about a minute on each of two machines (Linux for Chrome and Firefox, a Mac for Safari).
- `rows.nim` timed adding two rows of float64 in ordinary and in typed arrays (`Float64Array`). For a new row of 100 numbers, in nanoseconds for each number, less is better: Chrome 1.7 ordinary and 6.9 typed, Firefox 5.0 and 2.2, Safari 3.2 and 1.8.
- narry keeps the ordinary array: Chrome would lose the most by the change, at every size, and Edge has the same engine. Why Chrome is slower with typed arrays was not looked into.
- Choosing by engine when a page opens was not tried. Each loop would then have to work on two kinds of array.

## Terms

- Engine: the part of a browser that runs JavaScript.
- Typed array: a JavaScript array that holds numbers of one kind only.

## Not known

- No phone was tried. Safari on an iPhone has the same engine as on a Mac.
- The times are from GitHub's shared, noisy machines: the middle of three runs.
- The question comes back if a page must hand narry's numbers to a WebGL or a worker without a copy, which only a typed array can do.

## Links

- `rows.nim`, `rows.json`, here; `tools/browser.sh`, `tools/page/`
- [The first measurement, on Node](https://pietroppeter.github.io/narry/devlog/the-reference-cpu-backend/#would-a-typed-array-be-a-better-buffer-in-the-browser)
- [ECMAScript on `Math`](https://tc39.es/ecma262/#sec-function-properties-of-the-math-object)
