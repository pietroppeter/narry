<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# narry for Python

```yaml
did:
  - {kind: found, part: python, what: "scikit-learn fits a logistic regression on narry's arrays without a change"}
```

## Point

A try-out, not a release: scikit-learn 1.10 fits a logistic regression on narry's arrays without any change to scikit-learn. The post compares two ways to make the Python package, and recommends narry 0.1 for Nim now, then the C ABI step, then the Python package, and no packages for parts.

## Facts

- The fit takes the same number of steps as on NumPy, and its coefficients differ by less than 1e-12 (relative). It takes 2.1 to 3.2 times NumPy's time, so narry is slower (one thread).
- scikit-learn's own tests for other libraries' arrays: 634 pass, 136 fail, all for missing linear algebra (`svd` 70, `diagonal` 27, `trace` 13). With NumPy's functions lent to narry, all 770 pass.
- 13 of 26 estimator settings pass scikit-learn's check.
- The standard's suite: 1,354 pass, 110 fail (linalg 59, special cases 28, fft 14, DLPack 9). Of the special cases, 24 fail in NumPy too.
- Two doors were built: a C library called with `ctypes`, and a module made with nimpy. nimpy was about 4 microseconds quicker on small computing calls, and no quicker at converting arrays, but it crashes on import in free-threaded Python. The C library loads there and crashes with four threads. We would ship the C library.
- nimlang can build that C library into wheels for Linux, Alpine, macOS and Windows from one Linux machine. Only the Linux x86-64 wheels were run.
- nimlang needs Nim 2.4 (it brings 2.2.6), a way to pass flags to Nim, and four smaller things.
- With Arraymancer's matrix product as a backend, a 1000 by 1000 product takes 95 ms in place of 212 (NumPy 29). The logistic regression gains nothing, because it multiplies a matrix by a vector.
- Copying a million numbers from NumPy to narry takes 1.7 ms. DLPack would avoid the copy.
- Parts: `narry/random` and `narry/draw` each bring 28 of narry's 42 files. In Nim a part is an import, so a separate package gains little and costs work at every release.
- SciPy looks for `marray` in a module's name, and the library was then called nimarray, so nine tests failed. The Python layer gives itself another name inside.

## Terms

- Wheel: the file that `pip` or `uv` downloads, with the compiled library inside.
- C ABI: functions with C's plain types, which almost any language can call.
- Door: how Python calls Nim. Builder: who compiles for each system.
- Backend: the part of narry that holds an array's numbers and works on them.

## Not known

- The macOS, Windows, ARM and Alpine wheels were built and not run.
- Why the two crashes happen was not proved.
- Times are from a shared machine: read the ratios.

## Links

- [Decision 0073](https://pietroppeter.github.io/narry/decisions/)
- [What a first build costs](https://pietroppeter.github.io/narry/devlog/what-a-first-build-costs/)
- `capi.nim`, `door.nim`, `nimpy_door.nim`, `checks/`, `results.json`
