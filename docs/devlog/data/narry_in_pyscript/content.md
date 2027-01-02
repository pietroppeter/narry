<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# narry in PyScript

```yaml
did:
  - {kind: added, part: python, what: "A wheel for Pyodide"}
  - {kind: fixed, part: beyond, what: "Seeds above 2,147,483,647 work in a page"}
```

## Point

narry's Python package also runs in a web page (27 December 2026). It is compiled from the same Nim source for Pyodide, the Python that PyScript uses.

## Facts

- The wheel for a page is 0.4 MB and compiles in about 12 seconds.
- Of the package's 217 tests, 199 pass in Pyodide. 16 need a GPU, and two start several threads, where a page has one.
- To use it: `"packages": ["narry"]` in a PyScript page. PyPI has the wheel since version 0.3.0. `display(x)` shows an array as its picture; `ny.draw(x)` gives a picture that is also a string, which PyScript shows as text, so it needs `display(HTML(ny.draw(x)))`.
- What had to change: the compiler is `emcc`, without threads and without the GPU backend. ctypes worked with no change.
- The tests found one mistake: Nim's `int` has 32 bits in a page, so seeds above 2,147,483,647 failed. Seeds and the ends of `randint` now have their full size in Python; in narry compiled to JavaScript, `randint` with a dtype has it too.
- Speed (`speed.py`, the best of five rounds; the computer was not recorded) in Pyodide, beside NumPy there: on 100,000 numbers `a + b`, sum, exp and sort take 1.0 to 1.7 times NumPy's time (NumPy is faster or equal). The matrix product, 300 by 300, takes 3.9 ms and NumPy's 14.4 ms, so narry is 3.7 times as fast. For ten numbers narry takes three to fourteen times as long, because every call goes through ctypes.
- In an ordinary Python NumPy is faster in all that was timed but the sum of 100,000 numbers, which is almost equal.
- WebAssembly's instructions for several numbers at once made narry's matrix product almost twice as fast, with the same answers (the post says so; no data file has the measurement).
- scikit-learn 1.8.0 in Pyodide: a PCA and a ridge regression learned the same from narry's arrays and NumPy's, to 15 decimals.
- PEP 783, accepted on 6 April 2026, named the systems of Pyodide's wheels, and PyPI takes them. The wheel `2026_0` is for Python 3.14; Python 3.15 will need another.

## Terms

- WebAssembly: a language that browsers run fast.
- Emscripten: a compiler from C to WebAssembly; its command is `emcc`.
- Pyodide: Python compiled with Emscripten, with NumPy, SciPy and scikit-learn.
- PyScript: runs Python written between two tags of a page, with Pyodide.
- Wheel: the file that pip installs.

## Not known

- Safari, Firefox and a phone were not tried. The speeds are from Node, not a browser.
- PyScript was tested from its npm package, not from pyscript.net.
- Arrays on a GPU from Python in a page: left for later.

## Links

- Data beside this file: `checks.json`, `speed_in_a_page.json`, `speed_native.json`, `learned.json`; a page to copy, `page.txt`
- [The post](https://pietroppeter.github.io/narry/devlog/narry-in-pyscript/)
- [Arrays on a GPU, from Python](https://pietroppeter.github.io/narry/devlog/arrays-on-a-gpu-from-python/)
- [PEP 783](https://peps.python.org/pep-0783/)
