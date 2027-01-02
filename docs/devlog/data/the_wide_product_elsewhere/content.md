<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The wide product, elsewhere

```yaml
did:
  - {kind: faster, part: cpu, what: "The product in blocks works on Nimony, 2.7 times as fast at side 400, and on a Mac"}
  - {kind: found, part: cpu, what: "On Linux with an ARM processor the blocks gain almost nothing, so the plain loops stay there"}
```

## Point

The matrix product in blocks, which uses the processor's wide registers, now works on Nimony and on a Mac too, with the same bits as before. On Linux with an ARM processor it gains about 3% on large tables and loses on thin ones, so narry keeps its plain loops there. (27 December 2026.)

## Facts

- Times are nanoseconds for each multiplication and its addition, on one thread; less is better.
- Nimony, `float64`, side 400: 0.145 before, 0.054 now (2.7 times as fast), as on Nim 2 (0.053). NumPy takes 0.031. At side 10 the product keeps the plain loop.
- GitHub's Mac (M1), `float64`: 0.168 with the plain loops and 0.103 with the blocks at side 1,000 (1.6 times as fast); 0.335 and 0.138 for 100,000 × 20 times 20 × 8 (2.4 times). `float32` at side 100 became 5% slower, and we left it.
- GitHub's Linux machine with an ARM processor: about 3% faster on large tables, and 0.325 against 0.210 on 1797 × 64 times 64 × 10. So narry keeps the plain loops there.
- On large tables NumPy is about twice as fast as the blocks on both of these machines. On a Mac laptop it takes 0.0046 at side 400, about twenty times less than our blocks on GitHub's Mac, because Apple's library uses a part of the processor made for matrix products.
- The first version had pieces of C inside the Nim code, which Nimony does not take. Both compilers can add a C file with `{.compile.}`, so the kernels are now in `kernels.c` (seventy lines, no assembly).
- `-ffp-contract=off` keeps a product and its sum as two roundings. One rounding would be faster, but the last digits would depend on the machine.
- Apple's processors have 32 registers of two `float64`. The tile of 6 × 8 takes 24 of them, so the same C serves.
- `tests/test_wide.nim` compares the bits with the plain loops on all of them.
- `-d:narryPlainProduct` still turns the blocks off. Decision 0096 stays: wide registers for the matrix product only.

## Terms

- Register: a place inside the processor where numbers must be to be computed with. A wide one holds several.
- Kernel: the small loop at the center of a product. It makes one tile, a small rectangle of the answer.
- Blocks: the whole way of making a product with copies of parts of the tables and a kernel.

## Not known

- Why the blocks do not help on Linux with ARM. Our guess: that processor is limited by how many multiplications it can start. We did not look at its counters.
- Nimony's time on a Mac.

## Links

- `measured.json` and `kernels_that_day.c`, beside this file
- [A product as wide as the processor](https://pietroppeter.github.io/narry/devlog/a-product-as-wide-as-the-processor/), the step before
- [Decision 0096](https://pietroppeter.github.io/narry/decisions/#0096-the-matrix-product-may-be-as-wide-as-the-processor)
- [OpenBLAS's kernel for ARM processors](https://github.com/OpenMathLib/OpenBLAS/blob/develop/kernel/arm64/dgemm_kernel_8x4.S)
