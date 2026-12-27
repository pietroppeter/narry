/* Internal: the four kernels of the matrix product in blocks (wide.nim says what they are for).

   A kernel makes a tile of the answer: `tall` rows by `across` registers. The tile is taken out of `z`, takes `steps`
   products for each of its numbers, and is put back, and in between it stays in the processor's registers. `x` and `y`
   lie as they are read: `tall` numbers of `x` for a step, then the next. `down` is the way to the next row of `z`.

   No instruction is named and there is no assembly: a register is a vector type of the C compiler, gcc or clang. C and
   not Nim, because Nim 2 and Nimony both compile a C file, and only Nim 2 can name these types.

   A product is rounded, and then its sum: -ffp-contract=off, which wide.nim passes, keeps the compiler from making
   one instruction of the two, whose last digits are others. */
#include <stddef.h>
#include <stdint.h>

#define KERNEL(name, target, number, bytes, tall, across)                                                        \
  target void name(intptr_t steps, const number *x, const number *y, number *z, intptr_t down) {                 \
    typedef number lanes __attribute__((vector_size(bytes)));                                                    \
    typedef number inMemory __attribute__((vector_size(bytes), aligned(sizeof(number)), may_alias));             \
    enum { wide = bytes / sizeof(number) };                                                                      \
    lanes t[tall][across];                                                                                       \
    for (int r = 0; r < tall; r++)                                                                               \
      for (int c = 0; c < across; c++) t[r][c] = *(const inMemory *)(z + r * down + c * wide);                   \
    for (intptr_t s = 0; s < steps; s++) {                                                                       \
      lanes b[across];                                                                                           \
      for (int c = 0; c < across; c++) b[c] = *(const inMemory *)(y + c * wide);                                 \
      for (int r = 0; r < tall; r++)                                                                             \
        for (int c = 0; c < across; c++) t[r][c] += x[r] * b[c];                                                 \
      x += tall;                                                                                                 \
      y += across * wide;                                                                                        \
    }                                                                                                            \
    for (int r = 0; r < tall; r++)                                                                               \
      for (int c = 0; c < across; c++) *(inMemory *)(z + r * down + c * wide) = t[r][c];                         \
  }

#if defined(__x86_64__) || defined(_M_X64)

/* Six rows by two registers, or twelve: 12 registers of the 16 that AVX2 has, 24 of the 32 of AVX-512. */
KERNEL(narryTileFour, __attribute__((target("avx2"))), double, 32, 6, 2)
KERNEL(narryTileFour32, __attribute__((target("avx2"))), float, 32, 6, 2)
KERNEL(narryTileEight, __attribute__((target("avx512f"))), double, 64, 12, 2)
KERNEL(narryTileEight32, __attribute__((target("avx512f"))), float, 64, 12, 2)

/* How many float64 a register of this processor holds, for these kernels: 8, 4, or 0 where it has neither kind. */
static intptr_t registers(void) {
  __builtin_cpu_init();
  return __builtin_cpu_supports("avx512f") ? 8 : __builtin_cpu_supports("avx2") ? 4 : 0;
}

#else

/* ARM with 64 bits has 32 registers of two float64. The tile of six rows by eight is 24 of them, so it is the one
   above, in registers half as wide. The larger tile is never asked for there. */
KERNEL(narryTileFour, , double, 16, 6, 4)
KERNEL(narryTileFour32, , float, 16, 6, 4)
KERNEL(narryTileEight, , double, 16, 12, 8)
KERNEL(narryTileEight32, , float, 16, 12, 8)

static intptr_t registers(void) { return 4; }

#endif

/* The width the product works at. The processor is asked once; two threads that ask at the same time get, and write, the
   same answer. It is here and not in wide.nim because Nimony lets no thread read a global variable. */
static intptr_t lanes = -1;

intptr_t narryLanes(void) {
  if (lanes < 0) lanes = registers();
  return lanes;
}

/* Narrower, for a test or a measurement: 8, 4 or 0, and never wider than the processor is. */
void narrySetLanes(intptr_t wanted) {
  intptr_t most = registers();
  lanes = wanted >= 8 && most >= 8 ? 8 : wanted >= 4 && most >= 4 ? 4 : 0;
}
