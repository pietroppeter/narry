<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A GPU for narry

```yaml
did:
  - {kind: found, part: gpu, what: "On an M3 Pro, WebGPU from Nim computes a formula over ten million numbers about twenty times faster than narry's loops"}
  - {kind: found, part: gpu, what: "WebGPU has no float64, and waiting for an answer costs more than a small operation"}
```

## Point

narry, an array library for Nim, computes on the processor. Every Mac with an Apple chip has a GPU that can run array programs, and Nim used it on the two we tried, and large NVIDIA cards can be rented by the second. The post proposes WebGPU for narry's first GPU backend, and Pietro chose it on 26 December 2026.

## Facts

- A GPU has thousands of small workers, each slower than a processor's core. The copies and the wait decide whether it pays.
- Our kernels, about 200 lines of Nim over wgpu-native, on Pietro's Mac (M3 Pro), times in milliseconds with the numbers already on the GPU. Ten million items: `exp(a) * sin(b)` 1.5 on the GPU, 35 with narry on the processor; with copies there and back 21. `a + b`: 1.5 on the GPU, 1.0 on the processor.
- One operation item by item costs between 1 and 1.6 ms, from ten numbers to ten million. MLX, Apple's library, needs 0.08, so most of ours is probably in how the program waits.
- The same small addition a hundred times: 154 ms waiting after each, 3.3 waiting once.
- Product of two tables of side 2,048: our simple kernel 83 ms, narry on the processor 444, NumPy with no GPU 12, MLX 4.4.
- The two products of a logistic regression, a million rows of 20 columns, NumPy against MLX: `X @ w` 4.8 and 0.74, `X.T @ g` 1.9 and 5.0. Together about the same.
- Apple's GPUs and WebGPU have no `float64`. NVIDIA's cards for games compute it at 1/64 of the `float32` speed, the large data centre cards at 1/2. narry's default is `float64`.
- 3,583 of the 19,215 cases compared with NumPy use nothing that WebGPU lacks.
- Prices of 26 December 2026, an hour: Modal's T4 $0.54, with $30 of free credits a month, about 55 hours. GitHub's Mac runners are free for public repositories and have an Apple GPU.
- NVIDIA's names give the generation (Turing, Ampere, Ada, Hopper, Blackwell, Rubin), the family (GeForce, workstation, data centre) and the size, which can be compared only inside one family and generation.
- Why WebGPU: it runs on the Mac, on the test machines and on rented cards. MLX is better for speed on a Mac alone. A fast matrix product in WebGPU is much work.

## Terms

- Kernel (or compute shader): the small program that every worker runs.
- CUDA: NVIDIA's way to program its GPUs. Metal: Apple's.
- `tape`: narry's backend that writes operations down and computes when the numbers are read.

## Not known

- Any speed on NVIDIA's cards: nothing was rented. Times are from one laptop and from shared machines, so read the ratios.

## Links

- `first.nim`, `wgpu.nim`, `mlx_beside_numpy.py`, `mac.json`, `mac_mlx.json`, `prices.json`, beside this file
- [What a backend brings](https://pietroppeter.github.io/narry/devlog/what-a-backend-brings/)
