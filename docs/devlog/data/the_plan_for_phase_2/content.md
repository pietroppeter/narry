<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The plan for phase 2

```yaml
did:
  - {kind: added, part: records, what: "The plan of phase 2: the functions first, then the speed"}
```

## Point

The plan of 25 December 2026 for phase 2. The phase finishes the core of the Array API standard (everything outside linear algebra and Fourier transforms), then makes it fast. Its rules: research before each hard choice, functions first, speed last. It has 8 build steps, 3 research steps and 5 side quests.

## Facts

- The core has 187 names. On that day 54 were done, 56 started (nearly always without complex numbers) and 77 missing.
- The milestone is M3: every row of the coverage map outside the two extensions done, with NumPy's values on Nim, Nimony and JavaScript, except the three DLPack rows, which wait for the C interface.
- Five stretches; the steps of one run at the same time, and side quests run beside them without holding them up.
  1. Fill in the functions: what the formulas lack, the other elementwise functions, casting. Beside them, the research on indexing and a Mandelbrot set.
  2. Choose items: arrays between the brackets, the rest of creation and sets, the research on complex numbers. Side quest: missing values.
  3. Complex numbers, and the research on speed. Side quests: a plugin for Nimony, the price of a small array.
  4. Speed: no temporaries, faster loops. Side quest: a spectrogram.
  5. The milestone post.
- Why research on indexing first: in phase 1 a syntax was proposed before reading how others write it, and it had to be changed.
- Why complex numbers come last among the functions: they are added to every kernel, so earlier they would have to be taken up again for each new function.
- Why speed is last: some kernels would otherwise be made fast twice. The cost: what is slow stays slow until stretch 4.
- Measured before: on a million numbers narry's `a + b * c` takes more than twice the time of one loop by hand; on C, adding two transposed arrays of 4,000 by 4,000 takes four times as long as adding them the plain way round.
- Risks: the phase grows, a step collects leftovers, JavaScript is slow with complex numbers, speed changes a value.
- Asked of Pietro: functions first, then speed?

## Terms

- **Kernel**: the code that computes one operation.
- **Mask**: an array of bools, one for each item.
- **Backend**: the part that holds the numbers and computes with them.
- **DLPack**: the way two array libraries share the same memory.
- **Referee**: the program that compares narry with NumPy.

## Not known

- How NumPy, Eigen, Julia and JAX avoid temporaries and make loops fast is general knowledge here, to be checked by the research step.
- How a complex array will sit in memory.

## Links

- [What does a + b * c cost?](https://pietroppeter.github.io/narry/devlog/what-does-a-plus-b-times-c-cost/)
- [Are smaller strides faster?](https://pietroppeter.github.io/narry/devlog/are-smaller-strides-faster/)
- [Decision 0050](https://pietroppeter.github.io/narry/decisions/#0050-a-phase-opens-with-a-step-for-its-plan-whose-article-discusses-what-the-phase-will-do)
