<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# narry in Python

```yaml
did:
  - {kind: added, part: python, what: "The Python package, through ctypes"}
  - {kind: added, part: ci, what: "Wheels for five systems, each tried there"}
  - {kind: rule, part: rules, what: "No value is made in Python"}
```

## Point

narry is a Python package too, `import narry as ny`: one file for each system, checked there, and waiting for a release to be published. On 27 December 2026 it has no random numbers, drawings or arrays on a GPU.

## Facts

- Five systems: Linux on Intel and AMD and on ARM, Macs with Apple's chips and with Intel's, Windows. Each file serves every Python from 3.10. Linux has two for each processor, for glibc and for musl (Alpine).
- The names are the standard's, and one of ours, `set_backend`, which chooses where new arrays are made.
- Python calls a C library through `ctypes`. Its function `na_call` takes a function's name, handles of arrays, and the other arguments as JSON.
- One lock lets one call compute at a time, because narry counts who holds an array without a lock of its own. Atomic counts would slow Nim programs.
- An array that NumPy gives back never waits for the lock: it goes on a list, which the thread inside empties. Waiting could last for ever, because of Python's lock. Eight threads test this.
- 18,700 calls with NumPy's answers, in 160 files, run from Python on each system, beside tests written for the package. The mistakes found were all in the thin Python layer. One: `x + 300` on `uint8` added 44 without an error. So no value is made in Python.
- scikit-learn's 770 tests pass on each system. Of the standard's, about 1,468 pass, and the 24 or 25 that fail do so with NumPy too. These two suites did not run on the files for Alpine.
- The system's C library decides the last digit of `exp` and `log`. Where two parts nearly cancel, as in `logaddexp`, the difference is compared with the size of the numbers that went in.
- Time on one thread in the cloud, less is better. Ten numbers: the calls in the post's table take 3.7 to 15 µs, nearly all of it the way there and back; `x + x` about ten times NumPy's time. A million: `x + x` and `sum` take the same time as NumPy; `exp` takes 5,248 µs against 745, because NumPy computes several at a time.
- A logistic regression of scikit-learn: 100 rows 9.5 ms (NumPy 3.0), 100,000 rows 66 ms (NumPy 40).
- A published release uploads the files to PyPI through a trusted publisher, with no password kept.

## Terms

- Wheel: a file with a Python package that holds compiled code, for one system.
- Handle: a number that stands for an array kept in Nim.

## Not known

- The upload to PyPI: it needs a release.
- Windows on ARM, and Pythons that are not CPython: not checked.

## Links

- `speed.json`, `speed.py`, `wheels.json`, here
- [narry for Python](https://pietroppeter.github.io/narry/devlog/narry-for-python/), the try-out
- Decisions [0073](https://pietroppeter.github.io/narry/decisions/#0073-the-python-package-is-a-c-library-called-with-ctypes-and-one-package), 0128, 0130
