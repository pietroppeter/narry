<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Arrays on a GPU, from Python

```yaml
did:
  - {kind: added, part: python, what: "Arrays on a GPU from Python, with the extra narry[gpu], and scikit-learn computes there"}
  - {kind: open, part: python, what: "NVIDIA's and AMD's cards are not tried"}
```

## Point

`ny.asarray(table, dtype=ny.float32, device="gpu")` puts an array on the GPU from Python, and scikit-learn computes there. It pays for products of large tables and for long formulas over millions of numbers, not for small arrays, nor for the logistic regression we timed.

## Facts

- An extra, `narry[gpu]`, from version 0.3.0 on. It installs the package `wgpu`, which carries wgpu-native, the library that reaches the GPU through Metal, Vulkan or DirectX. narry's own package grows from 1.0 to 1.1 MB.
- narry must start without that library, so it is built with `-d:narryWgpuLater`, which opens it at the first array on the GPU. Without the package or without a GPU, the error says which is missing.
- WebGPU has numbers of 32 bits only. On the GPU `int64` gives `int32`; a whole number that does not fit is an `OverflowError`; `float64` is a `ValueError`, because digits would be lost silently (decision 0131, accepted by Pietro on 27 December 2026).
- With an error for `int64` too, 502 of scikit-learn's 770 array API tests failed. Now 753 pass on GitHub's Mac and 755 on Linux. 15 need a dtype our GPU backend lacks: 12 in functions that hand back `float64`, 3 that want complex numbers. On the Mac 2 more stop because `float32` cannot show that the loss still falls.
- `bincount` was added, with NumPy's name and answers: many of those tests needed it.
- Times on GitHub's Mac (3 cores, virtual GPU), `float32`, in ms, less is better: NumPy, narry on the processor, narry on the GPU.
  - Ten numbers, add 1 and sum: 0.002, 0.03, 1.6
  - A formula over 4 million numbers: 15, 23, 13
  - Sums of squares by column, 100,000 by 100: 7.5, 12, 14
  - A product, 1,500 by 1,500: 29, 395, 24
  - `LogisticRegression().fit`, 100,000 by 100: 124, 187, 531
  - `PCA(5).fit`, the same table: 22, 88, 50
- The regression is slower on the GPU because SciPy's optimizer works on the processor: 98 trips in one fit of 15 steps, with only a table times a vector between two of them.
- The regression gets 0.96939 of the rows right in all three ways.
- Our 17 tests of the GPU also pass on GitHub's Windows machine, where the processor does the GPU's work.

## Terms

- Extra: other packages that a Python package installs only when asked.
- WebGPU: the way browsers reach a GPU.

## Not known

- A card of NVIDIA's or AMD's, and a Mac with an Intel processor: not tried.
- scikit-learn's tests on a GPU on Windows: not run.

## Links

- `mac.json`, `checks.json`, `time.py`, here
- [An array in a GPU's memory](https://pietroppeter.github.io/narry/devlog/an-array-in-a-gpu/), the backend
- [A model that learns on a GPU](https://pietroppeter.github.io/narry/devlog/a-model-that-learns-on-a-gpu/), from which size it wins
- Decisions 0115, 0121, 0130, 0131
- [wgpu on PyPI](https://pypi.org/project/wgpu/)
