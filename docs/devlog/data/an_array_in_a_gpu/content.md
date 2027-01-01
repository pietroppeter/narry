<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# An array in a GPU's memory

```yaml
did:
  - {kind: added, part: gpu, what: "The first backend that computes on a GPU, through WebGPU, on a Mac and on Linux"}
  - {kind: open, part: gpu, what: "NVIDIA's and AMD's cards, and Windows, are not tried"}
```

## Point

narry has its first backend that computes on a GPU, through WebGPU, from one source for a Mac and Linux, Nim 2 and Nimony. It pays on large arrays that stay in the GPU's memory. True of 26 December 2026.

## Facts

- The whole test suite passes on GitHub's Mac (Apple's GPU) and on Linux, where `llvmpipe` imitates a GPU with the processor.
- An operation is a kernel written on a list. Only reading a number waits. The list is handed over then, or at 256 kernels. WebGPU has such a list, so narry adds none.
- An array is a room of the GPU's memory and a way to read it. The way is an array of the CPU backend without numbers, so a view costs nothing. Rooms are used again.
- A sum is made in rounds of up to 128 numbers for each worker.
- What has no kernel (`sort`, `argsort`, `searchsorted`, `argmax`, `cumulativeSum`, positions) is answered by the processor, slowly. `gpuCounts().byProcessor` counts it.
- Tests: 6,494 stored cases from NumPy, 43 test files. A function may be 4 units in the last place from the exact answer; a long sum may differ in the last place, measured against the sum of the sizes; below 1.2e-38 an answer may be 0.
- On the Mac, against narry's CPU backend on one core, in `float32`: `exp` of ten million numbers takes 3.4 ms on the GPU and 28 on the processor. With one wait for each operation the GPU wins from about 200,000 numbers, with 64 operations for one wait from about 5,000. `x + y` never wins.
- Copying the numbers there and back for one operation wins only for products of tables of about side 600 or more.
- Moving ten million numbers there and back takes 106 ms on Linux, 19 of them between processor and GPU; the rest is converting to `float64` and back.
- Two tables of side 1,000: 26 ms on the GPU, 87 with narry's plain loops. Its fast product is for Intel and AMD.
- One wait on the Mac: 1.2 ms when the program asks again and again, 5.6 when it sleeps and is told. So it asks for 2 ms, then sleeps.
- The calls to WebGPU are in C (`through_wgpu.c`), because the two compilers write its records and callbacks differently.

## Terms

- Kernel: a small program that many workers of the GPU run at once.
- Room: a piece of the GPU's memory with one owner.

## Not known

- An unshared Mac, NVIDIA's and AMD's cards, the backend on Windows.
- About a quarter of the Mac's times moved by more than a third between two runs.

## Links

- `mac.txt`, `linux.txt`, `sizes.nim`, `copies.txt` and `gpu_that_day.nim`, beside this file
- [A right answer in float32](https://pietroppeter.github.io/narry/devlog/a-right-answer-in-float32/)
- [Decision 0121](https://pietroppeter.github.io/narry/decisions/)
