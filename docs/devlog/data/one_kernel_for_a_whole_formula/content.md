<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# One kernel for a whole formula

```yaml
did:
  - {kind: faster, part: gpu, what: "The operations of a formula, and the sum at its end, run as one kernel: 1.5 times faster in the middle of 14 formulas"}
```

## Point

On a GPU, narry (an array library for Nim) joins the operations of a formula, and the sum at its end, into one kernel. Memory is what a simple kernel waits for, so fewer walks through it take less time. The bits of the answers do not change. True of 26 December 2026.

## Facts

- `tanh(a * b) + 0.01 * a` was four kernels and is now one.
- An operation is written down, and computed when somebody needs its numbers: a reading, a matrix product, a sort, a slice or a transpose of the formula, a formula over a larger shape.
- One kernel joins up to 16 operations on up to six arrays. WebGPU promises eight arrays to a kernel; the answer and the list of what the kernel is told take two. When a formula does not fit, its argument with the longest formula is computed first.
- Numbers and shapes are told to the kernel, not written in its text, so a formula is compiled once. Compiling takes 8 to 79 ms on GitHub's Mac.
- Ten million numbers on that Mac, 14 formulas: the middle one takes 1.5 times less than with a kernel for each operation, the best 5.2, the worst 1.1. At 100,000 numbers the middle gain is 1.1, because most of the time is the wait at the end. On Linux, with Mesa's llvmpipe in place of a GPU, it is 1.9 at ten million.
- A random program found `0.0` turned into `-0.0`: the driver's compiler saw both steps and rewrote `0 - b` as `-b`. Each number now goes to the next step through `kept`, a function that changes nothing and that the compiler cannot see through. Without it, last digits move on the Mac in 3 of the 14 formulas, and on Linux in none.
- A step used twice is computed on the way the first time; the second time it is computed once more and stays. So `softmax` computes `exp` twice and gains only 1.1 times on the Mac, and nothing on Linux.
- A write into an array does not change a formula that waits: the array goes on with a copy.
- Two early measurements were wrong because of waits: sleeping added about 5 ms on the Mac, and wgpu-native's 8-bit answer, read as 32 bits, ended the wait too early on Linux.
- Tests compare the bits of 40 random programs.

## Terms

- Kernel: a small program that a GPU runs for every item.
- WGSL: the language of the kernels.

## Not known

- Times on a Mac that is not shared, and on NVIDIA's and AMD's cards.

## Links

- `timed.nim`, `mac.txt`, `linux.txt`, `moved.txt` and `text.txt`, beside this file
- [Decision 0122](https://pietroppeter.github.io/narry/decisions/)
- [An array in a GPU's memory](https://pietroppeter.github.io/narry/devlog/an-array-in-a-gpu/)
- [WGSL on reassociation and fusion](https://www.w3.org/TR/WGSL/#reassociation-and-fusion)
