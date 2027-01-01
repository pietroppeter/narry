<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A product as wide as the processor

```yaml
did:
  - {kind: faster, part: cpu, what: "The product of two large tables of floats uses the processor's wide registers and takes about a third of the time with AVX-512, with the same bits"}
```

## Point

The product of two large tables of floats now uses the processor's wide registers, chosen when the program starts. It takes about a third of the time it took with AVX-512 and about 0.6 of it with AVX2, and not one bit of an answer changed. True of 26 December 2026: a later step brought it to Nimony and to a Mac.

## Facts

- Side 1,000, `float64`, one thread, Intel Xeon with AVX-512, nanoseconds a multiplication (less is better): 0.185 with the plain loop, 0.110 with registers of four, 0.068 with registers of eight, 0.033 with NumPy.
- NumPy is slower than narry up to side 16, about three times faster at sides 64 and 100, and about twice from side 200 on.
- What NumPy has more: an instruction that multiplies and adds with one rounding, and a kernel written by hand. We leave the first out (about 1.4 times faster) because the last digits would depend on the processor.
- The kernel keeps a tile of the answer in registers: 6 × 8 numbers with four `float64` a register, 12 × 16 with eight, twice as many columns for `float32`. It uses the vector types of gcc and clang, without assembly or a package.
- Blocks of 256 steps and 96 rows, copied in the order in which the kernel reads them. So a transposed table costs about the same.
- The bits stay because each number of the answer adds its products from the first to the last, each rounded. `tests/test_wide.nim` compares every bit with the plain loops at each width.
- A product keeps the plain loop under 12 rows on the left, because copying the right table would cost more than the kernel gains, or under 1,728 multiplications (measured). For `float64` the kernel of eight starts at 48 rows and 12 columns.
- Nimony, a Mac, JavaScript, whole numbers and complex numbers keep the plain loop. One thread only.
- It is an exception to decision 0088 (our own backends stay small and use no processor's own instructions). Pietro allowed it for this one request: decision 0096. `-d:narryPlainProduct` turns it off.

## Terms

- Register: where a processor holds the numbers it computes with. AVX2 registers hold 4 `float64`, AVX-512 registers 8.
- Kernel: the procedure that computes one tile.
- Tile: a small rectangle of the answer.

## Not known

- On that day, whether a tile helps on a Mac. *The wide product, elsewhere* measured it: it does.
- The time on a processor of AMD's: only an Intel one was measured.

## Links

- `measured.json`, `measure.sh` and `widebody.nim` (the kernels of that day), beside this file
- [A matrix product that fits the cache](https://pietroppeter.github.io/narry/devlog/a-product-that-fits-the-cache/), where the idea was tried
- [A table times a vector](https://pietroppeter.github.io/narry/devlog/a-table-times-a-vector/), the step before
- [The wide product, elsewhere](https://pietroppeter.github.io/narry/devlog/the-wide-product-elsewhere/), the step that followed
- [Decision 0096](https://pietroppeter.github.io/narry/decisions/#0096-the-matrix-product-may-be-as-wide-as-the-processor)
