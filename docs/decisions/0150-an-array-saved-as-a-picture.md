---
title: An array is saved as a picture by a module of its own
domain: The design of the library
status: accepted
date: 2027-01-01
---

## Context

`draw` (decision 0028) explains an array with a large tile for each number. Four coding agents that had never seen narry needed the other thing, a pixel for each number, and
each wrote a PNG or BMP writer of its own (the post [Four agents who had never seen narry](../devlog/four-agents-who-had-never-seen-narry/)).

## Decision

Pietro was shown the names, four examples and the pictures they make, and answered: "Ok to both" (1 January 2027; the other was about the pages the post shows).

The module `narry/picture`, which `import narry` does not bring, has:

1. **`savePicture(path, a, colours, low, high, zoom)`**, which writes a PNG, and **`picture(a, ...)`**, which gives the same bytes in a string, for a web page. On JavaScript there is only
   `picture`, because a page has no files.
2. **Colours are a list of `"#rrggbb"`**, from the smallest number to the largest. `viridis` (the default, as in matplotlib), `magma` and `greys` are such lists. There is no type for a
   colour map, and no list of names to look up.
3. **`low` and `high`** are the numbers with the first and the last colour: the smallest and the largest of the array when they are not given, and false and true for bools.
4. **A third axis of 3 or 4 is red, green, blue and how solid**: floats from 0 to 1, integers from 0 to 255, cut beyond, as matplotlib's `imshow`.
5. **A NaN is transparent.**
6. **No dependency**: the PNG and its compression are written in the module, from the standards.

The other ways:

1. `savePng` and `png`, or `imsave` as in matplotlib, whose arguments are `cmap`, `vmin` and `vmax`.
2. An enum of colour maps, which a user cannot add to.
3. The package zippy, which compresses better, and would be narry's first dependency.
4. Part of `import narry`.

## Consequences

- PNG is the only format. A browser, a phone and nimib's `nbImage` all show it.
- Python does not get it: matplotlib and Pillow are there.
