<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Labels and chunks

```yaml
did:
  - {kind: found, part: entry, what: "Names for axes, labels and stored chunks stay outside narry, as layers around an array"}
```

## Point

Should narry take pieces of xarray (names for axes, labels for positions) and Zarr (arrays stored in chunks)? No: both are layers around an array. Try each as a side quest outside `src/`. Pietro chose this option (A) on 24 December 2026; it is decision 0024.

## Facts

- xarray has four layers: names, labels, datasets, trees. All of it is 89,871 lines; its `namedarray` (names) is 3,600. Julia's NamedDims.jl is 1,209. xarray's roadmap wants the names as a package of their own.
- Names prevent silent errors: subtracting a mean per day from a 3 by 3 table pairs it with the cities by position, and gives no error and wrong numbers.
- xarray pairs axes by name in any order. PyTorch and NamedDims.jl pair by position and refuse two different names in a pair (an axis without a name goes with any). NamedDims.jl keeps names in the type; the others keep them as values.
- Labels are where a data frame library begins: they need an index (xarray uses pandas's), a search for numbers and dates, and missing values.
- PyTorch put names inside its tensor: a prototype from version 1.3 to 2.12, gone from the documentation after that.
- Zarr: a JSON description and a file for each chunk. A toy in 67 lines of Nim writes a store that zarr-python 3.5.0 reads. It lacks compression (C libraries), stores other than a folder, and the rest of the format.
- Zarr format 3 has `dimension_names`, a place for a names layer's names.
- narry's 13 dtypes are all among Zarr's 14 named types, with the same names; Zarr also has `float16`.
- A names layer needs only the standard's functions: `mean` with `axis`, `permute_dims`, `expand_dims`, `take`, broadcasting. All were planned on the day of the post.
- A Zarr reader needs one thing from narry: an array from existing bytes, without a copy. It belongs to the step *The backend behind a C ABI*.

## The options

- A (chosen): two side quests, *Axes with names* and *A real weather store*.
- B: names inside `Array`. Every function then needs a rule for names.
- C: a names module now, before the functions it stands on.
- D: a small xarray and a Zarr package as projects of their own.

## Terms

- Chunk: a block of the array, stored as one file, or with others in one file (a shard).
- Codec: a step from chunk to file bytes.
- Store: where the files are: a folder, a zip file, a cloud bucket, a web server.

## Not known

- xarray was not run, and speed was not measured.
- No search was made for a Nim library that decompresses.
- Where PyTorch says why its page went away was not found.

## Links

- [Decision 0024](https://pietroppeter.github.io/narry/decisions/)
- `named.nim`, `labelled.nim`, `zarrtoy.nim`, `check_zarr.py`, `sizes.json`, `web_checks.txt`
