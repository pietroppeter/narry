<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Arrays on small devices

```yaml
did:
  - {kind: found, part: words, what: "A library that learns the dtype when it runs carries the loops of every dtype, and a list of dtypes chosen when a program is built would make it small"}
```

## Point

Array libraries do run on microcontrollers, and the size of their code is what a general one has to solve. A library that learns the dtype while the program runs carries the loops for every dtype. The remedy they share is a list of what a program needs. narry's interface can stay as it is; a list of dtypes, chosen when a program is built, is the door to open.

## Facts

- Devices: from the Arduino Uno (31.5 KB for code, 2 KB of memory) to the Playdate (16 MB of memory). Code stays in flash, arrays in RAM. Asking for memory is risky over years, `float64` is slow on almost all, and answers have deadlines.
- Three kinds of library: loops (CMSIS-DSP, CMSIS-NN), arrays (ulab, Rust's ndarray and nalgebra), networks (TensorFlow Lite Micro, ExecuTorch, TinyMaix). Burn is of the last two kinds.
- One calculation (subtract each row's mean, add up the columns), in KB of code, less is better: CMSIS-DSP 0.6, a toy in Nim with fixed shapes 1.6, ndarray 8.5, Burn 270, narry 371, narry with `float32` alone 136 (an experiment). ulab adds 5.8 to 158 to MicroPython's 238, by how much of it is kept.
- ulab writes 25 loops for `a + b`, one for each pair of its five types. narry brings both arrays to one dtype first, so it needs one loop for each dtype and the conversions.
- Lists: ulab has 179 switches; in TensorFlow Lite Micro a program names its operations; an ExecuTorch tool lists operations and dtypes from the model.
- Memory plan: network libraries know every step before the first run, so arrays that never live at the same time share a place. The example goes from 22,792 to 9,408 bytes.
- Quantization stores a number in one byte with a scale and a zero. It is arithmetic on top of arrays, not a dtype.
- For narry: a list of dtypes, as the list of backends (decision 0037), and later of operations; a small backend may call Arm's loops; a backend that records can plan memory. Aim at the second micro:bit, the Pico 2 and above, not at the Uno.

## Terms

- Microcontroller: a computer in one chip.
- Flash and RAM: memory for code and constants, and memory for what changes.
- ulab: NumPy's arrays inside MicroPython.
- Burn: a Rust library of arrays and networks.

## Not known

- Speed: an emulator does not measure it.
- How much of Burn's size comes from the late dtype; it is a guess that it is most.
- Whether an array library for microcontrollers exists in Nim: one web search found none.
- ulab and narry were measured for a Cortex-M7, the others for a Cortex-M4F.

## Links

- [Decision 0037](https://pietroppeter.github.io/narry/decisions/#0037-the-set-of-backends-is-closed-when-a-program-is-built-not-when-narry-is-written)
- [An open set of backends](https://pietroppeter.github.io/narry/devlog/an-open-set-of-backends/)
- `sizes.json`, `measure.sh`, `planner.nim`, `still.nim`
