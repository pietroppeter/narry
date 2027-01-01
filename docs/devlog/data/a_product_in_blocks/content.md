<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A matrix product in blocks

```yaml
did:
  - {kind: faster, part: gpu, what: "The matrix product on a GPU works in blocks of 4 by 4 and is about six times faster at side 1,024"}
  - {kind: open, part: gpu, what: "Large tables still take about twice the time of MLX, Apple's library, and why is not known"}
```

## Point

On a GPU, the matrix product of narry, an array library for Nim, now gives each worker a block of 4 by 4 numbers of the answer and not one number, and is about six times faster at side 1,024. A long product with a small answer is also cut into pieces of 512 steps. True of 26 December 2026.

## Facts

- `float32`, milliseconds on GitHub's shared Mac (a virtual GPU), less is better:

| product | before | now | NumPy, on the processor | MLX |
|---|---:|---:|---:|---:|
| side 1,024 | 27 | 4.6 | 12.5 | 2.5 |
| side 2,048 | 203 | 29 | 96 | 12.8 |
| 32 × 100,000 times 100,000 × 8 | 23 | 1.8 | 1.4 | 1.1 |

- Why blocks: a number that is fetched serves four answers, so there is a quarter of the fetching for the same arithmetic.
- The kernel reads any array through its strides, so nothing is copied before a product. Each answer adds its products in the old order, with the same bits.
- Fourteen kernels were tried. Tiles in the group's memory lost to blocks of 4 by 4 for tables in order. Apple's instruction for products of 8 by 8 helped at side 1,024 (2.5 ms against 3.4) and not at 2,048, and needs a changed build of wgpu-native.
- Without checks of the indices the plain kernel is 1.5 times faster at side 2,048 and narry's blocks almost no faster. The checks stay, so that a mistake cannot read other memory.
- A model needs `X.T ∙ e`, 32 × 100,000 times 100,000 × 8. Its answer has 256 numbers, so few workers have work: blocks alone took 17 ms. Now, when the answer has at most 4,096 numbers and there are 1,024 steps or more, pieces of 512 are made at once and added (decision 0123).
- The pieces change last digits, and in the three products measured they come nearer to the exact answer: for `X.T ∙ e` the farthest number is 0.00014 away, where it was 0.0025.
- On Nimony some kernels were compiled again at every use (850 against 582), because the address of a short name was read after its variable was gone. The answers were right. It is repaired, and a test counts the compiled kernels.

## Terms

- Kernel: the program that each worker of a GPU runs.
- Strides: how far away the next number is in memory along each axis.
- MLX: Apple's array library.

## Not known

- Why MLX is still about twice as fast on large tables, and why one kernel without checks gave other last digits.
- Nothing was timed on graphics cards of NVIDIA and AMD, where tiles may win, nor on a Mac that is not shared.

## Links

- `mac.txt`, `kernels_mac.txt`, `cooperative_mac.txt`, `gen.py`, `product_that_day.nim` here
- [Decision 0123](https://pietroppeter.github.io/narry/decisions/#0123-on-a-gpu-a-product-is-made-in-blocks-and-a-long-one-in-pieces), [Upstream debt](https://pietroppeter.github.io/narry/upstream/)
- [MLX's kernel](https://github.com/ml-explore/mlx/blob/main/mlx/backend/metal/kernels/steel/gemm/gemm.h)
