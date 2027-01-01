<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Where arrays are used

```yaml
did:
  - {kind: found, part: functions, what: "76 of NumPy's names are used by half of the array libraries read, which says what to build first"}
```

## Point

Before choosing narry's first functions, the post counts who in Python depends on NumPy, what they ask of it, what an array is in each field, and who accepts the Array API standard. narry itself does not run in it.

## Facts

- Of the 15,000 most downloaded packages on PyPI, 1,666 (11%) require NumPy and 354 offer it as an option. pandas is required by 539, SciPy by 519.
- The source of 56 libraries was read by a script; 44 of them use arrays. They write 717 different NumPy names. 76 are used by half of the libraries or more: 53 of these are in the standard under the same name, 15 under another, 8 not at all.
- `float64` and `float32` are named by 32 of the 44 libraries, `uint8` by 28.
- 14 of the 44 have compiled code that reads NumPy's memory, so the layout of an array matters as much as its functions.
- Shapes differ by field: a photo is (height, width, 3), a satellite image (bands, rows, columns), a forecast (time, level, latitude, longitude). Libraries disagree on the order of the axes.
- 7 array libraries implement the standard themselves, 3 through a wrapper (CuPy, PyTorch, Dask). 10 of the 44 mention it. SciPy is far ahead, scikit-learn second; both keep it behind a switch, off by default.
- xarray is a layer that gives names to axes and labels to positions; it holds an array of another library. Zarr is a file format that cuts an array in compressed chunks; the shape of the chunks decides which question is cheap.
- 68% of the places where SciPy and scikit-learn write a NumPy name are in the standard under the same name, 20% more under another. scikit-learn uses 104 of SciPy's 1,777 public names (6%), mostly in `sparse`, `linalg` and `special`.
- For narry: choose the first functions by this ranking (Pietro agreed on 24 December 2026, decision 0025); treat `uint8` and `float32` as first-class; test many dimensions; leave named axes to a layer above; document the memory layout.

## Terms

- The standard: the Array API standard, a list of functions that array libraries agreed on.
- DLPack: a protocol by which libraries hand each other an array's memory.

## Not known

- Methods called on arrays (`a.sum()`) and indexing were not counted. Places in source are not calls: how often anything runs is unknown.
- The libraries were chosen by hand and are not a sample. Private code was not seen.

## Links

- `survey.json`, `pypi_deps.json`, `libraries.json`, `scipy_in_sklearn.json` in the post's data folder
- The post *The Array API standard*; decision 0025
