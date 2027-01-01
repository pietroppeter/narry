<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# A matrix product that fits the cache

```yaml
did:
  - {kind: found, part: cpu, what: "What narry's matrix product lacked beside Arraymancer's was width, several numbers in one instruction, and not care for the memory"}
```

## Point

The fast matrix product inside Arraymancer (Mamy Ratsimbazafy's Laser) is taken apart one idea at a time and rebuilt in about 200 lines of our own. narry's product already spared the memory; what it lacked is width, that is instructions that multiply 4 or 8 numbers at once.

## Facts

Times are nanoseconds for one multiplication and its addition, `float64`, square tables of side 1000 unless said, one thread, one virtual machine with AVX-512. Lower is faster.

- The definition (rows times columns): 0.74, but 5.8 at side 1024, where the lines of a column compete for the same shelves of the cache.
- By rows (two loops exchanged): 0.29 at both sides. narry's product, with two more improvements: 0.137.
- The full recipe (a tile of the answer kept in registers, blocks of 256 steps and 96 rows, copies in reading order): 0.125 with 2 numbers at a time, as narry uses; 0.063 with 4 (AVX2); 0.043 with 8 (AVX-512).
- With one rounding for a product and its sum: 0.030. Arraymancer takes 0.030, NumPy (OpenBLAS) 0.026.
- For the kernel of 4 numbers, blocks alone take off 2% at side 1000 and 12% at 2000; at 1024 blocks and copies together make it 3.3 times faster.
- gcc finds the wide instructions unreliably: at side 400 a tile of 6 by 8 in plain Nim was 4.9 times slower than one of 4 by 8. So the kernels name the registers, with the vector types of gcc and clang.
- Blocks need not change the last digits: each tile is taken out of the answer and added to, so the order of additions stays. Checked on Nim, Nimony and JavaScript, on seven shapes. One rounding does change them, and narry keeps it off.
- In JavaScript the recipe gains almost nothing at side 400: 1.1, where narry's product takes 1.2 and by rows 1.1. At side 10 it is 1.6 times slower than narry's. On thin tables it gains less.
- Result: a roadmap step, *A matrix product as wide as the processor*, with the same bits.

## Terms

- **Line**: eight neighbouring `float64`, fetched at once.
- **Register**: where a processor holds the numbers it computes with; 16 or 32 of them.
- **Kernel**: the small product that fills one tile of the answer.
- **BLAS**: the family of libraries that NumPy takes its product from; OpenBLAS and BLIS are two.

## Not known

- Not tried: AMD, a Mac, `float32`, whole numbers, several cores, the time on Nimony.
- Goto and van de Geijn's paper of 2008 could not be opened.

## Links

- Laser: https://github.com/mratsim/laser
- BLISlab: https://arxiv.org/abs/1609.00076
- MOMMS: https://arxiv.org/abs/1904.05717
- Issue 422 of Arraymancer: https://github.com/mratsim/Arraymancer/issues/422
