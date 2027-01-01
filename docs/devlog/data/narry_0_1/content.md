<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# narry 0.1, a Christmas release

```yaml
did:
  - {kind: added, part: entry, what: "Release 0.1: 185 names of the standard, three backends"}
```

## Point

The first release of narry, an array library for Nim that follows the Python array API standard. The post speaks from 25 December 2026, the day 0.1.0, 0.1.1 and 0.1.2 came out, and is about 0.1.2. The library was then called nimarray. It is an experiment: for real work in Nim, the post recommends Arraymancer.

## Facts

- 185 of the standard's 226 names. 14,157 calls are compared with NumPy 2.5.5's answers, all but 386 to the last bit. In those, NumPy's own answer changes between machines.
- One source for Nim 2.4 or later (C and JavaScript) and Nimony.
- Three backends: plain Nim (the default), Arraymancer's tensors (Nim 2 on C), and a toy that records and computes later.
- On Nimony, `oneLoop()` turns a formula into one loop, with the same bits: only `float64` arrays of one shape, each in one block; the rest runs as written. Twelve operations on a million numbers went from 7.0 to 0.8 nanoseconds a number (NumPy: 7.0).
- Speed beside NumPy on one thread, on a cloud machine. Ten items: 158 operations faster, 11 even, 7 slower. A million: 21 faster, 97 even, 58 slower, and the typical one takes 1.5 times NumPy's time.
- 74 differences between the compilers are listed, a few about JavaScript. Five are silent: both run, and print different things.
- Missing: linear algebra beyond products, Fourier transforms, threads in the default backend, a GPU, a Python package.
- Pietro's reasons, in his words: the array API standard gives an interface library a reference, and automatic programming makes the ambition possible. Goal: scikit-learn.
- How it was made: Claude writes the code and the pages; Pietro directs, decides and reviews by reading posts, not code.
- Pietro asks for feedback on two choices. Two lists between the brackets are refused, with `pointsAt` for pairs and `blockAt` for a block. The matrix product is `∙`, or `matmul`.
- The snowflake at the top is Clifford Reiter's model of 2005, on 14,641 tiles. A text is the seed of its weather. Five crystals have the same steps, the same count of ice and the same sum of water as NumPy's.

## Terms

- **Backend**: the part that holds the numbers and computes with them, behind the interface.
- **View**: a part of an array that shares its memory.
- **Nimony**: the new Nim compiler, still being built.
- **Plugin**: a small program that Nimony runs on a module while it compiles.

## Not known

- Bugs where no compared call looks: nobody has read the code line by line.
- The timings of the formulas were measured once, on a shared machine.

## Links

- [A Nimony plugin that knows arrays](https://pietroppeter.github.io/narry/devlog/a-plugin-that-knows-arrays/), [Arraymancer as a backend](https://pietroppeter.github.io/narry/devlog/arraymancer-as-a-backend/), [narry for Python](https://pietroppeter.github.io/narry/devlog/narry-for-python/)
- [A fresh Nimony, and fifty questions for two compilers](https://pietroppeter.github.io/narry/devlog/a-fresh-nimony/)
- [The next release](https://pietroppeter.github.io/narry/devlog/narry-0-2/)
- [Reiter's article](https://www.patarnott.com/pdf/SnowCrystalGrowth.pdf)
