<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# How fast is narry?

```yaml
did:
  - {kind: added, part: bench, what: "Fourteen whole programs, timed on every way to run narry"}
  - {kind: found, part: cpu, what: "Sorting takes 9 times NumPy's time in the cloud, because it moves one number at a time"}
  - {kind: found, part: python, what: "A call from Python costs a few microseconds, so small arrays are slow"}
  - {kind: found, part: gpu, what: "A large matrix product is ten times faster on a Mac's GPU than on its processor"}
```

## Point

Compiled with Nim, narry takes 1.2 to 1.4 times NumPy's time. We timed fourteen programs every way narry runs, on two machines (27 December 2026, commit 9e19f34b). NumPy ran on one thread.

## Facts

Ratios are narry's time over NumPy's: below 1, narry is faster. "Typical" is a geometric mean.

- Typical program, cloud (Intel): Nim 1.2, Nimony 1.4, Python package 2.2, browser 8.1. Mac (M3 Pro): Nim 1.4, GPU 0.92 (`float32`, thirteen programs).
- Single operations, typical, compiled with Nim. 10 numbers: narry is faster, because a call in Nim costs less than one from Python. 1,000: 0.99 in the cloud, 0.79 on the Mac. A million: 1.4 in the cloud, 1.1 with NumPy's wide registers turned off, 0.81 on the Mac.
- Sorting: 9.0 in the cloud, 2.4 on the Mac. NumPy's sort moves eight numbers at a time, narry's one.
- A million numbers, cloud: `exp` 3.8, `sinh` 18, `tanh` 15, `atan` 13. NumPy's versions use wide registers.
- Spectrogram (Fourier transforms), cloud: 3.0. NumPy transforms several signals at once.
- Five planets (about 2,000 calls on ten numbers or fewer): 14 ms in Python, 0.40 ms in Nim. A call from Python costs a few microseconds.
- Matrix product on the Mac: 11, because NumPy uses Apple's library. This also slows 500 equations (5.6) and PCA (6.0).
- GPU against the Mac's processor, `float32`: matrix product 0.42 and 4.3 ms, a formula over a million numbers 0.44 and 2.3 ms, five planets 5.7 and 0.34 ms. Sorting and picking with a mask are slower on the GPU too.
- Since the end of its second day (24 December), the typical of the ten programs that ran then became 5.2 times as fast on C and 4.9 in a browser, most of it by early 26 December.
- Six steps gave most of it: write over arrays without a name; check before a loop, not inside; no call per number in a browser; one missing `inline`; add several rows at once; matrix product in blocks with wide registers.
- The answers did not change, within rounding. Those of *Fit ten classes* were not compared.
- In the cloud the slowest pass took 29% longer than the fastest in the middle case, so only the fastest runs count.

## Terms

- Wide register: a place in the processor that holds several numbers, so one instruction works on all.
- Backend: the part of narry that holds the numbers and computes.
- Nimony: the new Nim compiler.
- Browser: Node, Chrome's engine.

## Not known

- Why Nimony sometimes takes twice Nim 2's time, or 3.4 times (*Game of life*, Mac).
- Their speed in Python in a web page.
- Other machines

## Links

- Times: `whole_cloud.json`, `whole_mac.json`, `cloud.json`, `mac.json`, `history.json`, beside this file
- Programs: `tools/bench/programs.nim`, `tools/bench/programs.py`
- [Benchmark](https://pietroppeter.github.io/narry/benchmark/)
- [Is Arraymancer slower than NumPy?](https://pietroppeter.github.io/narry/devlog/is-arraymancer-slower-than-numpy/)
