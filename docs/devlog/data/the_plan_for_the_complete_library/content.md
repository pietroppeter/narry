<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# The plan for the complete library

```yaml
did:
  - {kind: found, part: python, what: "A first version of the Python package passes all 770 of scikit-learn's own tests for other arrays"}
```

## Point

The plan of 26 December 2026 for phase 6, the last before narry is announced: one release of the whole library, for Nim and for Python. The Python package, which looked like the largest part, already passes scikit-learn's own tests. The plan says what must come before the announcement and what can wait.

## Facts

- We added the 14 Fourier functions to the Python try-out, in 74 lines, and ran two suites on Linux (Intel, ARM), Mac (Apple's chips, Intel) and Windows.
- scikit-learn's tests for other libraries' arrays: all 770 pass on every system.
- The standard's tests: about 1,450 pass. 24 to 28 fail with NumPy too; 11 to 15 fail only with narry. Nine of these are DLPack on every system, one is the tolerance of `pinv` for a stack of tables, the rest are corners (the sign of a NaN, some complex numbers).
- Those corners change with the system mostly because NumPy asks each system's C library, and partly by the draw of the examples; narry's answers do not change.
- Windows could not load the library until the C compiler's files were put inside it with Nim's option `--passL:-static`.
- Not tried: speed, installation, several threads at once. On Python without the global lock, four threads still crash the package.
- Five stretches: the last names; the files of a release (Python package, ready-made libraries, browser tests); pages for a new reader; what was learned (an article on the effort, the stage); the release and the milestone.
- Eighteen steps had gathered in the phase. Twelve could wait: only two, about speed on a Mac, would perhaps be missed on the first day.
- Three sizes were proposed. A: 11 steps, recommended. B: 13, with two steps on speed on a Mac. C: all 23.
- Pietro's answers, 27 December: B, plus a user's own function over a whole array, so 14 steps, with nine moved to phase 7; the release is 0.3.0; he has an account on PyPI.

## Terms

- **DLPack**: how two libraries lend each other an array without copying it.
- **Stage**: the rules, the tools and the site of this repository, for the next library to start from.
- **Upkeep**: the second part of a project, when users decide what comes next.
- **algy, learny**: the next libraries, after SciPy and scikit-learn.

## Not known

- Whether narry moves to SciNim: to be asked after the first months.
- Whether nimlang, which brings Nim into a Python project, will have Nim 2.4 in time. Otherwise GitHub's machines build with plain Nim.
- The standard's tests ran with 20 examples each, fewer than the default, from a fixed seed: others can find more.

## Links

- [narry for Python](https://pietroppeter.github.io/narry/devlog/narry-for-python/), the first try
- [A PCA and a line](https://pietroppeter.github.io/narry/devlog/a-pca-and-a-line/)
- [The last names](https://pietroppeter.github.io/narry/devlog/the-last-names/)
- [array-api-tests](https://github.com/data-apis/array-api-tests)
