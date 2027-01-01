<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A right answer in float32

```yaml
did:
  - {kind: rule, part: rules, what: "A function computed in 32 bits is at most 4 steps from the exact answer, on every backend"}
  - {kind: added, part: tests, what: "tools/judge32.nim judges every elementwise function in float32"}
  - {kind: found, part: gpu, what: "Most of a GPU's own functions miss that limit, so 36 were written again"}
```

## Point

narry is an array library for Nim, and this prepares its first backend on a GPU. A function of narry computed in 32 bits may be at most 4 steps from the exact answer, on every backend (decision 0117). Most of a GPU's own functions are further away, so 36 were written again, in `careful.wgsl`, and all pass on the four machines asked.

## Facts

- The limit is NumPy's: on four million numbers its `float32` functions are at most 3.7 steps away. The exception is `logaddexp`, 79,749 where two numbers nearly cancel; it is measured in the steps of the largest of its arguments and answer.
- Half a step (the nearest number) for `+ - * /`, square root, remainder and roundings; 2 for `floor_divide`. Infinity and NaN come where NumPy has them. Below 1.2e-38, 0 is a right answer.
- The judge, `tools/judge32.nim`, asks one in four thousand of all `float32`, the neighbours of the difficult places, and a million pairs. The right answers are computed in 64 bits.
- Machines: Apple's GPU on GitHub's Mac, the only real one, and three programs that do a GPU's work on the processor (Microsoft's on Windows, Mesa's on Linux, Google's in Chrome).
- Of the GPU's own 36, 6 pass on Apple, 7 on Windows, 7 on Linux, 9 in Chrome. The worst places are where the answer is close to 0. WGSL's rules allow it: `atan` may be 4,096 steps away.
- `+`, `-`, `*`, `negative` and the four roundings are right everywhere, so the GPU's are used.
- The logarithm: split the number into a fraction between 0.71 and 1.41 and a power of two, a polynomial for the fraction, log(2) in two parts. The sine: multiply by 2/π in whole numbers, with the 96 bits of it that matter (Payne and Hanek, 1983).
- Drivers changed the programs: Apple's joined two multiplications by 2⁶⁴ into an infinite one; Windows lost the sign of -0. So the functions are tested, not promised, and each new machine is asked again.
- Time against the GPU's own, the middle of the 36: 1.1 times on Apple, 1.9 on Linux, 1.7 on Windows. `pow` takes about 4 times as long on Apple.
- A sum of ten million numbers: 45.8 steps away added one after the other, 0.2 when added two by two at the end.

## Terms

- Step (unit in the last place): the gap from one `float32` to the next.
- Driver: the program between a program and the GPU. WGSL: the language for a GPU through WebGPU.

## Not known

- NVIDIA's, AMD's and Intel's GPUs, and phones, were not asked.

## Links

- `careful.wgsl`, `ask.nim`, `fit.py`, `numpy.txt`, `mac.txt`, `windows.txt`, `linux.txt`, `chrome.txt`, beside this file
- [Decision 0117](https://pietroppeter.github.io/narry/decisions/#0117-what-a-right-answer-in-float32-is)
