<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# How small can narry get?

```yaml
did:
  - {kind: found, part: cpu, what: "narry runs on an emulated processor of a small device, in 344 KB, or 137 KB with the loops of float32 alone"}
```

## Point

narry, an array library for Nim, compiles, without a change, for the processor of a small device with no operating system, and its tests pass on an emulated one. The smallest program is 344 KB, and 137 KB when only the loops for `float32` are compiled.

## Facts

- The processor is an ARM Cortex-M7, as in the Playdate, a game console with 16 MB of memory. It has 32-bit integers and computes with `float32`; `float64` is imitated by routines that use whole numbers.
- The program makes four numbers, multiplies, adds and sums them. Compiled for the smallest code: 13 KB for Nim and C alone, 344 KB with narry and every dtype, 325 KB without complex numbers, 184 KB with `bool`, `int64` and the two floats, 160 KB without `float64`, 137 KB (60% less than 344) with only `float32`. With every dtype, `-O2` gives 412 KB and `-O3` 520 KB.
- The linker cannot drop the unused loops: in narry the dtype is a value read when the program runs, so every loop is called from somewhere.
- With only `float32` the casts go from 42 KB to 1 KB. C's libraries stay at 49 KB, because `sin`, `exp` and `pow` compute in `float64` and round at the end.
- The experiment is a script that changes a copy of narry: each loop is kept only if `-d:narryDtypes` names its dtype. An array of another dtype cannot be made: it fails with a message.
- In the smallest build `arange(12)` fails, because it makes `int64`.
- All 28 test files pass on the emulator, the comparison with NumPy's values included.
- A snowflake of 510 steps on 14,641 tiles takes 3.8 million instructions a step in `float32` and 22.1 million in `float64`. The most memory in use is 0.57 MB and 1.10 MB. Each step asks for 727 pieces of memory. Both grow the same crystal.
- On a real console a step later took 402 ms, then 8 ms once it was written by hand as one loop.
- Decision 0088: narry's own backends need no package and stay minimal and fast enough; the interface leads to more powerful ones. The CPU backend must keep compiling for such a processor; nothing is promised about size.
- A new roadmap step, *Only the loops a program needs*, turns the experiment into a switch.

## Terms

- Backend: what holds the numbers and computes.
- QEMU: an emulator, here of a board with a Cortex-M7.
- Cast: changing an array's dtype.

## Not known

- Time on a real device was not measured in this step, nor any other processor, nor Nimony.
- A list of operations beside the list of dtypes was not tried.

## Links

- `measured.json`, `measure.py`, `few_dtypes.py`, beside this file
- [Growing a snowflake on a Playdate](https://pietroppeter.github.io/narry/devlog/a-snowflake-with-a-crank/)
- [Decision 0088](https://pietroppeter.github.io/narry/decisions/)
